#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <sys/time.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "dashboard.h"

#include "secrets.h"
static_assert(sizeof(AP_PASSWORD) >= 9 && sizeof(AP_PASSWORD) <= 64, "Set a local AP password of 8-63 bytes in secrets.h");
const char* AP_NAME = "SmartSolar";
constexpr uint8_t SDA_PIN=21, SCL_PIN=22, BAT_PIN=34, CHARGER_PIN=35;
constexpr uint8_t DHT_PIN=27;
DHT dht(DHT_PIN,DHT11);
float temperature=NAN,humidity=NAN;
uint32_t lastDHT=0;
constexpr uint8_t SOLAR_ADDR=0x40, LOAD_ADDR=0x41, LCD_ADDR=0x27;
TwoWire loadBus(1);  // Load INA219 only: SDA GPIO32, SCL GPIO33
constexpr float CAPACITY_AH=1.2f, NOMINAL_V=3.7f, RESERVE_SOC=10.0f;
// Adjust from DMM calibration; defaults are nominal resistor/shunt values.
constexpr float BAT_RATIO=2.0f, CHARGER_RATIO=168.0f/68.0f;
constexpr float BAT_GAIN=1.0f, BAT_OFFSET=0.0f, CHARGER_GAIN=1.0f, CHARGER_OFFSET=0.0f;
constexpr float CURRENT_DEADBAND=0.0015f, LOAD_ACTIVE=0.003f;
constexpr uint32_t SAMPLE_MS=1000, SAVE_MS=300000, HISTORY_N=300;
constexpr int32_t IST_OFFSET=19800;
struct Meter {
  uint8_t address; float shuntOhm, gainI, offsetI, gainV, offsetV; bool configured=false, ok=false;
  float v=NAN,i=NAN,p=NAN,rawP=NAN;
  Meter(uint8_t a,float r,float gi,float oi,float gv,float ov):address(a),shuntOhm(r),gainI(gi),offsetI(oi),gainV(gv),offsetV(ov){}
};
Meter solar(SOLAR_ADDR,0.1f,1,0,1,0), load(LOAD_ADDR,0.1f,1,0,1,0);
struct Day { int32_t key; double solarWh, loadWh; };
struct Ledger { uint32_t magic; double solarWh, loadWh, undatedSolar, undatedLoad; Day days[7]; };
constexpr uint32_t MAGIC=0x534F4C32;
Ledger ledger={}; bool dirty=false,nvsOK=false,saveOK=true;
struct Record { uint32_t sec; int64_t epoch; float sv,si,sp,lv,li,lp,bv,soc,temp,rh; };
Record history[HISTORY_N]; uint16_t head=0,count=0;
Preferences prefs; WebServer server(80);
float batteryV=NAN, chargerV=NAN, soc=NAN, backup=NAN;
bool low=false, sun=false, lcdOK=false, haveSample=false;
const char* status="Starting";
uint32_t lastSample=0,lastSave=0,lastLCD=0,lastWifi=0,lastTick=0;
uint64_t uptimeMs=0; uint8_t lcdPage=0; int64_t lastEpoch=0;
float previousSolar=NAN,previousLoad=NAN;

void invalidate(Meter &m);
void sampleMeter(Meter &m,bool sourceSide,TwoWire &port);
Day* getDay(int32_t key,bool create);

bool ping(uint8_t addr){Wire.beginTransmission(addr);return Wire.endTransmission()==0;}
bool writeReg(TwoWire &port,uint8_t addr,uint8_t reg,uint16_t val){port.beginTransmission(addr);port.write(reg);port.write(uint8_t(val>>8));port.write(uint8_t(val));return port.endTransmission()==0;}
bool readReg(TwoWire &port,uint8_t addr,uint8_t reg,uint16_t &val){port.beginTransmission(addr);port.write(reg);if(port.endTransmission(false)!=0)return false;if(port.requestFrom(addr,uint8_t(2))!=2)return false;val=(uint16_t(port.read())<<8)|uint8_t(port.read());return true;}
float smooth(float old,float value){return isfinite(old)?0.45f*value+0.55f*old:value;}
void invalidate(Meter &m){m.ok=false;m.v=m.i=m.p=m.rawP=NAN;}
void sampleMeter(Meter &m,bool sourceSide,TwoWire &port){
  if(!m.configured){m.configured=writeReg(port,m.address,0,0x399F);invalidate(m);return;}
  uint16_t sh,bus,cfg;
  if(!readReg(port,m.address,0,cfg)||cfg!=0x399F||!readReg(port,m.address,1,sh)||!readReg(port,m.address,2,bus)){
    m.configured=false;invalidate(m);return;
  }
  const float shuntV=int16_t(sh)*0.00001f;
  float v=((bus>>3)*0.004f+(sourceSide?shuntV:0.0f))*m.gainV+m.offsetV;
  float i=(shuntV/m.shuntOhm)*m.gainI+m.offsetI;
  if(!isfinite(v)||!isfinite(i)||v< -0.08f||v> (sourceSide?16.0f:4.5f)||fabsf(i)>1.0f){invalidate(m);return;}
  v=fmaxf(v,0); if(fabsf(i)<CURRENT_DEADBAND)i=0;
  m.rawP=v*i; m.v=smooth(m.v,v);m.i=smooth(m.i,i);m.p=m.v*m.i;m.ok=true;
}
float adcVoltage(uint8_t pin,float ratio,float gain,float offset){uint32_t mv=0;for(uint8_t k=0;k<16;k++)mv+=analogReadMilliVolts(pin);return (mv/16000.0f)*ratio*gain+offset;}
float estimateSOC(float v){
  const float x[]={3.0,3.3,3.5,3.6,3.7,3.75,3.8,3.9,4.0,4.1,4.2};
  const float y[]={0,3,8,15,25,40,55,70,82,93,100};
  if(v<=x[0])return 0;if(v>=x[10])return 100;
  for(int k=1;k<11;k++)if(v<=x[k])return y[k-1]+(v-x[k-1])*(y[k]-y[k-1])/(x[k]-x[k-1]);return NAN;
}
int64_t epochNow(){time_t t=time(nullptr);return t>=1704067200LL?int64_t(t):0;}
int32_t dayKey(int64_t t){return int32_t((t+IST_OFFSET)/86400);}
Day* getDay(int32_t key,bool create){
  Day* oldest=&ledger.days[0];
  for(auto &d:ledger.days){if(d.key==key)return &d;if(d.key<oldest->key)oldest=&d;}
  if(!create)return nullptr;*oldest={key,0,0};return oldest;
}
void addEnergy(double s,double l,int64_t start,int64_t end){
  if(s==0&&l==0){if(start&&end&&solar.ok&&load.ok&&!getDay(dayKey(end),false)){getDay(dayKey(end),true);dirty=true;}return;}
  ledger.solarWh+=s;ledger.loadWh+=l;dirty=true;
  if(!start||!end||end<start||end-start>4){ledger.undatedSolar+=s;ledger.undatedLoad+=l;return;}
  int32_t a=dayKey(start),b=dayKey(end);
  if(a==b){Day*d=getDay(b,true);d->solarWh+=s;d->loadWh+=l;}
  else {double f=double(int64_t(b)*86400-IST_OFFSET-start)/double(end-start);f=fmax(0,fmin(1,f));Day*d=getDay(a,true);d->solarWh+=s*f;d->loadWh+=l*f;d=getDay(b,true);d->solarWh+=s*(1-f);d->loadWh+=l*(1-f);}
}
void saveLedger(uint32_t now){if(now-lastSave<SAVE_MS)return;lastSave=now;if(dirty&&nvsOK){saveOK=prefs.putBytes("ledger",&ledger,sizeof(ledger))==sizeof(ledger);if(saveOK)dirty=false;}}
void acquire(uint32_t now){
  uint32_t dt=now-lastSample;lastSample=now;int64_t epoch=epochNow();
  sampleMeter(solar,true,Wire);sampleMeter(load,false,loadBus);
  float bv=adcVoltage(BAT_PIN,BAT_RATIO,BAT_GAIN,BAT_OFFSET);
  float cv=adcVoltage(CHARGER_PIN,CHARGER_RATIO,CHARGER_GAIN,CHARGER_OFFSET);
  batteryV=(bv>=2.5f&&bv<=4.35f)?smooth(batteryV,bv):NAN;
  chargerV=(cv>=0&&cv<=6.5f)?cv:NAN;
  // HW-736 CN3065: onboard LEDs indicate cell charge state. No LED wires to ESP32.
  soc=isfinite(batteryV)?estimateSOC(batteryV):NAN;
  low=isfinite(batteryV)&&(batteryV<=3.5f||soc<=15);
  sun=solar.ok&&solar.v>=4.4f;
  bool solarOn=solar.ok&&solar.rawP>=LOAD_ACTIVE*fmaxf(solar.v,0.1f);
  bool loadOn=load.ok&&load.rawP>0&&load.rawP>=LOAD_ACTIVE*fmaxf(load.v,0.1f);
  if(isfinite(chargerV)&&chargerV>6.0f)status="High input";
  else if(!solar.ok||!load.ok)status="Unknown";
  else if(solarOn&&loadOn)status="Solar + Load";
  else if(solarOn)status="Solar input";
  else if(loadOn)status="Discharging";
  else if(isfinite(chargerV)&&chargerV>0.5f&&chargerV<4.4f)status="Weak input";
  else status="Idle";
  backup=(loadOn&&solar.ok&&!solarOn&&chargerV<=0.5f&&isfinite(soc)&&load.p>0.01f)?CAPACITY_AH*NOMINAL_V*fmaxf(0,soc-RESERVE_SOC)/100.0f/load.p:NAN;
  if(haveSample&&dt<=2500){
    double s=(isfinite(previousSolar)&&solar.ok)?(fmaxf(0,previousSolar)+fmaxf(0,solar.rawP))*0.5*dt/3600000.0:0;
    double l=(isfinite(previousLoad)&&load.ok)?(fmaxf(0,previousLoad)+fmaxf(0,load.rawP))*0.5*dt/3600000.0:0;
    addEnergy(s,l,lastEpoch,epoch);
  }
  previousSolar=solar.rawP;previousLoad=load.rawP;lastEpoch=epoch;haveSample=true;
  history[head]={uint32_t(uptimeMs/1000),epoch,solar.v,solar.i,solar.p,load.v,load.i,load.p,batteryV,soc,temperature,humidity};
  head=(head+1)%HISTORY_N;if(count<HISTORY_N)count++;
  Serial.printf("Solar %.3f V %.4f A | Load %.3f V %.4f A | Bat %.3f V | VIN %.3f | %s\n",solar.v,solar.i,load.v,load.i,batteryV,chargerV,status);
}
// Common PCF8574 backpack pin mapping: P0 RS, P1 RW, P2 E, P3 backlight, P4..7 D4..7.
void lcdOut(uint8_t b){Wire.beginTransmission(LCD_ADDR);Wire.write(b|0x08);if(Wire.endTransmission()!=0)lcdOK=false;}
void lcdNibble(uint8_t n,bool rs){uint8_t b=(n&0xF0)|(rs?1:0);lcdOut(b);lcdOut(b|4);lcdOut(b);}
void lcdByte(uint8_t b,bool rs=false){lcdNibble(b,rs);lcdNibble(b<<4,rs);}
void initLCD(){lcdOK=ping(LCD_ADDR);if(!lcdOK)return;delay(50);lcdNibble(0x30,false);delay(5);lcdNibble(0x30,false);delayMicroseconds(150);lcdNibble(0x30,false);lcdNibble(0x20,false);lcdByte(0x28);lcdByte(0x08);lcdByte(0x01);delay(2);lcdByte(0x06);lcdByte(0x0C);}
void lcdLine(uint8_t row,const char* line){lcdByte(row?0xC0:0x80);size_t n=strlen(line);for(uint8_t j=0;j<16;j++)lcdByte(j<n?line[j]:' ',true);}
String localIP(){return WiFi.status()==WL_CONNECTED?WiFi.localIP().toString():WiFi.softAPIP().toString();}
void showLCD(){if(!lcdOK){initLCD();if(!lcdOK)return;}char a[40],b[40];
  switch(lcdPage){
    case 0: if(solar.ok){snprintf(a,sizeof(a),"S%.2fV %.3fA",solar.v,solar.i);snprintf(b,sizeof(b),"Solar %.3fW",solar.p);}else{strcpy(a,"Solar sensor");strcpy(b,"No data");}break;
    case 1: if(load.ok){snprintf(a,sizeof(a),"Load %.2fV",load.v);snprintf(b,sizeof(b),"Power %.3fW",load.p);}else{strcpy(a,"Load sensor");strcpy(b,"No data");}break;
    case 2: if(isfinite(soc))snprintf(a,sizeof(a),"Bat %3.0f%% %s",soc,low?"LOW":"");else strcpy(a,"Battery --");snprintf(b,sizeof(b),"%s",status);break;
    case 3: snprintf(a,sizeof(a),"Gen %.2fWh",ledger.solarWh);snprintf(b,sizeof(b),"Use %.2fWh",ledger.loadWh);break;
    case 5: if(isfinite(temperature)&&isfinite(humidity)){snprintf(a,sizeof(a),"Temp %.1f C",temperature);snprintf(b,sizeof(b),"Humidity %.0f%%",humidity);}else{strcpy(a,"DHT11 sensor");strcpy(b,"No data");}break;
    default: snprintf(a,sizeof(a),"WiFi %s",WiFi.status()==WL_CONNECTED?"Router":"AP local");snprintf(b,sizeof(b),"%s",localIP().c_str());break;
  }lcdLine(0,a);lcdLine(1,b);
}
String num(double x,uint8_t digits=3){return isfinite(x)?String(x,static_cast<unsigned int>(digits)):String("null");}
String jsonBoolean(bool v){return v?"true":"false";}
String dayLabel(int32_t key){time_t t=time_t(int64_t(key)*86400);struct tm tmv;gmtime_r(&t,&tmv);char s[16];strftime(s,sizeof(s),"%Y-%m-%d",&tmv);return String(s);}
void json(const String &s){server.sendHeader("Cache-Control","no-store");server.send(200,"application/json",s);}
void api(){
  String s; s.reserve(1700);int64_t e=epochNow();
  s="{\"solarV\":"+num(solar.v)+",\"solarA\":"+num(solar.i,4)+",\"solarW\":"+num(solar.p,4)+",\"loadV\":"+num(load.v)+",\"loadA\":"+num(load.i,4)+",\"loadW\":"+num(load.p,4);
  s+=",\"batteryV\":"+num(batteryV)+",\"chargerV\":"+num(chargerV)+",\"soc\":"+num(soc,1)+",\"backupH\":"+num(backup,2)+",\"status\":\""+String(status)+"\",\"low\":"+jsonBoolean(low)+",\"sun\":"+jsonBoolean(sun)+",\"solarOK\":"+jsonBoolean(solar.ok)+",\"loadOK\":"+jsonBoolean(load.ok)+",\"lcdOK\":"+jsonBoolean(lcdOK)+",\"storageOK\":"+jsonBoolean(nvsOK&&saveOK);
  s+=",\"temperatureC\":"+num(temperature,1)+",\"humidityPct\":"+num(humidity,1)+",\"dhtOK\":"+jsonBoolean(isfinite(temperature)&&isfinite(humidity));
  s+=",\"solarWh\":"+num(ledger.solarWh,5)+",\"loadWh\":"+num(ledger.loadWh,5)+",\"undatedSolar\":"+num(ledger.undatedSolar,5)+",\"undatedLoad\":"+num(ledger.undatedLoad,5)+",\"clockOK\":"+jsonBoolean(e!=0)+",\"ip\":\""+localIP()+"\",\"mode\":\""+(WiFi.status()==WL_CONNECTED?String("Router + AP"):String("Access point"))+"\",\"days\":[";
  if(e){for(int k=6;k>=0;k--){int32_t key=dayKey(e)-k;Day*d=getDay(key,false);if(k!=6)s+=",";s+="{\"date\":\""+dayLabel(key)+"\",\"solar\":"+(d?num(d->solarWh,5):String("null"))+",\"load\":"+(d?num(d->loadWh,5):String("null"))+"}";}}s+="]}";json(s);
}
void historyJSON(){String s;s.reserve(count*44+10);s="[";for(uint16_t k=0;k<count;k++){const Record&r=history[(head+HISTORY_N-count+k)%HISTORY_N];if(k)s+=",";s+="["+String(r.sec)+","+num(r.sp,4)+","+num(r.lp,4)+"]";}s+="]";json(s);}
String csvNum(float v,uint8_t n=4){return isfinite(v)?String(v,static_cast<unsigned int>(n)):String("");}
void csv(){String s;s.reserve(count*100+100);s="uptime_s,epoch_utc,solar_V,solar_A,solar_W,load_V,load_A,load_W,battery_V,soc_est_pct,ambient_C,humidity_pct\r\n";for(uint16_t k=0;k<count;k++){const Record&r=history[(head+HISTORY_N-count+k)%HISTORY_N];char ep[24];snprintf(ep,sizeof(ep),"%lld",(long long)r.epoch);s+=String(r.sec)+","+(r.epoch?String(ep):String(""))+","+csvNum(r.sv)+","+csvNum(r.si)+","+csvNum(r.sp)+","+csvNum(r.lv)+","+csvNum(r.li)+","+csvNum(r.lp)+","+csvNum(r.bv)+","+csvNum(r.soc,1)+","+csvNum(r.temp,1)+","+csvNum(r.rh,1)+"\r\n";}server.sendHeader("Content-Disposition","attachment; filename=solar-live.csv");server.send(200,"text/csv",s);}
void dailyCSV(){String s="date_IST,generated_Wh,consumed_Wh\r\n";int64_t e=epochNow();if(e)for(int k=6;k>=0;k--){int32_t key=dayKey(e)-k;Day*d=getDay(key,false);s+=dayLabel(key)+","+(d?num(d->solarWh,5):String(""))+","+(d?num(d->loadWh,5):String(""))+"\r\n";}s+="undated,"+num(ledger.undatedSolar,5)+","+num(ledger.undatedLoad,5)+"\r\n";server.sendHeader("Content-Disposition","attachment; filename=solar-daily.csv");server.send(200,"text/csv",s);}
void setClock(){if(!server.hasArg("epoch")){server.send(400,"text/plain","Missing epoch");return;}String a=server.arg("epoch");if(a.length()!=10){server.send(400,"text/plain","Invalid epoch");return;}for(char c:a)if(c<'0'||c>'9'){server.send(400,"text/plain","Invalid epoch");return;}int64_t t=strtoll(a.c_str(),nullptr,10),old=epochNow();if(t<1704067200LL||t>4102444800LL||(old&&llabs(t-old)>120)){server.send(409,"text/plain","Clock rejected; check phone time or restart device");return;}struct timeval tv={time_t(t),0};if(settimeofday(&tv,nullptr)!=0){server.send(500,"text/plain","Clock error");return;}server.send(200,"text/plain","OK");}
void setup(){
  Serial.begin(115200);dht.begin();Wire.begin(SDA_PIN,SCL_PIN,100000);Wire.setTimeOut(50);
  loadBus.begin(32,33,100000);
  loadBus.setTimeOut(50);
  // Keep original 0x41 if present, otherwise use the unmodified INA219 address.
  loadBus.beginTransmission(LOAD_ADDR);
  if(loadBus.endTransmission()!=0) load.address=0x40;
  Serial.println("I2C devices:");for(uint8_t addr=8;addr<120;addr++){if(ping(addr))Serial.printf("  0x%02X\n",addr);}
  analogReadResolution(12);analogSetPinAttenuation(BAT_PIN,ADC_11db);analogSetPinAttenuation(CHARGER_PIN,ADC_11db);
  ledger.magic=MAGIC;nvsOK=prefs.begin("solar",false);if(nvsOK&&prefs.getBytesLength("ledger")==sizeof(ledger)){Ledger old;if(prefs.getBytes("ledger",&old,sizeof(old))==sizeof(old)&&old.magic==MAGIC)ledger=old;}
  solar.configured=writeReg(Wire,solar.address,0,0x399F);load.configured=writeReg(loadBus,load.address,0,0x399F);initLCD();
  WiFi.mode(WIFI_AP_STA);WiFi.softAP(AP_NAME,AP_PASSWORD);WiFi.setAutoReconnect(true);if(strlen(WIFI_SSID))WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
  server.on("/",HTTP_GET,[]{server.sendHeader("Cache-Control","no-store");server.send_P(200,"text/html",DASHBOARD_HTML);});
  server.on("/api",HTTP_GET,api);server.on("/history",HTTP_GET,historyJSON);server.on("/csv",HTTP_GET,csv);server.on("/daily.csv",HTTP_GET,dailyCSV);server.on("/clock",HTTP_POST,setClock);server.onNotFound([]{server.send(404,"text/plain","Not found");});server.begin();
  lastTick=lastSample=lastSave=lastLCD=lastWifi=lastDHT=millis();showLCD();Serial.println(WiFi.softAPIP());
}
void loop(){uint32_t now=millis();uptimeMs+=uint32_t(now-lastTick);lastTick=now;server.handleClient();if(now-lastDHT>=2500){lastDHT=now;float t=dht.readTemperature(),h=dht.readHumidity();bool valid=isfinite(t)&&isfinite(h)&&t>=0&&t<=50&&h>=0&&h<=100;temperature=valid?t:NAN;humidity=valid?h:NAN;}if(now-lastSample>=SAMPLE_MS)acquire(now);if(now-lastLCD>=3000){lastLCD=now;lcdPage=(lcdPage+1)%6;showLCD();}if(now-lastWifi>=30000){lastWifi=now;if(strlen(WIFI_SSID)&&WiFi.status()!=WL_CONNECTED)WiFi.reconnect();}saveLedger(now);}

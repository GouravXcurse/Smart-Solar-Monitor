"""Build a standalone local dashboard preview. No board or network required."""
from pathlib import Path

root = Path(__file__).resolve().parents[1]
html = (root / "dashboard/index.html").read_text(encoding="utf-8")
start = html.index("async function request(")
end = html.index("async function sync()", start)
mock = """
const previewStart = Date.now();
async function request(path) {
  const t = Math.floor((Date.now()-previewStart)/1000);
  const solar = x => 1.32 + 0.31*Math.sin(x/29) + 0.14*Math.sin(x/11);
  const load = x => 0.52 + 0.085*Math.sin(x/19);
  if(path === '/history') return Response.json(Array.from({length:300}, (_,i)=>{
    const x = t+i-299;
    return [x+600,solar(x),load(x)];
  }));
  if(path === '/clock') return new Response('OK');
  if(path !== '/api') throw new Error('Unknown preview endpoint');
  return Response.json({
    solarV:5.4, solarA:solar(t)/5.4, solarW:solar(t),
    loadV:3.8, loadA:load(t)/3.8, loadW:load(t),
    batteryV:3.87, chargerV:5.1, soc:70, backupH:null,
    status:'Solar + Load', low:false, sun:true, solarOK:true, loadOK:true,
    lcdOK:true, storageOK:true, temperatureC:27.5, humidityPct:52, dhtOK:true,
    solarWh:42.1, loadWh:21.7, undatedSolar:0, undatedLoad:0, clockOK:true,
    ip:'Sample data', mode:'Offline preview',
    days:Array.from({length:7},(_,i)=>({
      date:new Date(Date.now()-(6-i)*86400000).toISOString().slice(0,10),
      solar:[6,7,4,8,5,6.2,5.9][i], load:[3,3,2,4,4,2.7,3][i]
    }))
  });
}
"""
html = (html[:start] + mock + html[end:]).replace(
    '<body class="light">', '<body class="light demo-mode">'
).replace("Offline AP · ESP32", "Simulated ESP32")
output = root / "preview.html"
output.write_text(html, encoding="utf-8")
print(f"Open {output.name} in a browser.")

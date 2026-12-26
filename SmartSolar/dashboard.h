#pragma once
#include <Arduino.h>
const char DASHBOARD_HTML[] PROGMEM = R"SOLARHTML(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>SmartSolar</title>
<style>
@property --beam-a{syntax:'<angle>';inherits:false;initial-value:0deg}
:root{
  color-scheme:dark;
  /* Motion Design Tokens */
  --ease-expo:cubic-bezier(.16,1,.3,1);
  --ease-spring:cubic-bezier(.22,1,.36,1);
  --ease-in-out:cubic-bezier(.45,0,.55,1);
  --dur-micro:160ms;
  --dur-base:300ms;
  --dur-slow:640ms;
  /* Lunar-Matched Palette */
  --bg:#060807;
  --ink:#f5f2e9;
  --ink-2:#d0cec3;
  --muted:#95988e;
  --solar:#dcf778;
  --load:#cabdff;
  --green:#dcf778;
  --orange:#ffc188;
  --card:rgba(10,12,10,.48);
  --card-2:rgba(13,16,13,.60);
  --scene:rgba(9,11,9,.42);
  --line:rgba(244,241,232,.13);
  --line-hi:rgba(244,241,232,.28);
  --nav-bg:rgba(10,12,10,.86);
  --shadow:0 20px 56px rgba(0,0,0,.50),inset 0 1px 0 rgba(255,255,255,.14);
  --shadow-h:0 28px 68px rgba(0,0,0,.62),inset 0 1px 0 rgba(255,255,255,.22);
  --glass:linear-gradient(155deg,rgba(255,255,255,.14) 0%,rgba(255,255,255,.035) 52%,rgba(255,255,255,.09) 100%);
  --glass-h:linear-gradient(155deg,rgba(255,255,255,.22) 0%,rgba(255,255,255,.08) 52%,rgba(255,255,255,.15) 100%);
  --glass-act:linear-gradient(135deg,rgba(245,242,233,.18) 0%,rgba(220,247,120,.20) 50%,rgba(202,189,255,.18) 100%);
  --glass-act-h:linear-gradient(135deg,rgba(245,242,233,.28) 0%,rgba(220,247,120,.32) 50%,rgba(202,189,255,.28) 100%);
  --glass-bd:rgba(245,242,232,.19);
  --glass-sh:0 8px 24px rgba(0,0,0,.38),inset 0 1px 0 rgba(255,255,255,.26),inset 0 -1px 0 rgba(0,0,0,.22);
  --title-grad:linear-gradient(180deg,#fcfaf4 0%,#d0cdc0 100%);
  --shimmer-grad:linear-gradient(110deg,#f7f4ea 0%,#e2fa8a 26%,#f4f1e6 50%,#cabaff 74%,#f7f4ea 100%);
  --lunar-val:linear-gradient(160deg,#fbf9f2 0%,#d5d2c3 100%);
  --solar-val:linear-gradient(135deg,#f6f4ea 0%,#dcf778 68%,#b5d852 100%);
  --load-val:linear-gradient(135deg,#f4f1fa 0%,#cabdff 68%,#a28df2 100%);
  --spot:rgba(245,242,233,.095);
  --tip-bg:rgba(14,17,14,.86);
  --beam-c1:rgba(245,242,233,0);
  --beam-c2:rgba(245,242,233,.46);
  --beam-c3:rgba(220,247,120,.50);
  --bar-solar:rgba(220,247,120,.28);
  --bar-load:rgba(202,189,255,.28);
  --txt-sh:0 2px 18px rgba(0,0,0,.72);
  --bc-paper:#090b08;
  --bc-ink:#f5f2e9;
  --bc-muted:#9b9e93;
}
body.light{
  color-scheme:light;
  --bg:#eceee7;
  --ink:#161913;
  --ink-2:#373c32;
  --muted:#5a6054;
  --solar:#35560b;
  --load:#503198;
  --green:#35560b;
  --orange:#9e490d;
  --card:rgba(250,251,246,.54);
  --card-2:rgba(252,253,249,.70);
  --scene:rgba(235,239,229,.48);
  --line:rgba(22,26,19,.13);
  --line-hi:rgba(22,26,19,.26);
  --nav-bg:rgba(250,251,246,.90);
  --shadow:0 18px 48px rgba(20,26,16,.11),inset 0 1px 0 rgba(255,255,255,.92);
  --shadow-h:0 24px 60px rgba(20,26,16,.15),inset 0 1px 0 #fff;
  --glass:linear-gradient(155deg,rgba(255,255,255,.94) 0%,rgba(244,247,239,.88) 52%,rgba(255,255,255,.92) 100%);
  --glass-h:linear-gradient(155deg,#fff 0%,rgba(236,240,230,.92) 52%,rgba(255,255,255,.98) 100%);
  --glass-act:linear-gradient(135deg,rgba(255,255,255,.95) 0%,rgba(222,238,198,.90) 52%,rgba(228,220,248,.90) 100%);
  --glass-act-h:linear-gradient(135deg,#fff 0%,rgba(214,234,182,.96) 52%,rgba(220,210,246,.96) 100%);
  --glass-bd:rgba(22,26,19,.15);
  --glass-sh:0 6px 20px rgba(20,26,16,.09),inset 0 1px 0 #fff,inset 0 -1px 0 rgba(20,26,16,.05);
  --title-grad:linear-gradient(180deg,#121510 0%,#3a4035 100%);
  --shimmer-grad:linear-gradient(110deg,#151812 0%,#3a600b 28%,#2c3127 52%,#54349e 76%,#151812 100%);
  --lunar-val:linear-gradient(160deg,#141711 0%,#41473c 100%);
  --solar-val:linear-gradient(135deg,#1d2614 0%,#3a620c 68%,#294406 100%);
  --load-val:linear-gradient(135deg,#1d1929 0%,#5231a0 68%,#3b2278 100%);
  --spot:rgba(22,28,18,.065);
  --tip-bg:rgba(252,253,249,.92);
  --beam-c1:rgba(22,26,19,0);
  --beam-c2:rgba(22,26,19,.30);
  --beam-c3:rgba(53,86,11,.42);
  --bar-solar:rgba(53,86,11,.20);
  --bar-load:rgba(80,49,152,.18);
  --txt-sh:0 1px 12px rgba(244,246,238,.82);
  --bc-paper:#f4f5ef;
  --bc-ink:#141812;
  --bc-muted:#575d52;
}
*{box-sizing:border-box}
html{scroll-behavior:smooth;scroll-padding-top:100px}
body{
  margin:0;background:var(--bg);color:var(--ink);
  font:400 14px/1.5 -apple-system,BlinkMacSystemFont,'SF Pro Text','Inter','Segoe UI',system-ui,sans-serif;
  -webkit-font-smoothing:antialiased;text-rendering:optimizeLegibility;overflow-x:hidden;
}
/* Tactile offline micro-grain overlay */
body::after{
  content:'';position:fixed;inset:0;z-index:2;pointer-events:none;opacity:.028;
  background-image:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='120' height='120'%3E%3Cfilter id='n'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.9' numOctaves='2' stitchTiles='stitch'/%3E%3C/filter%3E%3Crect width='100%25' height='100%25' filter='url(%23n)'/%3E%3C/svg%3E");
}
#orbitBg{position:fixed;inset:0;width:100vw;height:100vh;display:block;z-index:0;pointer-events:none}
.demo,.shell{position:relative;z-index:3}
a{color:inherit;text-decoration:none}

/* View Transition Theme Ripple */
::view-transition-old(root),::view-transition-new(root){animation:none;mix-blend-mode:normal}
::view-transition-new(root){animation:themeWave .56s var(--ease-spring)}
@keyframes themeWave{from{clip-path:circle(0% at var(--tx,88%) var(--ty,5%))}to{clip-path:circle(150% at var(--tx,88%) var(--ty,5%))}}

/* Keyframes */
@keyframes shimmer{0%{background-position:0% 50%}100%{background-position:-260% 50%}}
@keyframes beamSpin{to{--beam-a:360deg}}
@keyframes riseIn{0%{opacity:0;transform:translate3d(0,18px,0) scale(.988)}100%{opacity:1;transform:translate3d(0,0,0) scale(1)}}
@keyframes secPulse{0%{transform:translate3d(0,10px,0);opacity:.65}100%{transform:translate3d(0,0,0);opacity:1}}
@keyframes tickFlash{0%{opacity:.55;transform:translate3d(0,3px,0)}100%{opacity:1;transform:translate3d(0,0,0)}}
@keyframes radar{0%{transform:scale(1);opacity:.72}100%{transform:scale(2.8);opacity:0}}
@keyframes floatY{0%,100%{transform:translate3d(0,0,0)}50%{transform:translate3d(0,-4px,0)}}
@keyframes riseDot{0%{transform:translateY(0) scale(.7);opacity:0}20%{opacity:.88}100%{transform:translateY(-130px) scale(1.05);opacity:0}}
@keyframes fillShimmer{0%{background-position:-200% 0}100%{background-position:200% 0}}
@keyframes travel{to{stroke-dashoffset:-42}}
@keyframes orbitGlow{0%,100%{opacity:.22}50%{opacity:.46}}
@keyframes spin360{to{transform:rotate(360deg)}}

/* Tactile Liquid Glass Buttons */
button,.action{
  position:relative;overflow:hidden;isolation:isolate;
  display:inline-flex;align-items:center;justify-content:center;gap:8px;
  font:inherit;font-size:13px;font-weight:560;letter-spacing:-.015em;line-height:1;
  color:var(--ink);cursor:pointer;white-space:nowrap;
  background:var(--glass);border:1px solid var(--glass-bd);border-radius:999px;
  padding:10px 18px;
  backdrop-filter:blur(20px) saturate(165%);-webkit-backdrop-filter:blur(20px) saturate(165%);
  box-shadow:var(--glass-sh);will-change:transform;
  transition:transform var(--dur-base) var(--ease-expo),background var(--dur-micro) ease,border-color var(--dur-micro) ease,box-shadow var(--dur-base) var(--ease-expo);
}
button svg,.action svg{width:14px;height:14px;flex:none;stroke:currentColor;fill:none;stroke-width:1.85;stroke-linecap:round;stroke-linejoin:round}
button::before,.action::before{
  content:'';position:absolute;inset:0;z-index:-1;pointer-events:none;border-radius:inherit;
  background:radial-gradient(120% 85% at 50% 0%,rgba(255,255,255,.24),transparent 62%);
}
body.light button::before,body.light .action::before{background:radial-gradient(120% 85% at 50% 0%,rgba(255,255,255,.92),transparent 62%)}
button::after,.action::after{
  content:'';position:absolute;top:-25%;bottom:-25%;left:-50%;width:44%;z-index:-1;pointer-events:none;
  background:linear-gradient(105deg,transparent,rgba(255,255,255,.34),transparent);
  transform:skewX(-18deg) translateX(-160%);
  transition:transform .68s var(--ease-expo);
}
body.light button::after,body.light .action::after{background:linear-gradient(105deg,transparent,rgba(255,255,255,.92),transparent)}
button:hover,.action:hover{
  transform:translate3d(0,-1px,0);background:var(--glass-h);border-color:var(--line-hi);
  box-shadow:0 14px 32px rgba(0,0,0,.44),inset 0 1px 0 rgba(255,255,255,.36);
}
body.light button:hover,body.light .action:hover{box-shadow:0 12px 26px rgba(20,26,16,.15),inset 0 1px 0 #fff}
button:hover::after,.action:hover::after{transform:skewX(-18deg) translateX(480%)}
button:active,.action:active{transform:translate3d(0,0,0) scale(.965)}
button:focus-visible,a:focus-visible{outline:2px solid var(--green);outline-offset:3px}
.spinning svg{animation:spin360 .7s linear infinite}

.action{background:var(--glass-act);border-color:rgba(220,247,120,.34);padding:11px 21px}
body.light .action{border-color:rgba(53,86,11,.34)}
.action:hover{background:var(--glass-act-h);border-color:var(--solar);box-shadow:0 14px 36px rgba(220,247,120,.20),inset 0 1px 0 rgba(255,255,255,.46)}
body.light .action:hover{box-shadow:0 12px 28px rgba(53,86,11,.20),inset 0 1px 0 #fff}

.ghost-btn{
  background:transparent;border-color:transparent;box-shadow:none;backdrop-filter:none;-webkit-backdrop-filter:none;
  color:var(--ink-2);padding:6px 12px;font-size:11.5px;font-weight:540;
}
.ghost-btn::before,.ghost-btn::after{display:none}
.ghost-btn:hover{background:var(--glass);border-color:var(--glass-bd);color:var(--ink);box-shadow:var(--glass-sh);transform:none}

/* Floating Glass Pill Navbar + Hairline Scroll Progress Rail */
.shell{max-width:1440px;margin:auto;padding:16px 28px 44px}
.nav{
  position:sticky;top:14px;z-index:25;overflow:hidden;
  display:flex;align-items:center;justify-content:space-between;gap:14px;
  padding:8px 12px 8px 16px;border-radius:999px;
  background:var(--nav-bg);border:1px solid var(--line);
  backdrop-filter:blur(26px) saturate(175%);-webkit-backdrop-filter:blur(26px) saturate(175%);
  box-shadow:var(--shadow);
}
.scroll-rail{
  position:absolute;left:22px;right:22px;bottom:0;height:1.5px;pointer-events:none;
  background:linear-gradient(90deg,var(--solar),var(--ink),var(--load));
  transform-origin:0 50%;transform:scaleX(0);opacity:.72;border-radius:99px;
  will-change:transform;
}
.brand{display:flex;gap:10px;align-items:center;font-size:18.5px;font-weight:750;letter-spacing:-.045em}
.brandmark{
  display:grid;place-items:center;width:34px;height:34px;border-radius:11px;
  background:linear-gradient(145deg,#ecffa0,#c2e54f);color:#141c0d;
  box-shadow:0 6px 20px rgba(220,247,120,.26),inset 0 1px 0 rgba(255,255,255,.78),inset 0 -2px 0 rgba(78,108,18,.35);
}
.brandmark svg{width:20px;height:20px}
.brand-txt{background:var(--title-grad);-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent}
.orbit-chip{
  font:600 9px ui-monospace,SFMono-Regular,monospace;letter-spacing:.16em;text-transform:uppercase;
  color:var(--ink-2);padding:3px 8px;border-radius:999px;border:1px solid var(--line);background:rgba(255,255,255,.04);
}
.navlinks{
  position:relative;display:flex;align-items:center;gap:2px;padding:4px;border-radius:999px;
  background:rgba(255,255,255,.035);border:1px solid var(--line);
}
body.light .navlinks{background:rgba(20,26,16,.04)}
.nav-pill{
  position:absolute;top:4px;left:0;height:calc(100% - 8px);border-radius:999px;z-index:0;pointer-events:none;
  background:var(--glass-h);border:1px solid var(--line-hi);
  box-shadow:0 6px 18px rgba(0,0,0,.26),inset 0 1px 0 rgba(255,255,255,.32);
  transform:translate3d(4px,0,0);width:86px;
  transition:transform .46s var(--ease-spring),width .46s var(--ease-spring);
  will-change:transform,width;
}
body.light .nav-pill{box-shadow:0 4px 12px rgba(20,26,16,.11),inset 0 1px 0 #fff}
.navlinks a{
  position:relative;z-index:1;display:inline-flex;align-items:center;
  padding:8px 17px;border-radius:999px;font-size:12.5px;font-weight:560;letter-spacing:-.01em;
  color:var(--muted);transition:color var(--dur-micro) ease,transform var(--dur-micro) var(--ease-expo);
}
.navlinks a:hover,.navlinks a.active{color:var(--ink)}
.navlinks a:active{transform:scale(.95)}
.tools{display:flex;gap:8px;align-items:center}
.pill{
  position:relative;display:inline-flex;align-items:center;gap:8px;padding:7px 12px;border-radius:999px;
  font-size:11.5px;font-weight:580;letter-spacing:-.01em;color:var(--orange);
  background:rgba(255,193,136,.10);border:1px solid rgba(255,193,136,.26);white-space:nowrap;
}
.pill-dot{position:relative;width:7px;height:7px;border-radius:50%;background:currentColor;box-shadow:0 0 10px currentColor}
.pill.online{color:var(--green);background:rgba(220,247,120,.09);border-color:rgba(220,247,120,.28)}
.pill.online .pill-dot::after{content:'';position:absolute;inset:0;border-radius:50%;border:1px solid currentColor;animation:radar 2.2s cubic-bezier(0,.2,.8,1) infinite}
body.light .pill.online{background:rgba(53,86,11,.08);border-color:rgba(53,86,11,.26)}

/* Editorial Hero */
.heading{display:flex;align-items:flex-end;justify-content:space-between;gap:20px;margin:40px 4px 26px}
.eyebrow{
  display:inline-flex;align-items:center;gap:9px;font-size:10px;font-weight:660;
  letter-spacing:.22em;text-transform:uppercase;color:var(--ink-2);text-shadow:var(--txt-sh);
}
.eyebrow::before{content:'';width:20px;height:1px;background:linear-gradient(90deg,var(--ink),transparent)}
h1{
  font-size:clamp(42px,5.6vw,74px);font-weight:790;line-height:1.08;letter-spacing:-.062em;
  margin:10px 0 8px;padding-bottom:6px;
  background:var(--title-grad);-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent;
  filter:drop-shadow(0 8px 26px rgba(0,0,0,.35));
}
body.light h1{filter:none}
h1 span{
  background:var(--shimmer-grad);background-size:260% 100%;
  -webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent;
  animation:shimmer 7.5s linear infinite;
}
.hero-meta{display:flex;align-items:center;gap:10px;flex-wrap:wrap}
.hero-meta p{margin:0;color:var(--ink-2);font-size:12.5px;text-shadow:var(--txt-sh)}
.chip{
  display:inline-flex;align-items:center;gap:6px;padding:5px 11px;border-radius:999px;
  font-size:11px;font-weight:560;color:var(--ink-2);letter-spacing:-.005em;
  background:var(--card);border:1px solid var(--line);
  backdrop-filter:blur(12px);-webkit-backdrop-filter:blur(12px);
}
.heading-actions{display:flex;gap:10px;align-items:center;flex-wrap:wrap}

h2{font-size:15px;letter-spacing:-.022em;margin:0;font-weight:640;color:var(--ink)}
p{margin:6px 0}
small,.muted{color:var(--muted)}
.solar{color:var(--solar)}
.load{color:var(--load)}
.val-lunar{background:var(--lunar-val);-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent}
.val-solar{background:var(--solar-val);-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent}
.val-load{background:var(--load-val);-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent}
.unit{font-size:.54em;font-weight:560;letter-spacing:-.01em;margin-left:.18em;opacity:.72;-webkit-text-fill-color:var(--ink-2)}
.tick{animation:tickFlash .28s var(--ease-expo)}

/* Choreographed GPU Reveal */
.reveal{opacity:1;will-change:transform,opacity}
.do-reveal .reveal{animation:riseIn var(--dur-slow) var(--ease-spring) both;animation-delay:calc(var(--i,0) * 52ms)}
.sec-focus{animation:secPulse .55s var(--ease-spring) both}

/* Bento Cards */
.grid{display:grid;grid-template-columns:repeat(12,minmax(0,1fr));gap:16px}
.card{
  min-width:0;position:relative;overflow:hidden;border-radius:24px;padding:22px;isolation:isolate;
  background:var(--card);border:1px solid var(--line);
  backdrop-filter:blur(11px) saturate(145%);-webkit-backdrop-filter:blur(11px) saturate(145%);
  box-shadow:var(--shadow);
  transition:border-color var(--dur-micro) ease,transform var(--dur-base) var(--ease-expo),box-shadow var(--dur-base) var(--ease-expo);
}
.card::before{
  content:'';position:absolute;inset:0;z-index:-1;pointer-events:none;border-radius:inherit;
  background:radial-gradient(380px circle at var(--mx,-300px) var(--my,-300px),var(--spot),transparent 62%);
  opacity:0;transition:opacity .32s ease;
}
.card:hover::before{opacity:1}
.card:hover{border-color:var(--line-hi);transform:translate3d(0,-1px,0);box-shadow:var(--shadow-h)}

.beam-card::after{
  content:'';position:absolute;inset:0;border-radius:inherit;padding:1.2px;pointer-events:none;z-index:2;
  background:conic-gradient(from var(--beam-a),var(--beam-c1) 0deg,var(--beam-c1) 256deg,var(--beam-c2) 308deg,var(--beam-c3) 342deg,var(--beam-c1) 360deg);
  -webkit-mask:linear-gradient(#000 0 0) content-box,linear-gradient(#000 0 0);
  -webkit-mask-composite:xor;mask-composite:exclude;
  animation:beamSpin 8.5s linear infinite;opacity:.72;
}
.topline{display:flex;justify-content:space-between;align-items:center;gap:10px}
.tag{
  font-size:11px;font-weight:560;color:var(--ink-2);
  border:1px solid var(--line);border-radius:999px;padding:5px 11px;white-space:nowrap;
  background:rgba(255,255,255,.04);backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px);
}
.tag.state{background:var(--glass);border-color:var(--glass-bd);color:var(--ink)}

/* Interactive Power Flow Hero */
.hero{grid-column:span 8;background:var(--scene);padding:24px 24px 18px;min-height:400px;display:flex;flex-direction:column;justify-content:space-between}
.hero .intro{font-size:12.5px;color:var(--ink-2);margin:4px 0 0}
.scene-wrap{position:relative;width:100%}
.scene{width:100%;display:block;max-height:282px;margin:4px 0 0;overflow:visible}
.scene .floor{stroke:var(--line)}
.scene .pipe{stroke:var(--line-hi);stroke-width:3;stroke-linecap:round;stroke-dasharray:4 7;fill:none;transition:opacity .25s ease}
.scene .pipe.active{stroke:var(--solar);stroke-dasharray:8 13;animation:travel 1s linear infinite;filter:drop-shadow(0 0 7px var(--solar))}
.scene #loadPipe.active{stroke:var(--load);filter:drop-shadow(0 0 7px var(--load))}
.scene-node{cursor:pointer;transition:opacity .28s var(--ease-expo),filter .28s ease}
.scene-node:focus-visible{outline:none;filter:drop-shadow(0 0 10px var(--solar))}
.scene.focusing .scene-node:not(.hot){opacity:.42}
.scene.focusing .pipe:not(.hot){opacity:.25}
.scene-tip{
  position:absolute;top:10px;right:6px;z-index:4;pointer-events:none;
  padding:8px 13px;border-radius:14px;font-size:11.5px;font-weight:560;line-height:1.35;color:var(--ink);
  background:var(--tip-bg);border:1px solid var(--line-hi);
  backdrop-filter:blur(16px);-webkit-backdrop-filter:blur(16px);
  box-shadow:0 12px 30px rgba(0,0,0,.32);
  opacity:0;transform:translate3d(0,6px,0) scale(.97);
  transition:opacity var(--dur-micro) ease,transform .28s var(--ease-expo);
}
.scene-tip.show{opacity:1;transform:translate3d(0,0,0) scale(1)}
.scene-tip small{display:block;font-size:10px;letter-spacing:.1em;text-transform:uppercase;color:var(--muted)}
.float-el{animation:floatY 5.4s ease-in-out infinite}
.sun-halo{animation:orbitGlow 3.4s ease-in-out infinite}
.scene-labels{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;text-align:center;margin-top:0}
.scene-labels small{display:block;font-size:10px;letter-spacing:.12em;text-transform:uppercase;color:var(--muted)}
.scene-labels b{display:block;font-size:21px;font-weight:730;letter-spacing:-.04em;font-variant-numeric:tabular-nums;margin-top:2px;text-shadow:var(--txt-sh)}
.flow-note{display:block;margin:14px 0 0;padding-top:12px;border-top:1px solid var(--line);font-size:11.5px;color:var(--ink-2)}

/* Battery 3D Card */
.batterycard{
  grid-column:span 4;display:flex;flex-direction:column;min-height:400px;justify-content:space-between;
  background:radial-gradient(ellipse 90% 70% at 84% 12%,rgba(220,247,120,.11),transparent 62%),var(--card);
}
.battery-display{display:flex;align-items:center;justify-content:center;gap:24px;margin:24px 0 18px}
.battery-3d{width:88px;height:158px;border-radius:20px;background:linear-gradient(95deg,#7c8c6d,#ecefe4 14%,#a8b69a 20%,#344331 82%,#1b231a);padding:5px;position:relative;box-shadow:10px 16px 0 rgba(0,0,0,.22),18px 28px 32px rgba(0,0,0,.36);transform:rotate(-7deg);animation:floatY 6s ease-in-out infinite}
.battery-3d:before{content:'';position:absolute;top:-12px;left:28px;width:33px;height:14px;border-radius:7px 7px 0 0;background:linear-gradient(90deg,#8a9980,#e8eee0,#54624c)}
.battery-inner{height:100%;background:#121d14;border-radius:16px;overflow:hidden;position:relative;box-shadow:inset 0 1px 10px rgba(0,0,0,.75)}
.battery-fill{
  position:absolute;bottom:0;width:100%;height:0;
  background:linear-gradient(90deg,#6fa022,#dcf778 52%,#f4fae0 62%,#97bf36);background-size:200% 100%;
  transition:height .65s var(--ease-expo);box-shadow:0 0 28px rgba(220,247,120,.50);
}
.battery-fill.charging{animation:fillShimmer 3s linear infinite}
.battery-fill:before{content:'';position:absolute;inset:0;background:repeating-linear-gradient(0deg,transparent 0 23px,rgba(25,36,22,.42) 24px 26px)}
.battery-inner:after{content:'';position:absolute;inset:0;background:linear-gradient(100deg,transparent 20%,rgba(255,255,255,.30) 24%,rgba(255,255,255,.06) 35%,transparent 52%)}
.bat-bubbles{position:absolute;inset:0;pointer-events:none;opacity:0;transition:opacity .4s ease}
.bat-bubbles.on{opacity:1}
.bat-bubbles i{position:absolute;bottom:-6px;width:4px;height:4px;border-radius:50%;background:rgba(255,255,240,.82);animation:riseDot 2.4s linear infinite}
.bat-bubbles i:nth-child(1){left:20%;animation-delay:0s}
.bat-bubbles i:nth-child(2){left:50%;animation-delay:.8s;width:5px;height:5px}
.bat-bubbles i:nth-child(3){left:76%;animation-delay:1.5s;width:3px;height:3px}
.battery-number{font-size:clamp(42px,4.4vw,64px);font-weight:800;letter-spacing:-.075em;line-height:1;font-variant-numeric:tabular-nums;background:var(--shimmer-grad);background-size:260% 100%;-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent;animation:shimmer 8.5s linear infinite}
.battery-bottom{border-top:1px solid var(--line);padding-top:14px;display:grid;gap:4px}
.battery-bottom b{font-weight:620;font-size:13.5px;color:var(--ink)}

/* KPI Cards with Inline Sparklines */
.metric{grid-column:span 3;min-height:176px;background:var(--card-2);display:flex;flex-direction:column;justify-content:space-between}
.metrichead{display:flex;justify-content:space-between;gap:8px;align-items:center}
.metrichead h2{font-size:12.5px;color:var(--ink-2);font-weight:580}
.metricicon{
  width:36px;height:36px;border-radius:12px;display:grid;place-items:center;
  background:var(--glass);border:1px solid var(--glass-bd);color:var(--ink);
  box-shadow:inset 0 1px 0 rgba(255,255,255,.22),0 5px 14px rgba(0,0,0,.16);
  transition:transform var(--dur-base) var(--ease-expo);
}
.metric:hover .metricicon{transform:rotate(-6deg) scale(1.05)}
.metricicon svg{width:18px;height:18px;stroke:currentColor;fill:none;stroke-width:1.75;stroke-linecap:round;stroke-linejoin:round}
.metric .value{font-size:clamp(28px,3.1vw,42px);line-height:1.12;font-weight:760;letter-spacing:-.058em;margin:12px 0 3px;font-variant-numeric:tabular-nums}
.metric .muted{font-size:12px;color:var(--ink-2)}
.metric small{font-size:11px}
.spark{width:100%;height:26px;display:block;margin-top:8px;overflow:visible}

/* Architectural Notice Bar */
.notice{
  display:flex;gap:12px;align-items:center;justify-content:space-between;color:var(--ink-2);
  border:1px solid var(--line);background:var(--card-2);border-radius:16px;
  padding:13px 18px;margin:18px 0;font-size:12.5px;
  backdrop-filter:blur(16px) saturate(150%);-webkit-backdrop-filter:blur(16px) saturate(150%);
  box-shadow:var(--shadow);
}
.notice-left{display:flex;gap:10px;align-items:center;min-width:0}
.notice-left::before{content:'';width:8px;height:8px;border-radius:50%;flex:none;background:var(--green);box-shadow:0 0 12px var(--green)}
.notice.warning{color:var(--orange);border-color:rgba(255,193,136,.36)}
.notice.warning .notice-left::before{background:var(--orange);box-shadow:0 0 12px var(--orange)}
.notice-badge{font:500 10.5px ui-monospace,SFMono-Regular,monospace;letter-spacing:.08em;text-transform:uppercase;color:var(--muted);padding:4px 9px;border-radius:999px;border:1px solid var(--line);white-space:nowrap}

/* Section Headers */
.sectionhead{display:flex;justify-content:space-between;align-items:flex-end;margin:40px 4px 16px;scroll-margin-top:98px}
.sectionhead h2{font-size:26px;letter-spacing:-.045em;font-weight:740;padding-bottom:2px;background:var(--title-grad);-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent}

/* Interactive Chart with Crosshair Tooltip */
.chartcard{grid-column:span 8}
.totals{grid-column:span 4;display:flex;flex-direction:column;justify-content:space-between}
.report{grid-column:1/-1}
.legend{display:flex;gap:16px;align-items:center;margin:12px 0 6px;font-size:12px;color:var(--ink-2)}
.legend i{display:inline-block;width:9px;height:9px;border-radius:50%;margin-right:6px;box-shadow:0 0 10px currentColor}
.chart-wrap{position:relative;width:100%}
canvas#chart{display:block;width:100%;height:242px;cursor:crosshair}
.chart-tip{
  position:absolute;top:12px;left:0;z-index:5;pointer-events:none;
  padding:8px 12px;border-radius:12px;font-size:11.5px;line-height:1.45;font-variant-numeric:tabular-nums;
  background:var(--tip-bg);border:1px solid var(--line-hi);color:var(--ink);
  backdrop-filter:blur(16px);-webkit-backdrop-filter:blur(16px);
  box-shadow:0 12px 28px rgba(0,0,0,.32);white-space:nowrap;
  opacity:0;transform:translate3d(0,4px,0);transition:opacity .14s ease,transform .18s var(--ease-expo);
}
.chart-tip.show{opacity:1;transform:translate3d(0,0,0)}
.chart-tip .t-row{display:flex;align-items:center;justify-content:space-between;gap:14px}
.chart-tip b{font-weight:660}

.meta{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin:16px 0}
.meta div{padding:12px 14px;border-radius:15px;background:rgba(255,255,255,.035);border:1px solid var(--line);transition:border-color var(--dur-micro) ease,transform var(--dur-micro) var(--ease-expo)}
body.light .meta div{background:rgba(255,255,255,.48)}
.meta div:hover{border-color:var(--line-hi);transform:translateY(-1px)}
.meta b{display:block;font-weight:730;font-size:19px;letter-spacing:-.035em;font-variant-numeric:tabular-nums;margin-top:2px;color:var(--ink)}
.network{border-top:1px solid var(--line);padding-top:14px;display:flex;flex-direction:column;gap:4px;align-items:flex-start}
.network button{margin-top:8px}

/* Daily Ledger with Proportional Micro-Bars */
.table{overflow:auto;margin:12px 0 8px}
table{border-collapse:collapse;width:100%;font-size:13px;font-variant-numeric:tabular-nums}
td,th{padding:14px 12px;border-bottom:1px solid var(--line);text-align:right;white-space:nowrap;position:relative}
tbody tr{transition:background var(--dur-micro) ease,box-shadow var(--dur-micro) ease}
tbody tr:hover{background:rgba(255,255,255,.045);box-shadow:inset 3px 0 0 var(--solar)}
body.light tbody tr:hover{background:rgba(20,26,16,.04)}
td:first-child,th:first-child{text-align:left}
th{font-weight:580;color:var(--muted);font-size:11px;letter-spacing:.08em;text-transform:uppercase}
.cell-bar{position:absolute;right:12px;bottom:6px;height:3px;border-radius:99px;pointer-events:none;transition:width .5s var(--ease-expo)}
.cell-bar.s{background:var(--solar);opacity:.55}
.cell-bar.l{background:var(--load);opacity:.55}
.foot{font-size:11.5px;color:var(--ink-2);margin:26px 4px 4px;display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;text-shadow:var(--txt-sh)}
.demo{display:none;position:relative;z-index:4}
.demo-mode .demo{display:block;color:#141e0b;background:linear-gradient(90deg,#dcf778,#eff6c4,#dcf778);padding:7px 14px;font-size:11.5px;font-weight:700;letter-spacing:.02em;text-align:center}
.demo-mode .action{opacity:1;pointer-events:auto}
.history-status{display:block;margin-top:4px;color:var(--ink-2)}

/* Burn Confirm Opening Overlay */
.bc-root{position:fixed;inset:0;z-index:100;overflow:hidden;pointer-events:auto;isolation:isolate;-webkit-font-smoothing:antialiased}
.bc-root.bc-done{display:none;pointer-events:none}
.bc-before{
  position:absolute;inset:0;z-index:1;display:flex;flex-direction:column;align-items:center;justify-content:center;text-align:center;padding:24px;
  background:radial-gradient(ellipse 68% 58% at 50% 42%,rgba(220,247,120,.09),transparent 65%),radial-gradient(ellipse 52% 45% at 50% 62%,rgba(90,61,242,.10),transparent 70%),var(--bc-paper);
  color:var(--bc-ink);
}
.bc-brand{width:60px;height:60px;border-radius:20px;display:grid;place-items:center;background:linear-gradient(145deg,#ecffa2,#c4e64e);color:#141c0d;box-shadow:0 16px 46px rgba(220,247,120,.28),inset 0 1px 0 rgba(255,255,255,.76),inset 0 -4px 0 rgba(78,108,18,.35)}
.bc-brand svg{width:34px;height:34px}
.bc-eyebrow{font-size:10.5px;font-weight:700;letter-spacing:.26em;text-transform:uppercase;color:var(--bc-muted);margin-top:18px}
.bc-title{font-size:clamp(38px,6.8vw,74px);font-weight:800;line-height:1.1;letter-spacing:-.058em;margin:10px 0 8px;padding-bottom:6px;background:var(--title-grad);-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent}
.bc-title span{background:var(--shimmer-grad);background-size:260% 100%;-webkit-background-clip:text;background-clip:text;-webkit-text-fill-color:transparent;animation:shimmer 7s linear infinite}
.bc-sub{font-size:13.5px;color:var(--bc-muted);max-width:360px;margin:0 0 30px}
.bc-hold{
  position:relative;min-width:186px;height:50px;padding:0 32px;border-radius:999px;
  background:var(--glass-act);border:1px solid var(--glass-bd);color:var(--ink);
  font-size:13.5px;font-weight:640;letter-spacing:-.015em;touch-action:none;user-select:none;-webkit-user-select:none;-webkit-tap-highlight-color:transparent;
  backdrop-filter:blur(20px) saturate(165%);-webkit-backdrop-filter:blur(20px) saturate(165%);
  box-shadow:0 16px 40px rgba(0,0,0,.36),inset 0 1px 0 rgba(255,255,255,.34);will-change:transform;
}
.bc-hold .bc-fill{position:absolute;inset:0;display:flex;align-items:center;justify-content:center;color:#240504;font-weight:720;clip-path:inset(0 100% 0 0);opacity:0;border-radius:inherit;will-change:clip-path,opacity;pointer-events:none}
.bc-hint{margin-top:16px;font-size:11px;color:var(--bc-muted);letter-spacing:.03em}
.bc-cv{position:absolute;inset:0;width:100%;height:100%;z-index:2;pointer-events:none;display:block}

@media(max-width:1050px){.shell{padding:14px 18px 28px}.metric{grid-column:span 6}.hero{grid-column:span 7}.batterycard{grid-column:span 5}.chartcard{grid-column:span 7}.totals{grid-column:span 5}}
@media(max-width:740px){
  .shell{padding:10px 12px 26px}
  .nav{border-radius:24px;flex-wrap:wrap;padding:10px 12px;gap:10px}
  .scroll-rail{display:none}
  .navlinks{order:3;width:100%;justify-content:space-between}
  .navlinks a{flex:1;justify-content:center;padding:8px 8px;font-size:12px}
  .heading{margin:26px 2px 18px;align-items:flex-start;flex-direction:column;gap:14px}
  h1{font-size:40px}
  .grid{gap:11px}
  .card{border-radius:20px;padding:16px}
  .hero,.batterycard,.chartcard,.totals{grid-column:1/-1;min-height:0}
  .batterycard{grid-row:3}
  .battery-display{margin:16px 0}
  .battery-3d{height:126px;width:72px}
  .battery-3d:before{left:20px}
  .battery-number{font-size:48px}
  .metric{min-height:150px}
  .metric .value{font-size:29px}
  .scene-labels b{font-size:16px}
  canvas#chart{height:195px}
  .notice{flex-direction:column;align-items:flex-start;gap:6px}
}
@media(max-width:360px){.orbit-chip{display:none}.metric .value{font-size:24px}}
@media(prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important;scroll-behavior:auto!important;transform:none!important}.beam-card::after{display:none}.bc-before{transition:opacity .26s ease!important}}

/* White-theme Burn Confirm harmony */
body.light .bc-hold{color:#151812;border-color:rgba(22,26,19,.18);background:linear-gradient(135deg,rgba(255,255,255,.92) 0%,rgba(88,136,24,.16) 50%,rgba(89,54,168,.14) 100%);box-shadow:0 12px 32px rgba(20,26,16,.14),inset 0 1px 0 #fff}
body.light .bc-brand{box-shadow:0 14px 36px rgba(84,132,22,.22),inset 0 1px 0 rgba(255,255,255,.85),inset 0 -3px 0 rgba(62,96,12,.25)}

/* Touch Ripple & Android smoothness */
button,.action,.navlinks a,.wx-tabs button{-webkit-tap-highlight-color:transparent;touch-action:manipulation}
.tap-rip{position:absolute;border-radius:50%;pointer-events:none;background:currentColor;opacity:.16;transform:scale(0);animation:tapRipple .52s var(--ease-expo) forwards;z-index:2}
@keyframes tapRipple{to{transform:scale(2.8);opacity:0}}
.card{contain:layout style}
html{overscroll-behavior-y:contain}

/* 21st.dev Word-by-Word Hero Reveal */
.w-rev{display:inline-block;overflow:hidden;vertical-align:bottom;padding-bottom:.06em;margin-bottom:-.06em}
.w-rev>span{display:inline-block;transform:translate3d(0,0,0)}
.do-reveal .w-rev>span{animation:wordUp .72s var(--ease-spring) both;animation-delay:calc(var(--wi,0) * 85ms + 60ms)}
@keyframes wordUp{0%{opacity:0;transform:translate3d(0,105%,0)}100%{opacity:1;transform:translate3d(0,0,0)}}

/* Scroll-triggered Animated Group */
.sg-in{animation:riseIn .58s var(--ease-spring) both}

/* Solar Weather & Seasonal Forecast Card */
.wx-card{
  grid-column:1/-1;
  display:grid;grid-template-columns:1.15fr 1fr;gap:22px;align-items:center;
  --wx-tint:rgba(218,165,32,.14);--wx-accent:#8f5e00;
  background:radial-gradient(ellipse 80% 90% at 8% 12%,var(--wx-tint),transparent 62%),var(--card-2);
  transition:background .55s ease,border-color .35s ease;
}
body:not(.light) .wx-card{--wx-tint:rgba(235,198,84,.12);--wx-accent:#f0cc66}
.wx-card[data-wx="cloudy"]{--wx-tint:rgba(120,136,158,.15);--wx-accent:#455468}
body:not(.light) .wx-card[data-wx="cloudy"]{--wx-accent:#b7c5d8}
.wx-card[data-wx="rainy"]{--wx-tint:rgba(76,102,204,.16);--wx-accent:#3a4ea8}
body:not(.light) .wx-card[data-wx="rainy"]{--wx-accent:#9cb3ff}
.wx-card[data-wx="winter"]{--wx-tint:rgba(56,148,168,.15);--wx-accent:#226678}
body:not(.light) .wx-card[data-wx="winter"]{--wx-accent:#88d6e6}

.wx-top{grid-column:1/-1;display:flex;align-items:center;justify-content:space-between;gap:14px;flex-wrap:wrap}
.wx-tabs{
  position:relative;display:inline-flex;align-items:center;gap:2px;padding:4px;border-radius:999px;
  background:rgba(20,26,16,.05);border:1px solid var(--line);
}
body:not(.light) .wx-tabs{background:rgba(255,255,255,.04)}
.wx-pill{
  position:absolute;top:4px;left:0;height:calc(100% - 8px);border-radius:999px;z-index:0;pointer-events:none;
  background:var(--glass-h);border:1px solid var(--line-hi);
  box-shadow:0 4px 12px rgba(20,26,16,.12),inset 0 1px 0 #fff;
  transition:transform .42s var(--ease-spring),width .42s var(--ease-spring);will-change:transform,width;
}
body:not(.light) .wx-pill{box-shadow:0 4px 14px rgba(0,0,0,.35),inset 0 1px 0 rgba(255,255,255,.28)}
.wx-tabs button{
  position:relative;z-index:1;background:transparent;border:0;box-shadow:none;backdrop-filter:none;-webkit-backdrop-filter:none;
  padding:7px 14px;font-size:12px;font-weight:560;color:var(--muted);min-height:0;
}
.wx-tabs button::before,.wx-tabs button::after{display:none}
.wx-tabs button:hover,.wx-tabs button.active{color:var(--ink);transform:none;background:transparent;box-shadow:none}

.wx-left{display:flex;align-items:center;gap:18px;min-width:0}
.wx-stage{
  width:96px;height:96px;flex:none;border-radius:22px;display:grid;place-items:center;
  background:var(--glass);border:1px solid var(--line);box-shadow:var(--glass-sh);overflow:hidden;position:relative;
}
.wx-stage svg{width:76px;height:76px;display:block;overflow:visible}
/* Animated Weather Scenes */
@keyframes wxSpin{to{transform:rotate(360deg)}}
@keyframes wxDrift{0%,100%{transform:translateX(-4px)}50%{transform:translateX(5px)}}
@keyframes wxRain{0%{transform:translate(-2px,-6px);opacity:0}25%{opacity:1}100%{transform:translate(-10px,18px);opacity:0}}
@keyframes wxSnow{0%{transform:translateY(-6px) rotate(0deg);opacity:0}25%{opacity:.95}100%{transform:translateY(16px) rotate(60deg);opacity:0}}
.wx-rays{transform-origin:38px 38px;animation:wxSpin 18s linear infinite}
.wx-cloud1{animation:wxDrift 4.6s ease-in-out infinite}
.wx-cloud2{animation:wxDrift 6.2s ease-in-out infinite reverse}
.wx-drop{animation:wxRain 1.15s linear infinite}
.wx-drop:nth-child(2){animation-delay:.35s}
.wx-drop:nth-child(3){animation-delay:.7s}
.wx-flake{transform-box:fill-box;transform-origin:center;animation:wxSnow 2.8s linear infinite}
.wx-flake:nth-child(2){animation-delay:.9s}
.wx-flake:nth-child(3){animation-delay:1.8s}

.wx-info{min-width:0}
.wx-cond{font-size:18px;font-weight:720;letter-spacing:-.03em;color:var(--ink)}
.wx-sub{font-size:12px;color:var(--ink-2);margin:2px 0 8px}
.wx-kpis{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px;margin-top:8px}
.wx-kpi{padding:10px 12px;border-radius:14px;background:rgba(255,255,255,.36);border:1px solid var(--line)}
body:not(.light) .wx-kpi{background:rgba(255,255,255,.04)}
.wx-kpi small{display:block;font-size:10px;letter-spacing:.08em;text-transform:uppercase;color:var(--muted)}
.wx-kpi b{display:block;font-size:17px;font-weight:720;letter-spacing:-.03em;color:var(--ink);font-variant-numeric:tabular-nums;margin-top:1px}

.wx-right{display:flex;flex-direction:column;gap:10px}
.wx-row{display:grid;grid-template-columns:72px 1fr 56px;align-items:center;gap:10px;font-size:12px}
.wx-row span{color:var(--ink-2);font-weight:560}
.wx-row b{text-align:right;font-variant-numeric:tabular-nums;color:var(--ink);font-weight:660}
.wx-track{height:7px;border-radius:99px;background:var(--line);overflow:hidden;position:relative}
.wx-fill{height:100%;border-radius:99px;transform-origin:0 50%;transform:scaleX(var(--r,0));transition:transform .7s var(--ease-expo);background:var(--wx-accent)}
.wx-fill.sunny{background:linear-gradient(90deg,#c99418,#e2c23c)}
.wx-fill.winter{background:linear-gradient(90deg,#2c7c92,#6cc1d4)}
.wx-fill.cloudy{background:linear-gradient(90deg,#596a80,#95a7be)}
.wx-fill.rainy{background:linear-gradient(90deg,#485ab8,#8a9cf2)}
.wx-note{grid-column:1/-1;font-size:11px;color:var(--muted);border-top:1px solid var(--line);padding-top:10px;display:flex;justify-content:space-between;gap:8px;flex-wrap:wrap}

/* Android / Mobile Smoothness & Touch Ergonomics */
@media(max-width:900px){
  .wx-card{grid-template-columns:1fr;gap:16px}
}
@media(max-width:740px){
  body::after{display:none}
  .card,.nav,.notice,button,.action,.scene-tip,.chart-tip{backdrop-filter:blur(7px)!important;-webkit-backdrop-filter:blur(7px)!important}
  .beam-card::after{animation:none;opacity:.45}
  .scene .pipe.active{filter:none}
  button,.action,.navlinks a{min-height:42px}
  .wx-tabs{width:100%;justify-content:space-between;overflow-x:auto}
  .wx-tabs button{flex:1;padding:8px 8px;font-size:11.5px;min-height:36px}
  .wx-stage{width:76px;height:76px}
  .wx-stage svg{width:62px;height:62px}
  .wx-kpis{grid-template-columns:1fr 1fr}
  .wx-left{gap:12px}
  #sec-analytics,#sec-reports{content-visibility:auto;contain-intrinsic-size:420px}
}


/* Text anti-overlap & mobile sticky safety */
.wx-info,.wx-cond,.wx-sub,.wx-kpi,.wx-kpi b,.notice-left{min-width:0;overflow-wrap:anywhere}
@media(max-width:740px){
  html{scroll-padding-top:24px}
  .nav{position:relative!important;top:0!important;z-index:20}
  .sectionhead{scroll-margin-top:24px}
  .wx-top{flex-direction:column;align-items:flex-start}
}
@media(min-width:741px){
  html{scroll-padding-top:96px}
  .sectionhead{scroll-margin-top:96px}
}
.wx-card{overflow:hidden}
.m3d-btn{background:var(--glass-act);border-color:rgba(53,86,11,.32)}
body:not(.light) .m3d-btn{border-color:rgba(220,247,120,.34)}

/* Full-screen Interactive 3D Hardware Model Viewer */
.m3d-ov{
  position:fixed;inset:0;z-index:120;display:flex;align-items:stretch;justify-content:stretch;padding:0;
  background:#0a120c;
  opacity:0;pointer-events:none;transition:opacity .28s ease;
}
.m3d-ov.open{opacity:1;pointer-events:auto}
.m3d-win{
  position:relative;width:100vw;height:100vh;border-radius:0;overflow:hidden;
  display:flex;flex-direction:column;
  background:transparent;border:0;
  transform:scale(.985);transition:transform .34s var(--ease-spring);
}
.m3d-ov.open .m3d-win{transform:scale(1)}
.m3d-head{
  display:flex;align-items:center;justify-content:space-between;gap:10px;padding:10px 16px;flex-wrap:wrap;
  background:rgba(248,250,245,.82);backdrop-filter:blur(14px);-webkit-backdrop-filter:blur(14px);
  border-bottom:1px solid rgba(25,36,24,.12);z-index:2;
}
body:not(.light) .m3d-head{
  background:rgba(12,18,14,.82);border-bottom:1px solid rgba(255,255,255,.12);
}
.m3d-head h3{margin:0;font-size:15px;font-weight:700;letter-spacing:-.02em;color:var(--ink)}
.m3d-head small{font-size:11px;color:var(--muted)}
.m3d-tools{display:flex;gap:6px;align-items:center;flex-wrap:wrap}
.m3d-tools button.on{background:var(--glass-act);border-color:var(--solar);color:var(--ink)}
.m3d-wx{display:inline-flex;gap:3px;padding:3px;border-radius:999px;background:rgba(0,0,0,.06);border:1px solid rgba(0,0,0,.08)}
body:not(.light) .m3d-wx{background:rgba(255,255,255,.07);border-color:rgba(255,255,255,.12)}
.m3d-wx button{padding:5px 9px;font-size:11px;min-height:0;border-radius:999px;border:0;background:transparent;color:var(--muted);cursor:pointer;font-weight:600}
.m3d-wx button.active{background:var(--ink);color:#fff}
body:not(.light) .m3d-wx button.active{background:#f2f4ee;color:#111}
.m3d-close{width:34px;height:34px;padding:0;min-height:0;border-radius:50%;font-size:18px;line-height:1}
.m3d-stage{position:relative;flex:1;min-height:260px;overflow:hidden;touch-action:none;cursor:grab}
.m3d-stage:active{cursor:grabbing}
.m3d-cv{position:absolute;inset:0;width:100%;height:100%;display:block}
.m3d-spec{
  position:absolute;left:16px;top:14px;max-width:305px;padding:12px 15px;border-radius:16px;
  background:rgba(252,253,249,.9);border:1px solid rgba(30,45,28,.16);font-size:12px;line-height:1.48;color:#273124;
  box-shadow:0 16px 38px rgba(0,0,0,.18);
  backdrop-filter:blur(14px);-webkit-backdrop-filter:blur(14px);
  opacity:0;transform:translate3d(0,8px,0);pointer-events:none;transition:opacity .25s ease,transform .25s var(--ease-spring);
}
body:not(.light) .m3d-spec{background:rgba(14,20,16,.88);border-color:rgba(255,255,255,.16);color:#e4eadf}
.m3d-spec.show{opacity:1;transform:translate3d(0,0,0);pointer-events:auto}
.m3d-spec b{display:block;font-size:13px;color:var(--ink);margin-bottom:3px}
.m3d-spec .m3d-role{display:inline-block;margin-top:6px;padding:3px 8px;border-radius:999px;font-size:10.5px;font-weight:600;background:rgba(104,160,48,.16);color:#2d5a16}
body:not(.light) .m3d-spec .m3d-role{background:rgba(140,210,75,.2);color:#c5f092}
.m3d-hint{
  position:absolute;right:14px;top:14px;padding:6px 12px;border-radius:999px;font-size:11px;
  color:var(--ink);background:rgba(252,253,249,.78);border:1px solid rgba(30,45,28,.14);pointer-events:none;
  backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px);
}
body:not(.light) .m3d-hint{background:rgba(14,20,16,.78);border-color:rgba(255,255,255,.14)}
.m3d-foot{
  display:flex;align-items:center;justify-content:space-between;gap:10px;padding:10px 16px;flex-wrap:wrap;z-index:2;
  background:rgba(248,250,245,.84);backdrop-filter:blur(14px);-webkit-backdrop-filter:blur(14px);
  border-top:1px solid rgba(25,36,24,.12);
}
body:not(.light) .m3d-foot{background:rgba(12,18,14,.84);border-top:1px solid rgba(255,255,255,.12)}
.m3d-parts{display:flex;gap:6px;flex-wrap:wrap}
.m3d-parts button{padding:6px 12px;font-size:11.5px;min-height:0}
.m3d-parts button.active{background:var(--glass-act);border-color:var(--solar);color:var(--ink)}
@media(max-width:640px){
  .m3d-ov{padding:0}
  .m3d-win{height:100vh;border-radius:0}
  .m3d-hint{display:none}
  .m3d-spec{left:10px;right:10px;top:10px;max-width:none;padding:9px 12px}
  .m3d-parts button{padding:6px 9px;font-size:11px;min-height:34px}
}

</style>
</head>
<body class="light">
<div id="bcRoot" class="bc-root" role="dialog" aria-modal="true" aria-label="Enter SmartSolar">
  <div id="bcBefore" class="bc-before">
    <span class="bc-brand"><svg viewBox="0 0 30 30" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><circle cx="15" cy="15" r="5"/><ellipse cx="15" cy="15" rx="13" ry="7" transform="rotate(-35 15 15)"/><path d="M15 4v3m0 16v3"/></svg></span>
    <div class="bc-eyebrow">SmartSolar</div>
    <div class="bc-title">Energy in <span>motion.</span></div>
    <p class="bc-sub">Offline solar telemetry, real-time power flow and battery reserve.</p>
    <button id="bcBtn" type="button" class="bc-hold"><span style="position:relative;display:inline-flex;align-items:center;gap:8px"><svg viewBox="0 0 24 24"><path d="M5 12h14m-6-6 6 6-6 6"/></svg>Enter</span><span id="bcFill" class="bc-fill" aria-hidden="true">Enter</span></button>
    <span class="bc-hint">Tap to ignite · Hold to charge</span>
  </div>
  <canvas id="bcCv" class="bc-cv" aria-hidden="true"></canvas>
</div>

<canvas id="orbitBg" aria-hidden="true"></canvas>
<div class="demo">DESIGN PREVIEW · Illustrative sensor values · Not connected to ESP32</div>

<div class="shell" id="appShell">
  <nav class="nav" aria-label="Main navigation">
    <a class="brand" href="#overview">
      <span class="brandmark"><svg viewBox="0 0 30 30" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><circle cx="15" cy="15" r="5"/><ellipse cx="15" cy="15" rx="13" ry="7" transform="rotate(-35 15 15)"/><path d="M15 4v3m0 16v3"/></svg></span>
      <span class="brand-txt">smartsolar</span>
    </a>
    <div class="navlinks" id="navLinks">
      <span class="nav-pill" id="navPill" aria-hidden="true"></span>
      <a href="#overview" data-sec="overview" class="active">Overview</a>
      <a href="#analytics" data-sec="analytics">Analytics</a>
      <a href="#reports" data-sec="reports">Reports</a>
    </div>
    <div class="tools">
      <span id="connection" class="pill" role="status"><span class="pill-dot"></span><span id="connTxt">Connecting</span></span>
      <button id="theme" type="button" aria-label="Switch color theme"><svg viewBox="0 0 24 24"><path d="M12 3a6 6 0 0 0 9 9 9 9 0 1 1-9-9z"/></svg><span id="themeLbl">Dark</span></button>
    </div>
    <span id="scrollRail" class="scroll-rail" aria-hidden="true"></span>
  </nav>

  <main id="overview">
    <div class="heading reveal" style="--i:0">
      <div>
        <div class="eyebrow">01 · Your energy workspace</div>
        <h1>Energy in <span>motion.</span></h1>
        <div class="hero-meta">
          <p id="updated">Awaiting live data</p>
          <span class="chip">Offline AP · ESP32</span>
        </div>
      </div>
      <div class="heading-actions">
        <button id="open3d" type="button" class="m3d-btn mag"><svg viewBox="0 0 24 24"><path d="m12 2 9 5-9 5-9-5 9-5z"/><path d="m3 7 9 5 9-5M3 17l9 5 9-5M3 12l9 5 9-5"/></svg>3D Model</button>
        <button id="btnCsv" type="button" class="action mag"><svg viewBox="0 0 24 24"><path d="M12 3v12m0 0 4-4m-4 4-4-4M4 19h16"/></svg><span id="btnCsvLbl">Export CSV</span></button>
      </div>
    </div>

    <div class="grid" id="sec-overview">
      <section class="card beam-card hero reveal" style="--i:1">
        <div>
          <div class="topline"><h2>Live power flow</h2><span id="statusHero" class="tag state">Waiting</span></div>
          <p class="intro">Hover any node to inspect live voltage, current and power flow.</p>
        </div>
        <div class="scene-wrap">
          <div id="sceneTip" class="scene-tip" role="status"></div>
          <svg id="flowScene" class="scene" viewBox="0 0 720 245" role="img" aria-label="3D-style diagram showing solar panel, battery and external load; moving lines indicate measured active path"><defs>
            <linearGradient id="deck" x1="0" y1="0" x2="0.8" y2="1"><stop stop-color="#3e4739"/><stop offset="1" stop-color="#232820"/></linearGradient>
            <linearGradient id="side" x1="0" x2="1"><stop stop-color="#111612"/><stop offset="1" stop-color="#2e352b"/></linearGradient>
            <linearGradient id="pv" x1="0" x2="1" y1="0" y2="1"><stop stop-color="#516c93"/><stop offset=".6" stop-color="#263d60"/><stop offset="1" stop-color="#152741"/></linearGradient>
            <linearGradient id="cell" x1="0" x2="1"><stop stop-color="#45612c"/><stop offset=".3" stop-color="#b7da5e"/><stop offset=".66" stop-color="#dcf778"/><stop offset="1" stop-color="#799f34"/></linearGradient>
            <linearGradient id="glass" x1="0" x2="1"><stop stop-color="#8b7ccc"/><stop offset=".45" stop-color="#eae5ff"/><stop offset="1" stop-color="#7566b8"/></linearGradient>
            <radialGradient id="sunball" cx=".35" cy=".3"><stop stop-color="#fff8d6"/><stop offset=".55" stop-color="#f5d16f"/><stop offset="1" stop-color="#bd7b26"/></radialGradient>
            <filter id="soft"><feGaussianBlur stdDeviation="8"/></filter>
            <g id="plinth"><path d="M-87 0 0 40 87 0 0-40Z" fill="url(#deck)" stroke="#687262"/><path d="M-87 0v13L0 54V40Z" fill="#20251e"/><path d="M0 40v14L87 13V0Z" fill="url(#side)"/><path d="M-79 0 0 36 79 0 0-36Z" fill="none" stroke="#6e7966" stroke-opacity=".4"/></g>
          </defs>
            <g opacity=".45" fill="none" class="floor" stroke-width=".7"><path d="M6 163 300 28M6 196 368 28M26 227 435 37M99 242 499 54M178 245 563 71M256 245 630 88M337 245 698 108M714 163 420 28M714 196 352 28M694 227 285 37M621 242 221 54M542 245 157 71M464 245 90 88M383 245 22 108"/></g>
            <ellipse cx="120" cy="204" rx="90" ry="18" fill="#000" opacity=".24" filter="url(#soft)"/><ellipse cx="360" cy="204" rx="90" ry="18" fill="#000" opacity=".24" filter="url(#soft)"/><ellipse cx="600" cy="204" rx="90" ry="18" fill="#000" opacity=".24" filter="url(#soft)"/>
            <path id="solarPipe" class="pipe" d="M198 167 240 148 282 167"/><path id="loadPipe" class="pipe" d="M438 167 480 148 522 167"/>
            <g class="scene-node" data-node="solar" tabindex="0" role="button" aria-label="Inspect solar panel">
              <use href="#plinth" transform="translate(120 167)"/>
              <ellipse cx="120" cy="167" rx="48" ry="13" fill="#111b18" opacity=".8"/><path d="M112 116 112 164 135 175 143 170 121 160 121 112Z" fill="#88998b"/><path d="M141 100 141 154 155 161 162 157 150 151 150 96Z" fill="#556759"/>
              <circle class="sun-halo" cx="73" cy="42" r="38" fill="#eacb62" opacity=".28" filter="url(#soft)"/><circle cx="73" cy="42" r="21" fill="url(#sunball)"/><g stroke="#f0d074" stroke-width="2" stroke-linecap="round"><path d="M73 11v-8M73 73v8M42 42h-8M104 42h8M51 20l-6-6M95 64l6 6M95 20l6-6M51 64l-6 6"/></g>
              <g transform="matrix(1 -.27 .48 .84 58 95)"><rect x="0" y="5" width="130" height="87" rx="4" fill="#0d1820"/><rect width="130" height="87" rx="4" fill="#c0cbcb"/><rect x="4" y="4" width="122" height="79" rx="2" fill="url(#pv)"/><g stroke="#8ba4c6" stroke-width="1" opacity=".8"><path d="M34 4v79M65 4v79M96 4v79M4 24h122M4 44h122M4 64h122"/></g><g stroke="#b1c5e4" stroke-width=".4" opacity=".5"><path d="M19 4v79M49 4v79M80 4v79M111 4v79"/></g><path d="M4 4h70L22 83H4Z" fill="#fff" opacity=".06"/></g>
            </g>
            <g class="scene-node" data-node="battery" tabindex="0" role="button" aria-label="Inspect battery reserve">
              <use href="#plinth" transform="translate(360 167)"/>
              <ellipse cx="360" cy="166" rx="45" ry="13" fill="#101b12" opacity=".8"/>
              <g transform="translate(323 53)"><g class="float-el"><rect x="20" y="-9" width="34" height="15" rx="4" fill="#b4c2a7"/><rect x="0" y="0" width="75" height="116" rx="14" fill="#34462e" stroke="#9ba98b"/><rect x="5" y="5" width="65" height="106" rx="10" fill="#1e2d1b"/><rect id="sceneFill" x="8" y="109" width="59" height="0" rx="5" fill="url(#cell)"/><path d="M8 32h59M8 58h59M8 84h59" stroke="#1e2d1b" stroke-width="3" opacity=".6"/><path d="M10 8h9v98h-9Z" fill="#fff" opacity=".12"/><path d="M39 38l-13 25h12l-4 17 17-26H39Z" fill="#f5ffce" opacity=".9"/></g></g>
            </g>
            <g class="scene-node" data-node="load" tabindex="0" role="button" aria-label="Inspect external DC load">
              <use href="#plinth" transform="translate(600 167)"/>
              <ellipse cx="600" cy="167" rx="44" ry="14" fill="#101b18" opacity=".8"/><ellipse cx="600" cy="161" rx="29" ry="10" fill="#6d6884"/><path d="M571 151v10c0 14 58 14 58 0v-10" fill="#423b5a"/><ellipse cx="600" cy="150" rx="29" ry="10" fill="#9d90c3"/><path d="M584 135h32v17c0 9-32 9-32 0Z" fill="#797188"/><path d="M584 139h32m-32 6h32m-32 6h32" stroke="#c0bad0" stroke-width="2"/><path d="M584 136c0-12-23-23-23-49a39 39 0 1 1 78 0c0 26-23 37-23 49Z" fill="url(#glass)" stroke="#eee7ff" stroke-width="1.4"/><path d="M575 79c0-10 9-19 18-22" stroke="#fff" stroke-width="6" stroke-linecap="round" opacity=".5"/><path d="M593 130 584 93 600 106 616 93 607 130" fill="none" stroke="#6c56ac" stroke-width="3" stroke-linecap="round"/><circle id="bulbGlow" cx="600" cy="87" r="48" fill="#d8c5ff" opacity="0" filter="url(#soft)"/>
            </g>
          </svg>
        </div>
        <div>
          <div class="scene-labels">
            <div><small>Solar input</small><b id="flowSolar" class="val-solar">—</b></div>
            <div><small>Battery</small><b id="flowBattery" class="val-lunar">—</b></div>
            <div><small>DC load</small><b id="flowLoad" class="val-load">—</b></div>
          </div>
          <small id="flowNote" class="flow-note">Waiting for data · Charge and load are mutually exclusive.</small>
        </div>
      </section>

      <section class="card beam-card batterycard reveal" style="--i:2">
        <div class="topline"><h2>Battery reserve</h2><span class="tag">Est. SOC</span></div>
        <div class="battery-display">
          <div id="batteryGauge" class="battery-3d" aria-hidden="true">
            <div class="battery-inner">
              <div id="batteryFill" class="battery-fill"></div>
              <div id="batBubbles" class="bat-bubbles"><i></i><i></i><i></i></div>
            </div>
          </div>
          <div>
            <div id="soc" class="battery-number">—</div>
            <small>estimated remaining</small>
          </div>
        </div>
        <div class="battery-bottom">
          <b id="batteryDetail">—</b>
          <small id="backup">—</small>
          <small>Voltage-based estimate · not battery health</small>
        </div>
      </section>

      <section class="card metric reveal" style="--i:3">
        <div>
          <div class="metrichead"><h2>Solar generation</h2><span class="metricicon solar"><svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="4"/><path d="M12 2v2m0 16v2M2 12h2m16 0h2M5 5l2 2m10 10 2 2M19 5l-2 2M7 17l-2 2"/></svg></span></div>
          <div id="solarW" class="value val-solar">—</div>
          <div id="solarVI" class="muted">— V · — A</div>
        </div>
        <div>
          <svg id="sparkSolar" class="spark" viewBox="0 0 120 26" preserveAspectRatio="none" aria-hidden="true"></svg>
          <small id="sun">—</small>
        </div>
      </section>
      <section class="card metric reveal" style="--i:4">
        <div>
          <div class="metrichead"><h2>Load demand</h2><span class="metricicon load"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="m13 2-9 12h7l-1 8 10-12h-7z"/></svg></span></div>
          <div id="loadW" class="value val-load">—</div>
          <div id="loadVI" class="muted">— V · — A</div>
        </div>
        <div>
          <svg id="sparkLoad" class="spark" viewBox="0 0 120 26" preserveAspectRatio="none" aria-hidden="true"></svg>
          <small>External DC load only</small>
        </div>
      </section>
      <section class="card metric reveal" style="--i:5">
        <div>
          <div class="metrichead"><h2>Temperature</h2><span class="metricicon"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M9 15V5a3 3 0 0 1 6 0v10a5 5 0 1 1-6 0zM12 8v9"/><circle cx="12" cy="18" r="1"/></svg></span></div>
          <div id="temp" class="value val-lunar">—</div>
        </div>
        <small id="climateNote">DHT11 · awaiting data</small>
      </section>
      <section class="card metric reveal" style="--i:6">
        <div>
          <div class="metrichead"><h2>Humidity</h2><span class="metricicon load"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 3C10 7 5 11 5 15a7 7 0 0 0 14 0c0-4-5-8-7-12zM8 15a4 4 0 0 0 4 4"/></svg></span></div>
          <div id="humidity" class="value val-load">—</div>
        </div>
        <small>DHT11 · ambient air</small>
      </section>
    </div>

    <div id="notice" class="notice reveal" style="--i:7" role="status"><span class="notice-left" id="noticeTxt">Waiting for ESP32 data.</span><span class="notice-badge" id="noticeState">IDLE</span></div>
    <section class="card wx-card reveal" style="--i:8" id="wxCard" data-wx="sunny" aria-label="Weather and seasonal solar forecast">
      <div class="wx-top">
        <div>
          <div class="eyebrow" style="margin-bottom:4px">Seasonal solar outlook</div>
          <h2 id="wxTitle">Weather & season forecast</h2>
        </div>
        <div class="wx-tabs" id="wxTabs" role="tablist" aria-label="Select sky condition">
          <span class="wx-pill" id="wxPill" aria-hidden="true"></span>
          <button type="button" data-wx="auto" class="active" role="tab" aria-selected="true">Auto</button>
          <button type="button" data-wx="sunny" role="tab" aria-selected="false">Sunny</button>
          <button type="button" data-wx="cloudy" role="tab" aria-selected="false">Cloudy</button>
          <button type="button" data-wx="rainy" role="tab" aria-selected="false">Rainy</button>
          <button type="button" data-wx="winter" role="tab" aria-selected="false">Winter</button>
          <button type="button" data-wx="night" role="tab" aria-selected="false">Night</button>
        </div>
      </div>
      <div class="wx-left">
        <div class="wx-stage" id="wxStage" aria-hidden="true"></div>
        <div class="wx-info">
          <div class="wx-cond" id="wxCond">Detecting season…</div>
          <div class="wx-sub" id="wxSub">Offline India irradiance estimate</div>
          <div class="wx-kpis">
            <div class="wx-kpi"><small>Expected PV</small><b id="wxPower">—</b></div>
            <div class="wx-kpi"><small>Est. Daily Yield</small><b id="wxYield">—</b></div>
            <div class="wx-kpi"><small>Model charge time*</small><b id="wxChg">—</b></div>
            <div class="wx-kpi"><small>Load Budget/day</small><b id="wxBudget">—</b></div>
          </div>
        </div>
      </div>
      <div class="wx-right" id="wxBars">
        <div class="wx-row"><span>Sunny</span><div class="wx-track"><div class="wx-fill sunny" id="barSunny"></div></div><b id="valSunny">—</b></div>
        <div class="wx-row"><span>Winter</span><div class="wx-track"><div class="wx-fill winter" id="barWinter"></div></div><b id="valWinter">—</b></div>
        <div class="wx-row"><span>Cloudy</span><div class="wx-track"><div class="wx-fill cloudy" id="barCloudy"></div></div><b id="valCloudy">—</b></div>
        <div class="wx-row"><span>Rainy</span><div class="wx-track"><div class="wx-fill rainy" id="barRainy"></div></div><b id="valRainy">—</b></div>
      </div>
      <div class="wx-note">
        <span id="wxHint">Using 2.0 W nominal panel · adjusted by season &amp; DHT11 air data when available.</span>
        <span>*Offline estimate · not live weather API or measured data.</span>
      </div>
    </section>


    <div class="sectionhead reveal" style="--i:8" id="analytics">
      <div><div class="eyebrow">02 · Trends & totals</div><h2>Energy analytics</h2></div>
      <span class="chip">1 s refresh</span>
    </div>
    <div class="grid" id="sec-analytics">
      <section class="card chartcard reveal" style="--i:9">
        <div class="topline"><h2>Power over time</h2><span class="tag">Last 5 min · scrub to inspect</span></div>
        <div class="legend"><span><i style="background:var(--solar);color:var(--solar)"></i>Solar W</span><span><i style="background:var(--load);color:var(--load)"></i>Load W</span></div>
        <div class="chart-wrap">
          <canvas id="chart" aria-label="Solar and load power graph"></canvas>
          <div id="chartTip" class="chart-tip" aria-hidden="true"></div>
        </div>
        <small id="historyStatus" class="history-status">Gaps indicate missing samples.</small>
      </section>
      <section class="card totals reveal" style="--i:10">
        <div>
          <h2>Lifetime energy</h2>
          <div class="meta">
            <div><small>Generated</small><b id="gen" class="val-solar">—</b></div>
            <div><small>Consumed</small><b id="used" class="val-load">—</b></div>
            <div><small>Undated solar</small><b id="undatedS">—</b></div>
            <div><small>Undated load</small><b id="undatedL">—</b></div>
          </div>
        </div>
        <div class="network">
          <small id="network">Network —</small>
          <small id="clock">Clock —</small>
          <button id="sync" type="button" class="mag"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/></svg><span id="syncLbl">Sync Clock</span></button>
        </div>
      </section>
    </div>

    <div class="sectionhead reveal" style="--i:11" id="reports">
      <div><div class="eyebrow">03 · Your history</div><h2>Daily reports</h2></div>
      <span class="chip">IST · 7 days</span>
    </div>
    <section class="card report reveal" style="--i:12" id="sec-reports">
      <div class="topline">
        <h2>Daily energy ledger</h2>
        <button id="btnDaily" type="button" class="action mag"><svg viewBox="0 0 24 24"><path d="M12 3v12m0 0 4-4m-4 4-4-4M4 19h16"/></svg><span id="btnDailyLbl">Export Daily</span></button>
      </div>
      <div class="table">
        <table>
          <thead><tr><th>Date</th><th>Generated Wh</th><th>Consumed Wh</th></tr></thead>
          <tbody id="days"></tbody>
        </table>
      </div>
      <small>A dash means no recorded interval; reports may be partial.</small>
    </section>

    <div class="foot">
      <span>SmartSolar · Local ESP32 · Zero external resources. SOC and backup are estimates. DHT11 measures ambient air, not cell temperature.</span>
      <button id="replayIntro" type="button" class="ghost-btn"><svg viewBox="0 0 24 24"><path d="M3 12a9 9 0 1 0 3-6.7L3 8"/><path d="M3 3v5h5"/></svg>Replay Intro</button>
    </div>
  </main>
</div>


<div id="m3dOv" class="m3d-ov" role="dialog" aria-modal="true" aria-label="Interactive 3D Solar Hardware Model">
  <div class="m3d-win">
    <div class="m3d-head">
      <div><h3>Interactive 3D Hardware Model</h3><small>Click any component to inspect · Drag to rotate · Scroll/pinch to zoom</small></div>
      <div class="m3d-tools">
        <div class="m3d-wx" id="m3dWx" role="group" aria-label="3D Environment Sky">
          <button type="button" data-sky="auto" class="active">Auto</button>
          <button type="button" data-sky="sunny">Sunny</button>
          <button type="button" data-sky="cloudy">Cloudy</button>
          <button type="button" data-sky="rainy">Rainy</button>
          <button type="button" data-sky="winter">Winter</button>
          <button type="button" data-sky="night">Night</button>
        </div>
        <button id="m3dTour" type="button" style="padding:6px 12px;font-size:11.5px;min-height:0">Auto Tour</button>
        <button id="m3dTop" type="button" style="padding:6px 12px;font-size:11.5px;min-height:0">Top View</button>
        <button id="m3dAuto" type="button" style="padding:6px 12px;font-size:11.5px;min-height:0">Auto Rotate</button>
        <button id="m3dReset" type="button" style="padding:6px 12px;font-size:11.5px;min-height:0">Reset</button>
        <button id="m3dClose" type="button" class="m3d-close" aria-label="Close 3D viewer">×</button>
      </div>
    </div>
    <div class="m3d-stage" id="m3dStage">
      <canvas id="m3dCv" class="m3d-cv"></canvas>
      <div id="m3dSpec" class="m3d-spec"><b>SmartSolar Rig</b>Click any component or start Auto Tour to inspect details.</div>
      <span class="m3d-hint">Click part to inspect · Drag · Scroll to zoom</span>
    </div>
    <div class="m3d-foot">
      <div class="m3d-parts" id="m3dParts">
        <button type="button" data-part="all" class="active">Full Rig</button>
        <button type="button" data-part="panel">Solar Panel</button>
        <button type="button" data-part="charger">HW-736 &amp; INA219</button>
        <button type="button" data-part="battery">Battery &amp; Fuse</button>
        <button type="button" data-part="esp32">ESP32</button>
        <button type="button" data-part="dht11">DHT11</button>
        <button type="button" data-part="lcd">16×2 LCD</button>
        <button type="button" data-part="load">DC Load</button>
      </div>
      <small id="m3dLive" style="font-variant-numeric:tabular-nums">Live status —</small>
    </div>
  </div>
</div>

<script>
'use strict';
const $=id=>document.getElementById(id);
const fmt=(v,d=2,u='')=>Number.isFinite(v)?v.toFixed(d)+(u?' '+u:''):'—';
const setVal=(el,num,dec,unit)=>{
  const txt=Number.isFinite(num)?num.toFixed(dec):'—';
  const key=txt+'|'+unit;
  if(el.dataset.v===key)return;
  el.dataset.v=key;
  if(Number.isFinite(num))el.innerHTML=`${txt}<span class="unit">${unit}</span>`;
  else el.textContent='—';
  el.classList.remove('tick');void el.offsetWidth;el.classList.add('tick');
};
let points=[],busy=false,lastOK=0,lastState=null,hoverPt=null;

const syncThemeLbl=()=>{const lt=document.body.classList.contains('light');const el=$('themeLbl');if(el)el.textContent=lt?'Dark':'Light'};
// Always open in crisp white (light) theme on fresh load
syncThemeLbl();

$('theme').onclick=ev=>{
  const apply=()=>{
    document.body.classList.toggle('light');
    
    syncThemeLbl();draw();drawSparks();
    if(window.__orbitPaint)window.__orbitPaint();
    requestAnimationFrame(placeNavPill);
  };
  if(document.startViewTransition&&!matchMedia('(prefers-reduced-motion:reduce)').matches){
    const r=ev.currentTarget.getBoundingClientRect();
    document.documentElement.style.setProperty('--tx',Math.round((r.left+r.width/2)/innerWidth*100)+'%');
    document.documentElement.style.setProperty('--ty',Math.round((r.top+r.height/2)/innerHeight*100)+'%');
    document.startViewTransition(apply);
  }else apply();
};

// Sliding Active Pill Navigation + Scroll-Spy + Hairline Scroll Progress Rail
const navLinks=[...document.querySelectorAll('#navLinks a')];
const navPill=$('navPill'),scrollRail=$('scrollRail');
let currentSec='overview',navLockUntil=0;
function placeNavPill(){
  const active=navLinks.find(a=>a.dataset.sec===currentSec)||navLinks[0];
  if(!active||!navPill)return;
  navLinks.forEach(a=>a.classList.toggle('active',a===active));
  navPill.style.width=active.offsetWidth+'px';
  navPill.style.transform=`translate3d(${active.offsetLeft}px,0,0)`;
}
function updateScrollRail(){
  if(!scrollRail)return;
  const max=Math.max(1,document.documentElement.scrollHeight-innerHeight);
  const p=Math.min(1,Math.max(0,scrollY/max));
  scrollRail.style.transform=`scaleX(${p.toFixed(4)})`;
}
function pulseSection(sec){
  const target=$('sec-'+sec);if(!target)return;
  target.classList.remove('sec-focus');void target.offsetWidth;target.classList.add('sec-focus');
}
navLinks.forEach(a=>{
  a.addEventListener('click',e=>{
    e.preventDefault();
    const sec=a.dataset.sec;currentSec=sec;navLockUntil=Date.now()+900;
    placeNavPill();
    const el=$(sec);if(el)el.scrollIntoView({behavior:'smooth',block:'start'});
    pulseSection(sec);
  });
});
addEventListener('scroll',()=>{
  updateScrollRail();
  if(Date.now()<navLockUntil)return;
  const y=scrollY+innerHeight*0.32;
  const rTop=$('reports').offsetTop,aTop=$('analytics').offsetTop;
  const next=y>=rTop?'reports':y>=aTop?'analytics':'overview';
  if(next!==currentSec){currentSec=next;placeNavPill()}
},{passive:true});
addEventListener('resize',()=>{placeNavPill();updateScrollRail()});
requestAnimationFrame(()=>{placeNavPill();updateScrollRail()});

// Staggered Entrance Trigger
window.__orbitReveal=()=>{
  const shell=$('appShell');if(!shell)return;
  shell.classList.remove('do-reveal');void shell.offsetWidth;shell.classList.add('do-reveal');
  requestAnimationFrame(()=>{placeNavPill();updateScrollRail()});
};

// Bento Card Cursor Spotlight (cards only — background planet untouched)
document.querySelectorAll('.card').forEach(card=>{
  card.addEventListener('pointermove',e=>{
    const r=card.getBoundingClientRect();
    card.style.setProperty('--mx',(e.clientX-r.left)+'px');
    card.style.setProperty('--my',(e.clientY-r.top)+'px');
  },{passive:true});
  card.addEventListener('pointerleave',()=>{card.style.setProperty('--mx','-300px');card.style.setProperty('--my','-300px')});
});

// Subtle Magnetic Pull on Action Pills
if(matchMedia('(hover:hover) and (pointer:fine)').matches&&!matchMedia('(prefers-reduced-motion:reduce)').matches){
  document.querySelectorAll('.mag').forEach(el=>{
    el.addEventListener('pointermove',e=>{
      const r=el.getBoundingClientRect(),dx=(e.clientX-(r.left+r.width/2))*0.12,dy=(e.clientY-(r.top+r.height/2))*0.18;
      el.style.transform=`translate3d(${dx.toFixed(1)}px,${(dy-1).toFixed(1)}px,0)`;
    },{passive:true});
    el.addEventListener('pointerleave',()=>{el.style.transform=''});
  });
}

// Interactive SVG Flow Node Inspection
const flowScene=$('flowScene'),sceneTip=$('sceneTip'),sPipe=$('solarPipe'),lPipe=$('loadPipe');
const showNodeTip=name=>{
  if(!flowScene||!sceneTip)return;
  flowScene.classList.add('focusing');
  flowScene.querySelectorAll('.scene-node').forEach(n=>n.classList.toggle('hot',n.dataset.node===name));
  sPipe.classList.toggle('hot',name==='solar'||name==='battery');
  lPipe.classList.toggle('hot',name==='load'||name==='battery');
  const s=lastState;
  if(!s){sceneTip.innerHTML=`<small>${name}</small>Awaiting live data`;sceneTip.classList.add('show');return}
  if(name==='solar')sceneTip.innerHTML=`<small>01 · Solar Panel</small>${fmt(s.solarV,2,'V')} · ${fmt(s.solarA,3,'A')} · <b>${fmt(s.solarW,3,'W')}</b>`;
  else if(name==='battery')sceneTip.innerHTML=`<small>02 · Battery Pack</small>${fmt(s.batteryV,2,'V')} · ${fmt(s.soc,0,'%')} est. · <b>${s.status}</b>`;
  else sceneTip.innerHTML=`<small>03 · External DC Load</small>${fmt(s.loadV,2,'V')} · ${fmt(s.loadA,3,'A')} · <b>${fmt(s.loadW,3,'W')}</b>`;
  sceneTip.classList.add('show');
};
const hideNodeTip=()=>{
  if(!flowScene||!sceneTip)return;
  flowScene.classList.remove('focusing');
  flowScene.querySelectorAll('.scene-node').forEach(n=>n.classList.remove('hot'));
  sPipe.classList.remove('hot');lPipe.classList.remove('hot');
  sceneTip.classList.remove('show');
};
if(flowScene){
  flowScene.querySelectorAll('.scene-node').forEach(n=>{
    n.addEventListener('pointerenter',()=>showNodeTip(n.dataset.node));
    n.addEventListener('focus',()=>showNodeTip(n.dataset.node));
    n.addEventListener('pointerleave',hideNodeTip);
    n.addEventListener('blur',hideNodeTip);
  });
}

// Live KPI Inline Sparklines (real history data only)
function drawSpark(id,idx,cssVar){
  const svg=$(id);if(!svg)return;
  const vals=points.slice(-40).map(p=>p[idx]).filter(Number.isFinite);
  if(vals.length<2){svg.innerHTML='';return}
  const col=getComputedStyle(document.body).getPropertyValue(cssVar).trim();
  const min=Math.min(0,...vals),max=Math.max(.05,...vals),span=Math.max(.05,max-min);
  const pts=vals.map((v,i)=>`${(i/(vals.length-1)*120).toFixed(1)},${(24-(v-min)/span*20).toFixed(1)}`);
  const d='M'+pts.join(' L');
  svg.innerHTML=`<path d="${d} L120,26 L0,26 Z" fill="${col}" opacity="0.14"/><path d="${d}" fill="none" stroke="${col}" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round" opacity="0.85"/>`;
}
const drawSparks=()=>{drawSpark('sparkSolar',1,'--solar');drawSpark('sparkLoad',2,'--load')};

async function request(path,options={}){
  const controller=new AbortController();const t=setTimeout(()=>controller.abort(),3500);
  try{const r=await fetch(path,{cache:'no-store',...options,signal:controller.signal});if(!r.ok)throw Error(await r.text());return r}
  finally{clearTimeout(t)}
}
async function sync(){
  const btn=$('sync'),lbl=$('syncLbl');
  if(btn)btn.classList.add('spinning');
  try{
    await request('/clock',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'epoch='+Math.floor(Date.now()/1000)});
    $('clock').textContent='Phone time accepted · IST';
    if(lbl){lbl.textContent='Synced';setTimeout(()=>lbl.textContent='Sync Clock',1800)}
  }catch(e){
    $('clock').textContent='Clock sync failed: '+e.message;
    if(lbl)lbl.textContent='Retry Sync';
  }finally{if(btn)setTimeout(()=>btn.classList.remove('spinning'),350)}
}
$('sync').onclick=sync;

// Interactive Live Chart with Crosshair Scrubbing & Tooltip
const chartCv=$('chart'),chartTip=$('chartTip');
function draw(){
  const c=chartCv,r=c.getBoundingClientRect(),d=window.devicePixelRatio||1;
  c.width=Math.max(1,Math.round(r.width*d));c.height=Math.max(1,Math.round(r.height*d));
  const ctx=c.getContext('2d');ctx.scale(d,d);
  const w=r.width,h=r.height,L=47,R=14,T=14,B=26;
  const css=getComputedStyle(document.body),col=k=>css.getPropertyValue(k).trim();
  const all=points.flatMap(p=>[p[1],p[2]]).filter(Number.isFinite);
  let min=Math.min(0,...all),max=Math.max(.1,...all);if(max-min<.1)max=min+.1;
  const end=points.length?points[points.length-1][0]:300,start=end-299;
  const X=t=>L+(t-start)/299*(w-L-R),Y=v=>T+(max-v)/(max-min)*(h-T-B);
  ctx.font='11px system-ui';ctx.fillStyle=col('--muted');ctx.strokeStyle=col('--line');ctx.lineWidth=1;
  for(let j=0;j<=4;j++){let val=min+(max-min)*j/4,y=Y(val);ctx.beginPath();ctx.moveTo(L,y);ctx.lineTo(w-R,y);ctx.stroke();ctx.fillText(val.toFixed(2),2,y+4)}
  ctx.fillText('-5 min',L,h-5);ctx.textAlign='right';ctx.fillText('now',w-R,h-5);ctx.textAlign='left';
  for(const [idx,color] of [[1,'--solar'],[2,'--load']]){
    const cVal=col(color);let seg=[],lastPt=null;
    const flush=()=>{
      if(seg.length<2){seg=[];return}
      const grad=ctx.createLinearGradient(0,T,0,h-B);
      ctx.save();ctx.beginPath();ctx.moveTo(seg[0][0],h-B);
      for(const [px,py] of seg)ctx.lineTo(px,py);
      ctx.lineTo(seg[seg.length-1][0],h-B);ctx.closePath();
      ctx.globalAlpha=0.16;grad.addColorStop(0,cVal);grad.addColorStop(1,'transparent');ctx.fillStyle=grad;ctx.fill();ctx.restore();
      ctx.save();ctx.strokeStyle=cVal;ctx.lineWidth=2.2;ctx.lineJoin='round';ctx.lineCap='round';ctx.beginPath();
      seg.forEach(([px,py],i)=>i?ctx.lineTo(px,py):ctx.moveTo(px,py));ctx.stroke();ctx.restore();
      seg=[];
    };
    let prev=null;
    for(const p of points){
      if(!Number.isFinite(p[idx])||p[0]<start){flush();prev=null;continue}
      if(prev!==null&&p[0]-prev>2)flush();
      const pt=[X(p[0]),Y(p[idx])];seg.push(pt);lastPt=pt;prev=p[0];
    }
    flush();
    if(lastPt){ctx.save();ctx.fillStyle=cVal;ctx.shadowColor=cVal;ctx.shadowBlur=12;ctx.beginPath();ctx.arc(lastPt[0],lastPt[1],3.6,0,Math.PI*2);ctx.fill();ctx.restore()}
  }
  if(hoverPt&&points.length){
    const hx=X(hoverPt[0]);
    if(hx>=L&&hx<=w-R){
      ctx.save();ctx.strokeStyle=col('--line-hi');ctx.setLineDash([3,4]);ctx.lineWidth=1;
      ctx.beginPath();ctx.moveTo(hx,T);ctx.lineTo(hx,h-B);ctx.stroke();ctx.restore();
      for(const [idx,color] of [[1,'--solar'],[2,'--load']]){
        if(!Number.isFinite(hoverPt[idx]))continue;
        const cVal=col(color);ctx.save();ctx.fillStyle=cVal;ctx.strokeStyle=col('--bg');ctx.lineWidth=2;
        ctx.beginPath();ctx.arc(hx,Y(hoverPt[idx]),4.5,0,Math.PI*2);ctx.fill();ctx.stroke();ctx.restore();
      }
      if(chartTip){
        const age=Math.max(0,Math.round(end-hoverPt[0]));
        chartTip.innerHTML=`<div class="t-row"><span style="color:var(--muted)">t-${age}s</span></div><div class="t-row"><span style="color:var(--solar)">Solar</span><b>${fmt(hoverPt[1],3,'W')}</b></div><div class="t-row"><span style="color:var(--load)">Load</span><b>${fmt(hoverPt[2],3,'W')}</b></div>`;
        const left=hx+14>w-130?hx-134:hx+14;
        chartTip.style.left=Math.max(6,left)+'px';
        chartTip.classList.add('show');
      }
    }
  }else if(chartTip)chartTip.classList.remove('show');
  if(!all.length){ctx.fillStyle=col('--muted');ctx.fillText('No sensor readings yet',L+8,h/2)}
}
chartCv.addEventListener('pointermove',e=>{
  if(!points.length)return;
  const r=chartCv.getBoundingClientRect(),x=e.clientX-r.left,L=47,R=14;
  const end=points[points.length-1][0],start=end-299;
  const t=start+((x-L)/Math.max(1,r.width-L-R))*299;
  let best=null,bd=1e9;
  for(const p of points){if(p[0]<start)continue;const d=Math.abs(p[0]-t);if(d<bd){bd=d;best=p}}
  hoverPt=best;draw();
},{passive:true});
chartCv.addEventListener('pointerleave',()=>{hoverPt=null;draw()});

function render(s){
  lastState=s;
  setVal($('temp'),s.temperatureC,1,'°C');
  setVal($('humidity'),s.humidityPct,0,'%');
  $('climateNote').textContent=s.dhtOK?'Ambient sensor · 2.5 s sampling':'DHT11 unavailable';
  $('statusHero').textContent=s.status;
  $('updated').textContent=(document.body.classList.contains('demo-mode')?'Sample readings · ':'Updated ')+new Date().toLocaleTimeString();
  setVal($('solarW'),s.solarW,3,'W');
  setVal($('loadW'),s.loadW,3,'W');
  $('solarVI').textContent=fmt(s.solarV,2,'V')+' · '+fmt(s.solarA,3,'A');
  $('loadVI').textContent=fmt(s.loadV,2,'V')+' · '+fmt(s.loadA,3,'A');
  $('sun').textContent=!s.solarOK?'Sensor unavailable':s.sun?'Panel voltage available':'Low / no panel voltage';
  $('soc').textContent=fmt(s.soc,0,'%');
  $('batteryGauge').style.setProperty('--charge',Number.isFinite(s.soc)?Math.min(100,Math.max(0,s.soc))+'%':'0%');
  const charge=Number.isFinite(s.soc)?Math.min(100,Math.max(0,s.soc)):0;
  const isChg=s.solarOK && s.solarW>0.005;
  $('batteryFill').style.height=charge+'%';
  $('batteryFill').classList.toggle('charging',isChg);
  $('batBubbles').classList.toggle('on',isChg);
  $('sceneFill').setAttribute('y',109-charge*1.01);
  $('sceneFill').setAttribute('height',charge*1.01);
  $('bulbGlow').setAttribute('opacity',s.loadOK&&s.loadW>0.005?'.52':'0');
  $('batteryDetail').textContent=fmt(s.batteryV,2,'V')+' · '+s.status;
  $('backup').textContent='Estimated backup: '+fmt(s.backupH,2,'h');
  $('flowSolar').textContent=fmt(s.solarW,3,'W');
  $('flowLoad').textContent=fmt(s.loadW,3,'W');
  $('flowBattery').textContent=fmt(s.soc,0,'%');
  $('solarPipe').classList.toggle('active',isChg&&s.solarW>0.005);
  $('loadPipe').classList.toggle('active',s.loadOK&&s.loadW>0.005);
  $('flowNote').textContent=s.status+' · charger input '+fmt(s.chargerV,2,'V');
  for(const [id,key] of [['gen','solarWh'],['used','loadWh'],['undatedS','undatedSolar'],['undatedL','undatedLoad']])$(id).textContent=fmt(s[key],4,'Wh');
  $('network').textContent=s.mode+' · '+s.ip;
  $('clock').textContent=s.clockOK?'Calendar clock synchronized · IST':'Calendar clock not set; sync phone time';
  let warnings=[];
  if(!s.solarOK)warnings.push('Solar INA219 unavailable');
  if(!s.loadOK)warnings.push('Load INA219 unavailable');
  if(!s.dhtOK)warnings.push('DHT11 unavailable');
  if(!s.lcdOK)warnings.push('LCD unavailable');
  if(!s.storageOK)warnings.push('NVS save unavailable');
  if(s.low)warnings.push('Low battery: switch load OFF');
  if(Number.isFinite(s.solarV)&&s.solarV>15)warnings.push('Panel over 15 V: disconnect panel');
  if(!Number.isFinite(s.batteryV))warnings.push('Battery voltage invalid');
  if(s.status.startsWith('Check')||s.status==='Unknown'||s.status==='Weak input')warnings.push(s.status);
  $('noticeTxt').textContent=warnings.length?warnings.join(' · '):'Monitoring normally · '+s.status;
  $('noticeState').textContent=warnings.length?'ATTENTION':s.status.toUpperCase();
  $('notice').classList.toggle('warning',warnings.length>0);
  const tbody=$('days');tbody.replaceChildren();
  const maxDay=Math.max(0.01,...s.days.flatMap(d=>[Number.isFinite(d.solar)?d.solar:0,Number.isFinite(d.load)?d.load:0]));
  for(const day of s.days){
    const tr=document.createElement('tr');
    const td0=document.createElement('td');td0.textContent=day.date;tr.append(td0);
    for(const [val,cls] of [[day.solar,'s'],[day.load,'l']]){
      const td=document.createElement('td');td.textContent=fmt(val,4);
      if(Number.isFinite(val)&&val>0){const bar=document.createElement('span');bar.className='cell-bar '+cls;bar.style.width=Math.max(4,Math.round(val/maxDay*88))+'px';td.append(bar)}
      tr.append(td);
    }
    tbody.append(tr);
  }
  if(!s.days.length){
    const tr=document.createElement('tr'),td=document.createElement('td');
    td.colSpan=3;td.textContent='Sync phone time to enable calendar reports.';tr.append(td);tbody.append(tr);
  }
}
function offline(){
  $('connTxt').textContent='Offline / stale';$('updated').textContent='Live connection unavailable';
  $('statusHero').textContent='Offline';$('connection').classList.remove('online');
  $('noticeTxt').textContent='ESP32 not reachable. Displayed readings are last received, not live.';
  $('noticeState').textContent='OFFLINE';$('notice').classList.add('warning');
  $('solarPipe').classList.remove('active');$('loadPipe').classList.remove('active');
  $('bulbGlow').setAttribute('opacity','0');$('batBubbles').classList.remove('on');
  $('batteryFill').classList.remove('charging');$('historyStatus').textContent='History is stale while offline.';
}
async function poll(){
  if(busy)return;busy=true;
  try{
    const s=await(await request('/api')).json();render(s);lastOK=Date.now();
    $('connTxt').textContent=document.body.classList.contains('demo-mode')?'Preview data':'Device online';
    $('connection').classList.add('online');
    try{points=await(await request('/history')).json();draw();drawSparks();$('historyStatus').textContent='Gaps indicate missing samples.'}
    catch(e){$('historyStatus').textContent='History unavailable; showing last received samples.'}
  }catch(e){offline()}finally{busy=false}
}
window.addEventListener('resize',()=>{draw();drawSparks()});
draw();sync();poll();setInterval(poll,1000);setInterval(()=>{if(lastOK&&Date.now()-lastOK>5000)offline()},1000);setInterval(sync,900000);


// Offline Seasonal & Weather Solar Generation Predictor (Physics-based India irradiance estimates)
const WX_MODEL={
  sunny:{label:'Sunny / Clear Sky',factor:1.00,psh:5.5,note:'Direct sun · peak generation window.'},
  winter:{label:'Winter / Light Haze',factor:0.62,psh:4.0,note:'Lower sun angle & morning fog reduce output.'},
  cloudy:{label:'Cloudy / Overcast',factor:0.45,psh:3.5,note:'Diffused light · expect slower charging.'},
  rainy:{label:'Rainy / Monsoon',factor:0.22,psh:2.0,note:'Heavy cloud cover · conserve battery load.'},
  night:{label:'Night / Moonlit Sky',factor:0.00,psh:0.0,note:'Zero solar irradiance · 1S Li-ion powers DC load.'}
};
const WX_SVGS={
  sunny:`<svg viewBox="0 0 76 76"><circle cx="38" cy="38" r="15" fill="#e6b830"/><g class="wx-rays" stroke="#d19a12" stroke-width="2.6" stroke-linecap="round"><path d="M38 10v7M38 59v7M10 38h7M59 38h7M18 18l5 5M53 53l5 5M58 18l-5 5M23 53l-5 5"/></g></svg>`,
  cloudy:`<svg viewBox="0 0 76 76"><g class="wx-cloud2" fill="#b7c2d0" opacity=".75"><path d="M26 42h29a9 9 0 0 0 0-18 13 13 0 0 0-25-3 10 10 0 0 0-4 21Z"/></g><g class="wx-cloud1" fill="#7f90a6"><path d="M18 52h36a10 10 0 0 0 0-20 14 14 0 0 0-27-3 11 11 0 0 0-9 23Z"/></g></svg>`,
  rainy:`<svg viewBox="0 0 76 76"><g class="wx-cloud1" fill="#6474b0"><path d="M18 42h38a9 9 0 0 0 0-18 13 13 0 0 0-25-3 10 10 0 0 0-13 21Z"/></g><g stroke="#5468d4" stroke-width="2.6" stroke-linecap="round"><line class="wx-drop" x1="28" y1="47" x2="24" y2="57"/><line class="wx-drop" x1="40" y1="47" x2="36" y2="57"/><line class="wx-drop" x1="52" y1="47" x2="48" y2="57"/></g></svg>`,
  winter:`<svg viewBox="0 0 76 76"><g class="wx-cloud2" fill="#9bc9d6" opacity=".68"><path d="M20 40h34a8 8 0 0 0 0-16 12 12 0 0 0-23-2 9 9 0 0 0-11 18Z"/></g><g fill="#3a8ea3"><circle class="wx-flake" cx="26" cy="48" r="2.6"/><circle class="wx-flake" cx="40" cy="46" r="2.2"/><circle class="wx-flake" cx="52" cy="50" r="2.5"/></g></svg>`,
  night:`<svg viewBox="0 0 76 76"><path d="M45 18a18 18 0 1 0 15 26 14 14 0 0 1-15-26Z" fill="#dce6ff"/><circle cx="20" cy="22" r="1.8" fill="#ffeaa0"/><circle cx="56" cy="18" r="1.4" fill="#fff"/><circle cx="22" cy="52" r="1.3" fill="#cfe0ff"/></svg>`
};
let wxSel='auto';
const detectSeason=()=>{
  const m=new Date().getMonth(); // 0=Jan .. 11=Dec
  if(m>=5&&m<=8)return{key:'rainy',name:'Monsoon (Jun–Sep)'};
  if(m===10||m===11||m<=1)return{key:'winter',name:'Winter (Nov–Feb)'};
  if(m===9)return{key:'cloudy',name:'Post-Monsoon (Oct)'};
  return{key:'sunny',name:'Summer (Mar–May)'};
};
const placeWxPill=()=>{
  const tabs=[...document.querySelectorAll('#wxTabs button')],pill=$('wxPill');
  const active=tabs.find(b=>b.dataset.wx===wxSel)||tabs[0];
  if(!active||!pill)return;
  tabs.forEach(b=>{const on=b===active;b.classList.toggle('active',on);b.setAttribute('aria-selected',on)});
  pill.style.width=active.offsetWidth+'px';
  pill.style.transform=`translate3d(${active.offsetLeft}px,0,0)`;
};
function updateWeatherForecast(s){
  const card=$('wxCard');if(!card)return;
  const seas=detectSeason();
  let autoKey=seas.key,hint=`Season: ${seas.name} · 2.0 W nominal panel`;
  if(s&&s.dhtOK&&Number.isFinite(s.humidityPct)&&s.humidityPct>=82){autoKey='rainy';hint=`High RH (${Math.round(s.humidityPct)}%) · rain/cloud likely (${seas.name})`}
  else if(s&&s.dhtOK&&Number.isFinite(s.humidityPct)&&s.humidityPct>=70&&autoKey==='sunny'){autoKey='cloudy';hint=`Humid air (${Math.round(s.humidityPct)}%) · clouds possible (${seas.name})`}
  else if(s&&s.dhtOK&&Number.isFinite(s.temperatureC)&&s.temperatureC<=20){autoKey='winter';hint=`Cool air (${s.temperatureC.toFixed(1)} °C) · winter profile (${seas.name})`}
  const modeKey=wxSel==='auto'?autoKey:wxSel;
  const mod=WX_MODEL[modeKey]||WX_MODEL.sunny;
  card.dataset.wx=modeKey;
  if($('wxStage').dataset.k!==modeKey){$('wxStage').dataset.k=modeKey;$('wxStage').innerHTML=WX_SVGS[modeKey]}
  $('wxCond').textContent=(wxSel==='auto'?'Auto · ':'')+mod.label;
  $('wxSub').textContent=mod.note;
  $('wxHint').textContent=hint;

  // Estimate from 2.0 W panel rating (and a hypothetical 0.37 W charge power limit)
  const NOM_W=2.0,CONV_EFF=0.72,BAT_WH=4.44,TP_MAX_W=0.37;
  const estW=NOM_W*mod.factor*0.85;
  const yieldWh=estW*mod.psh*CONV_EFF;
  const chgW=Math.min(estW*CONV_EFF,TP_MAX_W);
  const chgH=chgW>0.04?BAT_WH/chgW:Infinity;
  const refLoad=(s&&Number.isFinite(s.loadW)&&s.loadW>0.02)?s.loadW:0.30;
  const budgetH=yieldWh/refLoad;
  $('wxPower').textContent=estW.toFixed(2)+' W';
  $('wxYield').textContent=yieldWh.toFixed(2)+' Wh';
  $('wxChg').textContent=Number.isFinite(chgH)?chgH.toFixed(1)+' h':'—';
  $('wxBudget').textContent=budgetH.toFixed(1)+' h';

  const vals={
    sunny:NOM_W*WX_MODEL.sunny.factor*0.85*WX_MODEL.sunny.psh*CONV_EFF,
    winter:NOM_W*WX_MODEL.winter.factor*0.85*WX_MODEL.winter.psh*CONV_EFF,
    cloudy:NOM_W*WX_MODEL.cloudy.factor*0.85*WX_MODEL.cloudy.psh*CONV_EFF,
    rainy:NOM_W*WX_MODEL.rainy.factor*0.85*WX_MODEL.rainy.psh*CONV_EFF
  };
  const mx=vals.sunny;
  [['Sunny','sunny'],['Winter','winter'],['Cloudy','cloudy'],['Rainy','rainy']].forEach(([cap,k])=>{
    $('bar'+cap).style.setProperty('--r',(vals[k]/mx).toFixed(3));
    $('val'+cap).textContent=vals[k].toFixed(1)+' Wh';
  });
}
document.querySelectorAll('#wxTabs button').forEach(b=>{
  b.addEventListener('click',()=>{wxSel=b.dataset.wx;placeWxPill();updateWeatherForecast(lastState)});
});
addEventListener('resize',placeWxPill);
requestAnimationFrame(()=>{placeWxPill();updateWeatherForecast(null)});

// Hook forecast updates into live render()
const _origRender=render;
render=function(s){_origRender(s);updateWeatherForecast(s)};

// Tactile Ripple on Buttons (Android / Desktop)
document.addEventListener('pointerdown',e=>{
  const btn=e.target.closest('button,.action');if(!btn||btn.id==='bcBtn')return;
  const r=btn.getBoundingClientRect(),d=Math.max(r.width,r.height);
  const sp=document.createElement('span');sp.className='tap-rip';
  sp.style.cssText=`width:${d}px;height:${d}px;left:${e.clientX-r.left-d/2}px;top:${e.clientY-r.top-d/2}px`;
  btn.appendChild(sp);setTimeout(()=>sp.remove(),560);
},{passive:true});

// Smart Scroll Reveal via IntersectionObserver (Android smooth, never stays hidden)
if('IntersectionObserver' in window&&!matchMedia('(prefers-reduced-motion:reduce)').matches){
  const io=new IntersectionObserver(es=>{es.forEach(en=>{if(en.isIntersecting){en.target.classList.add('sg-in');io.unobserve(en.target)}})},{threshold:0.08});
  document.querySelectorAll('.sectionhead,#sec-analytics .card,#sec-reports').forEach(el=>io.observe(el));
}


// Working Export CSV & Export Daily buttons (real ESP32 endpoint + instant offline Blob fallback!)
function triggerDownload(filename,csvText){
  const blob=new Blob([csvText],{type:'text/csv;charset=utf-8;'});
  const url=URL.createObjectURL(blob);
  const a=document.createElement('a');a.href=url;a.download=filename;
  document.body.appendChild(a);a.click();a.remove();
  setTimeout(()=>URL.revokeObjectURL(url),1500);
}
function buildLiveCSV(){
  const s=lastState||{};
  const header='uptime_s,solar_W,load_W,solar_V,solar_A,load_V,load_A,battery_V,soc_est_pct,ambient_C,humidity_pct,status\r\n';
  if(!points.length){
    return header+`0,${Number.isFinite(s.solarW)?s.solarW.toFixed(4):''},${Number.isFinite(s.loadW)?s.loadW.toFixed(4):''},${Number.isFinite(s.solarV)?s.solarV.toFixed(3):''},${Number.isFinite(s.solarA)?s.solarA.toFixed(4):''},${Number.isFinite(s.loadV)?s.loadV.toFixed(3):''},${Number.isFinite(s.loadA)?s.loadA.toFixed(4):''},${Number.isFinite(s.batteryV)?s.batteryV.toFixed(3):''},${Number.isFinite(s.soc)?s.soc.toFixed(1):''},${Number.isFinite(s.temperatureC)?s.temperatureC.toFixed(1):''},${Number.isFinite(s.humidityPct)?s.humidityPct.toFixed(1):''},${s.status||''}\r\n`;
  }
  const rows=points.map(p=>`${p[0]},${Number.isFinite(p[1])?p[1].toFixed(4):''},${Number.isFinite(p[2])?p[2].toFixed(4):''},${Number.isFinite(s.solarV)?s.solarV.toFixed(3):''},${Number.isFinite(s.solarA)?s.solarA.toFixed(4):''},${Number.isFinite(s.loadV)?s.loadV.toFixed(3):''},${Number.isFinite(s.loadA)?s.loadA.toFixed(4):''},${Number.isFinite(s.batteryV)?s.batteryV.toFixed(3):''},${Number.isFinite(s.soc)?s.soc.toFixed(1):''},${Number.isFinite(s.temperatureC)?s.temperatureC.toFixed(1):''},${Number.isFinite(s.humidityPct)?s.humidityPct.toFixed(1):''},${s.status||''}`);
  return header+rows.join('\r\n')+'\r\n';
}
function buildDailyCSV(){
  const s=lastState||{};
  let out='date_IST,generated_Wh,consumed_Wh\r\n';
  const days=(s.days&&s.days.length)?s.days:[];
  for(const d of days){out+=`${d.date},${Number.isFinite(d.solar)?d.solar.toFixed(5):''},${Number.isFinite(d.load)?d.load.toFixed(5):''}\r\n`}
  out+=`undated,${Number.isFinite(s.undatedSolar)?s.undatedSolar.toFixed(5):'0.00000'},${Number.isFinite(s.undatedLoad)?s.undatedLoad.toFixed(5):'0.00000'}\r\n`;
  return out;
}
async function handleExport(btnId,lblId,endpoint,filename,fallbackFn,defaultTxt){
  const btn=$(btnId),lbl=$(lblId);if(!btn||!lbl)return;
  lbl.textContent='Exporting…';
  try{
    if(!document.body.classList.contains('demo-mode')){
      const r=await fetch(endpoint,{cache:'no-store'});
      if(r.ok){triggerDownload(filename,await r.text());lbl.textContent='Downloaded';setTimeout(()=>lbl.textContent=defaultTxt,1800);return}
    }
    triggerDownload(filename,fallbackFn());
    lbl.textContent='Downloaded';
  }catch(e){
    triggerDownload(filename,fallbackFn());
    lbl.textContent='Downloaded';
  }
  setTimeout(()=>lbl.textContent=defaultTxt,1800);
}
if($('btnCsv'))$('btnCsv').addEventListener('click',()=>handleExport('btnCsv','btnCsvLbl','/csv','solar-live.csv',buildLiveCSV,'Export CSV'));
if($('btnDaily'))$('btnDaily').addEventListener('click',()=>handleExport('btnDaily','btnDailyLbl','/daily.csv','solar-daily.csv',buildDailyCSV,'Export Daily'));

// Pure Offline Interactive 3D SmartSolar Hardware Model Viewer (Outdoor Forest Edition · Auto Tour + Weather + Night Moon)
(function(){
  const ov=$('m3dOv'),openBtn=$('open3d'),closeBtn=$('m3dClose'),stage=$('m3dStage'),cv=$('m3dCv'),specEl=$('m3dSpec'),liveEl=$('m3dLive'),autoBtn=$('m3dAuto'),resetBtn=$('m3dReset'),topBtn=$('m3dTop'),tourBtn=$('m3dTour');
  if(!ov||!openBtn||!cv)return;
  const ctx=cv.getContext('2d');

  const SPECS={
    all:['SmartSolar Hardware Bench','Outdoor walnut/slate testbed on forest ground. Click any component directly on the board or run Auto Tour to inspect its working & wiring.','Overview'],
    panel:['Solar array','The first INA219 measures the input channel on the primary I2C bus.','Solar input'],
    charger:['HW-736 and dual INA219','Two I2C buses measure solar input and load independently. The ESP32 does not read the charge controller LEDs.','Power monitoring'],
    battery:['Protected 1S Li-ion + 0.75 A Fuse','3.7 V 1200 mAh NMC cell in cradle with inline 0.75 A blade fuse on P+. Voltage monitored via 100k/100k divider on ESP32 GPIO34 ADC1.','Storage · 4.44 Wh'],
    esp32:['ESP32 DevKit V1 (WROOM-32)','Main brain on brass standoffs: reads both INA219 sensors, DHT11 & ADC1, hosts this offline Wi-Fi dashboard, logs CSV history & drives the LCD.','Controller · Wi-Fi AP'],
    dht11:['DHT11 Temp & Humidity Sensor','Digital 1-wire environmental sensor on GPIO27. Supplies ambient temperature (°C) & relative humidity (%) for solar weather prediction.','Environment · GPIO27'],
    lcd:['Tilted 16×2 I2C LCD (0x27)','Ergonomic 65° benchtop readout via PCF8574 I2C backpack & BSS138 3.3 V <-> 5 V level shifter. Auto-cycles PV, Load, Battery & Temp screens.','Display · I2C 0x27'],
    load:['DC Load + Status Dome','Controlled 5 V / 3.7 V output load measured by INA219 #2 (0x41). Glows purple when actively drawing power from the battery/solar rail.','Output · DC Load']
  };

  // Spacious non-overlapping coordinates on a 10.2 x 6.2 outdoor hardware bench
  const VIEWS={
    all:{yaw:-0.48,pitch:0.46,zoom:0.96,tx:0,ty:0.20,tz:0},
    top:{yaw:0.0,pitch:1.46,zoom:0.96,tx:0,ty:0.0,tz:0},
    panel:{yaw:-0.36,pitch:0.44,zoom:1.58,tx:-3.35,ty:0.78,tz:-1.05,px:-3.35,py:1.55,pz:-1.05},
    charger:{yaw:-0.52,pitch:0.58,zoom:1.68,tx:-1.85,ty:0.18,tz:1.55,px:-1.85,py:0.62,pz:1.55},
    battery:{yaw:0.28,pitch:0.46,zoom:1.78,tx:1.75,ty:0.28,tz:1.58,px:1.55,py:0.88,pz:1.55},
    esp32:{yaw:-0.16,pitch:0.68,zoom:1.82,tx:-0.45,ty:0.18,tz:-1.05,px:-0.45,py:0.62,pz:-1.05},
    dht11:{yaw:0.22,pitch:0.52,zoom:1.95,tx:1.40,ty:0.32,tz:-1.65,px:1.40,py:0.82,pz:-1.65},
    lcd:{yaw:0.18,pitch:0.34,zoom:1.82,tx:3.45,ty:0.56,tz:-1.15,px:3.45,py:1.30,pz:-1.15},
    load:{yaw:0.40,pitch:0.48,zoom:1.88,tx:3.65,ty:0.24,tz:0.55,px:3.65,py:0.76,pz:0.55}
  };
  const TOUR_ORDER=['panel','charger','battery','esp32','dht11','lcd','load'];
  const SKY_CYCLE=['sunny','cloudy','rainy','winter','night'];

  const SKY_PAL={
    sunny:{top:'#5da4de',mid:'#a9d6f5',hor:'#e6f2de',hill1:'#517d4d',hill2:'#3b6438',grass:'#4d8440',grass2:'#3b6b31',sunAlpha:1,cloudAlpha:0.15,isNight:false,rain:0,snow:0},
    cloudy:{top:'#697a8c',mid:'#99a8b8',hor:'#cad4db',hill1:'#436144',hill2:'#345036',grass:'#406b3a',grass2:'#32562d',sunAlpha:0.22,cloudAlpha:0.85,isNight:false,rain:0,snow:0},
    rainy:{top:'#3c4a5e',mid:'#5d6e82',hor:'#8a99a8',hill1:'#2f4736',hill2:'#233829',grass:'#315730',grass2:'#244324',sunAlpha:0.0,cloudAlpha:0.95,isNight:false,rain:48,snow:0},
    winter:{top:'#7fa5c4',mid:'#b9d2e6',hor:'#e4eef5',hill1:'#6a8378',hill2:'#556d64',grass:'#597860',grass2:'#46614c',sunAlpha:0.55,cloudAlpha:0.42,isNight:false,rain:0,snow:38},
    night:{top:'#060c1a',mid:'#0f1d38',hor:'#1d314d',hill1:'#11211b',hill2:'#0b1813',grass:'#172d1f',grass2:'#102116',sunAlpha:0.0,cloudAlpha:0.12,isNight:true,rain:0,snow:0}
  };

  let yaw=-0.48,pitch=0.46,zoom=0.96,tyaw=-0.48,tpitch=0.46,tzoom=0.96;
  let tx=0,ty=0.20,tz=0,ttx=0,tty=0.20,ttz=0;
  let autoRot=true,autoTour=false,tourIdx=0,tourT=0,showDetail=false;
  let skySel='auto',skyAutoIdx=0,skyAutoT=0;
  let active=false,raf=0,last=0,pulseT=0,part='all',drag=null;
  let hitboxes=[];

  // Deterministic trees, grass tufts, stars & weather drops
  const TREES=[
    [-6.6,-0.44,-4.4,1.25,'pine'],[-4.2,-0.44,-5.4,1.45,'pine'],[0.4,-0.44,-5.8,1.15,'oak'],
    [4.4,-0.44,-5.3,1.40,'pine'],[6.8,-0.44,-4.1,1.22,'oak'],[-7.2,-0.44,0.8,1.18,'oak'],
    [7.2,-0.44,0.4,1.30,'pine'],[-6.3,-0.44,4.4,1.12,'pine'],[6.4,-0.44,4.3,1.20,'oak'],
    [-2.5,-0.44,5.2,0.95,'pine'],[2.8,-0.44,5.1,1.05,'oak']
  ];
  const TUFTS=Array.from({length:34},(_,i)=>{
    const a=i*2.39996,r=3.8+(i%5)*0.95;
    return [Math.cos(a)*r*1.35,-0.43,Math.sin(a)*r*0.95,0.16+(i%3)*0.06];
  });
  const STARS=Array.from({length:55},(_,i)=>[((i*73+19)%100)/100,((i*41+7)%56)/100,0.9+(i%3)*0.6,i*0.7]);
  const DROPS=Array.from({length:48},(_,i)=>[((i*37+11)%100)/100,((i*59+23)%100)/100,0.7+(i%4)*0.22]);

  const app=(c,t,dt,k)=>c+(t-c)*(1-Math.exp(-dt*k));
  const rot=(px,py,pz)=>{
    const x=px-tx,y=py-ty,z=pz-tz;
    const cy=Math.cos(yaw),sy=Math.sin(yaw),cp=Math.cos(pitch),sp=Math.sin(pitch);
    const rx=x*cy-z*sy,rz=x*sy+z*cy;
    return[rx,y*cp-rz*sp,y*sp+rz*cp];
  };
  const proj=(p,cw,ch)=>{
    const dist=12.4/zoom,depth=Math.max(1.2,dist-p[2]),sc=Math.min(cw,ch)*0.86/depth;
    return[cw/2+p[0]*sc,ch/2-p[1]*sc,depth,sc];
  };
  const isFront=(a,b,c)=>((b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0]))<0;
  const shadeHex=(hex,f)=>{
    const n=parseInt(hex.slice(1),16);
    const r=Math.min(255,Math.max(0,Math.round(((n>>16)&255)*f)));
    const g=Math.min(255,Math.max(0,Math.round(((n>>8)&255)*f)));
    const b=Math.min(255,Math.max(0,Math.round((n&255)*f)));
    return `rgb(${r},${g},${b})`;
  };
  const drawPoly=(pts,fill,stroke,lw=0.75)=>{
    ctx.beginPath();ctx.moveTo(pts[0][0],pts[0][1]);
    for(let i=1;i<pts.length;i++)ctx.lineTo(pts[i][0],pts[i][1]);
    ctx.closePath();ctx.fillStyle=fill;ctx.fill();
    if(stroke){ctx.strokeStyle=stroke;ctx.lineWidth=lw;ctx.stroke()}
  };

  const activeSkyKey=()=>skySel==='auto'?SKY_CYCLE[skyAutoIdx]:skySel;

  const drawFrame=()=>{
    const isMob=/Android|Mobile|iPhone|iPad/i.test(navigator.userAgent)||innerWidth<=740;
    const dpr=Math.min(devicePixelRatio||1,isMob?1.35:1.8);
    const cw=Math.max(1,stage.clientWidth),ch=Math.max(1,stage.clientHeight);
    if(cv.width!==Math.floor(cw*dpr)||cv.height!==Math.floor(ch*dpr)){cv.width=Math.floor(cw*dpr);cv.height=Math.floor(ch*dpr)}
    ctx.setTransform(dpr,0,0,dpr,0,0);

    const skyKey=activeSkyKey(),pal=SKY_PAL[skyKey]||SKY_PAL.sunny;
    const isNight=pal.isNight;
    const s=lastState||{status:'Idle',solarW:0,loadW:0,soc:NaN};
    const isChg=s.solarOK && s.solarW>0.005;
    const isDis=s.loadOK && s.loadW>0.005;
    const socPct=Number.isFinite(s.soc)?Math.max(0,Math.min(100,s.soc)):64;

    // 0. NATURAL SKY + HORIZON + DISTANT FOREST HILLS (No white backdrop!)
    const skyG=ctx.createLinearGradient(0,0,0,ch*0.72);
    skyG.addColorStop(0,pal.top);skyG.addColorStop(0.62,pal.mid);skyG.addColorStop(1,pal.hor);
    ctx.fillStyle=skyG;ctx.fillRect(0,0,cw,ch);

    if(isNight){
      for(const [sx,sy,sr,ph] of STARS){
        const tw=0.42+0.58*Math.sin(pulseT*2.1+ph);
        ctx.fillStyle=`rgba(235,244,255,${tw.toFixed(2)})`;
        ctx.beginPath();ctx.arc(sx*cw,sy*ch,sr,0,Math.PI*2);ctx.fill();
      }
    }

    // Horizon rolling forest hills
    const horY=ch*0.44+Math.sin(pitch)*ch*0.08;
    ctx.fillStyle=pal.hill2;
    ctx.beginPath();ctx.moveTo(0,ch);ctx.lineTo(0,horY);
    for(let x=0;x<=cw;x+=cw/10){const y=horY-18*Math.sin(x*0.008+yaw*1.4)-10*Math.cos(x*0.015);ctx.lineTo(x,y)}
    ctx.lineTo(cw,ch);ctx.closePath();ctx.fill();

    ctx.fillStyle=pal.hill1;
    ctx.beginPath();ctx.moveTo(0,ch);ctx.lineTo(0,horY+26);
    for(let x=0;x<=cw;x+=cw/8){const y=horY+26-14*Math.cos(x*0.011-yaw*1.9);ctx.lineTo(x,y)}
    ctx.lineTo(cw,ch);ctx.closePath();ctx.fill();

    const gGrad=ctx.createLinearGradient(0,horY+20,0,ch);
    gGrad.addColorStop(0,pal.grass2);gGrad.addColorStop(1,pal.grass);
    ctx.fillStyle=gGrad;ctx.fillRect(0,horY+24,cw,ch-horY);

    // Soft clouds in sky
    if(pal.cloudAlpha>0.1){
      ctx.save();ctx.globalAlpha=pal.cloudAlpha*(isNight?0.35:0.75);
      ctx.fillStyle=isNight?'#26344a':(skyKey==='rainy'?'#7d8a99':'#f4f7f9');
      for(let c=0;c<4;c++){
        const cx=((c*0.28+pulseT*0.012)%1.2-0.1)*cw,cy=ch*(0.11+(c%2)*0.07);
        ctx.beginPath();ctx.arc(cx,cy,28,0,Math.PI*2);ctx.arc(cx+26,cy-8,34,0,Math.PI*2);ctx.arc(cx+56,cy,26,0,Math.PI*2);ctx.fill();
      }
      ctx.restore();
    }

    const baseItems=[],items=[],labels=[],newHits=[];
    const addHit=(id,x,y,z,rad=38)=>{
      const p=proj(rot(x,y,z),cw,ch);
      newHits.push({id,x:p[0],y:p[1],r:Math.max(24,p[3]*0.55,rad),depth:p[2]});
    };
    const addLabel=(id,text,x,y,z)=>{
      // In overview show non-overlapping landmark pills; when inspecting a part, the 3D pointer + spec card highlight it cleanly
      if(part!=='all')return;
      const p=proj(rot(x,y,z),cw,ch);
      labels.push({id,text,x:p[0],y:p[1],depth:p[2]});
    };

    const pushBox=(x,y,z,w,h,d,baseCol,pid,edgeCol=null,tiltX=0,dest=items)=>{
      const hx=w/2,hy=h/2,hz=d/2,cx=Math.cos(tiltX),sx=Math.sin(tiltX);
      const V=[[-hx,-hy,-hz],[hx,-hy,-hz],[hx,hy,-hz],[-hx,hy,-hz],[-hx,-hy,hz],[hx,-hy,hz],[hx,hy,hz],[-hx,hy,hz]].map(([dx,dy,dz])=>{
        const ry=tiltX?dy*cx-dz*sx:dy,rz=tiltX?dy*sx+dz*cx:dz;
        return rot(x+dx,y+ry,z+rz);
      });
      const P=V.map(v=>proj(v,cw,ch));
      const alpha=(part!=='all'&&pid!==part&&pid!=='all')?0.32:1;
      const edge=edgeCol||(isNight?'rgba(210,230,255,.14)':'rgba(24,32,20,.20)');
      const F=[{idx:[3,7,6,2],shade:1.10},{idx:[0,1,5,4],shade:0.50},{idx:[4,5,6,7],shade:0.92},{idx:[1,0,3,2],shade:0.70},{idx:[1,2,6,5],shade:0.84},{idx:[0,4,7,3],shade:0.65}];
      for(const f of F){
        const a=P[f.idx[0]],b=P[f.idx[1]],c=P[f.idx[2]],dP=P[f.idx[3]];
        if(!isFront(a,b,c))continue;
        const depth=(a[2]+b[2]+c[2]+dP[2])/4;
        const col=shadeHex(baseCol,f.shade*(isNight?0.72:1));
        dest.push({depth,draw:()=>{ctx.save();ctx.globalAlpha=alpha;drawPoly([a,b,c,dP],col,edge);ctx.restore()}});
      }
    };

    // 1. 3D FOREST GRASS GROUND + TREES + NATURAL BENCH SHADOW
    {
      const gCorners=[[-11,-0.45,-8],[11,-0.45,-8],[11,-0.45,8],[-11,-0.45,8]].map(([x,y,z])=>proj(rot(x,y,z),cw,ch));
      baseItems.push({depth:999,draw:()=>{drawPoly(gCorners,pal.grass,'rgba(0,0,0,0)',0)}});
      const bSh=proj(rot(0,-0.42,0),cw,ch);
      baseItems.push({depth:bSh[2]+0.5,draw:()=>{
        ctx.save();ctx.globalAlpha=isNight?0.45:0.22;ctx.fillStyle='#081208';
        ctx.beginPath();ctx.ellipse(bSh[0],bSh[1],5.5*bSh[3],3.2*bSh[3],0,0,Math.PI*2);ctx.fill();ctx.restore();
      }});
      for(const [tx0,ty0,tz0,ts] of TUFTS){
        const tp=proj(rot(tx0,ty0,tz0),cw,ch);
        baseItems.push({depth:tp[2],draw:()=>{
          const h=tp[3]*ts;ctx.strokeStyle=pal.grass2;ctx.lineWidth=1.6;
          ctx.beginPath();ctx.moveTo(tp[0],tp[1]);ctx.lineTo(tp[0]-h*0.4,tp[1]-h);
          ctx.moveTo(tp[0],tp[1]);ctx.lineTo(tp[0]+h*0.1,tp[1]-h*1.15);
          ctx.moveTo(tp[0],tp[1]);ctx.lineTo(tp[0]+h*0.45,tp[1]-h*0.9);ctx.stroke();
        }});
      }
      for(const [rx,ry,rz,sc,kind] of TREES){
        const pB=proj(rot(rx,ry,rz),cw,ch),pT=proj(rot(rx,ry+1.1*sc,rz),cw,ch);
        baseItems.push({depth:pB[2],draw:()=>{
          const sPx=pB[3]*sc;
          ctx.save();
          // Trunk
          ctx.strokeStyle=isNight?'#261c14':'#5b3f29';ctx.lineWidth=Math.max(3,sPx*0.24);ctx.lineCap='round';
          ctx.beginPath();ctx.moveTo(pB[0],pB[1]);ctx.lineTo(pT[0],pT[1]);ctx.stroke();
          if(kind==='pine'){
            const cols=isNight?['#143322','#1b442d','#225539']:['#2b5c34','#367240','#43884d'];
            for(let k=0;k<3;k++){
              const cy=pT[1]-sPx*(0.15+k*0.48),w=sPx*(0.85-k*0.18),h=sPx*0.72;
              drawPoly([[pT[0],cy-h],[pT[0]-w,cy],[pT[0]+w,cy]],cols[k],null,0);
            }
          }else{
            const c1=isNight?'#163825':'#3a733a',c2=isNight?'#1e4a31':'#4c8f48';
            ctx.fillStyle=c1;ctx.beginPath();ctx.arc(pT[0]-sPx*0.28,pT[1]-sPx*0.35,sPx*0.56,0,Math.PI*2);ctx.arc(pT[0]+sPx*0.30,pT[1]-sPx*0.32,sPx*0.52,0,Math.PI*2);ctx.fill();
            ctx.fillStyle=c2;ctx.beginPath();ctx.arc(pT[0],pT[1]-sPx*0.62,sPx*0.64,0,Math.PI*2);ctx.fill();
          }
          ctx.restore();
        }});
      }
    }

    // 2. SPACIOUS ENGINEERED WALNUT & SAGE BENCH (10.2 x 6.2)
    pushBox(0,-0.32,0, 10.2,0.16,6.2, '#6b4f36','all',null,0,baseItems);
    pushBox(0,-0.17,0, 9.85,0.12,5.85, isNight?'#263028':'#cfd6c6','all',null,0,baseItems);
    for(const [sx,sz] of [[-4.75,-2.75],[4.75,-2.75],[-4.75,2.75],[4.75,2.75]]){
      pushBox(sx,-0.42,sz, 0.30,0.10,0.30, '#272724','all',null,0,baseItems);
      pushBox(sx,-0.09,sz, 0.14,0.04,0.14, '#cfa84c','all',null,0,baseItems);
    }

    // 3. SOLAR PANEL (Left-Rear: -3.35, 0.86, -1.05) + SUN or MOON IN SKY
    pushBox(-3.82,0.34,-1.05, 0.14,0.92,0.16, '#9ca4a8','panel');
    pushBox(-2.88,0.34,-1.05, 0.14,0.92,0.16, '#9ca4a8','panel');
    pushBox(-3.35,0.68,-1.12, 0.58,0.18,0.40, '#2a2e30','panel');
    addHit('panel',-3.35,0.88,-1.05,54);
    addLabel('panel','Solar Array (6 V)',-3.35,1.52,-1.05);
    {
      const px0=-3.35,py0=0.88,pz0=-1.05,pvTilt=0.44,pw=2.42,pd=1.74;
      const pCorner=(u,v)=>{const z=v*pd,y=Math.sin(pvTilt)*z,zz=Math.cos(pvTilt)*z;return proj(rot(px0+u*pw,py0+y,pz0+zz),cw,ch)};
      const A=pCorner(-.5,-.5),B=pCorner(.5,-.5),C=pCorner(.5,.5),D=pCorner(-.5,.5);
      const pDepth=(A[2]+B[2]+C[2]+D[2])/4,alpha=(part!=='all'&&part!=='panel')?0.32:1;
      items.push({depth:pDepth,draw:()=>{
        ctx.save();ctx.globalAlpha=alpha;
        drawPoly([A,B,C,D],'#cfd6da','#7d888e',1.4);
        drawPoly([pCorner(-.46,-.45),pCorner(.46,-.45),pCorner(.46,.45),pCorner(-.46,.45)],isNight?'#101d34':'#172d4d','#244472',0.8);
        ctx.strokeStyle='rgba(195,222,248,.48)';ctx.lineWidth=0.75;
        for(let i=-2;i<=2;i++){const p1=pCorner(i/6.2,-.44),p2=pCorner(i/6.2,.44);ctx.beginPath();ctx.moveTo(p1[0],p1[1]);ctx.lineTo(p2[0],p2[1]);ctx.stroke()}
        for(let j=-1;j<=1;j++){const p1=pCorner(-.45,j/4.2),p2=pCorner(.45,j/4.2);ctx.beginPath();ctx.moveTo(p1[0],p1[1]);ctx.lineTo(p2[0],p2[1]);ctx.stroke()}
        if(!isNight&&pal.sunAlpha>0.2){
          const sw=((pulseT*0.42)%1.4)-0.2;
          if(sw>=0&&sw<=1)drawPoly([pCorner(sw-0.46,-.44),pCorner(Math.min(.46,sw-0.32),-.44),pCorner(Math.min(.46,sw-0.32),.44),pCorner(sw-0.46,.44)],'rgba(255,250,215,.22)',null);
        }
        ctx.restore();
      }});
    }

    // SKY CELESTIAL BODY: SUN (Day/Cloudy/Winter) or GLOWING CRESCENT MOON (Night)
    {
      const sp=proj(rot(-3.95,2.78,-1.85),cw,ch),rPx=Math.max(18,sp[3]*0.42);
      items.push({depth:sp[2],draw:()=>{
        ctx.save();
        if(isNight){
          const mh=ctx.createRadialGradient(sp[0],sp[1],rPx*0.2,sp[0],sp[1],rPx*2.6);
          mh.addColorStop(0,'rgba(215,230,255,.55)');mh.addColorStop(0.5,'rgba(145,175,235,.18)');mh.addColorStop(1,'rgba(145,175,235,0)');
          ctx.fillStyle=mh;ctx.beginPath();ctx.arc(sp[0],sp[1],rPx*2.6,0,Math.PI*2);ctx.fill();
          ctx.fillStyle='#eef4ff';ctx.beginPath();ctx.arc(sp[0],sp[1],rPx,0,Math.PI*2);ctx.fill();
          ctx.fillStyle=pal.top;ctx.beginPath();ctx.arc(sp[0]+rPx*0.42,sp[1]-rPx*0.22,rPx*0.86,0,Math.PI*2);ctx.fill();
        }else if(pal.sunAlpha>0.05){
          ctx.globalAlpha=pal.sunAlpha;
          const halo=ctx.createRadialGradient(sp[0],sp[1],rPx*0.2,sp[0],sp[1],rPx*2.4);
          halo.addColorStop(0,'rgba(255,232,135,.78)');halo.addColorStop(0.45,'rgba(240,185,55,.26)');halo.addColorStop(1,'rgba(240,185,55,0)');
          ctx.fillStyle=halo;ctx.beginPath();ctx.arc(sp[0],sp[1],rPx*2.4,0,Math.PI*2);ctx.fill();
          ctx.strokeStyle='#eab942';ctx.lineWidth=1.7;ctx.lineCap='round';
          for(let k=0;k<10;k++){const a=k/10*Math.PI*2+pulseT*0.4;ctx.beginPath();ctx.moveTo(sp[0]+Math.cos(a)*rPx*1.12,sp[1]+Math.sin(a)*rPx*1.12);ctx.lineTo(sp[0]+Math.cos(a)*rPx*1.45,sp[1]+Math.sin(a)*rPx*1.45);ctx.stroke()}
          const core=ctx.createRadialGradient(sp[0]-rPx*0.25,sp[1]-rPx*0.25,2,sp[0],sp[1],rPx);
          core.addColorStop(0,'#fffbe2');core.addColorStop(0.62,'#f2c144');core.addColorStop(1,'#cf7b16');
          ctx.fillStyle=core;ctx.beginPath();ctx.arc(sp[0],sp[1],rPx,0,Math.PI*2);ctx.fill();
          if(isChg){
            const pvHit=proj(rot(-3.35,0.92,-1.05),cw,ch);
            for(let p=0;p<4;p++){const u=((pulseT*0.52+p*0.25)%1);ctx.fillStyle=`rgba(255,228,110,${(1-u)*0.88})`;ctx.beginPath();ctx.arc(sp[0]+(pvHit[0]-sp[0])*u,sp[1]+(pvHit[1]-sp[1])*u,2.8,0,Math.PI*2);ctx.fill()}
          }
        }
        ctx.restore();
      }});
    }

    // 4. POWER & SENSING ROW (Front-Left & Center-Left, wide spacing)
    // 5V Buck-Boost (-3.45, 0, 1.55)
    pushBox(-3.45,-0.02,1.55, 0.96,0.10,0.68, '#265848','charger');
    pushBox(-3.55,0.10,1.55, 0.28,0.18,0.28, '#b56e32','charger');
    pushBox(-3.16,0.12,1.55, 0.16,0.22,0.16, '#2d3438','charger');
    // INA219 #1 (-1.85, 0, 1.55)
    pushBox(-1.85,-0.02,1.55, 0.84,0.12,0.58, '#256c5a','charger');
    pushBox(-1.85,0.06,1.55, 0.22,0.05,0.12, '#222628','charger');
    // HW-736 (-0.30, 0, 1.55)
    pushBox(-0.30,-0.02,1.55, 0.96,0.10,0.66, '#245890','charger');
    {
      const lpt=proj(rot(0.02,0.07,1.55),cw,ch),lcol=isChg?'#ff5a3c':'#44e078';
      items.push({depth:lpt[2]-0.08,draw:()=>{ctx.save();ctx.globalAlpha=(part!=='all'&&part!=='charger')?0.32:1;ctx.fillStyle=lcol;ctx.shadowColor=lcol;ctx.shadowBlur=10;ctx.beginPath();ctx.arc(lpt[0],lpt[1],3.2,0,Math.PI*2);ctx.fill();ctx.restore()}});
    }
    // INA219 #2 (1.85, 0, -0.25)
    pushBox(1.85,-0.02,-0.25, 0.84,0.12,0.58, '#256c5a','charger');
    pushBox(1.85,0.06,-0.25, 0.22,0.05,0.12, '#222628','charger');
    addHit('charger',-1.85,0.12,1.55,46);
    addHit('charger',-0.30,0.12,1.55,42);
    addLabel('charger','INA219 + HW-736',-1.85,0.56,1.55);

    // 5. PROTECTED 1S LI-ION + INLINE 0.75 A FUSE (1.55, 0.30, 1.55)
    pushBox(1.55,0.00,1.55, 2.04,0.16,0.88, '#1f2326','battery');
    addHit('battery',1.55,0.28,1.55,48);
    addLabel('battery',`1S Li-ion (${Math.round(socPct)}%) + Fuse`,1.55,0.82,1.55);
    {
      const alpha=(part!=='all'&&part!=='battery')?0.32:1,edge=isNight?'rgba(255,255,255,.12)':'rgba(0,0,0,.18)';
      const bx=1.55,by=0.30,bz=1.55,bRad=0.32,bLen=1.80,N=14;
      const x0=bx-bLen/2,x1=bx+bLen/2,xm=x0+bLen*(socPct/100);
      for(let i=0;i<N;i++){
        const a0=i/N*Math.PI*2,a1=(i+1)/N*Math.PI*2;
        const y0=by+Math.cos(a0)*bRad,z0=bz+Math.sin(a0)*bRad,y1=by+Math.cos(a1)*bRad,z1=bz+Math.sin(a1)*bRad;
        const shade=(0.65+0.42*Math.max(0,Math.cos((a0+a1)/2-0.4)))*(isNight?0.78:1);
        const segs=[];if(socPct>1)segs.push([x0,xm,'#58a832']);if(socPct<99)segs.push([xm,x1,'#2c4a6e']);
        for(const [sx0,sx1,col] of segs){
          const A=proj(rot(sx0,y0,z0),cw,ch),B=proj(rot(sx1,y0,z0),cw,ch),C=proj(rot(sx1,y1,z1),cw,ch),D=proj(rot(sx0,y1,z1),cw,ch);
          if(!isFront(A,B,C))continue;
          items.push({depth:(A[2]+B[2]+C[2]+D[2])/4,draw:()=>{ctx.save();ctx.globalAlpha=alpha;drawPoly([A,B,C,D],shadeHex(col,shade),edge,0.5);ctx.restore()}});
        }
      }
      const capL=[],capR=[];
      for(let i=0;i<N;i++){const a=i/N*Math.PI*2,yc=by+Math.cos(a)*bRad,zc=bz+Math.sin(a)*bRad;capL.push(proj(rot(x0,yc,zc),cw,ch));capR.push(proj(rot(x1,yc,zc),cw,ch))}
      if(isFront(capL[0],capL[1],capL[2]))items.push({depth:capL.reduce((s,p)=>s+p[2],0)/N,draw:()=>{ctx.save();ctx.globalAlpha=alpha;drawPoly(capL,shadeHex('#58a832',0.78),edge,0.6);ctx.restore()}});
      if(isFront(capR[2],capR[1],capR[0]))items.push({depth:capR.reduce((s,p)=>s+p[2],0)/N,draw:()=>{ctx.save();ctx.globalAlpha=alpha;drawPoly(capR,shadeHex('#2c4a6e',0.85),edge,0.6);ctx.restore()}});
      pushBox(x1+0.07,by,bz, 0.14,0.28,0.28, '#cfd6dc','battery');
      pushBox(3.05,0.02,1.75, 0.48,0.16,0.20, '#c89b44','battery');
    }

    // 6. ESP32 DEVKIT V1 (-0.45, 0.08, -1.05)
    for(const [bx,bz] of [[-1.42,-1.58],[0.52,-1.58],[-1.42,-0.52],[0.52,-0.52]])pushBox(bx,-0.02,bz, 0.08,0.14,0.08, '#cfa84c','esp32');
    pushBox(-0.45,0.08,-1.05, 2.15,0.09,1.22, '#1c2126','esp32');
    pushBox(0.02,0.18,-1.05, 0.76,0.15,0.72, '#cdd3d8','esp32');
    pushBox(0.49,0.13,-1.05, 0.22,0.03,0.68, '#262b30','esp32');
    pushBox(-1.42,0.15,-1.05, 0.28,0.13,0.34, '#b8bfc6','esp32');
    pushBox(-1.08,0.14,-1.32, 0.14,0.06,0.14, '#d8d4c8','esp32');
    pushBox(-1.08,0.14,-0.78, 0.14,0.06,0.14, '#d8d4c8','esp32');
    pushBox(-0.45,0.01,-1.56, 1.85,0.14,0.09, '#d6b14a','esp32');
    pushBox(-0.45,0.01,-0.54, 1.85,0.14,0.09, '#d6b14a','esp32');
    addHit('esp32',-0.45,0.14,-1.05,48);
    addLabel('esp32','ESP32-WROOM-32',-0.45,0.58,-1.05);
    {
      const led=proj(rot(-0.92,0.15,-0.70),cw,ch),blink=0.45+0.55*Math.sin(pulseT*4.5);
      items.push({depth:led[2]-0.08,draw:()=>{ctx.save();ctx.globalAlpha=((part!=='all'&&part!=='esp32')?0.32:1)*blink;ctx.fillStyle='#58b8ff';ctx.shadowColor='#58b8ff';ctx.shadowBlur=10;ctx.beginPath();ctx.arc(led[0],led[1],3.1,0,Math.PI*2);ctx.fill();ctx.restore()}});
    }

    // 7. DHT11 SENSOR (1.40, 0.22, -1.65)
    pushBox(1.40,0.22,-1.65, 0.48,0.62,0.40, '#3696cc','dht11');
    addHit('dht11',1.40,0.28,-1.65,34);
    addLabel('dht11','DHT11',1.40,0.74,-1.65);

    // 8. TILTED 16x2 I2C LCD (3.45, 0.52, -1.15)
    pushBox(2.90,0.04,-1.07, 0.16,0.28,0.38, '#7e8682','lcd');
    pushBox(4.00,0.04,-1.07, 0.16,0.28,0.38, '#7e8682','lcd');
    pushBox(3.45,0.52,-1.15, 2.28,1.06,0.12, '#225937','lcd',null,0.28);
    pushBox(3.45,0.52,-1.05, 1.88,0.68,0.08, '#8ed062','lcd',null,0.28);
    addHit('lcd',3.45,0.52,-1.15,50);
    addLabel('lcd','16×2 I2C LCD',3.45,1.25,-1.15);
    {
      const lp=proj(rot(3.45,0.53,-0.97),cw,ch);
      items.push({depth:lp[2]-0.16,draw:()=>{
        ctx.save();ctx.globalAlpha=(part!=='all'&&part!=='lcd')?0.32:1;
        ctx.fillStyle='#14280a';ctx.font='700 8.8px ui-monospace,monospace';ctx.textAlign='center';
        ctx.fillText(`S:${isNight?'0.00':(Number.isFinite(s.solarW)?s.solarW.toFixed(2):'1.45')}W L:${Number.isFinite(s.loadW)?s.loadW.toFixed(2):'0.32'}W`,lp[0],lp[1]-3);
        ctx.fillText(`BAT:${Math.round(socPct)}% ${isNight?'NIGHT':(s.status||'CHG')}`,lp[0],lp[1]+8);
        ctx.restore();
      }});
    }

    // 9. DC LOAD CERAMIC RESISTOR + GLOWING DOME (3.65, 0.28, 0.55)
    pushBox(3.65,-0.01,0.55, 0.68,0.22,0.44, '#ded9cc','load');
    addHit('load',3.65,0.28,0.55,38);
    addLabel('load','DC Load',3.65,0.74,0.55);
    {
      const gp=proj(rot(3.65,0.28,0.55),cw,ch),alpha=(part!=='all'&&part!=='load')?0.32:1;
      items.push({depth:gp[2]-0.1,draw:()=>{
        ctx.save();ctx.globalAlpha=alpha;
        if(isDis){ctx.shadowColor='#cabdff';ctx.shadowBlur=24}
        const g=ctx.createRadialGradient(gp[0]-3,gp[1]-4,2,gp[0],gp[1],gp[3]*0.28);
        g.addColorStop(0,isDis?'#ffffff':'#ddd6f5');g.addColorStop(0.55,isDis?'#cabdff':'#8e7ec2');g.addColorStop(1,isDis?'#785ce0':'#4b3e78');
        ctx.fillStyle=g;ctx.beginPath();ctx.arc(gp[0],gp[1],gp[3]*0.24,0,Math.PI*2);ctx.fill();ctx.restore();
      }});
    }

    // 10. ROUTED 3D INSULATED WIRES + ENERGY PACKETS (No circular orbit rings!)
    const WIRES=[
      {pts:[[-3.35,0.64,-1.05],[-3.45,0.06,0.35],[-3.45,0.04,1.55]],col:'#b7d94a',type:'solar'},
      {pts:[[-3.00,0.04,1.55],[-1.85,0.04,1.55],[-0.30,0.04,1.55]],col:'#b7d94a',type:'solar'},
      {pts:[[0.18,0.04,1.55],[0.62,0.16,1.55]],col:'#74ba3a',type:'solar'},
      {pts:[[3.05,0.06,1.75],[2.45,0.04,0.65],[1.85,0.04,-0.25]],col:'#9f8ee8',type:'load'},
      {pts:[[2.25,0.04,-0.25],[3.65,0.08,0.55]],col:'#9f8ee8',type:'load'},
      {pts:[[-0.45,0.08,-1.05],[1.40,0.16,-1.65]],col:'#5fa8ee',type:'sig'},
      {pts:[[-0.45,0.08,-1.05],[3.45,0.32,-1.07]],col:'#5fa8ee',type:'sig'}
    ];
    for(const w of WIRES){
      const act=(w.type==='solar'&&isChg)||(w.type==='load'&&isDis);
      const pts2=w.pts.map(pt=>proj(rot(pt[0],pt[1],pt[2]),cw,ch));
      const depth=pts2.reduce((a,p)=>a+p[2],0)/pts2.length-0.05;
      items.push({depth,draw:()=>{
        ctx.save();ctx.beginPath();pts2.forEach((p,i)=>i?ctx.lineTo(p[0],p[1]):ctx.moveTo(p[0],p[1]));
        ctx.strokeStyle=w.col;ctx.lineWidth=act?2.8:1.6;ctx.globalAlpha=act?0.95:0.52;
        if(act){ctx.setLineDash([7,9]);ctx.lineDashOffset=-pulseT*44;ctx.shadowColor=w.col;ctx.shadowBlur=10}
        ctx.stroke();
        if(act&&pts2.length>=2){
          const u=(pulseT*0.75)%1,seg=Math.min(pts2.length-2,Math.floor(u*(pts2.length-1))),f=u*(pts2.length-1)-seg;
          const ox=pts2[seg][0]+(pts2[seg+1][0]-pts2[seg][0])*f,oy=pts2[seg][1]+(pts2[seg+1][1]-pts2[seg][1])*f;
          ctx.fillStyle='#ffffff';ctx.shadowColor=w.col;ctx.shadowBlur=12;ctx.beginPath();ctx.arc(ox,oy,3.5,0,Math.PI*2);ctx.fill();
        }
        ctx.restore();
      }});
    }

    baseItems.sort((a,b)=>b.depth-a.depth);
    for(const it of baseItems)it.draw();
    items.sort((a,b)=>b.depth-a.depth);
    for(const it of items)it.draw();

    // 11. NON-OVERLAPPING PILL LABELS
    const placed=[];
    ctx.save();ctx.font='600 10.5px system-ui';ctx.textAlign='center';ctx.textBaseline='middle';
    for(const lb of labels){
      const tw=ctx.measureText(lb.text).width+14,th=20,x0=lb.x-tw/2,y0=lb.y-th/2;
      if(placed.some(b=>!(x0+tw+4<b.x||x0>b.x+b.w+4||y0+th+4<b.y||y0>b.y+b.h+4)))continue;
      placed.push({x:x0,y:y0,w:tw,h:th});
      ctx.fillStyle=isNight?'rgba(10,16,26,.82)':'rgba(255,255,252,.86)';
      ctx.strokeStyle=part===lb.id?'#74ba3a':(isNight?'rgba(255,255,255,.18)':'rgba(30,45,28,.16)');
      ctx.lineWidth=part===lb.id?1.4:0.8;
      ctx.beginPath();ctx.roundRect(x0,y0,tw,th,10);ctx.fill();ctx.stroke();
      ctx.fillStyle=isNight?'#eef4e8':'#1d241b';
      ctx.fillText(lb.text,lb.x,lb.y+0.5);
    }
    ctx.restore();

    // 12. ANIMATED 3D POINTER ARROW ABOVE SELECTED COMPONENT
    if(part!=='all'&&VIEWS[part]&&VIEWS[part].px!==undefined){
      const v=VIEWS[part],bob=Math.sin(pulseT*5.2)*0.11;
      const tip=proj(rot(v.px,v.py+bob,v.pz),cw,ch),top=proj(rot(v.px,v.py+0.52+bob,v.pz),cw,ch);
      ctx.save();
      ctx.strokeStyle='#a4e646';ctx.fillStyle='#a4e646';ctx.shadowColor='#74ba3a';ctx.shadowBlur=14;
      ctx.lineWidth=3;ctx.lineCap='round';
      ctx.beginPath();ctx.moveTo(top[0],top[1]);ctx.lineTo(tip[0],tip[1]);ctx.stroke();
      ctx.beginPath();ctx.moveTo(tip[0],tip[1]+4);ctx.lineTo(tip[0]-8,tip[1]-10);ctx.lineTo(tip[0]+8,tip[1]-10);ctx.closePath();ctx.fill();
      ctx.restore();
    }

    // 13. RAIN / WINTER SNOW OVERLAY
    if(pal.rain>0){
      ctx.save();ctx.strokeStyle='rgba(195,220,255,.52)';ctx.lineWidth=1.2;
      for(let i=0;i<pal.rain;i++){const d=DROPS[i],x=((d[0]+pulseT*0.18)%1)*cw,y=((d[1]+pulseT*1.15*d[2])%1)*ch;ctx.beginPath();ctx.moveTo(x,y);ctx.lineTo(x-5,y+14);ctx.stroke()}
      ctx.restore();
    }else if(pal.snow>0){
      ctx.save();ctx.fillStyle='rgba(245,252,255,.78)';
      for(let i=0;i<pal.snow;i++){const d=DROPS[i],x=((d[0]+Math.sin(pulseT+i)*0.02)%1)*cw,y=((d[1]+pulseT*0.22*d[2])%1)*ch;ctx.beginPath();ctx.arc(x,y,2.1*d[2],0,Math.PI*2);ctx.fill()}
      ctx.restore();
    }

    hitboxes=newHits;
    const skyTxt=skySel==='auto'?`Auto (${skyKey})`:skyKey;
    if(liveEl)liveEl.textContent=`${skyTxt.toUpperCase()} · ${isNight?'Discharging':(s.status||'Idle')} · PV ${isNight?'0.000':fmt(s.solarW,3,'W')} · Bat ${fmt(s.soc,0,'%')}`;
  };

  const setPart=(k,openSpec=true)=>{
    part=k;const v=VIEWS[k]||VIEWS.all;
    tyaw=v.yaw;tpitch=v.pitch;tzoom=v.zoom;ttx=v.tx;tty=v.ty;ttz=v.tz;
    autoRot=(k==='all'&&!autoTour);
    autoBtn.textContent=autoRot?'Auto Rotate':'Manual';
    showDetail=openSpec&&k!=='all';
    if(showDetail&&SPECS[k]){
      specEl.innerHTML=`<b>${SPECS[k][0]}</b>${SPECS[k][1]}<span class="m3d-role">${SPECS[k][2]}</span>`;
      specEl.classList.add('show');
    }else{
      specEl.classList.remove('show');
    }
    document.querySelectorAll('#m3dParts button').forEach(b=>b.classList.toggle('active',b.dataset.part===k));
  };

  const setTour=on=>{
    autoTour=on;
    if(tourBtn)tourBtn.classList.toggle('on',on);
    if(tourBtn)tourBtn.textContent=on?'Stop Tour':'Auto Tour';
    if(on){tourIdx=0;tourT=0;setPart(TOUR_ORDER[0],true)}
  };

  const loop=now=>{
    raf=0;if(!active)return;
    const dt=last?Math.min(0.05,(now-last)/1000):0;last=now;pulseT+=dt;
    if(skySel==='auto'){skyAutoT+=dt;if(skyAutoT>=6.5){skyAutoT=0;skyAutoIdx=(skyAutoIdx+1)%SKY_CYCLE.length}}
    if(autoTour){
      tourT+=dt;
      if(tourT>=4.4){tourT=0;tourIdx=(tourIdx+1)%TOUR_ORDER.length;setPart(TOUR_ORDER[tourIdx],true)}
    }
    if(autoRot&&!drag)tyaw+=dt*0.24;
    yaw=app(yaw,tyaw,dt,7);pitch=app(pitch,tpitch,dt,7);zoom=app(zoom,tzoom,dt,7);
    tx=app(tx,ttx,dt,7);ty=app(ty,tty,dt,7);tz=app(tz,ttz,dt,7);
    drawFrame();raf=requestAnimationFrame(loop);
  };

  openBtn.onclick=()=>{ov.classList.add('open');active=true;last=0;setTour(false);setPart('all',false);raf=requestAnimationFrame(loop)};
  const close=()=>{ov.classList.remove('open');active=false;setTour(false);if(raf){cancelAnimationFrame(raf);raf=0}};
  closeBtn.onclick=close;
  addEventListener('keydown',e=>{if(e.key==='Escape'&&active)close()});
  autoBtn.onclick=()=>{setTour(false);autoRot=!autoRot;autoBtn.textContent=autoRot?'Auto Rotate':'Manual'};
  resetBtn.onclick=()=>{setTour(false);setPart('all',false)};
  if(tourBtn)tourBtn.onclick=()=>setTour(!autoTour);
  if(topBtn)topBtn.onclick=()=>{
    setTour(false);part='all';const v=VIEWS.top;
    tyaw=v.yaw;tpitch=v.pitch;tzoom=v.zoom;ttx=v.tx;tty=v.ty;ttz=v.tz;
    autoRot=false;autoBtn.textContent='Manual';specEl.classList.remove('show');
    document.querySelectorAll('#m3dParts button').forEach(b=>b.classList.toggle('active',b.dataset.part==='all'));
  };
  document.querySelectorAll('#m3dParts button').forEach(b=>b.onclick=()=>{setTour(false);setPart(b.dataset.part,b.dataset.part!=='all')});
  document.querySelectorAll('#m3dWx button').forEach(b=>b.onclick=()=>{
    skySel=b.dataset.sky;skyAutoT=0;
    document.querySelectorAll('#m3dWx button').forEach(x=>x.classList.toggle('active',x===b));
  });

  // Pointer drag vs direct click on 3D component hitbox
  let downPt=null;
  stage.addEventListener('pointerdown',e=>{
    downPt={x:e.clientX,y:e.clientY};
    drag={id:e.pointerId,x:e.clientX,y:e.clientY};
    autoRot=false;autoBtn.textContent='Manual';
    try{stage.setPointerCapture(e.pointerId)}catch{}
  });
  stage.addEventListener('pointermove',e=>{
    if(!drag||e.pointerId!==drag.id)return;
    tyaw+=(e.clientX-drag.x)*0.008;
    tpitch=Math.max(0.06,Math.min(1.50,tpitch+(e.clientY-drag.y)*0.007));
    drag.x=e.clientX;drag.y=e.clientY;
  });
  const endDrag=e=>{
    if(drag&&downPt&&Math.hypot(e.clientX-downPt.x,e.clientY-downPt.y)<6){
      const rect=cv.getBoundingClientRect(),cx=e.clientX-rect.left,cy=e.clientY-rect.top;
      const hit=hitboxes.filter(h=>Math.hypot(cx-h.x,cy-h.y)<=h.r).sort((a,b)=>a.depth-b.depth)[0];
      setTour(false);
      if(hit)setPart(hit.id,true);
      else setPart('all',false);
    }
    drag=null;downPt=null;
  };
  stage.addEventListener('pointerup',endDrag);stage.addEventListener('pointercancel',()=>{drag=null;downPt=null});
  stage.addEventListener('wheel',e=>{e.preventDefault();tzoom=Math.max(0.65,Math.min(2.8,tzoom-e.deltaY*0.0012))},{passive:false});
})();

// Asteroid Belt Planet background — calm autonomous orbit (no mouse tracking)
(function(){
'use strict';
const cv=document.getElementById('orbitBg');if(!cv)return;
const isMob=/Android|Mobile|iPhone|iPad/i.test(navigator.userAgent)||innerWidth<=740;
const CFG={inner:1.20,outer:2.48,thick:0.13,tilt:23,roll:28,size:isMob?1.0:1.06,cx:0.57,cy:0.46,lightAng:138,lightFront:0.24,rocks:isMob?1350:3400,dust:isMob?3000:9500,stars:isMob?260:680,fov:28,omega:0.22,seed:7,levels:5,grain:1};
const mq=matchMedia('(prefers-reduced-motion:reduce)');let reduced=mq.matches;
const rng=s=>{let a=(Math.floor(s*9973+0x9e3779b9)>>>0);return()=>{a=(a+0x6d2b79f5)>>>0;let t=a;t=Math.imul(t^(t>>>15),t|1);t^=t+Math.imul(t^(t>>>7),t|61);return((t^(t>>>14))>>>0)/4294967296}};
const ss=(a,b,x)=>{const u=Math.max(0,Math.min(1,(x-a)/(b-a)));return u*u*(3-2*u)};
const bDens=r=>{const t=(r-CFG.inner)/(CFG.outer-CFG.inner);if(t<0||t>1)return 0;return ss(0,.12,t)*(1-ss(.72,1,t))*(1-.45*Math.exp(-(((t-.38)/.035)**2)))*(1-.3*Math.exp(-(((t-.63)/.02)**2)))};
const rockSz=u=>{const mn=.009,mx=.125,sl=1.55,k=1-Math.pow(mx/mn,-sl);return mn*Math.pow(1-u*k,-1/sl)};
const themeCols=()=>document.body.classList.contains('light')
  ?{ink:[0.44,0.48,0.42],bg:[0.945,0.949,0.929],exp:0.52}
  :{ink:[0.95,0.94,0.88],bg:[0.024,0.031,0.026],exp:1.42};
const frameCtr=(w,h)=>{const a=w/h,p=Math.max(0,Math.min(1,(a-.75)/.6));let x=.5+(CFG.cx-.5)*p;const hf=(CFG.size*Math.min(w,h)*.5)/w;x=hf<.5?Math.max(hf,Math.min(1-hf,x)):.5;return[x,CFG.cy]};

const mMul=(a,b)=>{const o=new Float32Array(16);for(let c=0;c<4;c++)for(let r=0;r<4;r++)o[c*4+r]=a[r]*b[c*4]+a[4+r]*b[c*4+1]+a[8+r]*b[c*4+2]+a[12+r]*b[c*4+3];return o};
const mPersp=(fov,asp,n,f)=>{const t=1/Math.tan(fov*Math.PI/360),o=new Float32Array(16);o[0]=t/asp;o[5]=t;o[10]=(f+n)/(n-f);o[11]=-1;o[14]=2*f*n/(n-f);return o};
const mLook=(ex,ey,ez)=>{let zx=ex,zy=ey,zz=ez,l=Math.hypot(zx,zy,zz)||1;zx/=l;zy/=l;zz/=l;let xx=zz,xy=0,xz=-zx;l=Math.hypot(xx,xy,xz)||1;xx/=l;xz/=l;const yx=zy*xz-zz*xy,yy=zz*xx-zx*xz,yz=zx*xy-zy*xx;return new Float32Array([xx,yx,zx,0,xy,yy,zy,0,xz,yz,zz,0,-(xx*ex+xy*ey+xz*ez),-(yx*ex+yy*ey+yz*ez),-(zx*ex+zy*ey+zz*ez),1])};
const mRotX=a=>{const c=Math.cos(a),s=Math.sin(a);return new Float32Array([1,0,0,0,0,c,s,0,0,-s,c,0,0,0,0,1])};
const mRotY=a=>{const c=Math.cos(a),s=Math.sin(a);return new Float32Array([c,0,-s,0,0,1,0,0,s,0,c,0,0,0,0,1])};
const mRotZ=a=>{const c=Math.cos(a),s=Math.sin(a);return new Float32Array([c,s,0,0,-s,c,0,0,0,0,1,0,0,0,0,1])};
const mMat3=m=>new Float32Array([m[0],m[1],m[2],m[4],m[5],m[6],m[8],m[9],m[10]]);
const mTrVec=(m,x,y,z)=>[m[0]*x+m[4]*y+m[8]*z,m[1]*x+m[5]*y+m[9]*z,m[2]*x+m[6]*y+m[10]*z];

const draw2dFallback=()=>{
  let c2=cv,ctx=c2.getContext('2d');if(!ctx){c2=cv.cloneNode(false);cv.replaceWith(c2);ctx=c2.getContext('2d')}if(!ctx)return;
  const rd=rng(CFG.seed),pts=[];
  for(let i=0;i<1800;i++){let r=CFG.inner;for(let k=0;k<30;k++){r=CFG.inner+rd()*(CFG.outer-CFG.inner);if(rd()<bDens(r))break}pts.push([r,rd()*Math.PI*2,(rd()-.5)*CFG.thick,rockSz(rd())])}
  const draw2d=t=>{const dpr=Math.min(devicePixelRatio||1,2),w=Math.max(1,innerWidth),h=Math.max(1,innerHeight);c2.width=Math.floor(w*dpr);c2.height=Math.floor(h*dpr);ctx.setTransform(dpr,0,0,dpr,0,0);const tc=themeCols(),toRGB=(c,a)=>`rgba(${Math.round(c[0]*255)},${Math.round(c[1]*255)},${Math.round(c[2]*255)},${a})`;ctx.fillStyle=toRGB(tc.bg,1);ctx.fillRect(0,0,w,h);const [fcx,fcy]=frameCtr(w,h),ox=fcx*w,oy=fcy*h,sc=(CFG.size*Math.min(w,h)*.5)/CFG.outer,tl=Math.sin(CFG.tilt*Math.PI/180),rl=CFG.roll*Math.PI/180,cr=Math.cos(rl),sr=Math.sin(rl);const proj=(x,y,z)=>[ox+(x*cr-z*sr)*sc,oy+(x*sr+z*cr)*sc+y*sc];const paintPts=front=>{for(const [r,ph,y,sz] of pts){const a=ph+t*CFG.omega*Math.pow(r,-1.5),x=Math.cos(a)*r,z=Math.sin(a)*r;if((z>=0)!==front)continue;const p=proj(x,y,z*tl),px=Math.max(1,sz*sc*1.1);ctx.fillStyle=toRGB(tc.ink,front?.78:.42);ctx.fillRect(p[0],p[1],px,px*.8)}};paintPts(false);const g=ctx.createRadialGradient(ox-sc*.32,oy-sc*.38,sc*.1,ox,oy,sc);g.addColorStop(0,toRGB(tc.ink,.92));g.addColorStop(.72,toRGB(tc.ink,.26));g.addColorStop(1,toRGB(tc.bg,1));ctx.fillStyle=g;ctx.beginPath();ctx.arc(ox,oy,sc,0,Math.PI*2);ctx.fill();paintPts(true)};
  window.__orbitPaint=()=>draw2d(tm);let tm=18,ls=performance.now();draw2d(tm);
  if(!reduced){const tick=now=>{if(!document.hidden){tm+=Math.min((now-ls)/1000,.05);draw2d(tm)}ls=now;requestAnimationFrame(tick)};requestAnimationFrame(tick)}
  addEventListener('resize',()=>draw2d(tm));
};

const gl=cv.getContext('webgl',{antialias:false,alpha:false,powerPreference:'high-performance',depth:true})||cv.getContext('experimental-webgl',{antialias:false,alpha:false,depth:true});
if(!gl){draw2dFallback();return}

const mkSh=(type,src)=>{const s=gl.createShader(type);gl.shaderSource(s,src);gl.compileShader(s);return s};
const mkProg=(vs,fs)=>{const p=gl.createProgram(),v=mkSh(gl.VERTEX_SHADER,vs),f=mkSh(gl.FRAGMENT_SHADER,fs);gl.attachShader(p,v);gl.attachShader(p,f);gl.linkProgram(p);if(!gl.getProgramParameter(p,gl.LINK_STATUS)){console.warn('ORBIT shader fallback:',gl.getShaderInfoLog(v)||'',gl.getShaderInfoLog(f)||'');return null}return p};
const mkBuf=(data,target=gl.ARRAY_BUFFER)=>{const b=gl.createBuffer();gl.bindBuffer(target,b);gl.bufferData(target,data,gl.STATIC_DRAW);return b};
const bindAttr=(prog,name,buf,sz)=>{const loc=gl.getAttribLocation(prog,name);if(loc<0)return;gl.bindBuffer(gl.ARRAY_BUFFER,buf);gl.enableVertexAttribArray(loc);gl.vertexAttribPointer(loc,sz,gl.FLOAT,false,0,0)};

const CMN=`precision highp float;
uniform vec3 uLight;uniform float uIn,uOut;
float h13(vec3 p){p=fract(p*.1031);p+=dot(p,p.zyx+31.32);return fract((p.x+p.y)*p.z);}
float n3(vec3 p){vec3 i=floor(p),f=fract(p),u=f*f*(3.-2.*f);
float a=mix(mix(h13(i),h13(i+vec3(1,0,0)),u.x),mix(h13(i+vec3(0,1,0)),h13(i+vec3(1,1,0)),u.x),u.y);
float b=mix(mix(h13(i+vec3(0,0,1)),h13(i+vec3(1,0,1)),u.x),mix(h13(i+vec3(0,1,1)),h13(i+vec3(1,1,1)),u.x),u.y);return mix(a,b,u.z);}
float bDens(float r){float t=(r-uIn)/(uOut-uIn);if(t<0.||t>1.)return 0.;float e=smoothstep(0.,.12,t)*(1.-smoothstep(.72,1.,t));
e*=1.-.45*exp(-pow((t-.38)/.035,2.));e*=1.-.3*exp(-pow((t-.63)/.02,2.));return e;}
float pShad(vec3 p){float b=dot(p,uLight);if(b>0.)return 1.;return smoothstep(.96,1.04,sqrt(max(dot(p,p)-b*b,0.)));}`;

const pBake=mkProg(`attribute vec2 aP;void main(){gl_Position=vec4(aP,0.,1.);}`,CMN+`
uniform vec2 uSz;uniform float uSeed;const float PI=3.14159265;
vec4 h43(vec3 p){vec4 q=fract(vec4(p.xyzx)*vec4(.1031,.1030,.0973,.1099));q+=dot(q,q.wzxy+33.33);return fract((q.xxyz+q.yzzw)*q.zywx);}
float smin(float a,float b,float k){float h=clamp(.5+.5*(b-a)/k,0.,1.);return mix(b,a,h)-k*h*(1.-h);}
float crat(vec3 p,float sc,float d,float sd){vec3 g=p*sc+sd,i=floor(g),f=g-i;float h=0.;
for(int z=-1;z<=1;z++)for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){vec3 o=vec3(float(x),float(y),float(z));vec4 r=h43(i+o+sd*1.37);if(r.w>d)continue;
float rad=.16+.3*fract(r.w*91.7+r.x*3.1);float q=length(f-(o+.15+r.xyz*.7))/rad;if(q>1.9)continue;
float ag=fract(r.x*17.3+r.y*5.1),cav=q*q-1.,rx=min(q-1.75,0.),rim=(.18+.3*ag)*rx*rx;
float s=-smin(-cav,.3+.2*ag,.3);s=smin(s,rim,.32);h+=s*rad*(.35+.65*ag);}return h/sc;}
float fbm(vec3 p){float s=0.,a=.5;for(int i=0;i<5;i++){s+=a*n3(p);p=p*2.03+11.7;a*=.5;}return s;}
void main(){vec2 uv=gl_FragCoord.xy/uSz;float lo=(uv.x-.5)*6.2831853,la=(uv.y-.5)*PI;
vec3 d=vec3(cos(la)*cos(lo),sin(la),cos(la)*sin(lo)),p=d+uSeed*.731;
float m=smoothstep(.47,.6,fbm(p*1.4+3.))*.65,rg=1.-abs(fbm(p*2.2+7.)*2.-1.);
float tr=(fbm(p*4.)-.5)*.08+rg*rg*.04+(fbm(p*16.)-.5)*.014;
float cr=crat(d,2.6,.24,uSeed)*1.35+crat(d,6.,.38,uSeed+7.)+crat(d,13.,.46,uSeed+13.)+crat(d,29.,.5,uSeed+29.)*.9;
float h=tr*(1.-.7*m)+cr*(1.-.45*m)*.52;
float alb=clamp(.90-.36*m+.12*(fbm(p*9.)-.5)+.65*clamp(-cr,0.,.05),.18,1.);
gl_FragColor=vec4(clamp(h*2.5+.5,0.,1.),alb,0.,1.);}`);

const pPlanet=mkProg(`attribute vec3 aPos;uniform mat4 uMVP,uMod;varying vec3 vO,vW;
void main(){vO=aPos;vW=(uMod*vec4(aPos,1.)).xyz;gl_Position=uMVP*vec4(aPos,1.);}`,CMN+`
uniform sampler2D uSurf;uniform vec3 uBN,uCam;uniform mat3 uRot;varying vec3 vO,vW;const float PI=3.14159265;
vec4 sf(vec3 d){return texture2D(uSurf,vec2(atan(d.z,d.x)/6.2831853+.5,asin(clamp(d.y,-1.,1.))/PI+.5));}
float hf(vec3 d){return (sf(d).r-.5)*.4;}
void main(){vec3 d=normalize(vO),a=abs(d.y)<.9?vec3(0.,1.,0.):vec3(1.,0.,0.),t1=normalize(cross(a,d)),t2=cross(d,t1);
float e=.0035;vec4 s0=sf(d);float h0=(s0.r-.5)*.4;
vec3 g=((hf(normalize(d+t1*e))-h0)*t1+(hf(normalize(d+t2*e))-h0)*t2)/e;
vec3 n=normalize(uRot*normalize(d-g*1.2)),ng=normalize(uRot*d),V=normalize(uCam-vW);
float ci=max(dot(n,uLight),0.)*smoothstep(-.06,.16,dot(ng,uLight)),co=max(dot(ng,V),0.);
float lit=mix(ci,ci/(ci+co+.05),.3),sh=1.,den=dot(uLight,uBN);
if(abs(den)>1e-3){float t=-dot(vW,uBN)/den;if(t>0.){vec3 q=vW+uLight*t;sh=1.-.88*bDens(length(q))*(.55+.45*n3(q*9.));}}
gl_FragColor=vec4(vec3(s0.g*(1.7*lit*sh+.025)),1.);}`);

const pRock=mkProg(`attribute vec4 aOrb,aSh;attribute vec2 aSp;
uniform mat4 uMV,uProj,uMod;uniform float uTime,uOm,uPx;varying vec3 vW;varying vec4 vSh;varying float vRot;
void main(){float r=aOrb.x,ang=aOrb.y+uTime*uOm*pow(r,-1.5);
vec3 lp=vec3(cos(ang)*r,aOrb.z,-sin(ang)*r);vec4 w=uMod*vec4(lp,1.),mv=uMV*vec4(lp,1.);
vW=w.xyz;vSh=aSh;vRot=aSp.x*uTime+aOrb.y*7.;
float px=aOrb.w*uPx/max(-mv.z,.1);gl_PointSize=clamp(px*2.6,1.8,44.);
gl_Position=uProj*mv;}`,CMN+`
varying vec3 vW;varying vec4 vSh;varying float vRot;
void main(){vec2 p=gl_PointCoord-.5;p.y=-p.y;float cr=cos(vRot),sr=sin(vRot);
vec2 q=vec2(p.x*cr-p.y*sr,p.x*sr+p.y*cr)*vec2(vSh.x,vSh.y);
float a=atan(q.y,q.x),ph=vSh.z;
float ed=.40+.06*cos(a*2.+ph)+.045*cos(a*3.+ph*1.7)+.03*cos(a*5.-ph*2.3);
float d=length(q);if(d>ed)discard;
float z=sqrt(max(.01,ed*ed-d*d));vec2 nq=q/ed;
float gr=n3(vec3(q*9.,ph))*.28-.14;
vec3 n=normalize(vec3(nq.x+gr,nq.y-gr,z/ed));
float ndl=max(dot(n,normalize(uLight+vec3(0.,0.,.2))),0.)*pShad(vW);
vec3 tp=normalize(-vW);float shn=max(dot(n,tp),0.)*max(dot(-tp,uLight),0.)*.10;
float lum=vSh.w*(1.85*ndl+.05+shn)*smoothstep(ed,ed-.04,d);
gl_FragColor=vec4(vec3(lum),1.);}`);

const pDust=mkProg(CMN+`attribute vec4 aOrb;attribute float aTn;uniform mat4 uMV,uProj,uMod;uniform float uTime,uOm,uPx;varying float vL;
void main(){float r=aOrb.x,ang=aOrb.y+uTime*uOm*pow(r,-1.5);vec3 lp=vec3(cos(ang)*r,aOrb.z,-sin(ang)*r);
vec4 w=uMod*vec4(lp,1.),mv=uMV*vec4(lp,1.);float px=aOrb.w*uPx/max(-mv.z,.1);
vL=aTn*pShad(w.xyz)*min(px*px*1.3,1.);gl_PointSize=max(px,1.1);gl_Position=uProj*mv;}`,
`precision highp float;varying float vL;void main(){float a=smoothstep(.5,.2,length(gl_PointCoord-.5));gl_FragColor=vec4(vec3(vL*a),1.);}`);

const pHaze=mkProg(`attribute vec3 aPos;uniform mat4 uMVP,uMod;varying vec3 vL,vW;
void main(){vL=aPos;vW=(uMod*vec4(aPos,1.)).xyz;gl_Position=uMVP*vec4(aPos,1.);}`,CMN+`
uniform float uTime,uOm,uLay;varying vec3 vL,vW;
void main(){float r=length(vL.xz),ang=atan(-vL.z,vL.x)-uTime*uOm*.3;
vec3 q=vec3(cos(ang)*r,sin(ang)*r,uLay)*2.2;float n=n3(q)*.6+n3(q*2.7+5.)*.4;
float lum=bDens(r)*smoothstep(.20,.82,n)*.28*(.14+.86*pShad(vW));gl_FragColor=vec4(vec3(lum),1.);}`);

const pStar=mkProg(`attribute vec3 aPos;attribute vec2 aSt;uniform mat4 uMVP;uniform float uDpr;varying float vL;
void main(){vL=aSt.y;gl_PointSize=aSt.x*uDpr;gl_Position=uMVP*vec4(aPos,1.);}`,
`precision highp float;varying float vL;void main(){gl_FragColor=vec4(vec3(vL*smoothstep(.5,.1,length(gl_PointCoord-.5))),1.);}`);

const pPost=mkProg(`attribute vec2 aP;void main(){gl_Position=vec4(aP,0.,1.);}`,
`precision highp float;uniform sampler2D uSc;uniform vec2 uRes;uniform float uCell,uLev,uExp,uGr;uniform vec3 uInk,uBg;
float h12(vec2 p){vec3 p3=fract(vec3(p.xyx)*.1031);p3+=dot(p3,p3.yzx+33.33);return fract((p3.x+p3.y)*p3.z);}
float ign(vec2 p){return fract(52.9829189*fract(dot(p,vec2(.06711056,.00583715))));}
float tn(vec2 uv){float x=texture2D(uSc,uv).r;return pow(clamp(1.-exp(-x*uExp*2.8),0.,1.),1.12);}
void main(){vec2 fc=gl_FragCoord.xy,cell=floor(fc/uCell);
float L=tn((cell+.5)*uCell/uRes)+uGr*.016*step(.984,h12(cell+3.1));
float v=clamp(floor(L*(uLev-1.)+mix(ign(cell),h12(cell),.45))/(uLev-1.),0.,1.);
gl_FragColor=vec4(mix(uBg,uInk,v),1.);}`);

if(!pBake||!pPlanet||!pRock||!pDust||!pHaze||!pStar||!pPost){draw2dFallback();return}

gl.disable(gl.DEPTH_TEST);gl.disable(gl.BLEND);
const quadBuf=mkBuf(new Float32Array([-1,-1,3,-1,-1,3]));
const bakeTex=gl.createTexture();gl.bindTexture(gl.TEXTURE_2D,bakeTex);
const BW=768,BH=384;
gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,BW,BH,0,gl.RGBA,gl.UNSIGNED_BYTE,null);
gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR);
gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.REPEAT);
gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
const bakeFB=gl.createFramebuffer();gl.bindFramebuffer(gl.FRAMEBUFFER,bakeFB);
gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,bakeTex,0);
gl.viewport(0,0,BW,BH);gl.useProgram(pBake);
gl.uniform2f(gl.getUniformLocation(pBake,'uSz'),BW,BH);
gl.uniform1f(gl.getUniformLocation(pBake,'uSeed'),(CFG.seed%97)*1.618);
bindAttr(pBake,'aP',quadBuf,2);gl.drawArrays(gl.TRIANGLES,0,3);
gl.bindFramebuffer(gl.FRAMEBUFFER,null);

const spPos=[],spIdx=[],SEG=48,RNG=32;
for(let j=0;j<=RNG;j++){const v=j/RNG,th=v*Math.PI;for(let i=0;i<=SEG;i++){const u=i/SEG,ph=u*Math.PI*2;spPos.push(-Math.cos(ph)*Math.sin(th),Math.cos(th),Math.sin(ph)*Math.sin(th))}}
for(let j=0;j<RNG;j++)for(let i=0;i<SEG;i++){const a=j*(SEG+1)+i,b=a+SEG+1;spIdx.push(a,b,a+1,b,b+1,a+1)}
const sphBuf=mkBuf(new Float32Array(spPos)),sphIdx=mkBuf(new Uint16Array(spIdx),gl.ELEMENT_ARRAY_BUFFER);

const rzPos=[],rzIdx=[],RS=96;
for(let i=0;i<=RS;i++){const a=i/RS*Math.PI*2,ca=Math.cos(a),sa=Math.sin(a),r0=CFG.inner*.95,r1=CFG.outer*1.04;rzPos.push(ca*r0,0,sa*r0,ca*r1,0,sa*r1)}
for(let i=0;i<RS;i++){const a=i*2;rzIdx.push(a,a+1,a+2,a+1,a+3,a+2)}
const hzBuf=mkBuf(new Float32Array(rzPos)),hzIdx=mkBuf(new Uint16Array(rzIdx),gl.ELEMENT_ARRAY_BUFFER);

const rd=rng(CFG.seed),gau=()=>{const u=Math.max(rd(),1e-6);return Math.sqrt(-2*Math.log(u))*Math.cos(2*Math.PI*rd())};
const clumps=Array.from({length:24},()=>{let r=0;for(let k=0;k<35;k++){r=CFG.inner+rd()*(CFG.outer-CFG.inner);if(rd()<bDens(r))break}return[r,rd()*Math.PI*2]});
const rOrb=new Float32Array(CFG.rocks*4),rSh=new Float32Array(CFG.rocks*4),rSp=new Float32Array(CFG.rocks*2);
for(let i=0;i<CFG.rocks;i++){
  let r=0,ph=rd()*Math.PI*2;
  if(rd()<.3){const c=clumps[Math.floor(rd()*clumps.length)];r=c[0]+gau()*.08;ph=c[1]+gau()*.22}
  else for(let k=0;k<35;k++){r=CFG.inner+rd()*(CFG.outer-CFG.inner);if(rd()<bDens(r))break}
  const t=(r-CFG.inner)/(CFG.outer-CFG.inner),s=rockSz(rd());
  rOrb.set([r,ph,gau()*CFG.thick*(.55+.8*t)*(s>.05?.5:1),s],i*4);
  rSh.set([1.15+rd()*.55,1.2+rd()*.55,rd()*6.28,.55+rd()*.45],i*4);
  rSp.set([(rd()<.5?-1:1)*(.2+rd()*1.1)*(s>.05?.4:1),rd()],i*2);
}
const bROrb=mkBuf(rOrb),bRSh=mkBuf(rSh),bRSp=mkBuf(rSp);

const dOrb=new Float32Array(CFG.dust*4),dTn=new Float32Array(CFG.dust);
for(let i=0;i<CFG.dust;i++){let r=0;for(let k=0;k<30;k++){r=CFG.inner*.97+rd()*(CFG.outer*1.06-CFG.inner*.97);if(rd()<Math.max(bDens(r),.04))break}
const t=(r-CFG.inner)/(CFG.outer-CFG.inner);dOrb.set([r,rd()*Math.PI*2,gau()*CFG.thick*(.7+.9*t),.0035+rd()*rd()*.013],i*4);dTn[i]=.42+rd()*.58}
const bDOrb=mkBuf(dOrb),bDTn=mkBuf(dTn);

const sPos=new Float32Array(CFG.stars*3),sSt=new Float32Array(CFG.stars*2);
for(let i=0;i<CFG.stars;i++){const z=rd()*2-1,a=rd()*Math.PI*2,q=Math.sqrt(1-z*z),b=Math.pow(rd(),2.6);
sPos.set([q*Math.cos(a)*150,z*150,q*Math.sin(a)*150],i*3);sSt.set([1+b*1.9,.18+.78*b],i*2)}
const bSPos=mkBuf(sPos),bSSt=mkBuf(sSt);

const scTex=gl.createTexture(),scDepth=gl.createRenderbuffer(),scFB=gl.createFramebuffer();
let fbW=0,fbH=0;
const sizeFB=(w,h)=>{if(w===fbW&&h===fbH)return;fbW=w;fbH=h;
  gl.bindTexture(gl.TEXTURE_2D,scTex);gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,w,h,0,gl.RGBA,gl.UNSIGNED_BYTE,null);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
  gl.bindRenderbuffer(gl.RENDERBUFFER,scDepth);gl.renderbufferStorage(gl.RENDERBUFFER,gl.DEPTH_COMPONENT16,w,h);
  gl.bindFramebuffer(gl.FRAMEBUFFER,scFB);
  gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,scTex,0);
  gl.framebufferRenderbuffer(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.RENDERBUFFER,scDepth);
  gl.bindFramebuffer(gl.FRAMEBUFFER,null);
};

let cssW=1,cssH=1,dpr=1,W=1,H=1,qual=1,time=18,clk=0;
const resize=()=>{cssW=Math.max(1,Math.floor(cv.clientWidth||innerWidth));cssH=Math.max(1,Math.floor(cv.clientHeight||innerHeight));dpr=Math.min(devicePixelRatio||1,isMob?1.25:2);W=Math.max(1,Math.floor(cssW*dpr));H=Math.max(1,Math.floor(cssH*dpr));cv.width=W;cv.height=H};
resize();

const la=CFG.lightAng*Math.PI/180,lx0=Math.cos(la)*.9,ly0=Math.sin(la)*.9,lz0=CFG.lightFront,ll=Math.hypot(lx0,ly0,lz0);
const L=[lx0/ll,ly0/ll,lz0/ll];

const render=()=>{
  if(Math.max(1,Math.floor(cv.clientWidth||innerWidth))!==cssW||Math.max(1,Math.floor(cv.clientHeight||innerHeight))!==cssH)resize();
  const sw=Math.max(1,Math.round(W*Math.min(dpr,1.5)/dpr*qual)),sh=Math.max(1,Math.round(H*Math.min(dpr,1.5)/dpr*qual));
  sizeFB(sw,sh);
  const tan=Math.tan(CFG.fov*Math.PI/360),dist=(CFG.outer*H)/(tan*CFG.size*Math.min(W,H));
  // Fixed serene camera — zero mouse tracking
  const yaw=0.04*Math.sin(clk*.08),pit=0.03*Math.sin(clk*.11+.5);
  const ex=Math.sin(yaw)*Math.cos(pit)*dist,ey=Math.sin(pit)*dist,ez=Math.cos(yaw)*Math.cos(pit)*dist;
  const view=mLook(ex,ey,ez),proj=mPersp(CFG.fov,W/H,.1,400);
  const [fcx,fcy]=frameCtr(W,H);proj[8]=-(fcx-.5)*2;proj[9]=-(.5-fcy)*2;
  const pxScale=sh/(2*tan);

  const beltM=mMul(mRotZ(CFG.roll*Math.PI/180),mMul(mRotX(CFG.tilt*Math.PI/180),new Float32Array([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1])));
  const beltN=mTrVec(beltM,0,1,0),bnl=Math.hypot(beltN[0],beltN[1],beltN[2])||1;
  const planM=mMul(mRotZ(.36),mMul(mRotX(-.24),mRotY(time*.022)));
  const vp=mMul(proj,view),bMV=mMul(view,beltM),bMVP=mMul(vp,beltM),pMVP=mMul(vp,planM);

  gl.bindFramebuffer(gl.FRAMEBUFFER,scFB);gl.viewport(0,0,sw,sh);
  gl.clearColor(0,0,0,1);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);

  gl.disable(gl.DEPTH_TEST);gl.depthMask(false);gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE);
  gl.useProgram(pStar);gl.uniformMatrix4fv(gl.getUniformLocation(pStar,'uMVP'),false,vp);
  gl.uniform1f(gl.getUniformLocation(pStar,'uDpr'),dpr*sw/W);
  bindAttr(pStar,'aPos',bSPos,3);bindAttr(pStar,'aSt',bSSt,2);gl.drawArrays(gl.POINTS,0,CFG.stars);

  gl.disable(gl.BLEND);gl.enable(gl.DEPTH_TEST);gl.depthMask(true);
  gl.useProgram(pPlanet);
  gl.uniformMatrix4fv(gl.getUniformLocation(pPlanet,'uMVP'),false,pMVP);
  gl.uniformMatrix4fv(gl.getUniformLocation(pPlanet,'uMod'),false,planM);
  gl.uniformMatrix3fv(gl.getUniformLocation(pPlanet,'uRot'),false,mMat3(planM));
  gl.uniform3fv(gl.getUniformLocation(pPlanet,'uLight'),L);
  gl.uniform3f(gl.getUniformLocation(pPlanet,'uBN'),beltN[0]/bnl,beltN[1]/bnl,beltN[2]/bnl);
  gl.uniform3f(gl.getUniformLocation(pPlanet,'uCam'),ex,ey,ez);
  gl.uniform1f(gl.getUniformLocation(pPlanet,'uIn'),CFG.inner);
  gl.uniform1f(gl.getUniformLocation(pPlanet,'uOut'),CFG.outer);
  gl.activeTexture(gl.TEXTURE0);gl.bindTexture(gl.TEXTURE_2D,bakeTex);
  gl.uniform1i(gl.getUniformLocation(pPlanet,'uSurf'),0);
  bindAttr(pPlanet,'aPos',sphBuf,3);gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,sphIdx);
  gl.drawElements(gl.TRIANGLES,spIdx.length,gl.UNSIGNED_SHORT,0);

  gl.useProgram(pRock);
  gl.uniformMatrix4fv(gl.getUniformLocation(pRock,'uMV'),false,bMV);
  gl.uniformMatrix4fv(gl.getUniformLocation(pRock,'uProj'),false,proj);
  gl.uniformMatrix4fv(gl.getUniformLocation(pRock,'uMod'),false,beltM);
  gl.uniform3fv(gl.getUniformLocation(pRock,'uLight'),L);
  gl.uniform1f(gl.getUniformLocation(pRock,'uIn'),CFG.inner);
  gl.uniform1f(gl.getUniformLocation(pRock,'uOut'),CFG.outer);
  gl.uniform1f(gl.getUniformLocation(pRock,'uTime'),time);
  gl.uniform1f(gl.getUniformLocation(pRock,'uOm'),CFG.omega);
  gl.uniform1f(gl.getUniformLocation(pRock,'uPx'),pxScale);
  bindAttr(pRock,'aOrb',bROrb,4);bindAttr(pRock,'aSh',bRSh,4);bindAttr(pRock,'aSp',bRSp,2);
  gl.drawArrays(gl.POINTS,0,CFG.rocks);

  gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE);gl.depthMask(false);
  gl.useProgram(pHaze);
  gl.uniformMatrix4fv(gl.getUniformLocation(pHaze,'uMVP'),false,bMVP);
  gl.uniformMatrix4fv(gl.getUniformLocation(pHaze,'uMod'),false,beltM);
  gl.uniform3fv(gl.getUniformLocation(pHaze,'uLight'),L);
  gl.uniform1f(gl.getUniformLocation(pHaze,'uIn'),CFG.inner);
  gl.uniform1f(gl.getUniformLocation(pHaze,'uOut'),CFG.outer);
  gl.uniform1f(gl.getUniformLocation(pHaze,'uTime'),time);
  gl.uniform1f(gl.getUniformLocation(pHaze,'uOm'),CFG.omega);
  bindAttr(pHaze,'aPos',hzBuf,3);gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,hzIdx);
  gl.uniform1f(gl.getUniformLocation(pHaze,'uLay'),0.);gl.drawElements(gl.TRIANGLES,rzIdx.length,gl.UNSIGNED_SHORT,0);
  gl.uniform1f(gl.getUniformLocation(pHaze,'uLay'),3.7);gl.drawElements(gl.TRIANGLES,rzIdx.length,gl.UNSIGNED_SHORT,0);

  gl.useProgram(pDust);
  gl.uniformMatrix4fv(gl.getUniformLocation(pDust,'uMV'),false,bMV);
  gl.uniformMatrix4fv(gl.getUniformLocation(pDust,'uProj'),false,proj);
  gl.uniformMatrix4fv(gl.getUniformLocation(pDust,'uMod'),false,beltM);
  gl.uniform3fv(gl.getUniformLocation(pDust,'uLight'),L);
  gl.uniform1f(gl.getUniformLocation(pDust,'uIn'),CFG.inner);
  gl.uniform1f(gl.getUniformLocation(pDust,'uOut'),CFG.outer);
  gl.uniform1f(gl.getUniformLocation(pDust,'uTime'),time);
  gl.uniform1f(gl.getUniformLocation(pDust,'uOm'),CFG.omega);
  gl.uniform1f(gl.getUniformLocation(pDust,'uPx'),pxScale);
  bindAttr(pDust,'aOrb',bDOrb,4);bindAttr(pDust,'aTn',bDTn,1);
  gl.drawArrays(gl.POINTS,0,CFG.dust);

  gl.bindFramebuffer(gl.FRAMEBUFFER,null);gl.viewport(0,0,W,H);
  gl.disable(gl.BLEND);gl.disable(gl.DEPTH_TEST);
  const tc=themeCols();gl.useProgram(pPost);
  gl.activeTexture(gl.TEXTURE0);gl.bindTexture(gl.TEXTURE_2D,scTex);
  gl.uniform1i(gl.getUniformLocation(pPost,'uSc'),0);
  gl.uniform2f(gl.getUniformLocation(pPost,'uRes'),W,H);
  gl.uniform1f(gl.getUniformLocation(pPost,'uCell'),Math.max(1,Math.round(dpr)));
  gl.uniform1f(gl.getUniformLocation(pPost,'uLev'),CFG.levels);
  gl.uniform1f(gl.getUniformLocation(pPost,'uExp'),tc.exp);
  gl.uniform1f(gl.getUniformLocation(pPost,'uGr'),CFG.grain);
  gl.uniform3fv(gl.getUniformLocation(pPost,'uInk'),tc.ink);
  gl.uniform3fv(gl.getUniformLocation(pPost,'uBg'),tc.bg);
  bindAttr(pPost,'aP',quadBuf,2);gl.drawArrays(gl.TRIANGLES,0,3);
};

window.__orbitPaint=render;
addEventListener('resize',()=>{resize();if(reduced)render()});

let raf=0,last=performance.now(),slow=0,smp=0;
const frame=now=>{
  raf=0;if(document.hidden||reduced)return;
  const raw=now-last,dt=Math.min(raw/1000,.05);last=now;clk+=dt;time+=dt;
  if(smp<240&&raw<250){smp++;if(raw>28)slow++;if(smp%60===0){if(slow>28&&qual>.55)qual*=.8;slow=0}}
  render();raf=requestAnimationFrame(frame);
};
cv.addEventListener('webglcontextlost',e=>{e.preventDefault();cancelAnimationFrame(raf);raf=0});
cv.addEventListener('webglcontextrestored',()=>location.reload());
const wake=()=>{if(!document.hidden&&!reduced&&!raf){last=performance.now();raf=requestAnimationFrame(frame)}};
document.addEventListener('visibilitychange',()=>{if(document.hidden){cancelAnimationFrame(raf);raf=0}else wake()});
mq.addEventListener('change',e=>{reduced=e.matches;if(reduced){cancelAnimationFrame(raf);raf=0;render()}else wake()});
render();if(!reduced)raf=requestAnimationFrame(frame);
})();

// Burn Confirm WebGL1 opening fire reveal — 60-120fps tuned
(function(){
'use strict';
const root=document.getElementById('bcRoot'),before=document.getElementById('bcBefore'),cv=document.getElementById('bcCv'),btn=document.getElementById('bcBtn'),fill=document.getElementById('bcFill'),replayBtn=document.getElementById('replayIntro');
if(!root||!before||!cv||!btn||!fill)return;
const mq=matchMedia('(prefers-reduced-motion:reduce)');let reduced=mq.matches;
const C0=[.43,.06,.08],C1=[.93,.25,.21],C2=[1,.6,.18],C3=[1,.98,.95],GLW=[.35,.24,.95];
const HOLD_MS=780,AUTO_CHARGE_MS=340,BURN_MS=2100;
const cl=(v,a,b)=>Math.min(b,Math.max(a,v));
const sst=(a,b,v)=>{const t=cl((v-a)/(b-a),0,1);return t*t*(3-2*t)};
const rgba=(c,a)=>`rgba(${Math.round(c[0]*255)},${Math.round(c[1]*255)},${Math.round(c[2]*255)},${a})`;
const paperRGB=()=>document.body.classList.contains('light')?[.957,.961,.937]:[.035,.043,.031];

const VERT='attribute vec2 p;void main(){gl_Position=vec4(p,0.,1.);}';
const FRAG=`precision highp float;
uniform vec2 u_res,u_org;uniform float u_s,u_t,u_r,u_heat,u_fl,u_smoke,u_seed;
uniform vec3 u_c0,u_c1,u_c2,u_c3,u_glow,u_paper;
float hash(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float noise(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
return mix(mix(hash(i),hash(i+vec2(1.,0.)),f.x),mix(hash(i+vec2(0.,1.)),hash(i+vec2(1.,1.)),f.x),f.y);}
float fbm(vec2 p){float a=.5,s=0.;for(int i=0;i<4;i++){s+=a*noise(p);p=p*2.03+vec2(17.1,9.2);a*=.5;}return s/.9375;}
float speck(vec2 q,float sc,float sp,float sd,float dens,out float r2){
  vec2 g=q*sc+vec2(sin(u_t*.6+sd)*.2,u_t*sp)+sd*13.7;
  vec2 c=floor(g),f=fract(g)-.5;
  float r=hash(c+sd);r2=hash(c*1.7+sd+5.3);
  vec2 o=(vec2(hash(c+1.3),hash(c+7.9))-.5)*.6;
  float sz=mix(.045,.21,r2*r2),an=r*6.2832+u_t*(r2-.5)*2.;
  vec2 v=mat2(cos(an),-sin(an),sin(an),cos(an))*(f-o);
  float chip=length(v*vec2(1.,1.+.7*r))+.16*sz*sin(atan(v.y,v.x)*(2.+floor(r2*3.))+r*21.);
  return (1.-smoothstep(sz*.35,sz,chip))*step(r,dens);
}
void main(){
  vec2 px=vec2(gl_FragCoord.x,u_res.y-gl_FragCoord.y);
  vec2 q=(px-u_org)/u_s,qs=q*vec2(.86,1.);
  float d=length(qs);vec2 dir=qs/max(d,1e-4);float pxs=1./u_s;
  float lob=fbm(dir*1.7+u_seed+vec2(u_r*.9,-u_r*.5));
  float det=fbm(q*7.+u_seed*1.7+vec2(0.,u_t*.03));
  float fine=noise(q*46.+3.1+u_t*.4);
  float grow=smoothstep(0.,.1,u_r);
  float edge=u_r*(1.+.34*(lob-.47))+grow*(.085*(det-.47)+.014*(fine-.5));
  float e=d-edge;float down=smoothstep(-.3,.65,dir.y);
  vec3 hot=u_c3,pink=mix(u_c1,vec3(1.,.72,.84),.45);
  vec3 col=vec3(0.);float a=0.;
  if(e<0.){
    float t=-e;
    float wob=fbm(q*5.+vec2(u_seed,u_t*.35));
    float wh=(.008+.03*wob)*(.55+1.1*down)*grow;
    float f=t<wh?1.:exp(-(t-wh)/(.016+.022*lob));
    vec3 rim=mix(u_glow*.5,u_glow,smoothstep(.2,.62,f));
    rim=mix(rim,pink,smoothstep(.6,.84,f));
    rim=mix(rim,mix(hot,vec3(1.),.6),smoothstep(.84,.98,f));
    float ra=smoothstep(.04,.55,f)*grow;
    float cn=fbm(vec2(q.x*6.2+u_seed,u_t*.45));
    float hF=(.04+.44*u_r)*(.05+2.3*cn*cn);
    float lick=fbm(vec2(q.x*7.5+u_seed,q.y*4.+u_t*1.25));
    float lick2=fbm(vec2(q.x*15.,q.y*7.+u_t*2.1));
    float fl=clamp((1.-t/max(hF,1e-3))*.95+(lick-.5)*1.3+(lick2-.5)*.25,0.,1.)*down*u_fl;
    vec3 flame=mix(u_c0,u_c1,smoothstep(.05,.3,fl));
    flame=mix(flame,pink,smoothstep(.2,.44,fl));
    flame=mix(flame,mix(hot,vec3(1.),.6),smoothstep(.38,.58,fl));
    float fa=smoothstep(.02,.28,fl);
    col=mix(rim*ra,flame,fa);a=clamp(max(ra,fa),0.,1.);
    float up=1.-down;float dens=u_fl*exp(-t/.075)*(.12+1.2*up*up);float r2,m;
    m=speck(q,32.,.24,1.,dens*1.2,r2);vec3 em=mix(u_c2,hot,r2);float ea=m*(.55+.45*sin(u_t*3.+r2*40.));col=col*(1.-ea)+em*ea;a=a+ea*(1.-a);
    m=speck(q,56.,.36,2.,dens*.9,r2);em=mix(u_c2,hot,r2*.8);ea=m*.85;col=col*(1.-ea)+em*ea;a=a+ea*(1.-a);
  }else{
    float sm=fbm(q*2.2+vec2(fbm(q*3.+u_t*.08)*1.6,-u_t*.12)+u_seed);
    float sa=u_smoke*smoothstep(.3,.75,sm)*.45*exp(-length(vec2(q.x*2.,(q.y-.16)*1.05))*1.9);
    col=vec3(.52,.52,.54)*sa;a=sa;
    float ang=atan(q.x,q.y);
    float pl=fbm(vec2(q.x*3.2+u_seed,q.y*2.2+u_t*.55));
    float pla=grow*u_fl*smoothstep(.4,.75,pl)*exp(-e/.11)*(1.-down)*.36;
    vec3 plc=mix(pink,u_glow,.3+.4*noise(q*4.+u_t*.2));
    col=col*(1.-pla)+plc*pla;a=a+pla*(1.-a);
    float sc=clamp(grow*.12*smoothstep(0.,.006,e)*exp(-e/(.05+.04*lob))*(.5+.7*det),0.,.92);
    vec3 scc=mix(u_c0*.25+vec3(.1,.055,.015),mix(u_c2,vec3(.8,.6,.38),.4),smoothstep(0.,.1,e)*(.5+.7*det));
    col=col*(1.-sc)+scc*sc;a=a+sc*(1.-a);
    float bw=.016+.012*det,bl=exp(-e/bw)*grow;
    float dp=length(vec2(qs.x+.02*sin(q.y*26.-u_t*7.)*u_heat,qs.y*(qs.y<0.?.4:1.2)));
    float pw=.012+.1*u_heat*(.75+.5*fbm(vec2(q.x*6.,q.y*5.+u_t*1.6)));
    float pre=u_heat*(1.-grow)*(1.-smoothstep(pw*.45,pw,dp));
    float tint=u_heat*(1.-grow)*(1.-smoothstep(pw*.8,pw*1.35,dp))*.34;
    vec3 tc=mix(u_glow,pink,.6+.4*sin(ang*3.+u_t));
    col=col*(1.-tint)+mix(u_paper,tc,.55)*tint;a=a+tint*(1.-a);
    float w=clamp(max(bl,pre),0.,1.);
    col=col*(1.-w)+mix(u_paper,hot,.5)*w;a=a+w*(1.-a);
    float halo=exp(-e/.011)*.48*grow;
    col=col*(1.-halo)+mix(u_glow,pink,.35*det)*halo;a=a+halo*(1.-a);
    float line=(1.-smoothstep(0.,1.8*pxs,abs(e-1.2*pxs)))*grow*.92;
    vec3 lc=mix(u_glow*.7,u_c0*.6,step(.5,noise(q*26.+u_seed)));
    col=col*(1.-line)+lc*line;a=a+line*(1.-a);
    float up=1.-down,dens=clamp(grow*u_fl*exp(-e/(.03+.06*u_r))*up*up*2.2,0.,.85);float r2,m;
    m=speck(q,24.,.3,4.,dens,r2);vec3 ac=mix(vec3(.16,.11,.06),mix(u_c2,vec3(.78,.66,.36),.7),r2*r2);col=col*(1.-m)+ac*m;a=a+m*(1.-a);
    m=speck(q,40.,.42,5.,dens*.9,r2);ac=mix(vec3(.12,.09,.07),mix(u_c2,vec3(.7,.6,.34),.7),r2*r2);col=col*(1.-m)+ac*m;a=a+m*(1.-a);
  }
  gl_FragColor=vec4(col,a);
}`;

let gl=null,ctx2d=null,uni={},glLost=false,dpr=1;
const initGL=()=>{
  if(reduced)return;
  try{gl=cv.getContext('webgl',{alpha:true,premultipliedAlpha:true,antialias:false,powerPreference:'high-performance'})}catch{gl=null}
  if(gl){
    const mk=(tp,src)=>{const s=gl.createShader(tp);gl.shaderSource(s,src);gl.compileShader(s);return s};
    const pr=gl.createProgram(),vs=mk(gl.VERTEX_SHADER,VERT),fs=mk(gl.FRAGMENT_SHADER,FRAG);
    gl.attachShader(pr,vs);gl.attachShader(pr,fs);gl.linkProgram(pr);
    if(!gl.getProgramParameter(pr,gl.LINK_STATUS)){console.warn('BurnConfirm fallback:',gl.getShaderInfoLog(fs)||'');gl=null}
    else{
      gl.useProgram(pr);
      const b=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,b);
      gl.bufferData(gl.ARRAY_BUFFER,new Float32Array([-1,-1,1,-1,-1,1,1,1]),gl.STATIC_DRAW);
      const loc=gl.getAttribLocation(pr,'p');gl.enableVertexAttribArray(loc);gl.vertexAttribPointer(loc,2,gl.FLOAT,false,0,0);
      for(const n of ['u_res','u_org','u_s','u_t','u_r','u_heat','u_fl','u_smoke','u_seed','u_c0','u_c1','u_c2','u_c3','u_glow','u_paper'])uni[n]=gl.getUniformLocation(pr,n);
      gl.disable(gl.DEPTH_TEST);gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE_MINUS_SRC_ALPHA);
    }
  }
  if(!gl){
    let c2=cv;try{ctx2d=c2.getContext('2d')}catch{ctx2d=null}
    if(!ctx2d){try{c2=cv.cloneNode(false);cv.replaceWith(c2);ctx2d=c2.getContext('2d')}catch{ctx2d=null}}
  }
};
initGL();
const painted=()=>!!(gl||ctx2d)&&!reduced;

let phase='idle',c=0,p=0,hold=false,autoCharge=false,downAt=0,ox=0,oy=0,w=0,h=0,t0=0,last=0,raf=0,seed=3.7;
const measure=()=>{
  const r=root.getBoundingClientRect();w=Math.max(1,r.width);h=Math.max(1,r.height);
  const br=btn.getBoundingClientRect();
  if(br.width){ox=br.left-r.left+br.width/2;oy=br.top-r.top+br.height/2}else{ox=w/2;oy=h*.54}
  if(painted()){
    const cap=Math.sqrt(((/Android|Mobile|iPhone|iPad/i.test(navigator.userAgent)||innerWidth<=740)?0.85e6:1.6e6)/Math.max(1,w*h));
    dpr=cl(Math.min(devicePixelRatio||1,1.5),0.65,cap);
    const targetCv=root.querySelector('canvas');
    if(targetCv){const cw=Math.max(1,Math.round(w*dpr)),ch=Math.max(1,Math.round(h*dpr));if(targetCv.width!==cw||targetCv.height!==ch){targetCv.width=cw;targetCv.height=ch}}
  }
};
const radius=S=>{
  let m=0;for(const [cx,cy] of [[0,0],[w,0],[0,h],[w,h]])m=Math.max(m,Math.hypot(((cx-ox)/S)*.86,(cy-oy)/S));
  const rmax=m*1.12+.05;
  return phase==='burning'?rmax*(.11*(1-Math.pow(1-Math.min(1,p/.12),2))+.6*p+.29*Math.pow(p,8)):phase==='burned'?rmax:0;
};
const paintDOM=now=>{
  const ch=phase==='idle'?c:1,cut=(1-ch)*100;
  fill.style.clipPath=`inset(0 ${cut.toFixed(2)}% 0 0)`;
  fill.style.opacity=ch>.001?'1':'0';
  fill.style.background=`linear-gradient(90deg,${rgba(C0,1)} 0%,${rgba(C1,1)} ${(ch*52).toFixed(1)}%,${rgba(C2,1)} ${(ch*93).toFixed(1)}%,rgba(255,214,89,1) ${(ch*99.5).toFixed(1)}%)`;
  const hot=phase==='idle'?sst(.25,1,c):0;
  btn.style.boxShadow=hot>.01?`0 0 ${(6+18*hot).toFixed(1)}px ${rgba(C2,.58*hot)},0 0 ${(14+34*hot).toFixed(1)}px ${rgba(GLW,.38*hot)}`:'';
  const j=(reduced?0:c*c*1.0*(hold||autoCharge?1:0)),jx=Math.sin(now*.09)*j,jy=Math.cos(now*.13)*j;
  btn.style.transform=`translate3d(${jx.toFixed(2)}px,${jy.toFixed(2)}px,0) scale(${(1-.035*(hold||autoCharge?1:0)).toFixed(3)})`;
  if(!painted()){
    if(phase==='burned')root.classList.add('bc-done');
    else if(phase==='burning')before.style.opacity=String(1-p);
    else{before.style.opacity='1';before.style.webkitMaskImage=before.style.maskImage='none'}
    return;
  }
  if(phase==='idle'){before.style.visibility='visible';before.style.opacity='1';before.style.webkitMaskImage=before.style.maskImage='none'}
  else if(phase==='burning'){
    const S=Math.max(1,Math.min(w,h)),R=radius(S)*S;
    const rx=(R/.86*.92).toFixed(1),ry=(R*.92).toFixed(1);
    const mask=`radial-gradient(ellipse ${rx}px ${ry}px at ${ox.toFixed(1)}px ${oy.toFixed(1)}px,transparent 74%,#000 94%)`;
    before.style.visibility='visible';before.style.webkitMaskImage=before.style.maskImage=mask;
  }else{if(gl){gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT)}else if(ctx2d){ctx2d.clearRect(0,0,w,h)}root.classList.add('bc-done');before.style.webkitMaskImage=before.style.maskImage='none'}
};
const drawGL=now=>{
  if(!painted()||glLost)return;
  const S=Math.max(1,Math.min(w,h)),R=radius(S);
  const heat=phase==='idle'?sst(.55,1,c):1;
  const fl=phase==='burning'?1-sst(.86,1,p):0;
  const smoke=phase==='burning'?sst(0,.15,p)*.65:0;
  const quiet=phase==='idle'&&heat<=0;
  if(gl){
    gl.viewport(0,0,cv.width,cv.height);
    gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT);
    if(quiet){t0=now;return}
    const v3=(n,a)=>gl.uniform3f(uni[n],a[0],a[1],a[2]);
    gl.uniform2f(uni.u_res,cv.width,cv.height);
    gl.uniform2f(uni.u_org,ox*dpr,oy*dpr);
    gl.uniform1f(uni.u_s,S*dpr);
    gl.uniform1f(uni.u_t,((now-t0)%600000)/1000+4);
    gl.uniform1f(uni.u_r,R);
    gl.uniform1f(uni.u_heat,heat);
    gl.uniform1f(uni.u_fl,fl);
    gl.uniform1f(uni.u_smoke,smoke);
    gl.uniform1f(uni.u_seed,seed);
    v3('u_c0',C0);v3('u_c1',C1);v3('u_c2',C2);v3('u_c3',C3);v3('u_glow',GLW);v3('u_paper',paperRGB());
    gl.drawArrays(gl.TRIANGLE_STRIP,0,4);
  }else if(ctx2d){
    const g=ctx2d;g.setTransform(dpr,0,0,dpr,0,0);g.clearRect(0,0,w,h);
    if(quiet)return;
    const Rp=R*S;
    if(Rp<2){const hr=12+55*heat,gr=g.createRadialGradient(ox,oy,0,ox,oy,hr);gr.addColorStop(0,rgba(C3,heat));gr.addColorStop(.6,rgba(C2,.35*heat));gr.addColorStop(1,rgba(C2,0));g.fillStyle=gr;g.fillRect(ox-hr,oy-hr,hr*2,hr*2);return}
    g.beginPath();for(let i=0;i<=120;i++){const a=i/120*Math.PI*2,wb=1+.09*Math.sin(a*3+seed)+.045*Math.sin(a*5+now*.0006),rr=Rp*wb,x=ox+Math.cos(a)*rr/.86,y=oy+Math.sin(a)*rr;if(i)g.lineTo(x,y);else g.moveTo(x,y)}g.closePath();
    g.lineWidth=6;g.strokeStyle=rgba(C2,.9);g.shadowColor=rgba(C1,1);g.shadowBlur=22;g.stroke();g.shadowBlur=0;
  }
};
const kick=()=>{if(!raf&&phase!=='burned')raf=requestAnimationFrame(frame)};
const frame=now=>{
  raf=0;if(phase==='burned')return;
  const dt=last?cl(now-last,0,50):0;last=now;
  if(phase==='idle'){
    if(hold||autoCharge){const dur=autoCharge?AUTO_CHARGE_MS:HOLD_MS;c+=dt/dur;if(c>=1){c=1;p=0;hold=false;autoCharge=false;phase='burning';measure();if(window.__orbitReveal)window.__orbitReveal();if(window.__orbitReveal)window.__orbitReveal()}}
    else c=Math.max(0,c-dt/360);
  }else if(phase==='burning'){
    const bm=painted()?BURN_MS:260;p+=dt/bm;if(p>=1){p=1;phase='burned';if(window.__orbitReveal)window.__orbitReveal()}
  }
  paintDOM(now);drawGL(now);
  if(phase!=='burned'&&(hold||autoCharge||c>0||phase==='burning'))raf=requestAnimationFrame(frame);else last=0;
};
const press=e=>{if(e.type==='pointerdown'&&e.button>0)return;if(phase!=='idle')return;downAt=performance.now();hold=true;autoCharge=false;measure();kick()};
const release=()=>{if(phase!=='idle'||!hold)return;const held=performance.now()-downAt;hold=false;if(held<240)autoCharge=true;kick()};
btn.addEventListener('pointerdown',e=>{try{btn.setPointerCapture(e.pointerId)}catch{}press(e)});
btn.addEventListener('pointerup',release);btn.addEventListener('pointercancel',release);btn.addEventListener('lostpointercapture',release);
btn.addEventListener('contextmenu',e=>e.preventDefault());
btn.addEventListener('keydown',e=>{if((e.key===' '||e.key==='Enter')&&!e.repeat){e.preventDefault();press(e)}});
btn.addEventListener('keyup',e=>{if(e.key===' '||e.key==='Enter')release()});
btn.addEventListener('blur',()=>{if(hold){hold=false;kick()}});
const replay=()=>{phase='idle';c=0;p=0;hold=false;autoCharge=false;last=0;seed=Math.random()*20+1;root.classList.remove('bc-done');before.style.visibility='visible';before.style.opacity='1';before.style.webkitMaskImage=before.style.maskImage='none';measure();paintDOM(performance.now());drawGL(performance.now())};
if(replayBtn)replayBtn.onclick=replay;
window.__burnReplay=replay;
addEventListener('resize',()=>{if(phase!=='burned'){measure();paintDOM(performance.now());drawGL(performance.now())}});
cv.addEventListener('webglcontextlost',e=>{e.preventDefault();glLost=true});
cv.addEventListener('webglcontextrestored',()=>{glLost=false;if(phase!=='burned')kick()});
mq.addEventListener('change',e=>{reduced=e.matches});
measure();paintDOM(0);drawGL(0);
})();
</script>
</body>
</html>
)SOLARHTML";

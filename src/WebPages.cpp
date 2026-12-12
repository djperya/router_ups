#include "WebPages.h"

const char MAIN_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#0b1220">
<title>UPS Control Center</title>
<style>
:root{color-scheme:dark;--bg:#0b1220;--panel:#121d2e;--panel2:#17243a;--line:#26364d;--text:#e7edf6;--muted:#8fa1b8;--cyan:#53d7e8;--green:#53d6a1;--amber:#f1bb65;--red:#ff737d;--blue:#80a9ff}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 50% -15%,#1b3451 0,transparent 52%),var(--bg);color:var(--text);font:15px/1.45 system-ui,-apple-system,"Segoe UI",sans-serif;min-height:100vh}button,input{font:inherit}button{cursor:pointer}.shell{max-width:1180px;margin:auto;padding:28px 24px 42px}.top{display:flex;align-items:center;justify-content:space-between;gap:20px;margin-bottom:24px}.brand{display:flex;align-items:center;gap:14px}.mark{width:44px;height:44px;border-radius:13px;background:#163549;color:var(--cyan);display:grid;place-items:center;border:1px solid #275366}.brand h1{font-size:20px;line-height:1.1;margin:0;letter-spacing:.01em}.brand p{margin:5px 0 0;color:var(--muted);font-size:13px}.connection{display:flex;gap:10px;align-items:center;flex-wrap:wrap;justify-content:flex-end}.pill{display:inline-flex;align-items:center;gap:7px;border:1px solid var(--line);background:#111b2b;padding:7px 10px;border-radius:99px;color:#b9c8d9;font-size:12px;white-space:nowrap}.dot{width:8px;height:8px;border-radius:50%;background:#738399}.dot.online{background:var(--green);box-shadow:0 0 10px #53d6a155}.dot.offline{background:var(--red)}.wifi-quality{display:inline-block;width:30px;height:4px;background:#26364d;border-radius:4px;overflow:hidden;vertical-align:middle}.wifi-quality i{display:block;height:100%;width:0;background:var(--green)}.layout{display:grid;grid-template-columns:repeat(12,minmax(0,1fr));gap:16px}.card{background:linear-gradient(145deg,#152238,#111b2b 70%);border:1px solid var(--line);border-radius:16px;padding:20px;box-shadow:0 12px 35px #03091430;min-width:0}.hero{grid-column:span 12;display:flex;justify-content:space-between;align-items:center;gap:22px;padding:24px 26px}.eyebrow,.label{color:var(--muted);text-transform:uppercase;letter-spacing:.095em;font-size:11px;font-weight:700}.hero h2{font-size:24px;margin:6px 0 3px}.hero p{margin:0;color:var(--muted);font-size:13px}.state{display:flex;align-items:center;gap:10px;padding:12px 15px;border-radius:12px;background:#1b2a3d;color:#dce8f4;font-size:13px;font-weight:700;letter-spacing:.04em}.state .dot{background:var(--amber)}.voltage{grid-column:span 4;min-height:174px}.cardhead{display:flex;justify-content:space-between;align-items:center;gap:8px}.cardhead h3{font-size:14px;margin:0;font-weight:650}.icon{width:34px;height:34px;border-radius:10px;display:grid;place-items:center;background:#203147;color:var(--cyan)}.reading{font-size:36px;font-weight:650;letter-spacing:-.04em;margin:22px 0 2px;font-variant-numeric:tabular-nums}.unit{font-size:14px;color:var(--muted);letter-spacing:0;margin-left:3px}.sub{color:var(--muted);font-size:12px}.status{display:inline-flex;align-items:center;gap:6px;font-size:11px;color:var(--amber);margin-top:10px}.status.ok{color:var(--green)}.status.error{color:var(--red)}.status .dot{width:6px;height:6px;background:currentColor}.wide{grid-column:span 7}.side{grid-column:span 5}.section-title{font-size:14px;margin:0 0 16px}.energy-card{grid-column:span 12;padding:22px}.energy-head{display:flex;align-items:center;justify-content:space-between;gap:12px}.energy-head .section-title{margin:4px 0 14px}.energy-frame{width:100%;overflow:hidden;border:1px solid #22344a;border-radius:14px;background:radial-gradient(ellipse at 50% 45%,#12243a,#0d1726 78%)}.energy-svg{display:block;width:100%;height:auto}.mobile-energy{display:none}.energy-node{fill:url(#panelD);stroke:#304761;stroke-width:2}.energy-svg .node-title{fill:#e8f0fa;font:700 17px system-ui,sans-serif}.energy-svg .small-title{font-size:14px}.energy-svg .node-value{fill:#66e0ee;font:700 24px ui-monospace,monospace}.energy-svg .node-caption{fill:#91a6be;font:11px system-ui,sans-serif;letter-spacing:.04em}.energy-svg .node-icon{fill:none;stroke:#62d8e8;stroke-width:3;stroke-linecap:round;stroke-linejoin:round}.energy-svg .battery-icon,.energy-svg .device-icon{fill:#172b40;stroke:#62d8e8;stroke-width:2}.energy-svg .energy-line{fill:none;stroke:#2a3d54;stroke-width:8;stroke-linecap:round;transition:stroke .2s,opacity .2s,filter .2s}.energy-svg .charge-line{stroke:#334257}.energy-svg .battery-line,.energy-svg .load-line,.energy-svg .charger-bus-line{stroke:#334257}.energy-svg .bus-junction{fill:#f1bb65;stroke:#fff0cf;stroke-width:2}.energy-svg .motion-path{fill:none;stroke:none}.energy-svg .particle{r:5;display:none;opacity:0;transition:opacity .2s;fill:#bcf8ff;filter:drop-shadow(0 0 5px #53d7e8)}.energy-svg .charge-particle{fill:#a8f6ff}.energy-svg .battery-particle,.energy-svg .load-particle{fill:#a9c9ff;filter:drop-shadow(0 0 5px #80a9ff)}.energy-svg .meter-marker{fill:#10243a;stroke:#f1bb65;stroke-width:3}.energy-svg .meter-label{fill:#ffe1a9;font:800 13px system-ui,sans-serif}.energy-svg .meter-caption{fill:#f1c878;font:700 10px system-ui,sans-serif;letter-spacing:.08em}.energy-svg .fet-chip{fill:#20334a;stroke:#66809c;stroke-width:1.5}.energy-svg .fet-label{fill:#c4d2e1;font:700 12px system-ui,sans-serif}.energy-svg .branch-status{fill:#aebdd0;font:700 11px system-ui,sans-serif;letter-spacing:.08em}.energy-svg .state-value{fill:#f1bb65;font-size:18px}.energy-svg.charge-active .charge-line{stroke:#53d7e8;filter:drop-shadow(0 0 8px #53d7e866)}.energy-svg.charge-active .charge-particle{display:block;opacity:1}.energy-svg.battery-active .battery-line,.energy-svg.battery-active .load-line{stroke:#80a9ff;filter:drop-shadow(0 0 8px #80a9ff66)}.energy-svg.charger-bus-active .charger-bus-line{stroke:#f1bb65;filter:drop-shadow(0 0 8px #f1bb6566)}.energy-svg.charger-bus-active .charger-bus-particle{display:block;opacity:1}.energy-svg.charger-bus-active .bus-junction{filter:drop-shadow(0 0 7px #f1bb65)}.energy-svg.battery-active .battery-particle,.energy-svg.battery-active .load-particle{display:block;opacity:1}.energy-svg.charger-no-power .charge-line{stroke:#6c3e4a;opacity:.8}.energy-svg.control-error .mosfet-node{stroke:#ff737d;filter:drop-shadow(0 0 7px #ff737d66)}.energy-note{margin:12px 2px 0;color:#9aacc2;font-size:12px}.energy-card .pill{white-space:normal;text-align:center}
@media(max-width:650px){.desktop-energy{display:none}.mobile-energy{display:block;max-width:400px;margin:0 auto}.energy-head{align-items:flex-start;flex-direction:column}.energy-card{padding:16px}}
@media(prefers-reduced-motion:reduce){.energy-svg .particle{display:none!important}.energy-svg .energy-line,.energy-svg .energy-node{transition:none}}
.energy-svg.mobile-energy .energy-node{fill:url(#panelM)}
.flow{display:grid;grid-template-columns:1fr auto 1fr auto 1fr auto 1fr;gap:8px;align-items:center}.node{min-height:84px;border:1px solid var(--line);border-radius:12px;background:#101a29;padding:12px 8px;text-align:center;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:6px;color:#c5d1df;font-size:12px}.node svg{color:var(--muted)}.arrow{text-align:center;color:#62758c;font-size:20px}.note{color:var(--muted);font-size:12px;margin:14px 0 0}.control-line{display:flex;justify-content:space-between;align-items:center;gap:12px}.control-value{font-size:21px;font-weight:650}.buttons{display:flex;gap:8px;margin-top:17px}.btn{border:1px solid #344964;border-radius:10px;padding:10px 14px;background:#1b2b41;color:var(--text);font-weight:650}.btn:hover{filter:brightness(1.12)}.btn.primary{background:#145365;border-color:#237487;color:#d9fbff}.btn.danger{background:#41242c;border-color:#70404a;color:#ffc6ca}.btn:disabled{opacity:.5;cursor:wait}.rgbCard{grid-column:span 12}.rgbGrid{display:grid;grid-template-columns:repeat(6,minmax(0,1fr));gap:12px;margin:14px 0}.rgbGrid label{font-size:11px;color:var(--muted)}.rgbGrid input{display:block;width:100%;height:38px;margin-top:6px;padding:3px;border:1px solid var(--line);border-radius:8px;background:#0e1929}.rgbPolarity{display:block;margin:12px 0;color:var(--muted);font-size:12px}.rgbPolarity select{display:block;margin-top:6px;padding:9px;border:1px solid var(--line);border-radius:8px;background:#0e1929;color:var(--text)}.calibration{grid-column:span 4}.calibration label{display:block;color:var(--muted);font-size:12px;margin:10px 0}.calibration input{width:100%;margin-top:5px;padding:9px;border:1px solid var(--line);border-radius:8px;background:#0e1929;color:var(--text)}.history{grid-column:span 8}.chart-wrap{height:220px;position:relative}.chart{width:100%;height:100%;display:block}.legend{display:flex;gap:16px;flex-wrap:wrap;color:var(--muted);font-size:11px;margin-top:8px}.legend span{display:flex;align-items:center;gap:6px}.swatch{width:8px;height:8px;border-radius:50%}.system{grid-column:span 4}.info{display:grid;grid-template-columns:1fr auto;gap:11px 8px;font-size:12px}.info span:nth-child(odd){color:var(--muted)}.info span:nth-child(even){text-align:right;color:#d7e1ed}.restore,.firmwareCard{grid-column:span 4}.restore .unavailable{color:var(--muted);font-size:13px}.restore strong{display:block;color:#c2d0df;margin:7px 0 4px;font-size:14px}.footer{color:#667991;text-align:center;font-size:11px;padding-top:22px}.ssid{max-width:160px;overflow:hidden;text-overflow:ellipsis}.hidden{display:none!important}
@media(max-width:800px){.rgbGrid{grid-template-columns:repeat(3,minmax(0,1fr))}.voltage{grid-column:span 6}.wide,.side{grid-column:span 12}.history{grid-column:span 12}.system,.restore,.calibration,.firmwareCard{grid-column:span 6}}
@media(max-width:560px){.rgbGrid{grid-template-columns:repeat(2,minmax(0,1fr))}.shell{padding:18px 14px 30px}.top{align-items:flex-start;flex-direction:column}.connection{justify-content:flex-start}.hero{align-items:flex-start;flex-direction:column}.hero h2{font-size:21px}.voltage,.system,.restore,.calibration,.firmwareCard{grid-column:span 12}.flow{grid-template-columns:1fr}.node{min-height:62px}.arrow{transform:rotate(90deg);height:18px}.reading{font-size:33px}.card{padding:17px}.chart-wrap{height:190px}}
@media(prefers-reduced-motion:no-preference){.card,.pill,.state{transition:border-color .2s ease,background-color .2s ease}.reading{transition:color .25s ease}.reading.changed{color:var(--cyan)}}
</style>
</head>
<body>
<main class="shell">
  <header class="top">
    <div class="brand"><div class="mark" aria-hidden="true"><svg width="25" height="25" viewBox="0 0 24 24" fill="none"><path d="M13.2 2.8 5.8 13h5.1l-.5 8.2L18.2 11h-5.1l.1-8.2Z" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"/></svg></div><div><h1>UPS Control Center</h1><p>Router &amp; ONU Backup Power</p></div></div>
    <div class="connection"><span class="pill"><i id="espDot" class="dot"></i><span id="espState">Connecting…</span></span><span class="pill"><i id="wifiDot" class="dot"></i><span id="wifiState">Wi-Fi —</span><i class="wifi-quality"><i id="wifiQuality"></i></i></span><span class="pill" id="ipAddress">IP —</span><a class="pill" href="/settings">Settings</a></div>
  </header>

  <section class="layout">
    <article class="card hero"><div><div class="eyebrow">System overview</div><h2 id="mainState">INITIALIZING</h2><p id="mainHint">Waiting for controller data.</p></div><div class="state"><i class="dot"></i><span id="lastUpdate">No data yet</span></div></article>

    <article class="card voltage"><div class="cardhead"><h3>Battery</h3><span class="icon"><svg width="19" height="19" viewBox="0 0 24 24" fill="none"><rect x="3" y="7" width="17" height="10" rx="2" stroke="currentColor" stroke-width="1.6"/><path d="M21 10v4M7 10v4m4-4v4m4-4v4" stroke="currentColor" stroke-width="1.6"/></svg></span></div><div id="batteryValue" class="reading">—<span class="unit">V</span></div><div id="batteryStatus" class="status"><i class="dot"></i><span>UNAVAILABLE</span></div><div id="batteryTime" class="sub">No measurement</div><div id="batteryRaw" class="sub"></div></article>
    <article class="card voltage"><div class="cardhead"><h3>Power Bus</h3><span class="icon"><svg width="19" height="19" viewBox="0 0 24 24" fill="none"><path d="M4 7h16M4 12h16M4 17h16M8 4v6m8 4v6" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"/></svg></span></div><div id="busValue" class="reading">—<span class="unit">V</span></div><div id="busStatus" class="status"><i class="dot"></i><span>UNAVAILABLE</span></div><div id="busTime" class="sub">No measurement</div><div id="busRaw" class="sub"></div></article>
    <article class="card voltage"><div class="cardhead"><h3>Charger input</h3><span class="icon"><svg width="19" height="19" viewBox="0 0 24 24" fill="none"><path d="M13.2 2.8 5.8 13h5.1l-.5 8.2L18.2 11h-5.1l.1-8.2Z" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round"/></svg></span></div><div id="chargerValue" class="reading">—<span class="unit">V</span></div><div id="chargerStatus" class="status"><i class="dot"></i><span>UNAVAILABLE</span></div><div id="chargerTime" class="sub">No measurement</div><div id="chargerPowerPresence" class="sub">Charger power: UNKNOWN</div><div id="chargerRaw" class="sub"></div></article>

    <article class="card energy-card"><div class="energy-head"><div><div class="eyebrow">Power architecture</div><h3 class="section-title">Energy flow</h3></div><span class="pill" data-ref="flowSummary">ENERGY FLOW NOT CONFIRMED</span></div>
      <div class="energy-frame">
        <svg class="energy-svg desktop-energy" viewBox="0 0 1080 510" role="img" aria-label="Illustrative UPS energy path">
          <defs><filter id="energyGlowD" x="-40%" y="-40%" width="180%" height="180%"><feGaussianBlur stdDeviation="5" result="blur"/><feMerge><feMergeNode in="blur"/><feMergeNode in="SourceGraphic"/></feMerge></filter><linearGradient id="panelD" x2="0" y2="1"><stop stop-color="#1b2b43"/><stop offset="1" stop-color="#111b2b"/></linearGradient></defs>
          <path id="chargePathD" class="motion-path" d="M220 178H650"/><path id="batteryPathD" class="motion-path" d="M745 260V335"/><path id="loadPathD" class="motion-path" d="M840 405H880"/><path id="chargerBusPathD" class="motion-path" d="M300 178V290H570V405H650"/>
          <path class="energy-line charge-line" d="M220 178H330M520 178H650"/><path class="energy-line battery-line" d="M745 260V335"/><path class="energy-line load-line" d="M840 405H880"/><path class="energy-line charger-bus-line" d="M300 178V290H570V405H650"/><circle class="bus-junction" cx="300" cy="178" r="6"/>
          <circle class="particle charge-particle"><animateMotion dur="2.5s" repeatCount="indefinite"><mpath href="#chargePathD"/></animateMotion></circle><circle class="particle charge-particle"><animateMotion dur="2.5s" begin="-1.25s" repeatCount="indefinite"><mpath href="#chargePathD"/></animateMotion></circle>
          <circle class="particle battery-particle"><animateMotion dur="1.8s" repeatCount="indefinite"><mpath href="#batteryPathD"/></animateMotion></circle><circle class="particle load-particle"><animateMotion dur="1.8s" repeatCount="indefinite"><mpath href="#loadPathD"/></animateMotion></circle><circle class="particle charger-bus-particle"><animateMotion dur="3.2s" repeatCount="indefinite"><mpath href="#chargerBusPathD"/></animateMotion></circle><circle class="particle charger-bus-particle"><animateMotion dur="3.2s" begin="-1.6s" repeatCount="indefinite"><mpath href="#chargerBusPathD"/></animateMotion></circle>
          <g><rect class="energy-node" x="30" y="95" width="190" height="165" rx="17"/><path class="node-icon" d="M125 116l-18 28h14l-4 22 25-32h-14l3-18Z"/><text class="node-title" x="125" y="188" text-anchor="middle">LiitoKala Charger</text><text class="node-value" data-ref="chargerValue" x="125" y="218" text-anchor="middle">—</text><text class="node-caption" x="125" y="242" text-anchor="middle">M3 output · before MOSFET</text></g>
          <g class="mosfet-visual" data-ref="mosfetVisual"><rect class="energy-node mosfet-node" x="330" y="100" width="190" height="155" rx="17"/><rect class="fet-chip" x="372" y="119" width="42" height="35" rx="6"/><rect class="fet-chip" x="436" y="119" width="42" height="35" rx="6"/><text class="fet-label" x="393" y="142" text-anchor="middle">Q1</text><text class="fet-label" x="457" y="142" text-anchor="middle">Q2</text><path class="node-icon" d="M414 137h22"/><text class="node-title small-title" x="425" y="181" text-anchor="middle">Charge MOSFET Module</text><text class="node-caption" x="425" y="202" text-anchor="middle">2 × HYG210P06 · opposed pair</text><text class="node-value state-value" data-ref="mosfetState" x="425" y="232" text-anchor="middle">ERROR</text></g>
          <g><rect class="energy-node" x="650" y="80" width="190" height="180" rx="17"/><rect class="battery-icon" x="713" y="101" width="65" height="36" rx="5"/><path class="node-icon" d="M778 112h7v14h-7M724 111v16m17-16v16m17-16v16"/><text class="node-title" x="745" y="170" text-anchor="middle">LiFePO4 Battery</text><text class="node-caption" x="745" y="191" text-anchor="middle">4S2P</text><text class="node-value" data-ref="batteryValue" x="745" y="229" text-anchor="middle">—</text></g>
          <g><rect class="energy-node" x="650" y="335" width="190" height="140" rx="17"/><path class="node-icon" d="M700 365h90m-90 12h90m-90 12h90"/><text class="node-title" x="745" y="423" text-anchor="middle">Power Bus</text><text class="node-value" data-ref="busValue" x="745" y="454" text-anchor="middle">—</text></g>
          <g><rect class="energy-node" x="880" y="335" width="170" height="140" rx="17"/><rect class="device-icon" x="930" y="359" width="70" height="40" rx="6"/><path class="node-icon" d="M941 371h48m-48 10h31"/><text class="node-title" x="965" y="426" text-anchor="middle">Router + ONU</text><text class="node-caption" x="965" y="450" text-anchor="middle">12 V load</text></g>
          <circle class="meter-marker" cx="275" cy="178" r="19"/><text class="meter-label" x="275" y="183" text-anchor="middle">M3</text><text class="meter-caption" x="275" y="218" text-anchor="middle">CHARGER</text>
          <circle class="meter-marker" cx="745" cy="296" r="19"/><text class="meter-label" x="745" y="301" text-anchor="middle">M1</text><text class="meter-caption" x="610" y="303" text-anchor="end">BATTERY VOLTAGE</text>
          <circle class="meter-marker" cx="860" cy="405" r="19"/><text class="meter-label" x="860" y="410" text-anchor="middle">M2</text><text class="meter-caption" x="860" y="440" text-anchor="middle">BUS VOLTAGE</text>
          <text class="branch-status" data-ref="chargerBusStatus" x="440" y="317" text-anchor="middle">CHARGER → BUS · UNKNOWN</text><text class="branch-status" data-ref="branchStatus" x="425" y="285" text-anchor="middle">UNKNOWN</text><text class="branch-status" data-ref="busSupplyStatus" x="745" y="315" text-anchor="middle">BUS SOURCE UNKNOWN</text>
        </svg>
        <svg class="energy-svg mobile-energy" viewBox="0 0 400 900" role="img" aria-label="Illustrative UPS energy path">
          <defs><linearGradient id="panelM" x2="0" y2="1"><stop stop-color="#1b2b43"/><stop offset="1" stop-color="#111b2b"/></linearGradient><filter id="energyGlowM" x="-40%" y="-40%" width="180%" height="180%"><feGaussianBlur stdDeviation="5" result="blur"/><feMerge><feMergeNode in="blur"/><feMergeNode in="SourceGraphic"/></feMerge></filter></defs>
          <path id="chargePathM" class="motion-path" d="M200 128V400"/><path id="batteryPathM" class="motion-path" d="M200 522V595"/><path id="loadPathM" class="motion-path" d="M200 716V785"/><path id="chargerBusPathM" class="motion-path" d="M200 190H35V650H70"/>
          <path class="energy-line charge-line" d="M200 128V215M200 330V400"/><path class="energy-line battery-line" d="M200 522V595"/><path class="energy-line load-line" d="M200 716V785"/><path class="energy-line charger-bus-line" d="M200 190H35V650H70"/><circle class="bus-junction" cx="200" cy="190" r="6"/>
          <circle class="particle charge-particle"><animateMotion dur="2.5s" repeatCount="indefinite"><mpath href="#chargePathM"/></animateMotion></circle><circle class="particle charge-particle"><animateMotion dur="2.5s" begin="-1.25s" repeatCount="indefinite"><mpath href="#chargePathM"/></animateMotion></circle><circle class="particle battery-particle"><animateMotion dur="1.8s" repeatCount="indefinite"><mpath href="#batteryPathM"/></animateMotion></circle><circle class="particle load-particle"><animateMotion dur="1.8s" repeatCount="indefinite"><mpath href="#loadPathM"/></animateMotion></circle><circle class="particle charger-bus-particle"><animateMotion dur="3.2s" repeatCount="indefinite"><mpath href="#chargerBusPathM"/></animateMotion></circle><circle class="particle charger-bus-particle"><animateMotion dur="3.2s" begin="-1.6s" repeatCount="indefinite"><mpath href="#chargerBusPathM"/></animateMotion></circle>
          <g><rect class="energy-node" x="70" y="20" width="260" height="110" rx="16"/><path class="node-icon" d="M190 37l-16 22h13l-3 19 23-26h-13l3-15Z"/><text class="node-title" x="200" y="92" text-anchor="middle">LiitoKala Charger</text><text class="node-value" data-ref="chargerValue" x="200" y="117" text-anchor="middle">—</text></g>
          <g class="mosfet-visual" data-ref="mosfetVisual"><rect class="energy-node mosfet-node" x="70" y="215" width="260" height="115" rx="16"/><rect class="fet-chip" x="139" y="230" width="42" height="32" rx="5"/><rect class="fet-chip" x="219" y="230" width="42" height="32" rx="5"/><text class="fet-label" x="160" y="251" text-anchor="middle">Q1</text><text class="fet-label" x="240" y="251" text-anchor="middle">Q2</text><text class="node-title small-title" x="200" y="282" text-anchor="middle">Charge MOSFET Module</text><text class="node-caption" x="200" y="302" text-anchor="middle">2 × HYG210P06 · GPIO10</text><text class="node-value state-value" data-ref="mosfetState" x="200" y="322" text-anchor="middle">ERROR</text></g>
          <g><rect class="energy-node" x="70" y="400" width="260" height="125" rx="16"/><rect class="battery-icon" x="170" y="414" width="60" height="30" rx="4"/><path class="node-icon" d="M230 422h7v13h-7m-49-7v14m16-14v14m16-14v14"/><text class="node-title" x="200" y="473" text-anchor="middle">LiFePO4 Battery · 4S2P</text><text class="node-value" data-ref="batteryValue" x="200" y="507" text-anchor="middle">—</text></g>
          <g><rect class="energy-node" x="70" y="595" width="260" height="125" rx="16"/><path class="node-icon" d="M150 618h100m-100 10h100m-100 10h100"/><text class="node-title" x="200" y="674" text-anchor="middle">Power Bus · 12 V</text><text class="node-value" data-ref="busValue" x="200" y="704" text-anchor="middle">—</text></g>
          <g><rect class="energy-node" x="70" y="785" width="260" height="100" rx="16"/><rect class="device-icon" x="165" y="799" width="70" height="34" rx="5"/><path class="node-icon" d="M175 810h50m-50 9h31"/><text class="node-title" x="200" y="861" text-anchor="middle">Router + ONU</text></g>
          <circle class="meter-marker" cx="200" cy="169" r="18"/><text class="meter-label" x="200" y="174" text-anchor="middle">M3</text><text class="meter-caption" x="236" y="174">CHARGER OUTPUT</text>
          <circle class="meter-marker" cx="200" cy="560" r="18"/><text class="meter-label" x="200" y="565" text-anchor="middle">M1</text><text class="meter-caption" x="236" y="565">BATTERY VOLTAGE</text>
          <circle class="meter-marker" cx="200" cy="752" r="18"/><text class="meter-label" x="200" y="757" text-anchor="middle">M2</text><text class="meter-caption" x="236" y="757">BUS VOLTAGE</text>
          <text class="branch-status" data-ref="chargerBusStatus" x="18" y="466" text-anchor="middle" transform="rotate(-90 18 466)">CHARGER → BUS · UNKNOWN</text><text class="branch-status" data-ref="branchStatus" x="200" y="366" text-anchor="middle">UNKNOWN</text><text class="branch-status" data-ref="busSupplyStatus" x="200" y="585" text-anchor="middle">BUS SOURCE UNKNOWN</text>
        </svg>
      </div><p class="energy-note">The charger-to-bus path bypasses the charge MOSFET. All animated flows are illustrative estimates only; no current sensors are installed, so actual current, power and energy direction are not measured.</p></article>

    <article class="card side"><h3 class="section-title">Charging control</h3><div class="control-line"><div><div class="label">GPIO10 output command</div><div id="mosfetValue" class="control-value">—</div></div><span class="pill">Manual</span></div><div class="sub" style="margin-top:5px">LOW = OFF · HIGH = ON</div><div class="buttons"><button id="mosfetOff" class="btn" onclick="setMosfet(0)">Turn OFF</button><button id="mosfetOn" class="btn primary" onclick="setMosfet(1)">Turn ON</button></div><p id="mosfetMessage" class="note">Output state is not physical MOSFET feedback.</p></article>

    <article class="card history"><h3 class="section-title">Recent voltage history</h3><div id="historyEmpty" class="note">Waiting for available voltage readings. History is kept in this browser session only.</div><div class="chart-wrap"><canvas id="chart" class="chart" aria-label="Voltage history chart"></canvas></div><div class="legend"><span><i class="swatch" style="background:#53d7e8"></i>Battery</span><span><i class="swatch" style="background:#80a9ff"></i>Power Bus</span><span><i class="swatch" style="background:#f1bb65"></i>Charger</span></div></article>

    <article class="card system"><h3 class="section-title">System information</h3><div class="info"><span>Controller</span><span>ESP32-C3</span><span>Firmware</span><span id="firmware">—</span><span>Uptime</span><span id="uptime">—</span><span>Free heap</span><span id="heap">—</span><span>Web server</span><span id="webState">—</span><span>OTA</span><span id="otaState">—</span><span>Wi-Fi SSID</span><span id="ssid" class="ssid">—</span><span>Signal</span><span id="rssi">—</span></div></article>



    <article class="card restore"><h3 class="section-title">Restoration charge</h3><div class="pill">NOT IMPLEMENTED</div><strong>Automatic recovery logic is not available</strong><div class="unavailable">No restoration flag, timer or waiting state is provided by firmware.</div></article>
    <article class="card firmwareCard"><h3 class="section-title">Firmware update</h3><p class="note">Upload a compiled .bin file using the protected OTA page.</p><a class="btn primary" href="/update">Open firmware update</a><p class="note">Keep the controller powered during update.</p></article>

  </section>
  <footer class="footer">Local UPS monitor · <span id="updatedAt">Last update —</span> · Voltage estimates require verified divider calibration.</footer>
</main>
<script>
const historyData = [];
const HISTORY_LIMIT = 120;
let refreshBusy = false;
let commandBusy = false;
let lastValues = {};
let lastStatusData = null;
const $ = id => document.getElementById(id);

function setDot(id, online) {
  $(id).className = 'dot ' + (online ? 'online' : 'offline');
}

function fmtUptime(ms) {
  if (!Number.isFinite(ms)) return '—';
  let seconds = Math.floor(ms / 1000);
  const days = Math.floor(seconds / 86400);
  seconds %= 86400;
  const hours = Math.floor(seconds / 3600);
  seconds %= 3600;
  const minutes = Math.floor(seconds / 60);
  seconds %= 60;
  return (days ? days + 'd ' : '') + String(hours).padStart(2, '0') + ':' +
    String(minutes).padStart(2, '0') + ':' + String(seconds).padStart(2, '0');
}

function renderReading(key, measurement) {
  if (!measurement) measurement = {};
  const value = $(key + 'Value');
  const status = $(key + 'Status');
  const volts = Number.isFinite(measurement.estimatedVoltageV)
    ? measurement.estimatedVoltageV : null;
  const display = volts === null ? '—' : (measurement.calibrated ? '' : '~') + volts.toFixed(2);
  if (lastValues[key] !== display) {
    value.innerHTML = display + '<span class="unit">V</span>';
    value.classList.add('changed');
    setTimeout(() => value.classList.remove('changed'), 350);
    lastValues[key] = display;
  }
  const state = measurement.status || 'UNAVAILABLE';
  status.querySelector('span').textContent = state;
  status.className = 'status ' + (state === 'SENSOR_ERROR' ? 'error' :
    (measurement.calibrated ? 'ok' : ''));
  $(key + 'Time').textContent = Number.isFinite(measurement.ageMs)
    ? 'Measured ' + Math.max(0, measurement.ageMs / 1000).toFixed(1) + ' s ago'
    : 'No measurement';
  $(key + 'Raw').textContent = Number.isFinite(measurement.adcMillivolts)
    ? 'ADC input ' + measurement.adcMillivolts + ' mV' : '';
}

function updateEnergyDiagram(data, disconnected = false) {
  const charging = data?.charging;
  const gpio = charging?.gpio10;
  const power = charging?.chargerPower || 'UNKNOWN';
  const hasControl = !!gpio && typeof gpio.commandHigh === 'boolean';
  const controlError = disconnected || !hasControl;
  const mosfetOn = hasControl && gpio.commandHigh;
  const chargeEnabled = !controlError && power === 'AVAILABLE_ESTIMATE' && mosfetOn;
  const chargerBusEstimated = !controlError && power === 'AVAILABLE_ESTIMATE' &&
    data?.powerFlow?.chargerToBus === 'ESTIMATED' && data?.powerFlow?.busToLoad === 'ESTIMATED';
  const batteryEstimated = !controlError && power === 'NO_POWER' &&
    data?.powerFlow?.batteryToBus === 'ESTIMATED' && data?.powerFlow?.busToLoad === 'ESTIMATED';

  document.querySelectorAll('.energy-svg').forEach(svg => {
    svg.classList.toggle('charge-active', chargeEnabled);
    svg.classList.toggle('battery-active', batteryEstimated);
    svg.classList.toggle('charger-bus-active', chargerBusEstimated);
    svg.classList.toggle('charger-no-power', power === 'NO_POWER');
    svg.classList.toggle('control-error', controlError);
  });

  const mosfetText = controlError ? 'ERROR' : (mosfetOn ? 'ON · GPIO10 HIGH' : 'OFF · GPIO10 LOW');
  document.querySelectorAll('[data-ref="mosfetState"]').forEach(el => { el.textContent = mosfetText; });
  let branchText = 'UNKNOWN · SET THRESHOLD';
  if (power === 'NO_POWER') branchText = 'NO POWER';
  else if (power === 'AVAILABLE_ESTIMATE') branchText = mosfetOn ? 'PATH ENABLED · ESTIMATE' : 'SOURCE AVAILABLE · PATH OFF';
  if (controlError) branchText = 'ERROR · CONTROL UNAVAILABLE';
  document.querySelectorAll('[data-ref="branchStatus"]').forEach(el => { el.textContent = branchText; });

  const chargerBusText = chargerBusEstimated ? 'CHARGER → BUS · ESTIMATE' :
    (power === 'NO_POWER' ? 'CHARGER INPUT · NO POWER' : 'CHARGER → BUS · UNKNOWN');
  document.querySelectorAll('[data-ref="chargerBusStatus"]').forEach(el => { el.textContent = controlError ? 'CHARGER → BUS · ERROR' : chargerBusText; });
  const busSupplyText = chargerBusEstimated ? 'CHARGER → LOAD · ESTIMATE' :
    (batteryEstimated ? 'BATTERY → LOAD · ESTIMATE' : 'BUS SOURCE UNKNOWN');
  document.querySelectorAll('[data-ref="busSupplyStatus"]').forEach(el => { el.textContent = controlError ? 'BUS SOURCE ERROR' : busSupplyText; });
  let summary = 'ENERGY FLOW NOT CONFIRMED';
  if (controlError) summary = 'ERROR · CONTROL OR FEEDBACK UNAVAILABLE';
  else if (chargeEnabled && chargerBusEstimated) summary = 'CHARGER TO BUS + CHARGE PATH · ESTIMATE';
  else if (chargeEnabled) summary = 'CHARGE PATH ENABLED · ILLUSTRATIVE';
  else if (chargerBusEstimated) summary = 'CHARGER TO LOAD · ESTIMATE';
  else if (batteryEstimated) summary = 'BATTERY TO LOAD · ESTIMATE';
  else if (power === 'NO_POWER') summary = 'NO CHARGER POWER · LOAD PATH ESTIMATE';
  document.querySelectorAll('[data-ref="flowSummary"]').forEach(el => { el.textContent = summary; });

  const refs = {
    chargerValue: data?.measurements?.charger,
    batteryValue: data?.measurements?.battery,
    busValue: data?.measurements?.bus
  };
  for (const [ref, measurement] of Object.entries(refs)) {
    const voltage = measurement?.estimatedVoltageV;
    const text = Number.isFinite(voltage) ? (measurement.calibrated ? '' : '~') + voltage.toFixed(2) + ' V' : '—';
    document.querySelectorAll('[data-ref="' + ref + '"]').forEach(el => { el.textContent = text; });
  }
}

function addHistory(data) {
  const point = {time: Date.now()};
  for (const key of ['battery', 'bus', 'charger']) {
    const value = data.measurements[key]?.estimatedVoltageV;
    point[key] = Number.isFinite(value) ? value : null;
  }
  if (['battery', 'bus', 'charger'].some(key => Number.isFinite(point[key]))) {
    historyData.push(point);
    if (historyData.length > HISTORY_LIMIT) historyData.shift();
  }
  drawChart();
}

function drawChart() {
  const canvas = $('chart');
  const box = canvas.getBoundingClientRect();
  if (!box.width || !box.height) return;
  const ctx = canvas.getContext('2d');
  const scale = window.devicePixelRatio || 1;
  canvas.width = box.width * scale;
  canvas.height = box.height * scale;
  ctx.setTransform(scale, 0, 0, scale, 0, 0);
  const w = box.width, h = box.height, p = {left: 42, right: 8, top: 12, bottom: 27};
  ctx.clearRect(0, 0, w, h);
  const series = [['battery', '#53d7e8'], ['bus', '#80a9ff'], ['charger', '#f1bb65']];
  const values = historyData.flatMap(point => series.map(item => point[item[0]])
    .filter(Number.isFinite));
  $('historyEmpty').classList.toggle('hidden', values.length > 0);
  if (!values.length) return;
  let min = Math.min(...values), max = Math.max(...values);
  if (max - min < 0.2) { min -= 0.1; max += 0.1; }
  else { const pad = (max - min) * 0.12; min -= pad; max += pad; }
  const plotW = w - p.left - p.right, plotH = h - p.top - p.bottom;
  ctx.strokeStyle = '#26364d'; ctx.fillStyle = '#8fa1b8'; ctx.font = '10px system-ui';
  for (let i = 0; i < 4; i++) {
    const y = p.top + plotH * i / 3, v = max - (max - min) * i / 3;
    ctx.beginPath(); ctx.moveTo(p.left, y); ctx.lineTo(w - p.right, y); ctx.stroke();
    ctx.fillText(v.toFixed(1) + ' V', 2, y + 3);
  }
  for (let i = 0; i < 3; i++) {
    const index = Math.round((historyData.length - 1) * i / 2);
    const point = historyData[index];
    if (point) ctx.fillText(new Date(point.time).toLocaleTimeString(),
      Math.max(p.left, p.left + plotW * i / 2 - 24), h - 5);
  }
  for (const [key, color] of series) {
    ctx.strokeStyle = color; ctx.lineWidth = 2; ctx.beginPath();
    let started = false;
    historyData.forEach((point, index) => {
      const value = point[key];
      if (!Number.isFinite(value)) { started = false; return; }
      const x = p.left + (historyData.length < 2 ? plotW : plotW * index / (historyData.length - 1));
      const y = p.top + (max - value) * plotH / (max - min);
      if (!started) { ctx.moveTo(x, y); started = true; } else ctx.lineTo(x, y);
    });
    ctx.stroke();
  }
}

async function refresh() {
  if (refreshBusy) return;
  refreshBusy = true;
  try {
    const response = await fetch('/api/status', {cache: 'no-store'});
    if (!response.ok) throw Error('HTTP ' + response.status);
    const data = await response.json();
    if (!data?.system || !data?.measurements || !data?.wifi) throw Error('Invalid status data');
    lastStatusData = data;
    updateEnergyDiagram(data);
    setDot('espDot', true); $('espState').textContent = 'ESP32 connected';
    setDot('wifiDot', !!data.wifi.connected);
    $('wifiState').textContent = data.wifi.connected ? 'Wi-Fi connected' : 'Wi-Fi disconnected';
    const signal = Number.isFinite(data.wifi.rssi)
      ? Math.max(0, Math.min(100, (data.wifi.rssi + 100) * 2)) : 0;
    $('wifiQuality').style.width = signal + '%';
    $('ipAddress').textContent = 'IP ' + (data.wifi.ip || '—');
    $('ssid').textContent = data.wifi.ssid || '—';
    $('rssi').textContent = Number.isFinite(data.wifi.rssi) ? data.wifi.rssi + ' dBm' : '—';
    $('firmware').textContent = data.system.firmwareVersion || '—';
    $('uptime').textContent = fmtUptime(data.system.uptimeMs);
    $('heap').textContent = Number.isFinite(data.system.freeHeapBytes)
      ? Math.round(data.system.freeHeapBytes / 1024) + ' KB' : '—';
    $('webState').textContent = data.system.webServer || '—';
    $('otaState').textContent = data.system.otaInProgress ? 'Uploading' : 'Ready';
    $('mainState').textContent = data.system.state || 'MONITORING_ONLY';
    $('mainHint').textContent = data.system.stateHint || 'Only measured states are shown.';
    const now = new Date().toLocaleTimeString();
    $('lastUpdate').textContent = 'Updated ' + now;
    $('updatedAt').textContent = 'Last update ' + now;
    renderReading('battery', data.measurements.battery);
    renderReading('bus', data.measurements.bus);
    renderReading('charger', data.measurements.charger);
    $('chargerPowerPresence').textContent = 'Charger power: '+
      (data.charging?.chargerPower || 'UNKNOWN');
    if (data.charging?.gpio10) {
      $('mosfetValue').textContent = data.charging.gpio10.commandHigh ? 'ON · HIGH' : 'OFF · LOW';
    }
    addHistory(data);
  } catch (error) {
    updateEnergyDiagram(lastStatusData, true);
    setDot('espDot', false); $('espState').textContent = 'ESP32 unavailable';
    $('mainState').textContent = 'CONNECTION LOST';
    $('mainHint').textContent = 'Retrying automatically. ' + (error.message || 'Request failed');
    for (const key of ['battery', 'bus', 'charger']) {
      const status = $(key + 'Status');
      status.querySelector('span').textContent = 'STALE · CONNECTION LOST';
      status.className = 'status error';
    }
  } finally { refreshBusy = false; }
}

async function setMosfet(value) {
  if (commandBusy) return;
  if (value === 1 && !confirm('Enable the charging control output on GPIO10? Confirm the charger path and hardware protections before continuing.')) return;
  commandBusy = true;
  const off = $('mosfetOff'), on = $('mosfetOn'); off.disabled = on.disabled = true;
  $('mosfetMessage').textContent = 'Sending command…';
  try {
    const body = new URLSearchParams({value: String(value)});
    const response = await fetch('/gpio', {method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body});
    if (!response.ok) throw Error(await response.text());
    if (lastStatusData?.charging?.gpio10) {
      lastStatusData.charging.gpio10.commandHigh = value === 1;
      lastStatusData.charging.gpio10.state = value === 1 ? 'ON' : 'OFF';
      lastStatusData.charging.gpio10.logic = value === 1 ? 'HIGH' : 'LOW';
      updateEnergyDiagram(lastStatusData);
    }
    $('mosfetMessage').textContent = 'Command accepted. Reading GPIO10 state…';
    await refresh();
  } catch (error) { $('mosfetMessage').textContent = 'Command failed: ' + (error.message || 'connection error'); }
  finally { commandBusy = false; off.disabled = on.disabled = false; }
}

window.addEventListener('resize', drawChart);
refresh();
setInterval(refresh, 2000);
</script>
</body>
</html>
)rawliteral";

const char SETTINGS_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta name="theme-color" content="#0b1220"><title>UPS Settings</title>
<style>
:root{color-scheme:dark;--bg:#0b1220;--panel:#142137;--line:#2a3a50;--text:#e7edf6;--muted:#95a8bf;--cyan:#53d7e8;--red:#ff737d}*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 50% -15%,#1b3451 0,transparent 52%),var(--bg);color:var(--text);font:15px/1.5 system-ui,-apple-system,"Segoe UI",sans-serif}.shell{max-width:900px;margin:auto;padding:24px 18px 40px}.top{display:flex;justify-content:space-between;align-items:center;gap:15px;margin-bottom:20px}.top h1{font-size:22px;margin:0}.top p{font-size:13px;color:var(--muted);margin:4px 0 0}a{color:var(--cyan);text-decoration:none}.card{background:linear-gradient(145deg,#152238,#111b2b 70%);border:1px solid var(--line);border-radius:16px;padding:20px;margin:14px 0;box-shadow:0 12px 35px #03091430}.card h2{font-size:16px;margin:0 0 6px}.note{font-size:12px;color:var(--muted);margin:5px 0 14px}.grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:14px}.field{display:block;color:var(--muted);font-size:12px}.field input,.field select{display:block;width:100%;margin-top:6px;padding:10px;border:1px solid var(--line);border-radius:9px;background:#0d1929;color:var(--text)}input[type=color]{height:42px;padding:4px}.buttons{display:flex;gap:9px;margin-top:16px;flex-wrap:wrap}.btn{border:1px solid #344964;border-radius:9px;padding:10px 14px;background:#1b2b41;color:var(--text);font-weight:650;cursor:pointer}.btn.primary{background:#145365;border-color:#237487;color:#e4fbff}.btn:disabled{opacity:.5;cursor:wait}.message{min-height:20px;color:var(--cyan);font-size:12px;margin:10px 0 0}.status{display:inline-flex;align-items:center;border:1px solid var(--line);background:#101b2b;padding:7px 10px;border-radius:20px;color:#b9c8d9;font-size:12px}.links{display:flex;gap:16px;flex-wrap:wrap;margin-top:18px;font-size:13px}
@media(max-width:620px){.shell{padding:18px 13px}.top{align-items:flex-start;flex-direction:column}.grid{grid-template-columns:repeat(2,minmax(0,1fr))}.card{padding:16px}}
@media(max-width:400px){.grid{grid-template-columns:1fr}}
</style></head><body><main class="shell">
<header class="top"><div><h1>UPS Control Center · Settings</h1><p>Changes are stored on the controller and require Basic Auth.</p></div><span id="connection" class="status">Connecting…</span></header>
<section class="card"><h2>Divider calibration</h2><p class="note">Estimated line voltage = ADC input voltage × factor. Leave a field blank until its divider is verified with a multimeter.</p><form id="factorForm" onsubmit="saveFactors(event)"><div class="grid"><label class="field">GPIO0 · Battery factor<input id="factor0" type="number" min="0.000001" max="1000000" step="any" placeholder="Not set"></label><label class="field">GPIO1 · Power Bus factor<input id="factor1" type="number" min="0.000001" max="1000000" step="any" placeholder="Not set"></label><label class="field">GPIO3 · Charger factor<input id="factor3" type="number" min="0.000001" max="1000000" step="any" placeholder="Not set"></label></div><div class="buttons"><button id="factorSave" class="btn primary" type="submit">Save factors</button><button class="btn" type="button" onclick="clearFactors()">Clear factors</button></div></form><p id="factorMessage" class="message"></p></section>
<section class="card"><h2>Charger input indication</h2><p class="note">This threshold controls only the diagram label NO POWER and its illustrative flow. It does not control GPIO10 or charging. Leave blank until the divider is verified.</p><form onsubmit="saveChargerThreshold(event)"><div class="grid"><label class="field">NO POWER threshold · V<input id="chargerThreshold" type="number" min="0.000001" max="1000000" step="any" placeholder="Not configured"></label></div><div class="buttons"><button id="thresholdSave" class="btn primary" type="submit">Save threshold</button><button class="btn" type="button" onclick="clearChargerThreshold()">Clear</button></div></form><p id="thresholdMessage" class="message"></p></section>
<section class="card"><h2>RGB status LED</h2><p class="note">Choose three distinct RGB output pins from GPIO4–GPIO7. GPIO0, GPIO1, GPIO3, GPIO10 and boot/flash/USB pins are excluded. Match the wiring selection to the physical LED. Use a current-limiting resistor on each channel.</p><form id="rgbForm" onsubmit="saveRgb(event)"><div class="grid"><label class="field">Red output<select id="redPin"><option>4</option><option>5</option><option>6</option><option>7</option></select></label><label class="field">Green output<select id="greenPin"><option>4</option><option>5</option><option>6</option><option>7</option></select></label><label class="field">Blue output<select id="bluePin"><option>4</option><option>5</option><option>6</option><option>7</option></select></label><label class="field">LED wiring<select id="commonAnode"><option value="1">Common anode</option><option value="0">Common cathode</option></select></label><label class="field">INITIALIZING<input id="rgbInitializing" type="color" value="#4a8cff"></label><label class="field">MONITORING_ONLY<input id="rgbMonitoring" type="color" value="#38d9c2"></label><label class="field">WARNING<input id="rgbWarning" type="color" value="#f1bb65"></label><label class="field">ERROR<input id="rgbError" type="color" value="#ff5e6c"></label><label class="field">WIFI_DISCONNECTED<input id="rgbWifiDisconnected" type="color" value="#a783ff"></label><label class="field">OTA_UPDATE<input id="rgbOtaUpdate" type="color" value="#68b5ff"></label></div><div class="buttons"><button id="rgbSave" class="btn primary" type="submit">Save RGB settings</button></div></form><p id="rgbMessage" class="message"></p></section>
<nav class="links"><a href="/">← Dashboard</a><a href="/update">Firmware update</a></nav>
</main><script>
const $=id=>document.getElementById(id);let busy=false;
async function loadSettings(){try{const r=await fetch('/api/status',{cache:'no-store'});if(!r.ok)throw Error('HTTP '+r.status);const d=await r.json();$('connection').textContent='Controller connected · '+(d.wifi.ip||'IP unavailable');$('chargerThreshold').value=d.charging.chargerPresentThresholdV===null?'':d.charging.chargerPresentThresholdV;for(const [id,value] of [['factor0',d.measurements.battery.factor],['factor1',d.measurements.bus.factor],['factor3',d.measurements.charger.factor]])$(id).value=value===null?'':value;if(d.rgbLed){$('redPin').value=String(d.rgbLed.pins.red);$('greenPin').value=String(d.rgbLed.pins.green);$('bluePin').value=String(d.rgbLed.pins.blue);$('commonAnode').value=d.rgbLed.commonAnode?'1':'0';for(const [key,id] of [['initializing','rgbInitializing'],['monitoring','rgbMonitoring'],['warning','rgbWarning'],['error','rgbError'],['wifiDisconnected','rgbWifiDisconnected'],['otaUpdate','rgbOtaUpdate']])$(id).value=d.rgbLed.colors[key]}}catch(e){$('connection').textContent='Controller unavailable · '+(e.message||'request error')}}
async function saveFactors(event){event.preventDefault();if(busy)return;busy=true;$('factorSave').disabled=true;$('factorMessage').textContent='Saving…';try{const body=new URLSearchParams({factor0:$('factor0').value,factor1:$('factor1').value,factor3:$('factor3').value});const r=await fetch('/factors',{method:'POST',body});if(!r.ok)throw Error(await r.text());$('factorMessage').textContent='Factors saved on controller.'}catch(e){$('factorMessage').textContent='Save failed: '+(e.message||'request error')}finally{busy=false;$('factorSave').disabled=false}}
function clearFactors(){$('factor0').value='';$('factor1').value='';$('factor3').value='';$('factorForm').requestSubmit()}
async function saveChargerThreshold(event){event.preventDefault();$('thresholdSave').disabled=true;$('thresholdMessage').textContent='Saving…';try{const body=new URLSearchParams({threshold:$('chargerThreshold').value});const r=await fetch('/charger-threshold',{method:'POST',body});if(!r.ok)throw Error(await r.text());$('thresholdMessage').textContent='Threshold saved. It only affects the illustrative display.'}catch(e){$('thresholdMessage').textContent='Save failed: '+(e.message||'request error')}finally{$('thresholdSave').disabled=false}}
function clearChargerThreshold(){$('chargerThreshold').value='';document.querySelector('form[onsubmit="saveChargerThreshold(event)"]').requestSubmit()}
async function saveRgb(event){event.preventDefault();if(busy)return;const pins=[$('redPin').value,$('greenPin').value,$('bluePin').value];if(new Set(pins).size!==3){$('rgbMessage').textContent='Select three different GPIO pins.';return}busy=true;$('rgbSave').disabled=true;$('rgbMessage').textContent='Saving…';const body=new URLSearchParams({redPin:pins[0],greenPin:pins[1],bluePin:pins[2],commonAnode:$('commonAnode').value,initializing:$('rgbInitializing').value,monitoring:$('rgbMonitoring').value,warning:$('rgbWarning').value,error:$('rgbError').value,wifiDisconnected:$('rgbWifiDisconnected').value,otaUpdate:$('rgbOtaUpdate').value});try{const r=await fetch('/rgb',{method:'POST',body});if(!r.ok)throw Error(await r.text());$('rgbMessage').textContent='RGB settings saved and applied.'}catch(e){$('rgbMessage').textContent='Save failed: '+(e.message||'request error')}finally{busy=false;$('rgbSave').disabled=false}}
loadSettings();
</script></body></html>
)rawliteral";

const char UPDATE_HTML[] PROGMEM = R"rawliteral(
<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta name="theme-color" content="#0b1220"><title>Firmware update · UPS</title><style>
*{box-sizing:border-box}body{margin:0;min-height:100vh;display:grid;place-items:center;background:#0b1220;color:#e7edf6;font:15px/1.5 system-ui,-apple-system,"Segoe UI",sans-serif;padding:20px}.card{max-width:520px;width:100%;background:#142137;border:1px solid #2a3a50;border-radius:18px;padding:26px;box-shadow:0 18px 45px #03091455}h1{font-size:22px;margin:0 0 8px}p{color:#9aacc2;font-size:13px}.warning{padding:12px;background:#362d1c;border:1px solid #63502b;border-radius:10px;color:#f3d796}.file{display:block;width:100%;margin:20px 0;padding:12px;border:1px solid #344964;border-radius:10px;background:#0e1929;color:#dbe6f3}.btn{background:#145365;border:1px solid #237487;border-radius:10px;padding:11px 16px;color:#e4fbff;font-weight:700}.btn:disabled{opacity:.5}.bar{height:9px;background:#0b1422;border-radius:9px;overflow:hidden;margin-top:18px}.fill{height:100%;width:0;background:#53d7e8;transition:width .15s}.status{min-height:24px;margin-top:10px;color:#bdcadd;font-size:13px}a{color:#53d7e8}
</style></head><body><main class="card"><h1>Firmware update</h1><p>Upload a compiled ESP32-C3 firmware file.</p><p class="warning">Do not disconnect power while firmware is being updated. GPIO10 is set LOW before writing.</p><form id="uploadForm"><input class="file" type="file" id="firmwareFile" accept=".bin" required><button class="btn" id="uploadButton" type="submit">Upload firmware</button></form><div class="bar"><div class="fill" id="progressFill"></div></div><div class="status" id="uploadStatus"></div><p><a href="/">← Back to UPS Control Center</a></p></main><script>
const form=document.getElementById('uploadForm'),file=document.getElementById('firmwareFile'),button=document.getElementById('uploadButton'),fill=document.getElementById('progressFill'),status=document.getElementById('uploadStatus');form.addEventListener('submit',e=>{e.preventDefault();if(!file.files.length)return;const f=file.files[0];if(!f.name.toLowerCase().endsWith('.bin')){status.textContent='Select a .bin firmware file.';return}const data=new FormData();data.append('firmware',f,f.name);const xhr=new XMLHttpRequest();button.disabled=true;status.textContent='Starting upload…';xhr.open('POST','/update');xhr.upload.onprogress=e=>{if(e.lengthComputable){const pct=Math.round(e.loaded*100/e.total);fill.style.width=pct+'%';status.textContent='Uploading: '+pct+'%'}};xhr.onload=()=>{status.textContent=xhr.responseText||('HTTP '+xhr.status);if(xhr.status>=200&&xhr.status<300){fill.style.width='100%';status.textContent='Upload complete. Controller is restarting…';setTimeout(()=>location.href='/',5000)}else button.disabled=false};xhr.onerror=()=>{status.textContent='Connection lost during upload. Check the controller before retrying.';button.disabled=false};xhr.send(data)});
</script></body></html>
)rawliteral";

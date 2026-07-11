#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ===== CHANGE THESE TO YOUR WIFI =====
const char* ssid     = "Smart home";
const char* password = "Smart_home@2026";
// =====================================

#define RELAY_FAN1   5   // D1  
#define RELAY_FAN2   4   // D2
#define RELAY_LIGHT1 14  // D5
#define RELAY_LIGHT2 12  // D6

bool fan1=false, fan2=false, light1=false, light2=false;
ESP8266WebServer server(80);

void setRelay(int pin, bool state){
  digitalWrite(pin, state ? LOW : HIGH);
}

void addCORSHeaders(){
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

String getStatus(){
  String s = "{";
  s += "\"fan1\":"   + String(fan1   ? "true":"false") + ",";
  s += "\"fan2\":"   + String(fan2   ? "true":"false") + ",";
  s += "\"light1\":" + String(light1 ? "true":"false") + ",";
  s += "\"light2\":" + String(light2 ? "true":"false");
  s += "}";
  return s;
}

String getPage(){
  String p = "";
  p += "<!DOCTYPE html><html><head>";
  p += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  p += "<meta charset='UTF-8'>";
  p += "<title>Smart Home AI</title>";
  p += "<link rel='preconnect' href='https://fonts.googleapis.com'>";
  p += "<link href='https://fonts.googleapis.com/css2?family=Syne:wght@400;500;700;800&family=DM+Mono:wght@400;500&display=swap' rel='stylesheet'>";
  p += "<style>";
  p += ":root{--bg:#080c14;--surface:#0f1621;--card:#151e2d;--border:#1e2d44;--accent:#3b82f6;--accent2:#06b6d4;--text:#e2eaf5;--muted:#4a5f7a;--on-fan:#f59e0b;--on-light:#fbbf24;--off:#1e2d44}";
  p += "*{box-sizing:border-box;margin:0;padding:0}";
  p += "body{background:var(--bg);color:var(--text);font-family:'Syne',Arial,sans-serif;min-height:100vh;padding:24px 20px;overflow-x:hidden}";
  p += ".wrap{max-width:480px;margin:0 auto;position:relative;z-index:1}";
  p += ".header{text-align:center;margin-bottom:32px}";
  p += ".logo-ring{width:56px;height:56px;border-radius:50%;background:linear-gradient(135deg,#1d4ed8,#0891b2);display:flex;align-items:center;justify-content:center;margin:0 auto 16px;font-size:26px;box-shadow:0 0 40px rgba(59,130,246,0.3)}";
  p += "h1{font-size:28px;font-weight:800;letter-spacing:-0.5px;background:linear-gradient(135deg,#93c5fd,#67e8f9);-webkit-background-clip:text;-webkit-text-fill-color:transparent}";
  p += ".sub{color:var(--muted);font-size:13px;font-family:'DM Mono',monospace;margin-top:4px}";
  p += ".ai-panel{background:var(--surface);border:1px solid var(--border);border-radius:20px;padding:20px;margin-bottom:24px}";
  p += ".ai-label{font-size:11px;font-family:'DM Mono',monospace;color:var(--muted);text-transform:uppercase;letter-spacing:2px;margin-bottom:12px}";
  p += ".voice-row{display:flex;gap:12px;align-items:center}";
  p += ".mic-btn{width:56px;height:56px;border-radius:50%;border:none;background:linear-gradient(135deg,#1d4ed8,#0891b2);cursor:pointer;font-size:22px;flex-shrink:0;transition:all 0.2s;box-shadow:0 0 0 0 rgba(59,130,246,0.4)}";
  p += ".mic-btn.active{animation:pulse 1.2s infinite;background:linear-gradient(135deg,#dc2626,#ea580c)}";
  p += "@keyframes pulse{0%{box-shadow:0 0 0 0 rgba(239,68,68,0.6)}70%{box-shadow:0 0 0 16px rgba(239,68,68,0)}100%{box-shadow:0 0 0 0 rgba(239,68,68,0)}}";
  p += ".transcript-box{flex:1;background:var(--card);border:1px solid var(--border);border-radius:14px;padding:14px 16px;min-height:56px;font-size:14px;color:var(--text);font-family:'DM Mono',monospace;display:flex;align-items:center}";
  p += ".transcript-box.empty{color:var(--muted)}";
  p += ".ai-response{margin-top:12px;padding:12px 16px;background:var(--card);border-radius:12px;border-left:3px solid var(--accent);font-size:13px;color:#93c5fd;font-family:'DM Mono',monospace;min-height:38px;display:none;word-break:break-word}";
  p += ".ai-response.show{display:block}";
  p += ".grid{display:grid;grid-template-columns:1fr 1fr;gap:14px;margin-bottom:24px}";
  p += ".card{background:var(--card);border:1px solid var(--border);border-radius:18px;padding:20px;cursor:pointer;transition:all 0.25s;position:relative;overflow:hidden}";
  p += ".card::before{content:'';position:absolute;inset:0;border-radius:18px;opacity:0;transition:opacity 0.3s}";
  p += ".card.fan-on{border-color:#f59e0b44;box-shadow:0 0 30px rgba(245,158,11,0.12)}";
  p += ".card.fan-on::before{background:radial-gradient(circle at 30% 30%,rgba(245,158,11,0.08),transparent 70%);opacity:1}";
  p += ".card.light-on{border-color:#fbbf2444;box-shadow:0 0 30px rgba(251,191,36,0.15)}";
  p += ".card.light-on::before{background:radial-gradient(circle at 70% 20%,rgba(251,191,36,0.12),transparent 70%);opacity:1}";
  p += ".card-icon{font-size:32px;margin-bottom:12px;display:block;transition:transform 0.3s}";
  p += ".card.fan-on .card-icon{animation:spin 3s linear infinite}";
  p += "@keyframes spin{from{transform:rotate(0)}to{transform:rotate(360deg)}}";
  p += ".card.light-on .card-icon{filter:drop-shadow(0 0 8px rgba(251,191,36,0.8))}";
  p += ".card-name{font-size:15px;font-weight:700;margin-bottom:4px}";
  p += ".card-status{font-size:11px;font-family:'DM Mono',monospace;color:var(--muted);margin-bottom:16px}";
  p += ".card.fan-on .card-status,.card.light-on .card-status{color:#fbbf24}";
  p += ".toggle{width:48px;height:26px;background:var(--off);border-radius:13px;border:none;cursor:pointer;position:relative;transition:background 0.3s}";
  p += ".toggle::after{content:'';position:absolute;width:20px;height:20px;background:#fff;border-radius:50%;top:3px;left:3px;transition:left 0.25s;box-shadow:0 1px 4px rgba(0,0,0,0.4)}";
  p += ".toggle.fan-active{background:#f59e0b}.toggle.fan-active::after{left:25px}";
  p += ".toggle.light-active{background:#fbbf24}.toggle.light-active::after{left:25px}";
  p += ".bottom-row{display:flex;gap:12px}";
  p += ".btn-all{flex:1;padding:14px;border:1px solid var(--border);border-radius:14px;background:var(--card);color:var(--text);font-family:'Syne',sans-serif;font-weight:700;font-size:14px;cursor:pointer;transition:all 0.2s}";
  p += ".btn-all:hover{background:var(--surface)}";
  p += ".btn-on{border-color:#3b82f644;color:#60a5fa}";
  p += ".btn-off{border-color:#ef444444;color:#f87171}";
  p += ".ip-bar{text-align:center;margin-top:16px;font-size:11px;font-family:'DM Mono',monospace;color:var(--muted)}";
  p += ".ip-bar span{color:var(--accent)}";
  p += ".voice-tips{margin-top:16px;padding:14px 16px;background:var(--card);border-radius:12px;border:1px solid var(--border)}";
  p += ".tips-title{font-size:11px;font-family:'DM Mono',monospace;color:var(--muted);text-transform:uppercase;letter-spacing:2px;margin-bottom:10px}";
  p += ".tip{font-size:12px;color:#60a5fa;font-family:'DM Mono',monospace;padding:4px 0;border-bottom:1px solid var(--border)}";
  p += ".tip:last-child{border-bottom:none}";
  p += ".tip b{color:var(--text)}";
  p += "</style></head><body>";

  p += "<div class='wrap'>";
  p += "<div class='header'>";
  p += "<div class='logo-ring'>&#127968;</div>";
  p += "<h1>Smart Home</h1>";
  p += "<p class='sub'>ESP8266 &middot; AI Voice Control</p>";
  p += "</div>";

  // AI Voice Panel
  p += "<div class='ai-panel'>";
  p += "<div class='ai-label'>&#127908; AI Voice Assistant</div>";
  p += "<div class='voice-row'>";
  p += "<button class='mic-btn' id='micBtn' onclick='toggleVoice()'>&#127908;</button>";
  p += "<div class='transcript-box empty' id='transcript'>Tap mic and speak a command...</div>";
  p += "</div>";
  p += "<div class='ai-response' id='aiResp'></div>";
  p += "</div>";

  // Device Grid
  p += "<div class='grid'>";
  // Fan 1
  p += "<div class='card' id='c-fan1' onclick='toggle(\"fan1\")'>";
  p += "<span class='card-icon'>&#127744;</span>";
  p += "<div class='card-name'>Fan 1</div>";
  p += "<div class='card-status' id='s-fan1'>OFF</div>";
  p += "<button class='toggle' id='b-fan1' onclick='event.stopPropagation();toggle(\"fan1\")'></button>";
  p += "</div>";
  // Fan 2
  p += "<div class='card' id='c-fan2' onclick='toggle(\"fan2\")'>";
  p += "<span class='card-icon'>&#127744;</span>";
  p += "<div class='card-name'>Fan 2</div>";
  p += "<div class='card-status' id='s-fan2'>OFF</div>";
  p += "<button class='toggle' id='b-fan2' onclick='event.stopPropagation();toggle(\"fan2\")'></button>";
  p += "</div>";
  // Light 1
  p += "<div class='card' id='c-light1' onclick='toggle(\"light1\")'>";
  p += "<span class='card-icon'>&#128161;</span>";
  p += "<div class='card-name'>Light 1</div>";
  p += "<div class='card-status' id='s-light1'>OFF</div>";
  p += "<button class='toggle' id='b-light1' onclick='event.stopPropagation();toggle(\"light1\")'></button>";
  p += "</div>";
  // Light 2
  p += "<div class='card' id='c-light2' onclick='toggle(\"light2\")'>";
  p += "<span class='card-icon'>&#128161;</span>";
  p += "<div class='card-name'>Light 2</div>";
  p += "<div class='card-status' id='s-light2'>OFF</div>";
  p += "<button class='toggle' id='b-light2' onclick='event.stopPropagation();toggle(\"light2\")'></button>";
  p += "</div>";
  p += "</div>";

  // All On / All Off
  p += "<div class='bottom-row'>";
  p += "<button class='btn-all btn-on' onclick='allOn()'>&#9889; ALL ON</button>";
  p += "<button class='btn-all btn-off' onclick='allOff()'>&#127769; ALL OFF</button>";
  p += "</div>";

  // Voice command tips
  p += "<div class='voice-tips'>";
  p += "<div class='tips-title'>Voice Command Examples</div>";
  p += "<div class='tip'><b>\"Turn on fan 1\"</b> &rarr; Fan 1 ON</div>";
  p += "<div class='tip'><b>\"Switch off all lights\"</b> &rarr; Both lights OFF</div>";
  p += "<div class='tip'><b>\"Turn on everything\"</b> &rarr; All devices ON</div>";
  p += "<div class='tip'><b>\"Turn off fan 2\"</b> &rarr; Fan 2 OFF</div>";
  p += "<div class='tip'><b>\"Turn off all\"</b> &rarr; All devices OFF</div>";
  p += "</div>";

  p += "<div class='ip-bar'>Device IP: <span>" + WiFi.localIP().toString() + "</span></div>";
  p += "</div>";

  // JavaScript
  p += "<script>";
  p += "var state={fan1:false,fan2:false,light1:false,light2:false};";

  p += "function updateUI(d){";
  p += "  Object.keys(d).forEach(function(k){state[k]=d[k];});";
  p += "  ['fan1','fan2','light1','light2'].forEach(function(k){";
  p += "    var on=d[k],isFan=k.indexOf('fan')===0;";
  p += "    document.getElementById('s-'+k).textContent=on?'ON':'OFF';";
  p += "    document.getElementById('c-'+k).className='card '+(on?(isFan?'fan-on':'light-on'):'');";
  p += "    document.getElementById('b-'+k).className='toggle '+(on?(isFan?'fan-active':'light-active'):'');";
  p += "  });";
  p += "}";

  p += "function fetchStatus(){";
  p += "  fetch('/status').then(function(r){return r.json();}).then(updateUI).catch(function(){});";
  p += "}";

  p += "var endpointMap={fan1:['f1on','f1off'],fan2:['f2on','f2off'],light1:['l1on','l1off'],light2:['l2on','l2off']};";

  p += "function toggle(dev){";
  p += "  var on=state[dev];";
  p += "  fetch('/'+endpointMap[dev][on?1:0]).then(fetchStatus);";
  p += "}";

  p += "function allOn(){fetch('/allon').then(fetchStatus);}";
  p += "function allOff(){fetch('/alloff').then(fetchStatus);}";

  p += "var recog=null,listening=false;";

  p += "function toggleVoice(){";
  p += "  var SR=window.SpeechRecognition||window.webkitSpeechRecognition;";
  p += "  if(!SR){showResp('Voice not supported. Use Chrome on Android/PC.');return;}";
  p += "  if(listening){if(recog)recog.stop();return;}";
  p += "  recog=new SR();";
  p += "  recog.lang='en-US';recog.interimResults=true;recog.maxAlternatives=1;";
  p += "  recog.onstart=function(){";
  p += "    listening=true;";
  p += "    document.getElementById('micBtn').classList.add('active');";
  p += "    var t=document.getElementById('transcript');";
  p += "    t.textContent='Listening...';t.classList.remove('empty');";
  p += "  };";
  p += "  recog.onresult=function(e){";
  p += "    var txt='';";
  p += "    for(var i=0;i<e.results.length;i++)txt+=e.results[i][0].transcript;";
  p += "    document.getElementById('transcript').textContent=txt;";
  p += "    if(e.results[e.results.length-1].isFinal)processCommand(txt);";
  p += "  };";
  p += "  recog.onend=function(){listening=false;document.getElementById('micBtn').classList.remove('active');};";
  p += "  recog.onerror=function(e){showResp('Mic error: '+e.error);listening=false;document.getElementById('micBtn').classList.remove('active');};";
  p += "  recog.start();";
  p += "}";

  p += "function processCommand(text){";
  p += "  var t=text.toLowerCase();";
  p += "  showResp('Processing: \"'+text+'\"');";
  p += "  var isOn=/\\b(on|start|open|enable)\\b/.test(t);";
  p += "  var isOff=/\\b(off|stop|close|disable)\\b/.test(t);";
  p += "  if(!isOn&&!isOff){showResp('Not sure what to do. Say: \"Turn on fan 1\" or \"Turn off all lights\"');return;}";
  p += "  var val=isOn;";
  p += "  var isAll=/\\ball\\b/.test(t)||/everything/.test(t);";
  p += "  var hasFan=/\\bfan(s)?\\b/.test(t);";
  p += "  var hasLight=/\\b(light|lamp|bulb)(s)?\\b/.test(t);";
  p += "  var fan1=/\\bfan\\s*1\\b/.test(t);";
  p += "  var fan2=/\\bfan\\s*2\\b/.test(t);";
  p += "  var light1=/\\blight\\s*1\\b/.test(t)||/\\blamp\\s*1\\b/.test(t);";
  p += "  var light2=/\\blight\\s*2\\b/.test(t)||/\\blamp\\s*2\\b/.test(t);";
  p += "  var actions=[];";
  p += "  if(isAll){actions.push(val?'allon':'alloff');}";
  p += "  else{";
  p += "    if(fan1||(hasFan&&!fan2))actions.push(val?'f1on':'f1off');";
  p += "    if(fan2)actions.push(val?'f2on':'f2off');";
  p += "    if(light1||(hasLight&&!light2))actions.push(val?'l1on':'l1off');";
  p += "    if(light2)actions.push(val?'l2on':'l2off');";
  p += "    if(hasFan&&!fan1&&!fan2){actions.push(val?'f1on':'f1off');actions.push(val?'f2on':'f2off');}";
  p += "    if(hasLight&&!light1&&!light2){actions.push(val?'l1on':'l1off');actions.push(val?'l2on':'l2off');}";
  p += "  }";
  p += "  if(actions.length===0){showResp('Could not identify device. Try: fan 1, light 2, all fans, etc.');return;}";
  p += "  var namesMap={f1on:'Fan 1 ON',f1off:'Fan 1 OFF',f2on:'Fan 2 ON',f2off:'Fan 2 OFF',l1on:'Light 1 ON',l1off:'Light 1 OFF',l2on:'Light 2 ON',l2off:'Light 2 OFF',allon:'ALL ON',alloff:'ALL OFF'};";
  p += "  var fetches=actions.map(function(a){return fetch('/'+a);});";
  p += "  Promise.all(fetches).then(function(){";
  p += "    fetchStatus();";
  p += "    showResp('Done! ' + actions.map(function(a){return namesMap[a]||a;}).join(', '));";
  p += "  });";
  p += "}";

  p += "function showResp(msg){";
  p += "  var el=document.getElementById('aiResp');";
  p += "  el.textContent=msg;el.classList.add('show');";
  p += "  setTimeout(function(){el.classList.remove('show');},5000);";
  p += "}";

  p += "fetchStatus();";
  p += "setInterval(fetchStatus,3000);";
  p += "<\/script>";
  p += "</body></html>";
  return p;
}

void setup(){
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=============================");
  Serial.println("   Smart Home AI Starting...");
  Serial.println("=============================");

  pinMode(RELAY_FAN1,   OUTPUT); digitalWrite(RELAY_FAN1,   HIGH);
  pinMode(RELAY_FAN2,   OUTPUT); digitalWrite(RELAY_FAN2,   HIGH);
  pinMode(RELAY_LIGHT1, OUTPUT); digitalWrite(RELAY_LIGHT1, HIGH);
  pinMode(RELAY_LIGHT2, OUTPUT); digitalWrite(RELAY_LIGHT2, HIGH);
  Serial.println("Relay pins ready (all OFF)");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  int tries = 0;
  while(WiFi.status() != WL_CONNECTED){
    delay(500); Serial.print("."); tries++;
    if(tries > 40){ Serial.println("\nWiFi FAILED!"); break; }
  }

  if(WiFi.status() == WL_CONNECTED){
    Serial.println("\nWiFi Connected!");
    Serial.print("Open in browser: http://");
    Serial.println(WiFi.localIP());
  }

  server.on("/", [](){ addCORSHeaders(); server.send(200, "text/html", getPage()); });
  server.on("/status", [](){ addCORSHeaders(); server.send(200, "application/json", getStatus()); });

  server.on("/f1on",  [](){ fan1=true;  setRelay(RELAY_FAN1,true);   Serial.println("FAN1 ON");  addCORSHeaders(); server.send(200,"text/plain","OK"); });
  server.on("/f1off", [](){ fan1=false; setRelay(RELAY_FAN1,false);  Serial.println("FAN1 OFF"); addCORSHeaders(); server.send(200,"text/plain","OK"); });
  server.on("/f2on",  [](){ fan2=true;  setRelay(RELAY_FAN2,true);   Serial.println("FAN2 ON");  addCORSHeaders(); server.send(200,"text/plain","OK"); });
  server.on("/f2off", [](){ fan2=false; setRelay(RELAY_FAN2,false);  Serial.println("FAN2 OFF"); addCORSHeaders(); server.send(200,"text/plain","OK"); });
  server.on("/l1on",  [](){ light1=true;  setRelay(RELAY_LIGHT1,true);  Serial.println("LIGHT1 ON");  addCORSHeaders(); server.send(200,"text/plain","OK"); });
  server.on("/l1off", [](){ light1=false; setRelay(RELAY_LIGHT1,false); Serial.println("LIGHT1 OFF"); addCORSHeaders(); server.send(200,"text/plain","OK"); });
  server.on("/l2on",  [](){ light2=true;  setRelay(RELAY_LIGHT2,true);  Serial.println("LIGHT2 ON");  addCORSHeaders(); server.send(200,"text/plain","OK"); });
  server.on("/l2off", [](){ light2=false; setRelay(RELAY_LIGHT2,false); Serial.println("LIGHT2 OFF"); addCORSHeaders(); server.send(200,"text/plain","OK"); });

  server.on("/allon", [](){
    fan1=fan2=light1=light2=true;
    setRelay(RELAY_FAN1,true); setRelay(RELAY_FAN2,true);
    setRelay(RELAY_LIGHT1,true); setRelay(RELAY_LIGHT2,true);
    Serial.println("ALL ON"); addCORSHeaders(); server.send(200,"text/plain","OK");
  });
  server.on("/alloff", [](){
    fan1=fan2=light1=light2=false;
    setRelay(RELAY_FAN1,false); setRelay(RELAY_FAN2,false);
    setRelay(RELAY_LIGHT1,false); setRelay(RELAY_LIGHT2,false);
    Serial.println("ALL OFF"); addCORSHeaders(); server.send(200,"text/plain","OK");
  });

  server.begin();
  Serial.println("Web server started!");
}

void loop(){
  server.handleClient();
}

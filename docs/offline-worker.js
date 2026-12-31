// Bump with each Configurator release. Only cache public assets in this app.
const root = self.registration.scope;
const prefix = "openpipe:" + root + ":";
const cacheName = prefix + "26.2.74";
const files = [
  "index.html", "styles.css", "configurator.js", "i18n.js", "live-audio.js", "loop-engine.js",
  "live-fingerings.js", "simulation-data.json", "preview-samples.json",
  "simulation.html", "simulation.css", "simulation-core.js", "simulation.js",
  "ble-offline.js", "offline.js", "app.webmanifest", "openpipe-192.png", "openpipe-512.png",
  "fingering-charts/Gaita_Asturiana_fingering.svg",
  "fingering-charts/Gaita_Galega_fingering.svg",
  "fingering-charts/Gaita_Galega_pre_26_3_15.svg",
  "fingering-charts/Gaita_Galega_through_26_3_11.svg",
  "fingering-charts/Great_Highland_Bagpipe_fingering.svg",
  "fingering-charts/Musette_de_Cour_Six_Finger_Tonic_fingering.svg",
  "fingering-charts/Northumbrian_Smallpipes_High_G_fingering.svg",
  "fingering-charts/OH_4_C_fingering.svg",
  "fingering-charts/OH_4_D_fingering.svg",
  "fingering-charts/Ohmi_Highland_7_Hole_fingering.svg",
  "fingering-charts/Ohmi_Highland_fingering.svg",
  "fingering-charts/Picocorder_V8_fingering.svg",
  "fingering-charts/Sackpipa_fingering.svg",
  "fingering-charts/OpenPipe_Single_Hole_Recorder.svg",
  "fingering-charts/OpenPipe_Single_Hole_Bell.svg",
  "fingering-charts/OpenPipe_Optional_Bell.svg",
  "fingering-charts/Teensycorder_optional_bell_fingering.svg",
  "fingering-charts/Soprano_Recorder_Single_Holes_fingering.svg",
  "fingering-charts/Teensycorder_Original_fingering.svg",
  "fingering-charts/Teensycorder_single_fingering.svg",
  "fingering-charts/Uilleann_Pipes_fingering.svg",
];
const assets = new Set(files.map(file => new URL(file, root).href));
self.addEventListener("install", event => {
  event.waitUntil((async () => {
    const cache = await caches.open(cacheName);
    await cache.addAll([...assets].map(url => new Request(url, {cache:"reload"})));
  })());
});
// Wait for old tabs to close before taking over. Never restart a performance.
self.addEventListener("activate", event => {
  event.waitUntil((async () => {
    for (const name of await caches.keys()) {
      if (name.startsWith(prefix) && name !== cacheName) await caches.delete(name);
    }
    await self.clients.claim();
  })());
});
self.addEventListener("fetch", event => {
  if (event.request.method !== "GET") return;
  const url = new URL(event.request.url);
  url.search = "";
  if (url.href === root) url.pathname += "index.html";
  if(url.href===new URL("bressan-a440.json",root).href){
    event.respondWith((async()=>{
      const cache=await caches.open(cacheName);
      const hit=await cache.match(url.href);
      if(hit)return hit;
      const response=await fetch(event.request);
      if(response.ok)await cache.put(url.href,response.clone()).catch(()=>{});
      return response;
    })());
    return;
  }
  if (!assets.has(url.href)) return;
  event.respondWith((async () => {
    const cache = await caches.open(cacheName);
    return (await cache.match(url.href)) || fetch(event.request);
  })());
});

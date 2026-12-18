"use strict";

const translations = {
  "Save activation": ["Guardar activación", "Enregistrer l’activation", "Aktivierung speichern"],
  "Startup activation mode saved.": ["Modo de activación inicial guardado.", "Mode d’activation au démarrage enregistré.", "Start-Aktivierung gespeichert."],
  "The chanter could not save the activation mode.": ["El puntero no pudo guardar el modo de activación.", "Le chanter n’a pas pu enregistrer le mode d’activation.", "Die Spielpfeife konnte den Aktivierungsmodus nicht speichern."],
  "Apply changes the activation now; Save remembers it after restart. Leave the breath sensor at rest when entering Breath, including startup.": ["Aplicar cambia la activación ahora; Guardar la conserva tras reiniciar. No soples al activar Soplo ni durante el arranque.", "Appliquer change l’activation immédiatement ; Enregistrer la conserve au redémarrage. Ne soufflez pas lors du passage en mode Souffle ni au démarrage.", "Übernehmen ändert die Aktivierung sofort; Speichern erhält sie nach dem Neustart. Beim Wechsel zu Atem und beim Start nicht blasen."],
  "Activation": ["Activación", "Activation", "Aktivierung"],
  "Touch": ["Contacto", "Contact", "Berührung"],
  "Breath": ["Soplo", "Souffle", "Atem"],
  "Layout inferred from the current fingering; save it to lock the layout.": ["Disposición inferida de la digitación actual; guárdala para fijarla.", "Disposition déduite du doigté actuel ; enregistrez-la pour la verrouiller.", "Belegung aus dem aktuellen Griff abgeleitet; zum Festlegen speichern."],
  "Gaita activation": ["Activación de gaita", "Activation de la gaita", "Gaita-Aktivierung"],
  "T2 touch": ["Contacto T2", "Contact T2", "T2-Berührung"],
  "Breath sensor": ["Sensor de soplo", "Capteur de souffle", "Blasdrucksensor"],
  "Apply activation": ["Aplicar activación", "Appliquer l’activation", "Aktivierung übernehmen"],
  "Release the breath sensor when switching to breath mode. Touch mode returns after restart.": ["Deja de soplar al activar el modo de soplo. Al reiniciar vuelve el modo táctil.", "Ne soufflez pas lors du passage en mode souffle. Le mode tactile revient au redémarrage.", "Beim Wechsel in den Blasmodus nicht blasen. Nach dem Neustart ist der Berührungsmodus wieder aktiv."],
  "Activation mode applied.": ["Modo de activación aplicado.", "Mode d’activation appliqué.", "Aktivierungsmodus übernommen."],
  "The chanter rejected that activation mode.": ["El puntero rechazó ese modo de activación.", "Le chanter a refusé ce mode d’activation.", "Die Spielpfeife hat den Aktivierungsmodus abgelehnt."],
  "Fingering changed, but tonic could not be refreshed: {detail}": ["Se cambió la digitación, pero no se pudo actualizar la tónica: {detail}", "Le doigté a changé, mais la tonique n’a pas pu être actualisée : {detail}", "Die Griffweise wurde geändert, aber der Grundton konnte nicht aktualisiert werden: {detail}"],
  "Original OpenPipe developer: Xulio Coira. OpenPipe 2026 continued by David Jacobs.": ["Desarrollador original de OpenPipe: Xulio Coira. OpenPipe 2026 continuado por David Jacobs.", "Développeur original d’OpenPipe : Xulio Coira. OpenPipe 2026 poursuivi par David Jacobs.", "Ursprünglicher OpenPipe-Entwickler: Xulio Coira. OpenPipe 2026 wird von David Jacobs weiterentwickelt."],
  "Changing language reloads the page. Reconnect your chanter with Connect MIDI after the reload. Continue?": ["Al cambiar el idioma, se recargará la página. Después, vuelve a conectar el puntero con Conectar MIDI. ¿Continuar?", "Le changement de langue recharge la page. Reconnectez ensuite le chanter avec Connecter MIDI. Continuer ?", "Beim Sprachwechsel wird die Seite neu geladen. Verbinde die Spielpfeife danach erneut über MIDI verbinden. Fortfahren?"],
  "Language": ["Idioma", "Langue", "Sprache"],
  "Automatic": ["Automático", "Automatique", "Automatisch"],
  "Connection": ["Conexión", "Connexion", "Verbindung"],
  "In Chrome or Edge, allow MIDI access and connect an OpenPipe 2026 chanter via USB MIDI (or ESP32 BLE MIDI).": ["En Chrome o Edge, permite el acceso MIDI y conecta un puntero OpenPipe 2026 por USB MIDI (o BLE MIDI en ESP32).", "Dans Chrome ou Edge, autorisez l’accès MIDI et branchez un chanter OpenPipe 2026 en USB MIDI (ou en BLE MIDI sur ESP32).", "Erlaube in Chrome oder Edge den MIDI-Zugriff und verbinde eine OpenPipe-2026-Spielpfeife per USB-MIDI (oder ESP32-BLE-MIDI)."],
  "Connect MIDI": ["Conectar MIDI", "Connecter MIDI", "MIDI verbinden"],
  "Chanter connected": ["Puntero conectado", "Chanter connecté", "Spielpfeife verbunden"],
  "MIDI device": ["Dispositivo MIDI", "Périphérique MIDI", "MIDI-Gerät"],
  "Choose a device": ["Selecciona un dispositivo", "Choisissez un périphérique", "Gerät auswählen"],
  "Waiting for a connection.": ["Esperando conexión.", "En attente de connexion.", "Warte auf Verbindung."],
  "Playing now": ["Nota actual", "Note jouée", "Gespielter Ton"],
  "Computer speaker": ["Altavoz del ordenador", "Haut-parleur de l’ordinateur", "Computerlautsprecher"],
  "🔇 Speaker muted": ["🔇 Altavoz silenciado", "🔇 Son coupé", "🔇 Lautsprecher stumm"],
  "🔊 Speaker on": ["🔊 Altavoz activado", "🔊 Son activé", "🔊 Lautsprecher an"],
  "Chanter tuning": ["Afinación del puntero", "Accord du chanter", "Stimmung der Spielpfeife"],
  "Drone note": ["Nota del bordón", "Note du bourdon", "Bordunton"],
  "Drone level": ["Volumen del bordón", "Volume du bourdon", "Bordunlautstärke"],
  "Show touched sensors": ["Mostrar sensores tocados", "Afficher les capteurs touchés", "Berührte Sensoren anzeigen"],
  "Touched sensors": ["Sensores tocados", "Capteurs touchés", "Berührte Sensoren"],
  "Toneholes/ Sensors": ["Agujeros / sensores", "Trous / capteurs", "Grifflöcher / Sensoren"],
  "Touch sensors": ["Sensores táctiles", "Capteurs tactiles", "Berührungssensoren"],
  "Connect your chanter first.": ["Conecta primero el puntero.", "Branchez d’abord le chanter.", "Schließe zuerst die Spielpfeife an."],
  "Connect your chanter first": ["Conecta primero el puntero", "Branchez d’abord le chanter", "Zuerst die Spielpfeife anschließen"],
  "Audio": ["Audio", "Audio", "Audio"],
  "Sample set in use:": ["Banco de sonidos en uso:", "Banque de sons active :", "Aktive Klangbank:"],
  "Sample set": ["Banco de sonidos", "Banque de sons", "Klangbank"],
  "Apply sample set": ["Aplicar banco de sonidos", "Appliquer la banque de sons", "Klangbank anwenden"],
  "Six-finger tonic": ["Tónica de seis dedos", "Tonique à six doigts", "Sechs-Finger-Grundton"],
  "Apply tonic": ["Aplicar tónica", "Appliquer la tonique", "Grundton anwenden"],
  "Apply drone": ["Aplicar bordón", "Appliquer le bourdon", "Bordunton anwenden"],
  "Reset tuning": ["Restablecer afinación", "Rétablir l’accord", "Stimmung zurücksetzen"],
  "Restores the active fingering’s default tonic and drone.": ["Restablece la tónica y el bordón predeterminados de la digitación activa.", "Rétablit la tonique et le bourdon par défaut du doigté actif.", "Stellt Grundton und Bordun der aktiven Griffweise wieder her."],
  "Independent drone tuning requires updated firmware.": ["La afinación independiente del bordón requiere firmware actualizado.", "L’accord indépendant du bourdon nécessite un micrologiciel à jour.", "Die unabhängige Bordunstimmung benötigt aktualisierte Firmware."],
  "Drone note applied.": ["Nota del bordón aplicada.", "Note du bourdon appliquée.", "Bordunton übernommen."],
  "Default tuning restored.": ["Afinación predeterminada restablecida.", "Accord par défaut rétabli.", "Standardstimmung wiederhergestellt."],
  "The chanter rejected that drone note.": ["El puntero rechazó esa nota del bordón.", "Le chanter a refusé cette note de bourdon.", "Die Spielpfeife hat den Bordunton abgelehnt."],
  "Reset to default tuning": ["Restablecer afinación", "Rétablir l’accord par défaut", "Standardstimmung wiederherstellen"],
  "Restores the active fingering’s default tuning and retunes the drone.": ["Restablece la afinación de la digitación activa y reajusta el bordón.", "Rétablit l’accord du doigté actif et réaccorde le bourdon.", "Stellt die Stimmung der aktiven Griffweise wieder her und stimmt den Bordun neu."],
  "Local audio only. USB MIDI pitches stay the same.": ["Solo afecta al audio local. Las notas USB MIDI no cambian.", "Audio local uniquement. Les notes USB MIDI restent identiques.", "Nur lokales Audio. Die USB-MIDI-Noten bleiben unverändert."],
  "Chanter tonic requires the current firmware for this board.": ["La tónica requiere el firmware actual de la placa.", "La tonique nécessite le micrologiciel actuel de cette carte.", "Der Grundton benötigt die aktuelle Firmware für diese Platine."],
  "Fingering": ["Digitación", "Doigté", "Griffweise"],
  "Chanter layout": ["Disposición del puntero", "Disposition du chanter", "Spielpfeifenbelegung"],
  "Choose a layout": ["Elige una disposición", "Choisissez une disposition", "Belegung wählen"],
  "Standard": ["Estándar", "Standard", "Standard"],
  "Save layout": ["Guardar disposición", "Enregistrer la disposition", "Belegung speichern"],
  "Layout selection requires firmware 26.3.9 or later.": ["La selección de disposición requiere firmware 26.3.9 o posterior.", "Le choix de disposition nécessite le micrologiciel 26.3.9 ou ultérieur.", "Die Belegungsauswahl benötigt Firmware 26.3.9 oder neuer."],
  "Choose and save the layout that matches your chanter.": ["Elige y guarda la disposición de tu puntero.", "Choisissez et enregistrez la disposition de votre chanter.", "Wähle und speichere die Belegung deiner Spielpfeife."],
  "Layout saved on the chanter.": ["Disposición guardada en el puntero.", "Disposition enregistrée sur le chanter.", "Belegung auf der Spielpfeife gespeichert."],
  "The chanter rejected that layout.": ["El puntero rechazó esa disposición.", "Le chanter a refusé cette disposition.", "Die Spielpfeife hat diese Belegung abgelehnt."],
  "The chanter could not save the layout.": ["El puntero no pudo guardar la disposición.", "Le chanter n’a pas pu enregistrer la disposition.", "Die Spielpfeife konnte die Belegung nicht speichern."],
  "Fingering chart": ["Tabla de digitación", "Tableau de doigté", "Grifftabelle"],
  "Fingering chart for {name}": ["Tabla de digitación de {name}", "Tableau de doigté pour {name}", "Grifftabelle für {name}"],
  "No chart is available for this fingering.": ["No hay una tabla disponible para esta digitación.", "Aucun tableau n’est disponible pour ce doigté.", "Für diese Griffweise ist keine Tabelle verfügbar."],
  "The fingering chart could not be loaded.": ["No se pudo cargar la tabla de digitación.", "Impossible de charger le tableau de doigté.", "Die Grifftabelle konnte nicht geladen werden."],
  "Open the chart at full size to see more detail.": ["Abre la tabla a tamaño completo para ver más detalles.", "Ouvrez le tableau en taille réelle pour voir plus de détails.", "Öffne die Tabelle in voller Größe für mehr Details."],
  "Active fingering": ["Digitación activa", "Doigté actif", "Aktive Griffweise"],
  "Startup preset": ["Ajuste de inicio", "Réglage au démarrage", "Startvorgabe"],
  "Choose a fingering": ["Selecciona una digitación", "Choisissez un doigté", "Griffweise auswählen"],
  "Apply": ["Aplicar", "Appliquer", "Anwenden"],
  "Save as startup preset": ["Guardar como ajuste de inicio", "Enregistrer pour le démarrage", "Als Startvorgabe speichern"],
  "Apply changes the playing preset immediately. Save remembers the applied preset after power-off.": ["Aplica el cambio inmediatamente. Guarda el ajuste para conservarlo al apagar.", "Le changement s’applique immédiatement. Enregistrez le réglage pour le conserver après extinction.", "Die Änderung gilt sofort. Speichere die Vorgabe, damit sie nach dem Ausschalten erhalten bleibt."],
  "Sensors used": ["Sensores utilizados", "Capteurs utilisés", "Verwendete Sensoren"],
  "OHMI Highland keeps its original five-pad sensor layout. For a seven-hole chanter, select OHMI Highland (7-hole).": ["OHMI Highland conserva su disposición original de cinco sensores. Para un puntero de siete agujeros, selecciona OHMI Highland (7-hole).", "OHMI Highland conserve sa disposition d’origine à cinq capteurs. Pour un chanter à sept trous, choisissez OHMI Highland (7-hole).", "OHMI Highland behält seine ursprüngliche Anordnung mit fünf Sensoren. Wähle für eine Spielpfeife mit sieben Löchern OHMI Highland (7-hole)."],
  "OHMI Highland (7-hole) uses T1 and holes 1–4 (E9, E10, E6, E7, E4); E5 is unused.": ["OHMI Highland (7-hole) usa T1 y los agujeros 1–4 (E9, E10, E6, E7, E4); E5 no se usa.", "OHMI Highland (7-hole) utilise T1 et les trous 1–4 (E9, E10, E6, E7, E4) ; E5 n’est pas utilisé.", "OHMI Highland (7-hole) verwendet T1 und die Löcher 1–4 (E9, E10, E6, E7, E4); E5 wird nicht verwendet."],
  "Firmware downloads and update": ["Descargas y actualización del firmware", "Téléchargements et mise à jour du micrologiciel", "Firmware-Downloads und Aktualisierung"],
  "Firmware downloads": ["Descargas de firmware", "Téléchargements du micrologiciel", "Firmware-Downloads"],
  "Board model": ["Modelo de placa", "Modèle de carte", "Platinenmodell"],
  "Download firmware": ["Descargar firmware", "Télécharger le micrologiciel", "Firmware herunterladen"],
  "Firmware update": ["Actualización del firmware", "Mise à jour du micrologiciel", "Firmware-Aktualisierung"],
  "Enter update mode": ["Activar modo de actualización", "Activer le mode de mise à jour", "Aktualisierungsmodus starten"],
  "Firmware and wiring on GitHub": ["Firmware y cableado en GitHub", "Micrologiciel et câblage sur GitHub", "Firmware und Verdrahtung auf GitHub"],
  "Choose your board": ["Selecciona la placa", "Choisissez votre carte", "Platine auswählen"],
  "MIDI and audio": ["MIDI y audio", "MIDI et audio", "MIDI und Audio"],
  "MIDI only": ["Solo MIDI", "MIDI uniquement", "Nur MIDI"],
  "MIDI + audio": ["MIDI + audio", "MIDI + audio", "MIDI + Audio"],
  "No audio module detected": ["No se detectó un módulo de audio", "Aucun module audio détecté", "Kein Audiomodul erkannt"],
  "Audio module detected, setup failed": ["Módulo de audio detectado, error de configuración", "Module audio détecté, échec de l’initialisation", "Audiomodul erkannt, Initialisierung fehlgeschlagen"],
  "Up to date": ["Actualizado", "À jour", "Aktuell"],
  "Newer than the available download": ["Más reciente que la descarga disponible", "Plus récent que le téléchargement disponible", "Neuer als der verfügbare Download"],
  "Update available ({version})": ["Actualización disponible ({version})", "Mise à jour disponible ({version})", "Aktualisierung verfügbar ({version})"],
  "Firmware {version}": ["Firmware {version}", "Micrologiciel {version}", "Firmware {version}"],
  "Firmware {version} · {status}": ["Firmware {version} · {status}", "Micrologiciel {version} · {status}", "Firmware {version} · {status}"],
  "Download {board} {version} · {mode} (.{ext})": ["Descargar {board} {version} · {mode} (.{ext})", "Télécharger {board} {version} · {mode} (.{ext})", "{board} {version} herunterladen · {mode} (.{ext})"],
  "Flash the merged BIN at address 0x0 using Espressif’s flasher.": ["Graba el BIN combinado en la dirección 0x0 con la herramienta de Espressif.", "Flashez le BIN fusionné à l’adresse 0x0 avec l’outil Espressif.", "Die zusammengeführte BIN-Datei mit dem Espressif-Flash-Tool an Adresse 0x0 schreiben."],
  "Copy the downloaded UF2 to RPI-RP2 once the board is in bootloader mode.": ["Copia el UF2 descargado a RPI-RP2 cuando la placa esté en modo de arranque.", "Copiez le fichier UF2 téléchargé sur RPI-RP2 lorsque la carte est en mode chargeur d’amorçage.", "Kopiere die heruntergeladene UF2-Datei im Bootloader-Modus auf RPI-RP2."],
  "Open the downloaded HEX in Teensy Loader and program the board in bootloader mode.": ["Abre el HEX descargado en Teensy Loader y programa la placa en modo de arranque.", "Ouvrez le fichier HEX dans Teensy Loader et programmez la carte en mode chargeur d’amorçage.", "Öffne die HEX-Datei in Teensy Loader und programmiere die Platine im Bootloader-Modus."],
  "Copy the {board} .uf2 file to the RPI-RP2 drive.": ["Copia el archivo .uf2 de {board} en la unidad RPI-RP2.", "Copiez le fichier .uf2 de {board} sur le volume RPI-RP2.", "Kopiere die .uf2-Datei für {board} auf das Laufwerk RPI-RP2."],
  "Program the {board} .hex file with Teensy Loader.": ["Programa el archivo .hex de {board} con Teensy Loader.", "Programmez le fichier .hex de {board} avec Teensy Loader.", "Programmiere die .hex-Datei für {board} mit Teensy Loader."],
  "Firmware default": ["Predeterminado del firmware", "Valeur par défaut du micrologiciel", "Firmware-Standard"],
  "Sensor display requires the current firmware.": ["La visualización de sensores requiere el firmware actual.", "L’affichage des capteurs nécessite le micrologiciel actuel.", "Die Sensoranzeige benötigt die aktuelle Firmware."],
  "Reading sensors…": ["Leyendo sensores…", "Lecture des capteurs…", "Sensoren werden gelesen…"],
  "Reading presets…": ["Leyendo ajustes…", "Lecture des réglages…", "Vorgaben werden gelesen…"],
  "Reading fingering presets from the chanter…": ["Leyendo las digitaciones del puntero…", "Lecture des doigtés du chanter…", "Griffweisen werden von der Spielpfeife gelesen…"],
  "Choose an OpenPipe MIDI device.": ["Selecciona un dispositivo MIDI OpenPipe.", "Choisissez un périphérique MIDI OpenPipe.", "Wähle ein OpenPipe-MIDI-Gerät."],
  "Identifying OpenPipe MIDI devices…": ["Identificando dispositivos MIDI OpenPipe…", "Identification des périphériques MIDI OpenPipe…", "OpenPipe-MIDI-Geräte werden erkannt…"],
  "Connect the chanter via USB MIDI or BLE MIDI on the ESP32.": ["Conecta el puntero por USB MIDI o BLE MIDI en el ESP32.", "Connectez le chanter en USB MIDI ou en BLE MIDI sur l’ESP32.", "Verbinde die Spielpfeife per USB-MIDI oder per BLE-MIDI am ESP32."],
  "MIDI output": ["Salida MIDI", "Sortie MIDI", "MIDI-Ausgang"],
  "Fingering {number}": ["Digitación {number}", "Doigté {number}", "Griffweise {number}"],
  "Sensors used by {name}": ["Sensores utilizados por {name}", "Capteurs utilisés par {name}", "Von {name} verwendete Sensoren"],
  "{label} on switch": ["{label} interruptor de activación", "{label} interrupteur de jeu", "{label} Spielschalter"],
  "{label} thumb": ["{label} pulgar", "{label} pouce", "{label} Daumen"],
  "Front hole {label}": ["Orificio delantero {label}", "Trou avant {label}", "Vorderes Griffloch {label}"],
  "{label} touched": ["{label} tocado", "{label} touché", "{label} berührt"],
  "{label} open": ["{label} abierto", "{label} ouvert", "{label} offen"],
  "T2 · ON": ["T2 · ACTIVAR", "T2 · MARCHE", "T2 · EIN"],
  "Default chanter tonic restored.": ["Se ha restablecido la tónica predeterminada.", "Tonique par défaut rétablie.", "Standardgrundton wiederhergestellt."],
  "Computer playback settings applied.": ["Se han aplicado los ajustes de reproducción del ordenador.", "Réglages de lecture sur l’ordinateur appliqués.", "Einstellungen für die Computerwiedergabe übernommen."],
  "Chanter tonic applied.": ["Tónica aplicada.", "Tonique appliquée.", "Grundton übernommen."],
  "Sample set applied.": ["Banco de sonidos aplicado.", "Banque de sons appliquée.", "Klangbank übernommen."],
  "Fingering applied.": ["Digitación aplicada.", "Doigté appliqué.", "Griffweise übernommen."],
  "Startup fingering saved.": ["Digitación de inicio guardada.", "Doigté de démarrage enregistré.", "Startgriffweise gespeichert."],
  "The chanter could not save the preset.": ["El puntero no pudo guardar el ajuste.", "Le chanter n’a pas pu enregistrer le réglage.", "Die Spielpfeife konnte die Vorgabe nicht speichern."],
  "The chanter rejected that audio tonic.": ["El puntero rechazó esa tónica.", "Le chanter a refusé cette tonique.", "Die Spielpfeife hat den Grundton abgelehnt."],
  "The chanter rejected that sample set.": ["El puntero rechazó ese banco de sonidos.", "Le chanter a refusé cette banque de sons.", "Die Spielpfeife hat die Klangbank abgelehnt."],
  "The chanter rejected update mode.": ["El puntero rechazó el modo de actualización.", "Le chanter a refusé le mode de mise à jour.", "Die Spielpfeife hat den Aktualisierungsmodus abgelehnt."],
  "The chanter rejected that fingering.": ["El puntero rechazó esa digitación.", "Le chanter a refusé ce doigté.", "Die Spielpfeife hat die Griffweise abgelehnt."],
  "No reply. Select the OpenPipe MIDI port and check that the updated firmware is installed.": ["Sin respuesta. Selecciona el puerto MIDI OpenPipe y comprueba el firmware.", "Aucune réponse. Sélectionnez le port MIDI OpenPipe et vérifiez le micrologiciel.", "Keine Antwort. Wähle den OpenPipe-MIDI-Port und prüfe die Firmware."],
  "MIDI device changed.": ["Ha cambiado el dispositivo MIDI.", "Le périphérique MIDI a changé.", "Das MIDI-Gerät wurde gewechselt."],
  "Web MIDI is unavailable here. Open the HTTPS page in desktop Chrome or Edge.": ["Web MIDI no está disponible aquí. Abre la página HTTPS en Chrome o Edge de escritorio.", "Web MIDI est indisponible ici. Ouvrez la page HTTPS dans Chrome ou Edge sur ordinateur.", "Web MIDI ist hier nicht verfügbar. Öffne die HTTPS-Seite in Chrome oder Edge am Computer."],
  "Allow SysEx MIDI access in the browser and try again.": ["Permite el acceso MIDI SysEx en el navegador y vuelve a intentarlo.", "Autorisez l’accès MIDI SysEx dans le navigateur et réessayez.", "Erlaube den MIDI-SysEx-Zugriff im Browser und versuche es erneut."],
  "Could not open MIDI. {detail}": ["No se pudo abrir MIDI. {detail}", "Impossible d’ouvrir MIDI. {detail}", "MIDI konnte nicht geöffnet werden. {detail}"],
  "Enter firmware update mode? The chanter will stop playing and disconnect from MIDI.": ["¿Activar el modo de actualización? El puntero dejará de sonar y se desconectará de MIDI.", "Activer le mode de mise à jour ? Le chanter cessera de jouer et se déconnectera de MIDI.", "Aktualisierungsmodus starten? Die Spielpfeife verstummt und trennt die MIDI-Verbindung."],
  "Update mode requested. {instructions}": ["Modo de actualización solicitado. {instructions}", "Mode de mise à jour demandé. {instructions}", "Aktualisierungsmodus angefordert. {instructions}"],
  "Could not load the sample banks.": ["No se pudieron cargar los bancos de sonidos.", "Impossible de charger les banques de sons.", "Die Klangbanken konnten nicht geladen werden."],
};
const supportedLanguages = ["en", "es", "fr", "de"];
const languageKey = "openpipe-configurator-language";
let languageChoice = new URLSearchParams(location.search).get("language");
if (!supportedLanguages.includes(languageChoice) && languageChoice !== "auto") {
  try { languageChoice = localStorage.getItem(languageKey); } catch {}
}
const language = supportedLanguages.includes(languageChoice) ? languageChoice :
  (navigator.languages || [navigator.language]).map(tag => (tag || "").toLowerCase().split("-")[0])
    .find(code => supportedLanguages.includes(code)) || "en";

function tr(message, values = {}) {
  const translated = translations[message]?.[supportedLanguages.indexOf(language) - 1] ?? message;
  return translated.replace(/\{(\w+)\}/g, (placeholder, key) => values[key] ?? placeholder);
}

document.documentElement.lang = language;
for (const element of document.querySelectorAll("[data-i18n]")) {
  element.textContent = tr(element.textContent);
}
for (const element of document.querySelectorAll("[aria-label]")) {
  element.setAttribute("aria-label", tr(element.getAttribute("aria-label")));
}
const languageSelect = document.getElementById("language-choice");
const initialLanguageChoice = supportedLanguages.includes(languageChoice) ? languageChoice : "auto";
languageSelect.value = initialLanguageChoice;
languageSelect.addEventListener("change", () => {
  if (!document.getElementById("firmware").hidden && !window.confirm(tr("Changing language reloads the page. Reconnect your chanter with Connect MIDI after the reload. Continue?"))) {
    languageSelect.value = initialLanguageChoice;
    return;
  }
  try { localStorage.setItem(languageKey, languageSelect.value); } catch {}
  const url = new URL(location.href);
  url.searchParams.set("language", languageSelect.value);
  // Use a fresh page URL when changing language rather than reusing a cached language page.
  url.searchParams.set("ui", "26.2.6-midi-identification");
  location.replace(url);
});

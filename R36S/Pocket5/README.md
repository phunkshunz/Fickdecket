# PHKNZ DJ pocket 5 • ArkOS R36S

Testversion. Prova på en konsol innan du ändrar den andra. Säkerhetskopiera systemkortet. PHKNZ-Enable ändrar ArkOS startskript. Uppdateringen av själva spelaren gör det inte.

## Mac utan Pixel

Packa upp hela zippen. Behåll PHKNZ-Mac.command bredvid Mac-mappen. Dubbelklicka i Finder. Det är ett läsbart, osignerat Bash-skript med AppleScript-dialoger. Om macOS stoppar dubbelklick, granska skriptet och öppna Terminal, skriv bash följt av mellanslag, dra in PHKNZ-Mac.command och tryck Retur. Terminalen tar emot bekräftelse och SSH-lösenord. Inga lösenord sparas av verktyget.

Anslut R36S till samma hemnät som Macen. Prova befintlig USB-C-hubb i OTG med nätverkskabel till hemroutern. Om ArkOS känner igen nätkortet, se Options → Network Info. Välj Options → Enable Remote Services. Starta Mac-verktyget, välj SSH och ange IP utan /24. Använd kontot ark. Kontrollera värdnyckeln vid första anslutning. Använd bara betrott lokalt nät. Tjänsten behöver normalt aktiveras igen efter omstart. Välj /roms eller /roms2 efter var ports finns. Vanlig USB-C mellan Mac och R36S kräver ett fungerande USB-nät på konsolen. Paketet aktiverar inget sådant.

Alternativt välj monterat EASYROMS och peka på volymen med mappen ports. Hämta loggar sparar en fil i Hämtade filer. Installera rev 5 kräver JA och överför bara programfiler, kontrollerar SHA-256 och sparar tidigare filer i ports/.phknz-backup-*. Avsluta spelaren först. Avbryt inte överföringen. Vid avbrott kan installationen behöva köras igen. För återgång till tidigare app, kopiera säkerhetskopians innehåll tillbaka till ports. ArkOS nästa start gäller tills du väljer Återuppta DJ-läge. Verktyget styr startläge och installation, inte liveuppspelning. I DJ-läge, pausa och håll START + SELECT fem sekunder för ArkOS.

## Direkt installation utan Mac-verktyget

Slå ihop ports med kortets ports. Ersätt aldrig hela mappen. Behåll egen pad.conf, data och musik. Packa inte upp Mac eller RESET i ports. Kör FickdecketSolo först och kontrollera att ljud och knappar fungerar.

## Frivillig autostart

Starta PHKNZ-Enable i Ports en gång och läs resultatet. Starta om normalt. Kräver standardfilen /usr/bin/emulationstation/emulationstation.sh med Bash, skrivåtkomst eller sudo utan lösenord, användaren ark och monterad /roms eller /roms2. Stäng av Quick Mode innan test. En kopia av originalet sparas med ändelsen .phknz-original. En markerad sektion startar spelaren en gång per systemstart, sedan fortsätter ArkOS. Vid fel eller avbruten körning kan autostart pausas. Kör Enable igen efter felsökning.

Nödutgång utan verktyg: skapa en tom ARKOS.TXT på BOOT eller EASYROMS. Ta bort den för att återuppta. PHKNZ-Restore tar bort startsektionen och försöker återställa de tre ljudvalen. Kontrollera START → Sound Settings om menyn skriver tillbaka sina inställningar. Vid behov slå av Frontend Music, Enable Navigation Sounds och Enable Video Audio. Mastervolymen ändras inte. Återställ innan en större ArkOS-uppdatering. Felrapporter finns i ports/PHKNZ. Vid startfel, kontrollera även FickdecketSolo/log.txt.

## Valfri logga och skydd

Kopiera originalet BOOT/logo.bmp till säker plats. Byt bara den filen mot BOOT/logo.bmp i paketet om din konsol använder samma bildformat 640 × 480, 24-bit BMP. Återställ genom att kopiera tillbaka originalet. Inga ändringar av boot.ini, kernel eller DTB.

RESET/guard.stl är en prototyp med 13 × 8 mm yttermått, 7 mm fri bredd, 3 mm fritt djup och 1,8 mm hål. Mät först. Justera guard.scad i OpenSCAD vid behov. Skriv ut platta taket mot bädden. Fäst endast fötterna med tunn dubbelhäftande tejp. Testa med avstängd konsol. Montera inte om RESET kan tryckas in när skyddet belastas eller om POWER blockeras.

## MIDI

S2 MK1 använder befintligt experimentellt HID-stöd. Launch Control original och XL 3 upptäcks via Linux ALSA raw MIDI, första läsbara port per kort, upp till åtta kort. Använd XL 3 i vanligt MIDI-/Custom-läge. Namnet beror på vad drivrutinen rapporterar. START → R2 → Button & MIDI mapping → välj funktion → X och rör reglaget. B sparar. Gemensam MIDI Learn-tabell. Välj olika kanaler vid överlappande CC. Inga nya fabriksmallar eller LED-profiler. Bara lokala spelaren styrs. Hubben måste ha lediga dataportar och tillräcklig ström.

Källkod för spelaren: använd Solo-source.zip från revision 4 (7b8b3771623fadb4a8df0a2a36b8f503bea39b9d) och ersätt src/mapping.c med Source/mapping.c. Originallicenser ligger i ports/FickdecketSolo. Bygginstruktioner finns i CONTROLS.md. Testat i Linux, simulerade MIDI-enheter och ARM64 användaremulering. Ingen fysisk verifiering av kort, konsoler, kontroller eller macOS.

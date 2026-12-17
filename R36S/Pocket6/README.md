# PHKNZ DJ pocket 6 • USB & ljudtest

Uppdatering för en redan fungerande Pocket 5. Börja med spelaren där hubben sitter. Ingen ändring av BOOT, autostart, musik, pad.conf eller sparade inställningar.

Pausa och håll SELECT + START i fem sekunder. Använd PHKNZ-Mac.command ur det nya paketet med Mac-mappen bredvid. Välj SSH om ArkOS redan är anslutet och Remote Services är igång. Alternativt välj monterat EASYROMS. Välj Installera rev 6. Programfilen säkerhetskopieras i ports/.phknz-backup-*. Verktyget är ett osignerat Bash-skript med AppleScript-dialoger. Manuell installation går också bra. Säkerhetskopiera och ersätt endast ports/FickdecketSolo/decks4all.aarch64. För återgång, kopiera tillbaka tidigare programfil. Starta FickdecketSolo igen. Kör inte Enable på nytt.

Tryck START, R2 och välj USB & ljudtest med A. Upp och ner bläddrar. B går tillbaka. Vänta ett par sekunder. MIDI visar kanal, CC eller not och värde. S2 HID visar ändrade knappar, rattar och jog. Testa PLAY och en ratt på kontrollern. Medan sidan visas stoppas nya MIDI-noter, CC och S2-reglage från att styra låten. Tidigare hållna knappar kan släppas. Pausa före diagnostik.

USB visar enheter som Linux har identifierat. Bara hubben syns betyder att systemet ännu inte visar någon annan USB-enhet. Ett namn på USB-raden är inte bevis på fungerande MIDI. MIDI IN eller S2 HID öppet innebär att appen öppnat porten. Ljud ut visar SDL:s uppspelningsenheter, Master visar den aktiva utgången. Ljudkort i ALSA kan även sakna uppspelningskanaler. Listan uppdateras varje sekund och visar bland annat åtkomstfel och ljud- eller HID-gränssnitt utan ansluten drivrutin. Inget ändras i Linux. Ingen mätning av faktisk USB-ström eller spänning. Diagram och skärmdumpar från emulator visar inte din egen hårdvara.

Källkod: utgå från Solo-source.zip i R36S/Solo i commit 7b8b3771623fadb4a8df0a2a36b8f503bea39b9d och ersätt motsvarande filer i src med Source. Bygg som för Solo med Zig och SDL2. Decks4All av Kim Schultz, GPL-3.0-or-later. Provad med ARM64-emulering och simulerade enheter under Linux. Fysisk ArkOS, S2, Novation och macOS återstår att verifiera.

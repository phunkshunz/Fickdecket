# Fickdecket Solo för R36S

Decks4All 1.5.7 med lokala kontroller, en spelare per konsol. Testversion för ARM64, PortMaster, glibc 2.29+ och SDL2 2.0.18+. Inte provad på fysisk R36S.

Installera samma FickdecketSolo.zip på båda. Packa upp FickdecketSolo.sh och FickdecketSolo bredvid varandra i ports på spelkortet. Lägg låtar på varje kort i music bredvid ports. Starta FickdecketSolo under Ports. Logg finns i FickdecketSolo/log.txt.

## Spelarvy

| Knapp | Lokal funktion |
|---|---|
| A / B | Spela eller pausa / Cue |
| X / Y | Sync på följaren / automatisk loop på eller av |
| L1 / R1 | Sätt loopens start / slut |
| L2 / R2 | Halvera / dubbla looplängden |
| ↑ / ↓ | +0,1 / −0,1 BPM. Håll för repetition från 0,5 s, snabbare efter 1,5 och 3 s. Kräver beatgrid och avstängd sync. |
| ← / → | Takthopp bakåt / framåt |
| Vänster spak | Sidled för jog eller sökning i paus. Höjdled för effekter som kan dämpa ljudet helt. |
| Höger spak | Sidled för grovtempo, höjdled för lokal kanalvolym |
| START | Kort tryck öppnar låtlistan |
| SELECT + ← / → | Halvera / dubbla takthopp |
| SELECT + Y | Återgå till föregående loop eller lämna loopen |
| SELECT + L1 / R1 | Kvantisering / tonartslås |
| START + ← ↑ ↓ → | Hot cues 1–4 |
| START + Y X B A | Hot cues 5–8 |

I låtlistan väljer ↑ ↓ låt och L1/R1 bläddrar sidvis. A eller Y laddar, B eller START går tillbaka. En spelande låt är skyddad mot inladdning. R2 öppnar inställningar.

## Två enheter

Single Deck Multiplayer är förvalt och låst. Använd samma privata lokala nätverk. Öppna START → R2 → Sync over WiFi. Välj Player A respektive B, samma Session och CONNECT på båda. Tillåt UDP 46820 och 46821 mellan spelarna. Använd separata ljudutgångar till varsin mixerkanal. Inget ljud eller musikbibliotek delas. X på följaren kräver anslutning och analyserade låtar. När sync är aktiv följer tempot ledaren.

Håll SELECT + START i fem sekunder för att avsluta. Släpp för att avbryta. FN-lagret kräver fyra sekunder om knappen rapporteras som KEY_FN. ArkOS-genvägar, fysisk reset och strömknappar omfattas inte. Prova alla knappar, nätverk och ljud före spelning. Vanliga spelkontroller inklusive paus och cue reagerar direkt.

## Källkod

GPLv3. Applicera solo.patch med git apply på [Decks4All](https://github.com/kimschultzdev/decks4all/tree/156c02ab85ed9bac9112ced0385baf60ac139557). Kör make port med Zig 0.13.0 utan aarch64-linux-gnu-gcc. Byt namnen decks4all.sh och decks4all i paketet till FickdecketSolo.sh och FickdecketSolo. Behåll binärens namn. Ersätt CONTROLS.md med den här filen. Solo-source.zip innehåller ändrad källkod. Hämta SDL2-länkbiblioteket i cross/lib från samma revision vid ombygge.

## Revision 2 • ArkOS

Packa upp båda objekten direkt i ports. Byt ut startskriptet och programfilerna om du uppdaterar. Säkerhetskopiera befintlig mapp först och behåll data och egen musik. Låtar kan också ligga i FickdecketSolo/music. Använd gärna uppdaterat PortMaster för knappmappning.

Om starten misslyckas, se FickdecketSolo/log.txt eller ports/FickdecketSolo-error.txt. Vid saknad logg, kontrollera först att skriptet syns i Ports och ligger bredvid programmappen. Loggen visar versionsnummer, ljud, skärm och avslutskod. SDL2 2.28.5 medföljer som reserv. Vid behov kan du lägga en enda rad i FickdecketSolo/pad.conf med SOLO_SDL=bundled för att tvinga reservbiblioteket eller SOLO_SDL=system för att testa systembiblioteket. Radera raden för automatisk kontroll. OD2_PAD_DEBUG=1 visar knappkoder.

Paketet använder SDL2 från projektets cross/lib med borttagen felsökningsinformation. Vid eget bygge kopieras libSDL2-2.0.so.0 till FickdecketSolo/libs med LICENSE-SDL2.txt från cross.
## Revision 3 • större text

[Ladda ner Fickdecket Solo för R36S](https://raw.githubusercontent.com/phunkshunz/Fickdecket/r36s-live/R36S/Solo/FickdecketSolo.zip) · [Knappguide i PDF](Fickdecket-Solo.pdf)

För uppdatering räcker det att byta ut FickdecketSolo/decks4all.aarch64 på båda korten. Behåll mappen data och pad.conf. Starta om programmet. Välj START → R2 → Layout → Text size. Från översta raden i Layout når du Text size med två tryck uppåt. Välj NORMAL, STOR eller EXTRA STOR med vänster/höger. B sparar valet. Extra stor används första gången med denna revision. Bildytorna är 800 × 600, 720 × 540 och 640 × 480, alla visas på 640 × 480. I de större lägena har låtnamnen fått omslagens plats. Knappmappningen är oförändrad.

PDF-sida 3 är ett förslag, gemensam ljudingångsmix och vidarebefordran av MIDI ingår inte. MIDI Learn finns via R2 → Button & MIDI mapping → välj funktion → X. B sparar.

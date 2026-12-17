# PHKNZ DJ pocket • R36S • rev 4

[Hämta hela paketet](https://raw.githubusercontent.com/phunkshunz/Fickdecket/r36s-live/R36S/Solo/FickdecketSolo.zip) · [ABOUT](ABOUT.md) · [Spelarvy](player.png)

Bygger på Kim Schultz Decks4All 1.5.7. ARM64-testversion för ArkOS med SDL2. Testad i emulering. Kontrollera knappar och ljud på hårdvaran före spelning.

Säkerhetskopiera först. Slå ihop mappen med ports/FickdecketSolo och ersätt också ports/FickdecketSolo.sh på båda korten. Behåll data, music och egen pad.conf. Startnamnet i Ports kan fortfarande vara FickdecketSolo. Lägg låtar i music bredvid ports.

## Nytt i spelaren

SELECT + L2 sänker och SELECT + R2 höjer med 0,01 BPM. Håll SELECT först. Håll sedan axelknappen för acceleration. ↑ och ↓ ändrar 0,10. Stäng av SYNC först. Kräver analyserat beatgrid och tillräckligt tempoomfång. Samma BPM garanterar inte samma fas.

START → R2 → Layout → PHKNZ display växlar NIGHT och DAY. Under Layout finns också Text size och DJ LOCK. B sparar. Låset är på från början och spärrar avslut samt byte av ljudutgång och monoläge under uppspelning. Paus och cue fungerar direkt. Pausa före avslut. RESET är fortfarande fysisk.

Rött vid högst 30 sekunder kvar av spåret utanför loop. Fyra segment följer beatgrid. Batterivarning vid 15 % eller lägre. --% betyder att systemet saknar batterivärde.

## Hörlurar

START → R2 → Audio routing & headphone cue. Välj Output mode = STEREO MASTER och Master channel = STEREO. SPLIT CUE delar avsiktligt upp uttaget i två monokanaler. Kopiera Stereo-L-R.wav från programmappen till musikbiblioteket och testa med låg volym. Först vänster två sekunder, sedan höger två sekunder. Om båda hörs i båda öronen, testa ett annat par stereohörlurar direkt i uttaget utan adapter och jämför med USB-ljudkort.

Speaker (restart) → OFF NEXT START. Spara med B, avsluta och öppna igen. SYSTEM återgår till systemets beteende efter omstart av appen. Kräver amixer och en separat högtalarbrytare på ALSA-kort 0 (PHKNZ_CARD kan ändras i pad.conf). UNAVAILABLE innebär att högtalaren kan vara på. Skriptet återställer brytaren vid normal avslutning. Kontrollera ljudet efter omstart.

## Traktor Kontrol S2 MK1 • experimentell HID

Anslut via strömförsörjd USB OTG till en R36S. En värd åt gången. Kontrollen ska vara i HID-läge. Linux behöver läsrätt på /dev/hidraw för 17cc:1101. Spelarroll A använder vänster sida och B höger. Ingen vidarebefordran till andra enheten. Båda använder lokala knappar som tidigare.

PLAY, CUE, SYNC, fyra hot cues i vald bank, IN/OUT, höger loopratt (tryck och vrid), jog för tillfällig fartjustering, tempo, kanalvolym och tre EQ-band. För reglagen förbi aktuellt värde för att ta över. Stäng låtlista och menyer först. Ingen styrning av lampor, crossfader eller S2-ljudkort ingår. Vanliga MIDI-enheter har kvar MIDI Learn under Button & MIDI mapping → X. [Referens för HID-fälten från Mixxx](https://github.com/mixxxdj/mixxx/blob/main/res/controllers/Traktor-Kontrol-S2-MK1-hid-scripts.js).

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

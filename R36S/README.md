# Fickdecket Live för R36S • testversion

Decks4All 1.5.7, ARM64, PortMaster. Anpassad 2026-12-17. Kräver glibc 2.29 eller senare och SDL2 med SDL_RenderGeometry (2.0.18+). Ej testad på fysisk R36S. Skärmen följer systemets läge med 640 × 480 som reservvärde.

Packa upp FickdecketLive.zip. Kopiera FickdecketLive.sh och mappen FickdecketLive till ports på spelkortet. Lägg låtar i music bredvid ports. Starta från Ports och välj Double Deck i Layout. Vid problem se FickdecketLive/log.txt. Originalinstallationen ligger kvar separat.

## Double Deck i spelarvyn

| Funktion | A | B |
|---|---|---|
| Spela/pausa | X | A |
| Cue | Y | B |
| Sync | L1 | R1 |
| Automatisk loop på/av | L2 | R2 |
| Markera loopstart | håll START + L1 | håll START + R1 |
| Markera loops slut | håll START + L2 | håll START + R2 |
| Halvera loop | SELECT + L2 | SELECT + R2 |
| Dubbla loop | SELECT + L1 | SELECT + R1 |

Tryck först ned START, tryck sedan kort på bakknappen. Släpp START mellan markeringarna om du vill. Dessa fyra kombinationer ersätter stämkontrollerna i spelarvyn och har företräde framför egen mappning. Övriga vyer har egna kommandon. START öppnar låtlistan.

## Skydd och begränsningar

Håll SELECT + START i fem sekunder för att avsluta. Släpp tidigare för att avbryta. Escape och SDL_QUIT avslutar inte direkt. Programmets FN-lager aktiveras efter fyra sekunder om FN rapporteras som KEY_FN. Långtryck för att ta bort en enskild hot cue i editorn är fyra sekunder. Vanliga spelkontroller som paus och cue reagerar direkt. Testa allt utan publik först. Kontrollera särskilt FN, ljud och knappmappning. ArkOS kan fånga knappar före programmet. Fysisk reset, ström, vila och externa systemkommandon skyddas inte.

## Källkod

[Decks4All](https://github.com/kimschultzdev/decks4all/tree/156c02ab85ed9bac9112ced0385baf60ac139557), GPLv3, med ändringar i live.patch. Bygg från den revisionen med git apply live.patch och make port med Zig 0.13.0 utan installerad aarch64-linux-gnu-gcc. Byt namn på decks4all.sh och katalogen decks4all till FickdecketLive.sh och FickdecketLive. Behåll binärens namn.

## Finjustera speltempot i Double Deck

Håll START först. Tryck ← eller → för −0,1 eller +0,1 BPM på A. Tryck ↓ eller ↑ för −0,1 eller +0,1 BPM på B. Håll riktningen i minst 0,5 s för repetition. Hastigheten ökar efter 1,5 s och 3 s. Släpp riktningen eller START för att stoppa. Kräver analyserat BPM och avstängd SYNC på valt däck. Ändrar inte låtens sparade beatgrid.

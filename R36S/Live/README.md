# PHKNZ DJ MIXER · ArkOS · Live 4 · R36S

Två spelare på samma konsol. Byggd för R36S 640 × 480, Linux ARM64 med glibc 2.29 eller senare och PortMaster. Vyn är alltid aktiv. Låtlistan öppnas i helskärm. Pausa och håll START + SELECT fem sekunder för att gå från Pocket till ArkOS.

![Spelarvyn i ARM-testet](Live.png)

## Kom igång

1. Packa upp [PHKNZ-Live.zip](PHKNZ-Live.zip). Lägg **PHKNZ-Live.sh** och mappen **PHKNZ-Live** bredvid varandra i **EASYROMS/ports/**. Lämna BOOT och Pocket som de är.
2. Lägg två låtar i **EASYROMS/music/**. Starta **Ports → PHKNZ-Live**. Om den hoppar tillbaka till menyn finns startloggen i PHKNZ-Live/log.txt.
3. START öppnar låtlistan. Välj med styrkorset. Y laddar A och A laddar B. START stänger listan. X spelar A och A spelar B i spelarvyn.
4. Öppna listan och tryck R2 för inställningar. **Layout → Text size** har NORMAL, STOR och EXTRA STOR. Extra stor är förvalt. B sparar och går tillbaka.
5. Stäng av SYNC för manuell tempojustering. Upp/ned ändrar A och höger/vänster ändrar B. Håll SELECT samtidigt för 0,01 BPM. Håll riktningen för snabbare ändring.

## Launch Control original MK1

Anslut till konsolens USB-värdport med datakabel. Prova Factory Template 1. Öppna USB & ljudtest och rör en ratt. Stäng testet för att styra spelarna.

| Från vänster | A1 | A2 | A3 | A4 | B1 | B2 | B3 | B4 |
|---|---|---|---|---|---|---|---|---|
| Övre | Gain | High | Mid | Low | Low | Mid | High | Gain |
| Nedre | Track | BPM | Loop | Vol | Vol | Loop | BPM | Track |
| Pads | Play | Loop | Sync | Kill low | Kill low | Sync | Loop | Play |

BPM behöver först registrera mittläget efter anslutning. Vrid till mitten och sedan förbi dödzonen (MIDI 51–77). Efter 300 ms ändras tempot i steg om 0,01 BPM. Större utslag ger snabbare ändring. Centrera för att stanna. Vid SYNC är manuell ändring spärrad.

VOL följer första rattrörelsen direkt och kan därför hoppa i nivå. Börja med låg förstärkarvolym. LOOP väljer längd. Paden startar och stoppar loopen. TRACK bläddrar utan att ladda.

TRACK rullar snabbare längre från mitten. Centrera för att stanna. Vänster/höger laddar A/B från listan. En spelande kanal är spärrad för laddning. Upp/ned växlar hörlurslyssning A/B. LOOP går från 1/8 till 32 slag med 4 i mitten. Vid PICKUP vrider du mot visat värde tills ratten tar över. Sänk först volymen på förstärkaren.

## AUDIO 8 DJ

Testa först med intern stereo. Koppla sedan kort och kontroll till en strömförsörjd USB-hubb på OTG-porten. Välj Audio routing & headphone cue och välj kortet som Master output om det syns. Separat förlyssning kräver att Linux har en fungerande drivrutin för kortet och att ljudsystemet kan öppna fyra kanaler. Testa fyrkanalsläget på låg volym och kontrollera vilka fysiska utgångar som får master respektive cue före spelning. Vanlig stereo ger ingen separat cue.

ARM-bygget har provkörts i QEMU med testmusik och simulerade MIDI-kommandon har testats separat. USB, lampor, fysisk ljudrouting och realtidsprestanda återstår att verifiera på hårdvaran.

Tack till Kim Shultz för grunden till projektet. PHKNZ DJ av Phunkshunz AUDIO. [Källkod och licenser](PHKNZ-Live-source.zip)

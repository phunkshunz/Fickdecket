# PHKNZ DJ pocket 7

En R36S. Två däck. Traktor Kontrol S2 MK1 som kontroller och ljudkort.

## Koppla in

1. S2:ans nätadapter i vägguttaget (den går utan, men lampor och hörlurar blir svaga).
2. S2:ans USB-kabel i R36S-porten märkt **OTG** (adapter USB-B till USB-C).
3. Laddare i R36S-porten märkt **DC**. Då laddas den medan du spelar.
4. Högtalare i S2:ans MAIN OUT. Hörlurar fram på S2:an.
5. Starta **Ports → PHKNZ-DJ-pocket**.

Appen hittar S2:an själv. Master hamnar i MAIN OUT, förlyssning i hörlurarna.
Rutan visar **S2: MASTER + HEADPHONES** när allt sitter rätt.

## S2:an

| Del | Gör |
|---|---|
| PLAY | Spela / pausa |
| CUE | CDJ-cue (håll för att lyssna) |
| SYNC | Synka till andra däcket |
| SHIFT + SYNC | Keylock av/på |
| Jog | Knuffa takten |
| SHIFT + jog | Tempo ±0,01 BPM |
| Pitchfader | Tempo. Tar över när fadern når nuvarande läge |
| RESET | Tempo till 0 |
| Pad 1–4 | Hot cue (tom pad = sätt, satt pad = hoppa) |
| SHIFT + pad | Radera hot cue |
| Vänster loopratt | Takthopp. SHIFT + vrid = ändra hopplängd |
| Vänster loopratt tryck | Quantize av/på |
| Höger loopratt | Looplängd halva / dubbla |
| Höger loopratt tryck | Loop av/på. SHIFT + tryck = reloop |
| IN / OUT | Manuell loop |
| GAIN-ratt | Gain ±0,5 dB per klick. Tryck = 0 dB |
| HI / MID / LOW | EQ. Mitten = 0 dB, botten = helt borta |
| SAMPLES | LOW KILL av/på (basbyte) |
| FX-ratt 1 | Filter. Vänster = lågpass, höger = högpass, mitten = av |
| FX-knapp 1 | HPF-lås av/på |
| Kanalfader | Volym |
| CUE (kanal) | Hörlursförlyssning av/på |
| CUE MIX | Blanda cue och master i lurarna |
| Browse-ratt | Öppna låtlistan och bläddra. SHIFT = 5 rader i taget |
| Browse tryck | Öppna mapp / stäng listan. SHIFT + tryck = mapp upp |
| LOAD A / B | Ladda vald låt. Ett spelande däck laddas aldrig över |
| Crossfader | Av. Båda däcken går fullt (ändra i pad.conf) |
| MAIN / CUE VOL | Volym direkt i S2:ans hårdvara |

Lamporna visar PLAY, CUE, SYNC, hot cues, loop, förlyssning och VU-mätare.

## Om något strular

- **Inget händer när du rör S2:an:** START → R2 → **USB & ljudtest**. Står det *S2 HID öppen*? Ta en bild och skicka.
- **Inget ljud i S2:an:** samma testsida. Syns S2:an under *Ljud ut*?
- **Pitchfadern går baklänges:** ta bort `#` före `PHKNZ_S2_PITCH_INVERT=1` i pad.conf.
- **Fel lampor tänds:** ta bort `#` före `PHKNZ_S2_LED_SHIFT=0` i pad.conf.
- Logg: `PHKNZ-DJ-pocket/log.txt`.

Avsluta: pausa, håll SELECT + START i fem sekunder.

## Launch Control MK1 (reserv)

Fungerar som förut (Factory Template 1). Ljudet går då ur R36S:ens egen
hörlursutgång, utan separat förlyssning.

---
Byggd på decks4all av Kim Schultz (GPL-3.0-or-later). PHKNZ DJ av Phunkshunz AUDIO.

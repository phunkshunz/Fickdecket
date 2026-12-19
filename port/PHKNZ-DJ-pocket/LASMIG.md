# PHKNZ DJ pocket 9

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
| FX-ratt 2 | Resonans på filtret (botten = mjukt, toppen = skrikigt) |
| FX-ratt 3 | Eko. Botten = av |
| FX-knapp 1 | HPF-lås av/på |
| FX-knapp 2 | Ekots längd: 3/4 → 1/2 → 1 → 1/4 takt |
| FX-knapp 3 | **REC**: tryck = börja spela in. SHIFT + tryck = stoppa och spara |
| Kanalfader | Volym |
| CUE (kanal) | Hörlursförlyssning av/på |
| CUE MIX | Blanda cue och master i lurarna |
| Browse-ratt | Öppna låtlistan och bläddra. SHIFT = 5 rader i taget |
| Browse tryck | Öppna mapp / stäng listan. SHIFT + tryck = mapp upp |
| LOAD A / B | Ladda vald låt. Ett spelande däck laddas aldrig över |
| SHIFT + LOAD | Sortera låtlistan **PASSAR IHOP** (av/på) |
| Crossfader | Av. Båda däcken går fullt (ändra i pad.conf) |
| MAIN / CUE VOL | Volym direkt i S2:ans hårdvara |

Lamporna visar PLAY, CUE, SYNC, hot cues, loop, förlyssning, eko, REC och VU-mätare.

## Två konsoler: master + slav (nytt i version 9)

Mastern spelar **båda** däcken och allt ljud, och S2:an sitter på den. Slaven är "dum":
den visar däck B och styr det på mastern. Däcken kan aldrig glida isär, allt spelas i mastern.
Bygger på decks4all 1.6.1 (två enheter med delat bibliotek).

1. Öppna `PHKNZ-DJ-pocket/pad.conf` på båda korten.
2. Master-kortet: ta bort `#` före `PHKNZ_ROLE=master`. Slav-kortet: före `PHKNZ_ROLE=slave`.
3. **Med USB-kabel:** strömförsörjd hubb i masterns OTG-port. I hubben: S2:an och en USB-C-kabel
   till slavens OTG-port. Laddare i DC-porten på båda.
   **Med wifi:** en USB-wifisticka i varje konsol, samma nätverk.
4. Starta appen på båda. Mastern visar *väntar på slaven*, slaven *letar efter mastern*.
   Under inställningar → MULTIPLAYER står **CONNECTED** när de hittat varandra.

Slaven bläddrar i masterns låtar. Låtarna behöver bara ligga på master-kortet.
Slavens egen hörlursutgång kan förlyssna däck B.

**USB-kabeln fungerar bara om slavens kärna har USB-enhetsläge.** Står det
`USB-NET: no UDC` i slavens `log.txt` går det inte via kabel med den firmwaren. Använd wifi då.

## Nytt i version 8

- **Batteri** längst ner i mitten. Rött och blinkande under 20 %, varningar vid 20 % och 10 %. `+` = laddar.
- **Kraschskydd.** Om appen kraschar startar den om direkt med samma låtar, på samma ställe,
  i samma tempo och med samma fadrar. Spelade däcken, spelar de igen.
- **REC.** Spelar in mastern (det publiken hör) som WAV i `PHKNZ-DJ-pocket/data/recordings/`.
  Filen sparas löpande, så den går att spela även om batteriet dör. Det står **REC** längst ner när den spelar in.
- **PASSAR IHOP.** Sortering i låtlistan: låtar nära i tempo (även halv/dubbel takt) och tonart
  (Camelot) jämfört med däcket som spelar kommer först. Följer med när du byter låt.
- **ANALYSERA ALLT.** Låtlistans meny (A i låtlistan) → *ANALYSERA ALLT (HELA KORTET)*.
  Går igenom alla mappar och sparar analysen. Pausar automatiskt när ett däck spelar.
  Bäst över natten med laddaren i. Välj samma rad igen för att stoppa.
- **Skicka till pocket** (Mac): se `mac/` i repot.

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

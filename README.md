# PHKNZ DJ pocket

En R36S. Två däck. Traktor Kontrol S2 MK1 som kontroller **och** ljudkort.
Byggd på [decks4all](https://github.com/kimschultzdev/decks4all) 1.6.1 av Kim Schultz. Två konsoler som master + slav: se LASMIG.

**Hämta:** GitHub → fliken **Actions** → senaste körningen av *PHKNZ DJ pocket* → **PHKNZ-DJ-pocket** under Artifacts.
Packa upp i `ports/` på R36S-kortet. Läs sedan [LASMIG.md](port/PHKNZ-DJ-pocket/LASMIG.md).

## Grenar

| Gren | Vad |
|---|---|
| `pocket` | **Den här.** En källkod, ett bygge, en zip. |
| `r36s-live` | Gamla testpaket (Solo, Live, Mixer, Pocket 5/6, DirectLink). Arkiv. |
| `main` | Gamla FreeDJ-3000/OpenDeck-koden. Används inte längre. |

## Bygga

```
make host && test/s2_test.sh   # testa på datorn med simulerad S2
make pocket                    # dist/PHKNZ-DJ-pocket.zip för R36S
```

`make pocket` kräver Zig 0.13 (`pip install ziglang==0.13.0`). GitHub bygger
samma zip vid varje push till `pocket`, och en release med taggen `pocket-*`.

## Vad som skiljer från decks4all

- `src/s2mk1.inc` – Traktor Kontrol S2 MK1 via Linux hidraw, båda däcken, lampor,
  automatiskt ljud (master 1–2, hörlurar 3–4), crossfader av som standard.
- `port/PHKNZ-DJ-pocket.sh` – startskript för ArkOS. Ger appen rätt att läsa S2:an.
- `src/session.inc` – kraschskydd (startskriptet startar om, appen återställer båda däcken).
- `src/record.c` – REC: mastern till WAV i `data/recordings`.
- `src/library.c` – PASSAR IHOP-sortering och ANALYSERA ALLT.
- `src/fx.c` – resonans och eko på S2:ans FX-rattar 2 och 3.
- `mac/Skicka till pocket.command` – Traktor-spellista → låtar + spellista på konsolen.
- Launch Control MK1-mappning, USB & ljudtest, DJ LOCK, stor text (från PHKNZ Live).

GPL-3.0-or-later. PHKNZ DJ av Phunkshunz AUDIO.

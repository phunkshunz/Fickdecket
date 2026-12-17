# PHKNZ Direct Link 0.1 för ArkOS

Fristående bänktest. Ändrar inte DJ-appen. Kräver Bash, Python 3.6+ och Linux. Inget nätverk. Ingen musik spelas upp. Du får textfiler på varje kort under ports/PHKNZ-Link. Startmenyn kan visa svart bild tills testet avslutas. Vänta upp till 90 sekunder. Nästa körning skriver över samma rapport.

## Först

Packa upp zip-filen i ports på båda korten. Behåll mappen PHKNZ-Link bredvid de tre .sh-filerna. Starta om menyn. Ladda konsolerna innan testet. Använd batteridrift och håll hubbens PD-ingång tom. Använd rätt nätadapter till S2 och vrid ner volymen. Testet kan öppna ljudkortet kortvarigt.

Kör PHKNZ-Check på B med OTG tom. Det läser systeminformation utan att ladda moduler. Om Check.txt saknar en rad som börjar med UDC kan den här metoden inte starta i nuvarande läge. Skicka då Check.txt och kör bara A med S2. Vissa kort har OTG låst till värdläge i firmware.

## Kabeltest

1. Anslut hubbens fasta USB-C-kabel till OTG på A och S2 till första USB-A. Låt B vara frånkopplad.
2. Starta PHKNZ-Link-B på B. Om programmet återgår direkt till menyn, läs Report-B.txt och låt B vara frånkopplad. Annars vänta fem sekunder.
3. Anslut en USB-A till USB-C-datakabel från hubbens andra USB-A till B:s OTG. Använd aldrig DC som dataport. Avbryt vid laddningsproblem eller instabil ström. Ingen laddning via OTG förutsätts.
4. Starta direkt PHKNZ-Link-A på A. Tryck och släpp PLAY på S2:s högra sida upprepade gånger i 15–20 sekunder. Låt båda programmen avslutas. Koppla sedan ur kabeln till B.
5. Skicka Report-A.txt och Report-B.txt från respektive kort. A kan köras ensam med S2. Då är TIMEOUT väntat.

## Tolkning

- S2 HID open True bekräftar läsåtkomst. Right buttons visar ändringar. S2 button transitions på B visar vad som kom fram.
- S2 PCM ... OPEN OK 4ch betyder att ALSA accepterade fyra uppspelningskanaler med angiven samplingsfrekvens. Hörlursroutning och faktisk analog signal återstår att testa.
- USB HANDSHAKE OK visar att båda svarar. DATA VERIFIED kräver 600 kontrollerade block stereo på 10 ms vardera. A skickar en sekvens och knappstatus, B ekar dem med PCM och CRC. Mål cirka 192 kB/s. Långa mellanrum kräver mer buffert. Inga ljudprover skickas ut i högtalarna.
- Permission denied betyder att åtkomst saknas. Ingen automatisk ändring av rättigheter. Ett misslyckat försök utesluter inte andra USB-lägen.

A försöker vid behov ladda cdc_acm. B försöker ladda g_serial use_acm=1 med modprobe, endast vid en ledig UDC. Kräver rättigheter via sudo -n eller root. En befintlig gadget ersätts inte. B försöker ta bort sin modul vid avslut. Starta om B om borttagningen misslyckas. Inga ändringar i bootfiler, drivrutiner på disk eller nätverksinställningar. Anslut endast dessa två enheter till varandra under provet.

Källkoden ingår. Kör python3 -B test.py i PHKNZ-Link på Linux för ett simulerat test med pseudoterminal och syntetiska knapptryck. Det kan inte bekräfta fysisk USB, S2 eller ström. Referenser [Linux g_serial](https://github.com/torvalds/linux/blob/v4.4/drivers/usb/gadget/legacy/serial.c) och [Mixxx S2 MK1](https://github.com/mixxxdj/mixxx/blob/main/res/controllers/Traktor-Kontrol-S2-MK1-hid-scripts.js).

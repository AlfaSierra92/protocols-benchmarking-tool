# Piano di estensione journal — Protocols Benchy

Data: 4 dicembre 2026. Piano proposto, non implementato. Baseline di codice ispezionata: d464266.

## Obiettivo e perimetro

Trasformare il benchmark in una caratterizzazione riproducibile delle condizioni nelle quali trasporto, middleware, serializzazione e compressione soddisfano requisiti di consegna tempestiva. Il risultato atteso è una mappa delle regioni operative, sostenuta da esperimenti controllati e validazione MASA. Le conclusioni saranno limitate a implementazioni, hardware e condizioni misurate.

Domande di ricerca:

- RQ1: quanto delle differenze dipende dall'implementazione e dalle politiche di buffering?
- RQ2: quando il risparmio di byte compensa il costo di serializzazione/compressione?
- RQ3: come cambiano frequenza sostenibile, code e latenza di coda con il carico?
- RQ4: quale frazione degli aggiornamenti arriva valida entro la deadline sotto perdita e RTT crescenti?
- RQ5: quali conclusioni si trasferiscono da rete controllata a collegamento wireless reale?

Contributi previsti: metodologia verificata, attribuzione degli effetti con ablation, soglie sperimentali di convenienza, mappe di consegna tempestiva e dataset riproducibile. Selettore automatico opzionale, successivo alla caratterizzazione. Nessuna pretesa di novità rispetto all'intera letteratura senza una ricerca dedicata.

## Riscontri nel codice e impatto sui test precedenti

1. In app/main.cpp il receiver costruisce serializer e compressore dalla propria BenchmarkConfig. Receiver::parse_wire legge l'header ma non configura automaticamente i decoder. Nei test S/C/P/R con elaborazione occorre quindi configurare anche il receiver. Una decodifica apparentemente riuscita con il pass-through non prova che il contenuto sia stato ricostruito.
2. ProtobufSerializer.cpp e proto/pbt_message.proto usano un involucro bytes data + source_format; CborSerializer.cpp interpreta il JSON. Non sono due codifiche strutturate equivalenti. Conservare il wrapper come modalità storica esplicita e aggiungere Protobuf strutturato.
3. e2e_delay_us e transport_us rappresentano lo stesso intervallo ts_sent→ts_received. Non includono il completamento della pipeline. Il timestamp di ricezione è applicativo, successivo alla ricostruzione del messaggio; non è il timestamp di arrivo alla NIC.
4. Le durate locali usano system_clock: usare steady_clock per gli intervalli locali e conservare timestamp epoch per il confronto fra host. Risoluzione in nanosecondi non significa accuratezza nanosecondo.
5. Il sender incrementa seq_id anche dopo un errore e usa il totale come sentinel; separare opportunità previste, tentativi e invii riusciti. Il receiver arresta la ricezione al sentinel: con UDP e riordino può escludere messaggi in ritardo.
6. La modalità paced invia un numero prefissato di messaggi. Se l'invio rallenta può oltrepassare duration_s, mentre il receiver ha un timeout indipendente. Rendere esplicita la semantica della durata.
7. MQTT pubblica con publish()->wait(): è un workload con backpressure sincrona. Non equivale a un generatore indipendente a frequenza costante.
8. Il conteggio duplicati attuale confronta con l'ultimo sequence ID; non garantisce il conteggio dei messaggi unici in presenza di riordino e duplicati non consecutivi.
9. L'analyzer impedisce confronti con rate o duration diversi: utile per ablation, insufficiente per sweep. Le configurazioni attuali registrano payload_size_bytes anche per file: misurare la dimensione reale e registrare hash del contenuto.
10. Esiste una divergenza fra ADR 0001 e implementazione Protobuf. Allineare documentazione e codice prima della campagna.

Non dichiarare invalidi automaticamente tutti i vecchi risultati: prima recuperarne versioni, log e configurazioni reali. Classificare le esecuzioni storiche come riproducibili, parzialmente documentate o non confrontabili. Non aggregarle con quelle nuove.

## Backlog software in ordine di dipendenza

### P0 — Integrità e controllo della campagna

| ID | Modifica | Componenti principali | Criterio di completamento |
|---|---|---|---|
| M01 | Validare protocollo wire, serializer, compressore, schema e dizionario; rifiutare mismatch | Receiver, WireHeader, BenchmarkConfig | Test negativo: mismatch esplicito, mai risultato dichiarato valido |
| M02 | Aggiungere schema Protobuf strutturato e modello applicativo comune a JSON/CBOR/Protobuf | serializers, proto, payloads | Round-trip semanticamente equivalente, tipi e unità documentati |
| M03 | Distinguere clock locali monotoni e timestamp fra host; registrare stato sync prima/dopo | Types, Sender, PacketProcessor, NtpSync | Intervalli locali stabili; run con clock step segnalata |
| M04 | Aggiungere pipeline latency, queue residence e ritardo di generazione | PacketMetrics, InboundPacket, CSV, RunResult | Microtest con ritardi artificiali: ogni stadio e somma ricostruibili |
| M05 | Correggere contatori di workload e messaggi unici | main, Sender, PacketProcessor | Sequenza con perdita, duplicati, riordino ed errori produce conteggi esatti |
| M06 | Manifest finale sender e chiusura con drenaggio; non dipendere dal sentinel UDP | orchestration, Receiver, analyzer | Sentinel perso/anticipato non causa falso zero-loss o arresto prematuro |
| M07 | Durata wall-clock definita e backpressure documentata | main, scheduler | Un run saturo non si prolunga senza limite e registra opportunità non servite |
| M08 | Report accoppiato sender/receiver con configurazioni distinte | DataManager, CSV, RunResult | Nessuna sovrascrittura; manifest unico e verifica config prima della misura |
| M09 | Metadati scientifici e versionamento dei risultati | BenchmarkConfig, RunResult, runner | Commit, dirty state, build, host, librerie, payload hash e schema presenti |

M01 non deve imporre identità di protocollo applicativo ai due ruoli MQTT oltre quanto richiesto: registrare publish QoS, subscribe QoS e QoS effettivo ricevuto; mantenere uguali quelli nominali nella campagna principale. Versionare l'header se cambia il formato. Distinguere errori CRC, errori di schema e validazione semantica.

Per M02 misurare separatamente: (a) conversione dal modello applicativo già costruito al formato; (b) percorso legacy JSON→formato. Includere il parsing JSON solo dove avviene realmente e dichiararlo. Contenuto, precisione dei numeri e campi devono restare equivalenti; la dimensione codificata deve poter differire.

### P1 — Metriche e automazione

| ID | Modifica | Criterio di completamento |
|---|---|---|
| M10 | Log di opportunità, generazione, enqueue, submit e completamento invio | Distinguere frequenza richiesta, generata, accettata dal trasporto e ricevuta |
| M11 | Code configurabili e occupazione: FIFO, bounded queue; politica overflow esplicita | Overflow e massimo backlog osservabili; impostazioni salvate |
| M12 | Goodput, delivery entro deadline e AoI offline | Validazione su tracce sintetiche con risultato noto |
| M13 | Quantili dai CSV completi e aggregazione per replica | p99 finale non dipende dal solo reservoir; CI fra run disponibili |
| M14 | CPU/RSS, byte di rete, broker e diagnostica socket | Contatori con finestra e livello di misura dichiarati |
| M15 | Runner dichiarativo con readiness, randomizzazione e repliche | Dry-run leggibile, fallimenti registrati, niente retry selettivi nascosti |
| M16 | Analyzer con modalità paired comparison e sweep | Asse variato esplicito; altri fattori controllati; export tabulare |
| M17 | Topologia e profili rete versionati | Due direzioni verificate, nessuna doppia applicazione del ritardo |

Evitare che la scrittura CSV determini la saturazione: confrontare logging pieno, buffering e logging ridotto su pochi casi; fissare la modalità usata. Le catture complete possono essere limitate a run diagnostici, confrontandone l'effetto sul carico.

### P2 — Opzioni da introdurre solo se utili

- Invio MQTT asincrono con numero massimo di messaggi in flight, completamenti e timeout registrati. Usare il generatore indipendente con tutti i trasporti se si confrontano sotto il medesimo workload open-loop.
- Flag TCP_NODELAY anche per TCP raw e verifica tramite getsockopt; per MQTT registrare separatamente client publisher, client subscriber e configurazione del broker. Il flag paho attuale non configura il broker.
- Versione diagnostica del polling ZMQ per ablation; non reintrodurlo come default.
- Politica latest-only e coalescing come studio separato dalla FIFO; non confrontarle nascondendo gli aggiornamenti scartati.
- Selettore offline o adattivo, soltanto dopo la validazione della mappa operativa.

I nomi di flag futuri e campi futuri sono proposte; non sono comandi già disponibili.

## Definizione delle misure

- L_comm: timestamp corretto di ricezione del messaggio completo meno timestamp pre-invio. Include middleware, buffering e ricostruzione prima della callback.
- L_pipeline: istante del dato semanticamente validato al receiver meno generazione effettiva al sender, con correzione fra clock.
- L_schedule: dato validato meno opportunità prevista. Include il ritardo del generatore; gli aggiornamenti mai generati restano nel denominatore di servizio ma non hanno una latenza finita.
- Queue residence: dequeue meno enqueue sulla stessa macchina, usando clock monotono. Misurare separatamente CRC, decompressione e deserializzazione.
- Send completion: durata della chiamata/completamento locale. Non equivale a consegna all'applicazione remota; il PUBCOMP del publisher riguarda il suo scambio con il broker.
- Delivery: messaggi unici validi ricevuti / invii applicativi riusciti, con finestra e drenaggio dichiarati. Non usare duplicati come nuove consegne.
- Timely service: aggiornamenti unici validi disponibili entro D dall'opportunità prevista / opportunità previste. Riportare anche la variante rispetto ai messaggi effettivamente generati.
- Goodput applicativo: contenuto utile consegnato per tempo di misura; riportare separatamente byte codificati e byte ai livelli IP/L2. Nei batch riportare anche record/s, oltre a messaggi/s.
- AoI(t): t meno il timestamp di generazione più recente fra gli aggiornamenti validi disponibili. Un messaggio vecchio riordinato non ringiovanisce lo stato. Finestra iniziale dichiarata; intervalli senza prima consegna riportati, non eliminati per convenienza.

Per le deadline, registrare conteggi certamente entro, certamente oltre e ambigui rispetto all'incertezza temporale stimata. RTT/2 SNTP è un indicatore con assunzioni, non una garanzia contro ogni errore di clock. Per differenze sottili usare un riferimento temporale adeguato o limitare le conclusioni.

## Workload e topologia

W1: telemetria V2X singola. W10: batch di 10 record. W50: batch di 50 record. Generare sequenze realistiche riproducibili con seed; evitare che il medesimo file ripetuto sia l'unico caso. Controllo sintetico a bassa comprimibilità da aggiungere a un sottoinsieme diagnostico. Non uguagliare artificialmente i byte dei diversi serializer: uguagliare l'informazione.

Tre topologie distinte: T0 loopback per debug; T1 due host MASA su fibra come riferimento; T2 un collegamento wireless reale con posizione, frequenza, banda, segnale e traffico concorrente registrati. Non aggregarle.

Per MQTT fissare e disegnare la posizione del broker, registrare versione, persistenza, limiti, QoS e risorse. Se broker e subscriber sono sul medesimo host, dichiararlo; una terza macchina cambia percorso e risorse. Distinguere il confronto fra sistemi completi dall'isolamento del solo trasporto.

Sincronizzazione su rete di gestione o percorso non sottoposto all'emulazione quando possibile. Un profilo di perdita non deve degradare senza controllo il riferimento temporale.

## Matrice principale proposta

Parametri iniziali da confermare nel pilot. Non costituiscono requisiti universali per applicazioni V2X.

| Blocco | Fattori | Condizioni distinte | Scopo |
|---|---|---:|---|
| E1 Rappresentazione | TCP/UDP/ZMQ PUSH-PULL × JSON/CBOR/Protobuf strutturato × W1/W10/W50; 30 Hz; fibra | 27 | Efficienza a contenuto equivalente |
| E2 Compressione | TCP/UDP × nessuna/Zstd/Zstd-dizionario × W10/W50 × 1/10/100 Mbit/s × RTT aggiunto 0/10/50 ms; 30 Hz | 108 | Soglie di convenienza, frammentazione e interazioni |
| E3 Carico | TCP/UDP/ZMQ/MQTT0/MQTT1/MQTT2 × W1/W50 × 30/200/1000/5000/8000 Hz; fibra, serializer fisso | 60 | Capacità sostenibile e ritardi sotto backpressure |
| E4 Tempestività | Stesse 6 comunicazioni × W1/W50 × 5 profili rete; 30 Hz, serializer fisso | 60 | Consegna tempestiva sotto perdita e ritardo |
| E5 Wireless | 4 pipeline selezionate con criterio prefissato × W1/W50, 30 Hz | 8 | Validazione fuori dall'emulazione |
| Totale | Esclude pilot, ablation ed eventuali approfondimenti | 263 | 2.630 run con 10 repliche |

E2 usa inizialmente Protobuf strutturato e un livello Zstd fisso. Non allenare il dizionario sui messaggi di test: separare training e test per sequenza/sessione, registrare hash e dimensione del dizionario. Se 1 Mbit/s è già insufficiente per un workload, riportare la condizione come overload e analizzarla separatamente dal crossover stabile. Confrontare sempre coppie identiche tranne la compressione.

Profili E4: N0 rete base; N1 RTT aggiunto 20 ms senza perdita; N2 RTT aggiunto 20 ms con perdita indipendente 0,1%; N3 stesso RTT con perdita 1%; N4 perdita a raffiche con modello e seed registrati e tasso medio confrontabile con N3. Precisare se perdita è applicata per datagramma/pacchetto e su quali direzioni. Per MQTT applicarla ai collegamenti interessati senza moltiplicare inconsapevolmente il deterioramento del percorso.

Su tutte le tracce E4 calcolare offline D = 10/20/50/100 ms; non servono nuove esecuzioni per ogni deadline. Questi sono punti di analisi, da collegare a requisiti applicativi documentati nel paper. Non scegliere le soglie dopo aver visto chi vince.

E3: per ciascuna condizione riportare carico richiesto, generato e ricevuto; non interpretare throughput basso per backpressure come prova di assenza di congestione. Inviare in burst solo in esperimenti separati, non come sostituto della generazione periodica. Aggiungere punti attorno alla soglia solo quando il pilot individua una transizione; dichiarare l'approfondimento.

E5: scegliere rappresentanti di latenza, compressione, middleware e affidabilità prima di guardare i risultati wireless. Distribuire le ripetizioni su sessioni diverse. Se si confrontano LoS/NLoS come due condizioni, raddoppiare E5 a 16 e dichiarare il nuovo totale.

## Pilot e ablation

E0: riprodurre i casi storici principali con configurazioni corrette; non confrontare direttamente valori vecchi e nuovi come prova causale, perché sono cambiate più cose.

Ablation: TCP_NODELAY on/off a 30 e 1000 Hz; ZMQ polling/bloccante a parità di resto; MQTT sync/async con in-flight controllato; logging on/off; eventuale confronto architettura x86/ARM su un piccolo sottoinsieme. Definire ogni confronto con una sola variabile indipendente. Non incrociare tutti questi fattori nella matrice principale.

Pilot: 3 repliche per pochi casi rappresentativi e stressati, inclusi errore decoder, saturazione, perdita del controllo di fine run e clock diagnostico. Scartare il pilot dalla stima finale se si modificano codice o protocollo sperimentale.

## Protocollo statistico e criteri di validazione

- Campagna finale: inizialmente 10 repliche indipendenti, warm-up 5 s e misura 60 s. Il pilot può richiedere warm-up più lungo, fissato prima della campagna. Riportare sempre durata effettiva e drenaggio.
- Randomizzazione entro blocchi omogenei di giorno/host/profilo; alternare le coppie compresso/non compresso e on/off per ridurre deriva.
- Campioni temporali nella stessa run non sono repliche indipendenti. Calcolare CI al 95% fra run, con bootstrap per run o blocchi dove giustificato; non trattare tutti i pacchetti come osservazioni indipendenti.
- Riportare differenza assoluta, effetto relativo e incertezza. Non basare la conclusione solo sul valore p.
- A 30 Hz × 60 s si ottengono circa 1.800 messaggi per run: p99 si basa su pochi campioni in coda, p99.9 non è una misura primaria. Prolungare un sottoinsieme se la conclusione riguarda eventi rari. Non mediare quantili per presentare un falso quantile aggregato.
- Criterio operativo iniziale di sostenibilità: frequenza generata almeno 99% della richiesta, nessuna crescita persistente del backlog, requisito di tempestività applicativo soddisfatto. Valutare ciascuna componente anche separatamente; perdita volontaria e latest-only richiedono criteri dichiarati.
- Fallimento scientificamente significativo (overload, perdita, timeout di protocollo) è un risultato. Escludere solo guasti dell'apparato o violazioni del protocollo sperimentale con ragione registrata; conservare tutti i log.
- Zero perdite osservate non dimostra affidabilità assoluta; indicare numero di opportunità, durata e intervalli pertinenti. QoS MQTT non implica esattamente una elaborazione applicativa persistente dopo ogni possibile guasto.
- Accettazione strumentale: decoder equivalenti, contatori riconciliati, configurazione verificata, clock monitorato, carico rete misurato e dati completi. Nessun clipping dei ritardi negativi per nascondere problemi di sincronizzazione.

## Pianificazione e dipendenze

| Settimana | Lavoro | Uscita verificabile |
|---|---|---|
| 1 | Audit dati storici, domanda scientifica, ricerca related work, M01–M03 | Tabella differenze conferenza/journal; schema comune; strategia clock |
| 2 | M04–M09 e test di correttezza | Versione di misura validata, conteggi e pipeline ricostruibili |
| 3 | M10–M17, runner, pilot e ablation essenziali | Protocollo congelato, matrice e costo confermati |
| 4 | E1 ed E2 | Efficienza formati e mappe compressione |
| 5 | E3 ed E4 | Limiti sostenibili e mappe deadline |
| 6 | E5 e soli approfondimenti motivati | Verifica wireless e analisi trasferibilità |
| 7 | Analisi statistica, figure, prima stesura | Manoscritto completo e dataset verificato |
| 8 | Revisione, riproduzione di un sottoinsieme, pacchetto di submission | Versione sottoponibile e dichiarazione dell'estensione |

Stima con 10 repliche: 263 × 10 × 65 s = 47,5 ore di esecuzione pura, escluse readiness, cooldown, drenaggio e trasferimenti. Con 20 s medi aggiuntivi per run: circa 62 ore. Reservare 70–90 ore macchina per campagna principale e recuperi; pilot, ablation e sessioni wireless possono aumentare la stima. Le 8 settimane sono una stima di calendario, condizionata alla disponibilità del testbed e al lavoro software.

Punto di arresto 1: non avviare E1 prima della validazione P0. Punto di arresto 2: non congelare 2.630 run senza pilot. Punto di arresto 3: una modifica che altera la misura dopo il congelamento richiede rivalutazione e ripetizione dei confronti interessati, senza mescolare versioni.

## Figure e struttura del manoscritto

Figure previste: topologia e confini dei timestamp; ablation con effetti e CI; dimensione codificata/costo CPU; heatmap del beneficio Zstd; frequenza richiesta/generata/ricevuta; p99 e backlog contro carico; consegna entro deadline contro perdita; AoI e blackout; validazione wireless. Tabelle: piattaforme/configurazioni, matrice e contributi nuovi rispetto alla conferenza.

Struttura: introduzione e domande; related work aggiornato; modello del sistema e semantica delle misure; framework e validazione; disegno sperimentale; risultati per RQ; linee guida di selezione; minacce alla validità; conclusioni.

La sezione metodologica deve dichiarare esplicitamente le modifiche rispetto alla conferenza. I nuovi risultati non devono essere presentati come semplici repliche delle vecchie implementazioni. Un selettore opzionale deve essere validato su sessioni/workload non usati per costruirlo, con baseline fisse e riferimento ottimo a posteriori.

## Pacchetto finale e checklist

- Manifest di ogni run con configurazioni dei due ruoli, commit/build, dipendenze, sistema operativo, CPU, governor/temperatura e topologia.
- Payload generator, seed, schema e hash; dizionario e provenienza del training separata.
- Log sender/receiver/broker, CSV completi, statistiche per run e risultati aggregati con CI.
- Profili di rete e comandi di applicazione/rimozione documentati; controllo di banda/RTT/perdita reali.
- Script per riprodurre tutte le figure e un esempio piccolo end-to-end.
- Documento di differenze rispetto al conference paper e fonti primarie per ogni affermazione di novità.
- Revisione di policy e scope della rivista al momento della submission, citazione e dichiarazione trasparente del lavoro precedente.
- Nessuna credenziale, MAC/indirizzo sensibile o dato personale non necessario nel dataset pubblico.

Perimetro minimo consigliato: P0/P1, E1–E4 e una validazione E5. Rimandare nuovi protocolli, ML, switching online, consumi energetici senza strumentazione e una campagna radio estesa se compromettono il completamento dei contributi principali.

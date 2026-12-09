# Tutti i test: preparazione e comandi server/client

Data: 9 dicembre 2026. Codice verificato: d464266.

## File da usare

- `experiments/journal/all-test-commands.md`: catalogo completo, con due comandi pb-tool e configurazione di rete per ciascuna delle 294 condizioni.
- `experiments/journal/test-matrix.csv`: elenco filtrabile: 263 condizioni E1–E5, 19 E0 e 12 A1.
- `scripts/journal_commands.py`: genera il catalogo, prepara i payload e stampa i comandi di un singolo test. Non avvia test, SSH o riconfigurazioni.
- `scripts/journal-network.sh`: helper Linux da eseguire esplicitamente per applicare/rimuovere il profilo di rete.

Server significa nodo receiver; client significa nodo sender. MQTT usa un broker sul server, in un terminale separato. Per gli altri protocolli non occorre broker.

## Stato: pilot subito, campagna journal dopo i prerequisiti

Tutti i flag pb-tool del catalogo esistono nella versione attuale. I comandi sono etichettati `phase=pilot` e `payload_schema=wrapper-v1`: Protobuf attualmente è un contenitore di byte. E1 non dimostra l'efficienza di Protobuf strutturato, E2 non ne rappresenta ancora il crossover finale e non sono disponibili tutte le metriche pipeline/AoI del piano.

Prima della campagna finale applicare P0/P1 del piano: contatori, equivalenza semantica, durata, drenaggio e misure. Poi rigenerare il catalogo aggiornando esplicitamente versione del payload, training del dizionario e metadati. Non esiste un flag per trasformare automaticamente il wrapper in Protobuf strutturato.

## 1. Preparazione su entrambi gli host

Usare lo stesso checkout e build Release. Dalla root del repository, su Linux:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
python3 scripts/journal_commands.py --prepare-payloads
```

Su macOS per la compilazione sostituire solo il secondo comando con:

```bash
cmake --build build -j"$(sysctl -n hw.logicalcpu)"
```

Il generatore produce workload deterministici sintetici. `w1.json`, `w10.json`, `w50.json` contengono una sequenza di 120 messaggi; ogni messaggio contiene un oggetto `records` rispettivamente da 1, 10, 50 elementi. Un array di 50 veicoli alla radice sarebbe interpretato da JsonSource come 50 messaggi separati, non come un batch.

Il corpus si ripete ciclicamente; non è un dataset di traffico veicolare reale. Per l'articolo serve includere variazioni realistiche e dichiarare la ripetizione. Gli E0 sono ricostruzioni controllate dei workload storici, non repliche byte-identiche di file non presenti nel checkout.

### Variabili — impostarle in entrambi i terminali

```bash
export SERVER_IP=192.168.12.251
export CLIENT_IP=192.168.12.250
export NTP_IP=192.168.12.251
export SERVER_IFACE=enp1s0
export CLIENT_IFACE=enp1s0
export CAMPAIGN=jpilot_20261209_a
export REP=01
unset PBT_NTP_OFFSET_NS
```

SERVER_IP riprende l'indirizzo dei comandi precedenti. CLIENT_IP, interfacce e NTP_IP sono valori di esempio da sostituire: NTP_IP deve essere un server NTP realmente attivo e raggiungibile da entrambi. Non basta che sia l'IP del receiver. Verificare con amministrazione del testbed o diagnostica del servizio. CAMPAIGN deve cambiare per una nuova esecuzione della stessa replica, per evitare sovrascritture.

Nessun `--no-ntp` nei test fra host. Il traffico NTP non viene filtrato dal nostro helper; eventuali percorsi condivisi possono comunque generare asimmetria. Per debug loopback, eseguire entrambi i ruoli sullo stesso host, impostare SERVER_IP=127.0.0.1 e usare esplicitamente --no-ntp su entrambi, senza helper di rete. Non includere il loopback nella campagna MASA.

### Dizionario: solo per i 36 casi E2 con compressione dict

La CLI `zstd` deve essere installata. Su un solo host:

```bash
zstd --train payloads/journal/training-wrapper-v1/*.bin \
  --maxdict=4096 -o payloads/journal/telemetry-wrapper-v1.zdict
sha256sum payloads/journal/telemetry-wrapper-v1.zdict
```

Copiare esattamente quel dizionario nell'identico percorso sul secondo host, poi verificare lo stesso hash. Non allenare indipendentemente sui due host. Su macOS per l'hash usare `shasum -a 256`. Il corpus di training è separato dai messaggi di test e codificato esattamente con l'attuale wrapper Protobuf. Quando si implementa lo schema strutturato, rigenerare i campioni serializzati e il dizionario; non rinominare quello vecchio fingendo che sia equivalente.

## 2. Broker MQTT sul server

Richiede Mosquitto disponibile e porta 1883 libera. Configurazione per rete di laboratorio isolata; non sostituire alla cieca un broker già gestito dal testbed. Il generatore crea due config dedicate: broker TCP_NODELAY false e true. Il riferimento E0–E5 e A1 usa false sul broker, mentre A1 varia solo i due client paho.

```bash
mkdir -p experiments/journal
python3 scripts/journal_commands.py
mosquitto -c experiments/journal/mosquitto-nd0.conf
```

Tenere il terminale del broker aperto. Config listener su 0.0.0.0:1883, allow_anonymous true e persistence false, destinata al testbed isolato. Se il broker richiede autenticazione usare la configurazione dell'amministratore ed esportare MQTT_USER/MQTT_PASSWORD; registrare il cambiamento. Non stampare credenziali nei log.

`--mqtt-tcp-nodelay 1` configura i client pb-tool, non il broker. I due settaggi non sono intercambiabili. Come approfondimento opzionale, fermare il broker dedicato con Ctrl-C e rilanciarlo con mosquitto-nd1.conf mantenendo uguale tutto il resto e usando un'altra CAMPAIGN. Questa variante non è inclusa nelle 294 condizioni.

## 3. Procedura per ogni test

1. Scegliere l'ID dal catalogo o dal CSV. Eseguire un solo test per volta sulla stessa coppia di nodi.
2. Impostare CAMPAIGN e REP uguali sui due host.
3. Eseguire il comando rete server e quello rete client prima di avviare pb-tool. Serve Linux per E2/E4; E0/E1/E3/E5/A1 possono essere eseguiti senza helper se non esistono profili residui e si è verificata la rete base.
4. Avviare il comando server (receiver), poi attendere `[READY]`.
5. Avviare il comando client (sender). Lanciare il client entro 30 s dalla readiness: il timeout receiver è già in corso.
6. Attendere la fine di entrambi; archiviare log e output. Un errore/timeout non deve diventare implicitamente una misura di latenza valida.
7. Ripetere con REP=02…10, in ordine randomizzato per blocchi e senza mischiare versioni del codice. Non eseguire loop indipendenti sui due host: non garantiscono readiness e accoppiamento.

Per mostrare una singola coppia senza eseguirla:

```bash
python3 scripts/journal_commands.py --show E1_tcp_none_w1 --rep 1
python3 scripts/journal_commands.py --show E2_udp_dict_w50_B10_R50 --rep 2
python3 scripts/journal_commands.py --show E4_mqtt1_w50_N3 --rep 3
```

Il parametro --rep sostituisce la replica nei comandi pb-tool stampati; imposta anche REP al medesimo numero prima del comando di rete per usare il seed coerente. I risultati sono separati per ruolo: results/journal/$CAMPAIGN/server e client. Copiare entrambi gli alberi nell'archivio della campagna; non unirli sovrascrivendo config.json.

## 4. Elenco completo delle famiglie e ordine

| Famiglia | Elenco esatto/espansione degli ID | Condizioni |
|---|---|---:|
| E0 baseline | E0_B1, E0_B2, E0_B3 | 3 |
| E0 serializzazione | E0_S1, E0_S2, E0_S3 | 3 |
| E0 compressione | E0_C1, E0_C2 | 2 |
| E0 confronto | E0_P1…E0_P6 = tcp, udp, zmq, mqtt0, mqtt1, mqtt2 | 6 |
| E0 stress | E0_ST1, E0_ST2, E0_ST3 = TCP 5000, UDP 5000, TCP burst | 3 |
| E0 affidabilità | E0_R1 UDP 8000, E0_R2 MQTT2 200 | 2 |
| E1 | E1_{tcp,udp,zmq}_{none,cbor,protobuf}_{w1,w10,w50} | 27 |
| E2 | E2_{tcp,udp}_{none,zstd,dict}_{w10,w50}_B{1,10,100}_R{0,10,50} | 108 |
| E3 | E3_{tcp,udp,zmq,mqtt0,mqtt1,mqtt2}_{w1,w50}_{30,200,1000,5000,8000}hz | 60 |
| E4 | E4_{tcp,udp,zmq,mqtt0,mqtt1,mqtt2}_{w1,w50}_{N0,N1,N2,N3,N4} | 60 |
| E5 | E5_{udp,zmq,mqtt1,tcp_zstd}_{w1,w50} | 8 |
| A1 | A1_mqtt{0,1,2}_{30,1000}hz_nd{0,1} | 12 |

Prima fare E0 e pilot selezionati; poi E1–E4; E5 con IP/interfacce del collegamento wireless; A1 all'interno dei blocchi diagnostici. Gli ID sono condizioni, non repliche. E1–E5: 263 condizioni ×10=2630 run. Con E0 e A1 anch'essi ripetuti dieci volte: 2940 run.

## 5. Rete Linux: profili riproducibili

L'helper usa prio con traffico normale sulla prima banda e netem soltanto per traffico IPv4 verso il peer sulle porte del benchmark 7001/1883. Sul client filtra dport, sul server sport: per MQTT il tratto publisher→broker attraversa il link, il subscriber locale sul server non viene deteriorato una seconda volta. SSH e NTP non sono inclusi dal filtro. Usare interfacce dedicate o verificare le qdisc esistenti: lo script rifiuta di sostituire una root non predefinita che non gli appartiene.

| Profilo | Client egress | Server egress | Interpretazione |
|---|---|---|---|
| BASE/N0 | Nessuna nostra qdisc | Nessuna nostra qdisc | Rete base, eventuali qdisc preesistenti vanno registrate |
| B1/B10/B100_R0/R10/R50 | Rate 1/10/100 Mbit/s, metà RTT aggiunto | Stesso rate e metà RTT aggiunto | Link simmetrico; RTT indicato aggiuntivo al naturale |
| N1 | 10 ms | 10 ms | RTT aggiunto 20 ms |
| N2 | 10 ms + perdita indipendente 0,1% | 10 ms, nessuna perdita artificiale | Perdita solo sul verso dati client→server |
| N3 | 10 ms + perdita indipendente 1% | 10 ms, nessuna perdita artificiale | Perdita solo sul verso dati client→server |
| N4 | 10 ms + Gilbert-Elliott | 10 ms | Perdita media teorica circa 1%, raffica cattiva media circa 10 pacchetti |

N4: p=0,1010101%, r=10%, perdita nello stato cattivo=100%, nello stato buono=0%. La perdita osservata va misurata: non è garantita identica su brevi run. Seed differente per replica e per verso. Richiede iproute2/kernel con supporto `seed`; lo script fallisce esplicitamente se non disponibile, senza passare silenziosamente a un esperimento diverso.

netem limit=10000 pacchetti è una scelta iniziale comune, non una proprietà della rete MASA. Annotare drop di coda e backlog; rivederla nel pilot e congelarla prima della campagna. Rate emulato, pacing e perdita possono risentire di timer e GSO/TSO/GRO: registrare impostazioni di offload e validare il profilo su un apparato controllato. Per conclusioni fini su TCP, una macchina emulatrice intermedia può essere preferibile a egress netem sull'endpoint.

I filtri non includono ICMP: ping misura il percorso naturale e non verifica il ritardo filtrato. Verificare contatori tc e, per TCP attivo, diagnostica `ss -ti`; validare ritardo/rate sul flusso benchmark. Il filtro porte assume IPv4 senza frammentazione IP: mantenere MTU IP standard e frammentazione applicativa UDP entro MTU. Non eseguire altri servizi su 7001/1883 fra quei peer durante la misura.

Prima/dopo ogni run, diagnostica Linux nel terminale del ruolo corrispondente:

```bash
tc -s qdisc show dev "$SERVER_IFACE"  # server
tc -s qdisc show dev "$CLIENT_IFACE"  # client
ss -ti
```

Rimozione del solo profilo creato dall'helper, da eseguire anche alla fine:

```bash
# Server
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP"
# Client
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP"
```

## 6. Esempio completo: primo test principale E1_tcp_none_w1

Preparare variabili e payload come sopra. Server:

```bash
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port 7001 \
  --serializer none --compression none --payload-format json \
  --payload-file payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 \
  --receiver-timeout-extra 30 --ntp-server "$NTP_IP" \
  --run-id "${CAMPAIGN}_E1_tcp_none_w1_r${REP}" \
  --meta group=E1 --meta phase=pilot --meta payload_schema=wrapper-v1
```

Client dopo `[READY]`:

```bash
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port 7001 \
  --serializer none --compression none --payload-format json \
  --payload-file payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 \
  --receiver-timeout-extra 30 --ntp-server "$NTP_IP" \
  --run-id "${CAMPAIGN}_E1_tcp_none_w1_r${REP}" --log-sender \
  --meta group=E1 --meta phase=pilot --meta payload_schema=wrapper-v1
```

Per gli altri 293 casi usare le coppie già espanse nel catalogo. Non cambiare soltanto il run-id lasciando inalterata la configurazione.

## 7. Test previsti ma non avviabili con flag attuali

| Test | Stato |
|---|---|
| TCP raw NODELAY on/off | Il raw TCP attuale è già corretto con NODELAY; manca il flag on/off |
| ZMQ polling/bloccante | Attuale bloccante; manca una variante diagnostica selezionabile |
| MQTT sincrono/asincrono | Attuale publish()->wait(); manca modalità asincrona con in-flight controllato |
| FIFO/latest-only | Manca politica di coda selezionabile |
| Generatore open-loop indipendente | Manca disaccoppiamento tra opportunità e invio |
| Latenza completa, servizio entro deadline e AoI finale | Occorrono timestamp/generazione/validazione previsti nel piano |
| Protobuf strutturato | Occorre implementare schema e modello comune |

Non sono stati inventati comandi per funzionalità mancanti. I relativi comandi andranno definiti insieme all'implementazione.

## Fonti per gli strumenti esterni

- Documentazione primaria iproute2 netem: https://kernel.googlesource.com/pub/scm/network/iproute2/iproute2-next/+/refs/heads/main/man/man8/tc-netem.8
- Documentazione Mosquitto: https://mosquitto.org/man/mosquitto-conf-5.html

Questa consegna prepara e controlla i comandi; non esegue la campagna remota e non applica qdisc sul computer locale.

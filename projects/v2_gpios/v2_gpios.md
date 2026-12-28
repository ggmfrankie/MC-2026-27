# Versuch 2: RGB-LED und Drucktaster

## Kurzbeschreibung

In Versuch 2 lernen Sie, GPIO Outputs und Inputs zu verwenden. Sie steuern die RGB-LED auf dem RapidIO-Board an, lesen die Zustände mehrerer Drucktaster und sollen auf Tasterbetätigungen reagieren. Dabei wird eine Folge von Farbkombinationen aus Rot, Grün und Blau auf der RGB-LED ausgegeben die entweder automatisch zyklisch durchlaufen wird, oder durch Tasterbetätigungen vorwärts bzw. rückwärts weitergeschaltet wird. Ein weiterer Taster schaltet zwischen beiden Modi um.


## Versuchsziele

- Ansteuerung der RGB-LED auf dem RapidIO-Board
- Auslesen der Tasterzustände durch Polling
- Erkennung von Tasterbetätigungen mehrerer Taster
- Steuerung der Systemzustände (zyklisch, vor, zurück) durch Tasterbetätigungen

## Grundlagen

## Versuchsdurchführung

### Teil 1: Initialisieren der GPIO-Pins

Machen Sie sich zunächst mit dem Schaltplan des RapidIO-Boards vertraut. Identifizieren Sie alle relevanten GPIO-Pins für:

- die rote, grüne und blaue LED
- den linken, rechten und mittleren Taster des Steuerkreuzes

Initialisieren Sie `IOMUX` und die relevanten `GPIO`-Register, so dass die LEDs geschaltet und die Taster eingelesen werden können.

**Tip**: Bevor Sie weitermachen, testen Sie ob sich die LEDs einschalten lassen und ob sie gedrückte und nicht gedrückte Taster erkennen können.

### Teil 2: Einlesen der Taster

Implementieren Sie ein **übersichtliche** und skalierbare Lösung, um Tasterbetätigungen erkennen zu können. Es ist sinnvoll, die Tasterzustände von den reinen GPIO-Inputs zu abstrahieren, um mit mehreren Tastern gleichzeitig umgehen zu können ohne komplizierte `if`/`else`-Kaskaden und häufige Wiederholung von Codeteilen.

#### Darstellung der Tasterzustände

Eine Möglichkeit ist, einen Bitvektor mit den Tasterzuständen zu definieren, idealerweise mit Präprozessorsymbolen zur Erhöhung der Lesbarkeit:

```C
#define BTN_R (1 << 0)
#define BTN_C (1 << 1)
#define BTN_L (1 << 2)
```

Dann können Sie eine Funktion `get_pressed()` implementieren, welche die GPIO-Pins der Taster einliest und einen Bitvektor zurückliefert, der für jeden gerade gedrückten Taster eine `1` enthält:

```C
int btns = get_pressed();

if (btns & BTN_L) {
    /* ... */
}
```

#### Erkennung von Tasterbetätigungen (Flanken)

Sie können nun die Tasterzustände zyklisch abfragen (*polling*). Wird ein Taster betätigt, soll darauf entsprechend reagiert werden (z.B. durch Schalten der LEDs). Die Zustände alleine reichen allerdings dabei nicht aus. Vielmehr müssen *Zustandsänderungen* (Flanken) erkannt werden. So soll z.B. nur bei Betätigung (*nicht gedrückt* -> *gedrückt*) eine Reaktion erfolgen.

Denken Sie sich eine elegante Möglichkeit aus, Zustandsänderungen zu erkennen. Ein Hinweis dazu: Wenn Sie sich die Zustände in einer statischen Variablen merken, können Veränderungen durch eine XOR-Verknüpfung erkannt werden:

```C
int changed = old_states ^ new_states;
```

Mit einer weiteren bool'schen Operation können Sie herausfinden, welche der geänderten Zustände jetzt `1` sind (also welche Taster gerade gedrückt wurden). 

Implementieren Sie eine Funktion `delay`, die eine übergebene Anzahl an Schleifendurchläufen wartet. Wenn Sie nun in Ihrer Hauptschleife die Taster pollen, können Sie durch ein kurzes Delay die Polling-Rate so einstellen, dass die Taster nicht prellen und dennoch ohne merkliche Verzögerung reagieren.

### Teil 3: Zyklisches Durchschalten von LED-Ausgaben (automatisch)

Die LEDs sollen Farben in einer bestimmten Reihenfolge anzeigen. Zunächst soll die Folge zyklisch mit einem angemessenen Delay (0.5s - 1s) durchschalten. Am Ende der Folge soll wieder von vorne begonnen werden.

Legen Sie zunächst ein Array an, in der sie die jeweils einzuschaltenden LED-Bits der Reihe nach platzieren. Die geforderte Reihenfolge lautet:

```
BLAU ->
ROT+BLAU -> 
ROT ->
ROT+GRÜN -> 
GRÜN ->
GRÜN+BLAU
```

Zwischen den einzelnen Zuständen soll eine sinnvolle Zeit gewartet werden, damit der jeweilige Zustand gut sichtbar ist (ca. 0.5s - 1s). Sie können jedoch kein längeres `delay` in die Schleife einbauen, da sie dann die Pollingrate der Taster (für Teil 4 nötig) reduzieren. Sie können aber beispielsweise eine Zählvariable `count` einführen, die sie nach jedem Schleifendurchlauf weiterzählen. Jetzt können Sie z.B. mit `count >> 6` Ihre Zustände durchschalten, also nur alle 64 Zählschritte. 

### Teil 4: Manuelles Durchschalten der Folge mit `BTN_R` und `BTN_L`.

Nun soll eine Interaktion mittels der Taster implementiert werden. Betätigung des mittleren Tasters (`BTN_C`) schaltet um zwischen dem automatischen Modus (aus Teil 3) und dem manuellen Modus.

Im manuellen Modus wartet das Programm auf Tastereingaben des rechten (`BTN_R`) und linken (`BTN_L`) Tasters. Betätigungen von `BTN_R` (bzw. `BTN_L`) sollen in der Folge vor (bzw. zurück) schalten. Erneutes Betätigen von `BTN_C` wechselt zurück in den automatischen Modus.

**Tips**: Nutzen Sie lokale Variablen für die aktuelle Position in der Folge und den Modus. Tastereingaben verändern diese. Je nach Modus zählen Sie die Position nach jeder Iteration weiter, oder nur nach Tastenbetätigung. Am Ender der Schleife geben Sie die Bitmaske der aktuellen Position auf dem GPIO-Port aus.

## Abgabe

Zur Abgabe müssen Sie das manuelle Vor- und Zurückschalten sowie den automatischen Modus vorführen.

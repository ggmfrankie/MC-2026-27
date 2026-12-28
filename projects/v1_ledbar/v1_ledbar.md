# Versuch 1: LED-Leiste und ARM Assembler

## Kurzbeschreibung
In V1 lernen Sie grundlegende Prinzipien des ARM-Assemblers. Es geht dabei um die Erstellung und den Aufruf von Funktionen, die Verwendung von Variablen und die Nutzung bedingter und unbedingter Sprungbefehle um Schleifen und Verzweigungen zu realisieren.

Im Lauf des Versuchs verwenden Sie API-Funktionen eines bereitgestellten Treibers, um die LED-Leiste auf dem RapidIO anzusteuern. 

## Versuchsziele
* Nutzung der Entwicklungsumgebung um `helloworld` erfolgreich zu übersetzen und zu flashen. 

* Erstellen einer einfachen `main` Funktion in ARM Assembler.

* Nutzung der `ioext` API um die LED-Leiste zu initialisieren und anzusteuern.

* Ausgabe von 8-Bit-Werten auf der Lichtleiste. 

* Implementierung eines Lauflichts.

## Grundlagen
Hier wird nur ein kurzer Überblick gegeben. Genauere Infos finden Sie in den Kapiteln 2 und 3 des MC-Skripts. 

### Funktionen in Assembler
Funktionen in ARM Assembler werden wie im folgenden Beispiel (Funktion `my_fun`) definiert. Die `.type` Direktive ist nötig, um dem Linker mitzuteilen dass es sich bei dem Symbol `my_fun` um eine Funktion handelt.

```arm
    .type my_fun, %function
    .global my_fun
my_fun:
    push{lr, ...}
    /* Funktionsimplementierung */
    pop {lr}
```
Werden Register ab R4 benutzt, müssen diese zu Beginn auf den Stack gepushed und vor Rückkehr wieder gepopt werden.

### Funktionsaufrufe
Funktionen werden durch den Sprungbefehl `bl` (_Branch with Link_) aufgerufen.

```arm
    bl my_fun
```

Sollen der Funktion Argumente übergeben werden, müssen diese der Reihe nach in die Register R0 bis R3 geschrieben werden, bevor die Funktion aufgerufen wird. Die aufgerufene Funktion verwendet diese Register als Übergabeargumente.

```arm
    /* my_fun(10, 42); */
    ldr r0, =10
    ldr r1, =42
    bl my_fun
```

Liefert eine Funktion einen Returnwert, legt sie diesen vor dem Rücksprung in R0.

```arm
    ldr r0, =10
    ldr r1, =42
    bl addition
    /* R0 ist jetzt der Returnwert 52 */
```

### Variablen

Globale Variablen können über ihr Symbol gelesen und geschrieben werden.

```arm
    /* a = a + 1 */
    ldr r0, =a
    ldr r1, [r0]
    adds r1, 1
    str r1, [r0]
```

Um globale Variablen in Assembler anzulegen, werden sie in der `.data` Speichersektion angelegt und initialisisert. 

```arm
    .data

    /* int foo = 42 */
foo:
    .word 42
    
    /* char bar = 5 */
bar:
    .byte 5

    /* char my_array[] = {1, 2, 3, 4} */
my_array:
    .byte 1, 2, 3, 4
```

### Schleifen und bedingte Sprünge

Schleifen und Conditionals können mittels bedingter Sprünge erzeugt werden. Bedingte Sprünge werden abhängig vom Ergebnis eines vorherigen Vergleichs ausgeführt oder nicht.

```arm
    /* Springe zu someplace wenn r1 != r2 */
    cmp r1, r2
    bne someplace
```

Durch eine geschickte Kombination aus Bedingungstests, bedingten und unbedingten Sprüngen können for-Schleifen, if/else-Conditionals, o.ä. aufgebaut werden.

```arm
    /* Einfache for-loop */
    movs r1, 10
loop:
    cmp r1, 0
    beq end
    /* Inhalt der Schleife */
    subs r1, 1
    b loop
end:
    /* ... */
```

## I/O-Expander

Auf dem RapidIO-Board ist ein I/O-Expander (MCP23008) über I2C angeschlossen. Ein I/O-Expander ist ein Baustein, der mehrere I/O-Pins bereitstellt, und über einen seriellen Bus (hier: I2C) vom Microcontroller aus gesteuert werden kann. Dies ist insbesondere nützlich, wenn mehr I/O-Signale benötigt werden, als freie Pins auf dem Microcontroller verfügbar sind.

Der I/O-Expander stellt damit einen zusätzlichen GPIO-Port (hier mit 8 Bit, bzw. 8 Pins) dar. Die Pins können durch schreiben eines Bytes an den Baustein gesteuert werden (Bits 0...7 entsprechen Pins 0...7). Der Zustand der Pins kann durch Lesen eines Bytes entsprechend ermittelt werden.

Für die Ansteuerung des I/O-Expanders über I2C steht ein Treiber zur Verfügung der im Folgenden genutzt werden soll. Die Schnittstelle (API) ist hier dokumentiert. Die Funktionen können aus einem Assemblerprogramm wie oben beschrieben aufgerufen werden.

### `ioexp` API

#### ioexp_init

```C
void ioexp_init()
```
* Initialisiert das `ioexp` Modul und den MCP23008.
* Konfiguriert alle Pins als Output.
* Muss aufgerufen werden, bevor `ioexp_write` benutzt wird.
---

<!-- Obsolete
#### ioexp_config

```C
void ioexp_config(uint8_t pins, uint8_t direction)
```

* Konfiguriert Pins des I/O-Ports als Input oder Output.
* `pins` ist eine Bitmaske, die festlegt, welche Pins konfiguriert werden
sollen. Z.B. `pins = 0xff` bedeutet alle Pins 0-7.
* `direction` legt fest, ob die mit `pins` gewählten Pins Inputs (`1`) oder Outputs (`0`) sein sollen.
* Beispiel: Um Pins 1, 2 und 3 als Outputs zu konfigurieren:

```C
ioexp_config(0xe, 0);
```
---
-->

#### ioexp_write

```C
void ioexp_write(uint8_t value)
```
* Gibt den Wert `value` auf dem I/O-Port aus. Nur als Output konfigurierte Pins werden angesteuert.
* Beispiel: Ausgabe von `0b01010101`:

```C
ioexp_write(0x55);
```

---

<!-- Obsolete
#### ioexp_read

```C
uint8_t ioexp_read()
```
* Liest den Zustand des gesamten Ports aus und gibt ihn als Rückgabewert
zurück.
* Bits 0...7 des Rückgabewerts entsprechen Pins 0...7
* Beispiel:

```C
uint8_t pins = ioexp_read();
```
---
-->

## Vorbereitung: Buildumgebung

Die aus der Vorlesung bekannte Entwicklungsumgebung ist im Labor bereits installiert.

Öffnen Sie das Verzeichnis `projects/helloworld` in vscode und verschaffen Sie sich einen Überblick über die Projektstruktur. Quelldateien finden sich alle im Verzeichnis 'src'.

Da die Extensions in vscode individuell für jeden Nutzer installiert werden müssen, tun sie dies zunächst für die in der README des git-Repositories erwähnte Extensions.

Anschließend bauen & flashen Sie das Projekt 'helloworld' nach den in der README vorhandenen Anweisungen.

## Versuchsdurchführung

### Teil 1: Ansteuerung der LEDs

Schreiben Sie eine `main` Funktion in Assembler (Sourcedatei `main.s`), die den I/O-Expander initialisiert und alle acht Pins als Outputs konfiguriert. Nutzen Sie dazu die oben beschriebene `ioexp` API.

__Hinweis:__ Es gibt zwar einen Header `ioexp.h`. Dieser kann aber nur in C-Code inkludiert werden. In Assembler können Sie einfach die Funktionen wie oben beschrieben aufrufen, ohne etwas zu inkludieren.

Schalten Sie alle anschließend alle LEDs an. Leuchten alle LEDs, können Sie zum nächsten Teil weitergehen.

### Teil 2: Anzeige von 8-Bit-Werten aus einem Array

Schreiben Sie in Assembler eine Funktion `loop_array`. Sie soll über ein als Argument übergebenes Byte-Array iterieren und jeden Wert aus dem Array auf der LED-Leiste anzeigen. In jedem Iterationsschritt soll anschließend eine Warteschleife durchlaufen werden, um den Wert für eine sinnvolle Zeitdauer (ca. eine Sekunde) anzuzeigen, bevor der nächste Wert an die Reihe kommt.

Die Funktion soll als Argumente einen Pointer auf das Array sowie dessen Länge übergeben bekommen.

```C
void loop_array(char *arr, int len);
``` 

Die Warteschleife soll in einer eigenen Funktion `delay_cycles` implementiert werden, die als Argument die Anzahl Warteschleifendurchläufe übergeben bekommt.

```C
void delay_cycles(int n)
```

Die Reihenfolge der LEDs auf der Platine entspricht nicht der gewohnten Leseart von Binärzahlen (LSB rechts). Wenn Ihre Implementierung grundsätzlich funktioniert, erweitern Sie Ihr Programm um eine Funktion `rbit8`, der Sie ein Byte übergeben und die das Byte in umgekehrter Bitreihenfolge zurückgibt. Diese können Sie dann für jeden Wert aufrufen, um die Zahlen in der korrekten Bitreihenfolge darzustellen.

```C
char rbit8(char byte)
```

Rufen Sie `loop_array` aus `main` auf und überprüfen Sie ihr Ergebnis.

### Teil 3: Lauflicht

Schreiben Sie eine weitere Funktion, in der auf der LED-Leiste ein Lauflicht angezeigt werden soll. Ein Block aus drei leuchtenden LEDs soll auf der Leiste abwechselnd hin und her laufen. Ein vollständiger Sweep (R->L->R) soll zwei Sekunden dauern. 

*Tipp*: Sie können die Shift-Instruktionen `lsls` (*logical shift left*) und `lsrs` (*logical shift right*) verwenden. Sie verschieben Bits in einem Register um die festgelegte Anzahl Stellen (entweder Immediate oder Register) nach links bzw. nach rechts.

```arm
    /* Linksshift von R3 um 2 Bits. */
    lsls r3, 2

    /* Rechtsshift von R3 um (R4) bits. */
    lsrs r3, r4
```

## Abgabe

Zur Abgabe müssen Sie die Funktionen aus Teil 2 und Teil 3 vorführen.
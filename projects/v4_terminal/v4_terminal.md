# Versuch 4: Serielles Terminal

**Pre-Alpha** - Versuchsbeschreibung ist noch nicht vollständig und kann sich jederzeit ändern! 

## Kurzbeschreibung

In Versuch 4 soll ein Kommandozeilen-Interface (CLI) implementiert werden.

## Versuchsziele

- Implementierung eines UART-Treibers
- Textein- und ausgabe mittels eines geeigneten Terminalprogrammes (PuTTY, minicom) über die serielle Schnittstelle
- Entwicklung eines Kommandozeileninterpreters, der über UART eingegebene Befehle einliest und auswertet
- Implementierung von Befehlen zur Steuerung der RGB-LED und der LED-Leiste.

## Wichtige Unterlagen

Alle Datenblätter und Schaltpläne sind im Verzeichnis doc des Repositories zu finden.

Für diesen Versuch besonders relevant sind:

- MSPM0G Manual
- MSPM0G Datenblatt
- Schaltplan RapidIO

## Grundlegende Konzepte

### UART-Treiber

Das MSPM0G Launchpad erlaubt serielle Verbindungen über USB mittels einer USB-UART-Bridge. Die Bridge ist mit einem der UARTs des MSPM0G-Microcontrollers verbunden.

Um die serielle Verbindung nutzen zu können, ist ein UART-Treiber nötig, der den entsprechenden UART initialisiert und Funktionen zum Senden und Empfangen von Daten bereitstellt. Für diesen Versuch sind blockierende Funktionen sinnvoll, also Funktionen, die erst zurückkehren wenn die entsprechende I/O-Operation abgeschlossen ist.

**Vorschlag**: Der Treiber könnte die folgende API anbieten, die sie im restlichen Teil des Projekts benutzen:

```C
/* Initialisiert den mit der Bridge verbundenen UART. */
void uart_init(); 

/* Sendet Zeichen <c> blockierend. */
void uart_putc(char c); 

/* Blockiert bis ein Zeichen empfangen wurde und gibt es zurück. */
char uart_getc(); 

/* Sendet nullterminierten ASCII-String <s>. */
void uart_puts(char *s); 

/* Empfängt blockierend eine Zeile bis ENTER. Die Zeile wird in den
   vom Caller bereitgestellten Buffer <buf> gespeichert, maximal aber
   <len> Bytes (Größe des Buffers). */
int uart_readln(char *buf, size_t len); 
```

Es ist sinnvoll, den Treiber in einem eigenen Modul `uart.c` und `uart.h` zu realisieren.

### Kommandozeilenbefehle

Ein Kommandozeileninterface (*Command Line Interface*, CLI) ist eine textbasierte Schnittstelle um Befehle einzugeben, auszuführen und den Output des Befehls lesen zu können.

In diesem Versuch soll ein Kommandozeileninterpreter auf dem MSPM0G implementiert werden, der zyklisch auf Eingaben über die serielle Schnittstelle wartet, sie auswertet und ausführt, und entsprechende Ausgaben zurücksendet. Ein *Prompt* (Eingabeaufforderung) zeigt dem Nutzer oder der Nutzerin an, dass das System bereit für eine Eingabe ist. Bekannte Shells (wie `cmd` oder `bash`) verwenden zum Beispiel ein ASCII-Zeichen wie `>` oder `$` als Prompt.

```
$ 
$ my-command
Output von my-command
$
```

Kommandozeilenbefehle bestehen in der Regel aus dem Befehl selbst und einer variablen Anzahl an durch Leerzeichen getrennten Argumenten. Allgemein:

```
command arg1 arg2 ... arg<n>
```

**Beispiel**: Befehl um auf der RGB-LED die 24-Bit-Farbe `#00ff99` einzustellen:

```
rgbset #00ff99
```

### Einlesen und Parsen von Befehlszeilen

Die weiter oben genannte Funktion `uart_readln` kann dazu genutzt werden, eine Befehlszeile zu empfangen. Sie muss über den UART Zeichen empfangen, bis ein `ENTER` (`\r`) empfangen wird. Die empfangenen Zeichen werden in den übergebenen Buffer gespeichert (ohne das `\r`) und nullterminiert.

Anschließend muss die Befehlszeile in Befehl und Argumente zerlegt werden und der Befehl entsprechend ausgeführt werden.

**Beispielcode**:

```C
char commandline[64];
uart_readln(commandline, 64);
/* commandline enthält jetzt die gesamte Befehlszeile */
process_cmd(commandline);
```

Die Verarbeitung des Befehls (im Beispiel in der Funktion `process_cmd`) erfolgt schrittweise:

1. Zerlegen der Kommandozeile in Befehl und Argumente (*tokenization*). 

Da Befehl und Argumente durch Leerzeichen getrennt sind, kann hierfür die Funktion `strtok` aus `string.h` genutzt werden. Das erste Token ist der Befehl, die folgenden sind die Argumente (die z.B. in einem `char*` Array für die weitere Verarbeitung gespeichert werden können).

**Hinweis**: `strtok` liefert für jedes gefundene Token einen Pointer auf den jeweiligen Teilstring zurück.

2. Identifizierung und Ausführung des eingegeben Befehls.

Der Befehl muss mit allen dem Interpreter bekannten Befehlen abgeglichen werden, um herauszufinden, welcher Befehl eingegeben wurde. 

Anstatt einer endlosen Kaskade an `if`-Conditionals mit `strcmp` zu programmieren, ist es sinnvoll sich eine generische Struktur zu überlegen.

**Vorschlag**: Eine Möglichkeit ist es, Befehle als `struct` zu hinterlegen mit dem Befehlsstring und einem Funktionspointer zu einer zugehörigen Funktion als Member.

```C
struct command {
    char cmdstr[16];
    /* Funktionspointer auf die Funktion die bei Eingabe des
       Befehls ausgeführt werden soll. Die Funktion bekommt ein Array
       mit den Teilstrings der Argumente des Befehls und dessen Länge
       übergeben. */
    void (*funct)(char**, int);
};
```

Alle implementierten Kommandos können dann als Einträge in einem Array dieser `struct` hinterlegt werden.

```C
struct command cmd_table[] = {
    {"foo", foo},
    {"bar", bar},
    /* ... */
};
```

Die Funktion, die bei Eingabe des jeweiligen Befehls ausgeführt werden soll, wird als Funktionspointer in der `struct` eingetragen. Diese Funktionen müssen alle die selbe Signatur aufweisen:

```C
void foo(char **argv, int argc)
{
    /* Wird ausgeführt, wenn "foo arg1 arg2" eingegeben wird. 
       Die Argumente befinden sich in argv[0] ("arg1") und
       argv[1] ("arg2") mit der Anzahl an Argumenten argc = 2.
     */
}
```

Wird nun ein Befehl (etwa `foo arg1 arg2`) eingegeben, muss `cmd_table` nach dem passenden Element durchsucht werden (durch Vergleich des ersten Tokens mit `cmdstr`). Wurde der Befehl gefunden, wird `cmd_table[i].funct()` aufgerufen und das Array mit den Argumenten übergeben. 

In der jeweiligen Funktion erfolgt anschließend die Ausführung des jeweiligen Befehls (z.B. schalten von LEDs) abhängig von den (optionalen) Argumenten.

3. Ausgaben

Es ist sinnvoll, dass bei der Ausführung auch eine entsprechende Rückmeldung im Terminal ausgegeben wird:

```
$ rgb set #00ff99
Setting color #00ff99.
$
```

Wurde der eingegebene Befehl nicht gefunden (z.B. Tippfehler) kann eine entsprechende Fehlermeldung ausgegeben werden:

```
$ fob arg1 arg2
Error: Unknown command "fob".
$
```

## Versuchsdurchführung

### Anforderungen

Das CLI soll die folgenden Befehle implementieren:

- `help` - Anzeige der Hilfe die die verfügbaren Befehle und deren Syntax erklärt.

- `rgbset <color>` - Ausgabe der Farbe `<color>` auf der RGB-LED. `<color>` wird dabei in 24-Bit hexadezimal angegeben, z.B. `#00ff99`.

- `rgbclear` - Zurücksetzen der RGB-LED auf `#000000`.

- `ledset <led> <value>` - Einstellung der individuellen Farbkanäle. `<led>` ist dabei der Farbkanal (`red`, `green`, `blue`) und `<value>` zwischen 0..255.

- `lightbar <value>` - Ausgabe des Wertes `<value>` (0..255) auf der LED-Leiste über den I/O-Expander.

- Optional noch eigene Ideen.

### Vorgehen

#### Serielle Verbindung implementieren

Um die serielle Verbindung über die UART-USB-Bridge des Launchpads herstellen zu können, müssen Sie zunächst ermitteln welcher UART und welche Pins hierfür verwendet werden. Nutzen Sie dazu die Dokumentation des MSPM0G-Launchpads.

Initialisieren Sie die IO-Pins über den `IOMUX` entsprechend, dass der UART über `UART_TX` senden und über `UART_RX` empfangen kann.

Implementieren Sie anschließend die Funktionen des UART-Treibers wie (oder ähnlich wie) weiter oben beschrieben. Denken Sie daran, dass Sie bei der Initialisierung eine Baudrate verwenden, die von gängigen Terminalprogrammen unterstützt wird (z.B. 9600 Baud oder 115200 Baud). 

Nutzen Sie dann ein geeignetes Terminalprogramm (z.B. *PuTTY* oder *minicom*) um zu Testen ob Ihr UART-Treiber wie erwartet funktioniert.

```C
uart_puts("Hello, World\r\n");
char message[80];
uart_readln(message, 80);
```

**Hinweise**:

- Ein Terminalprogramm zeigt standardmäßig *nicht* die eingegeben Zeichen an, sondern nur die Empfangenen. Deswegen muss der Microcontroller ein Echo zurücksenden. Dies sollte am besten in der Funktion `uart_readln` geschehen.

- Zeichenketten, die Ihr Programm sendet, sollten mit `CR LF` (`"\r\n"`) abgeschlossen werden, damit im Terminalprogramm ein Zeilenumbruch mit Wagenrücklauf angezeigt wird. 

#### Implementierung des Kommandozeileninterpreters

Können Sie Strings senden und Zeilen empfangen, entwickeln Sie als nächstes den Kommandozeileninterpreter, das Herzstück des Projekts. In einer Endlosschleife lesen Sie Befehlszeilen ein und führen diese aus.

Implementieren Sie die geforderten Funktionen und Kommandos. Zur Ansteuerung der RGB-LED und der LED-Leiste verwenden Sie am besten den Code aus den vorherigen Versuchen wieder.

## Abgabe

Demonstrieren und erklären Sie Ihre Lösung im Abgabegespräch.

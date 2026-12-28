# Versuch 3: Erzeugung von RGB-Farben mittels PWM durch den SysTick-Timer

## Kurzbeschreibung

In diesem Projekt wird die RGB-LED des RapidIO-Boards mit Hilfe von PWM (Pulse Width Modulation) angesteuert. Die Helligkeit der drei Farbkanäle Rot, Grün und Blau soll über einen Drehgeber eingestellt werden. Die PWM-Signale werden durch GPIO-Pins erzeugt mittels einer durch den SysTick-Timer bereitgestellten Zeitbasis. Durch Mischung unterschiedlicher Intensitäten der drei Grundfarben lassen sich verschiedene Farben erzeugen. Zur Benutzereingabe steht ein Drehgeber mit integriertem Drucktaster zur Verfügung. Da Drehgeber prellen können, muss eine geeignete Entprellung implementiert werden.

## Ziele

- Ansteuerung der RGB-LED mittels PWM.
- Erzeugung des PWM-Signals in Software mit dem SysTick-Timer als Zeitgeber.
- Einlesen und Entprellen des Drehgebers durch einen GPIO-Interrupt, so dass Schritte in beide Richtungen sauber gezählt werden.
- Einstellen der Farbe durch Veränderung der Helligkeit der drei Farbkanäle mittels des Drehgebers.

## Grundlagen

In diesem Kapitel finden Sie für den Versuch besonders relevante Themen aus der Vorlesung kurz zusammengefasst und auf das Wesentliche reduziert. Die Vorlesung liefert die Hintergründe und Beispiele zu den jeweiligen Themenkomplexen. 

### GPIO-Interrupts

GPIO-Pins können so konfiguriert werden, dass sie zu steigenden und bzw. oder fallenden Flanken Interrupts auslösen. So kann im Interrupt-Handler (IRQ Handler) asynchron auf eine Flanke reagiert werden. 

Die folgenden Schritte sind dazu nötig:

#### Konfigurieren der Interrupterzeugung des entsprechenden GPIO-Ports

Es gibt pro Port (`GPIOA`, `GPIOB`) einen Interrupt, die Interrupterzeugung kann pro Pin individuell konfiguriert werden. 

Die Register `GPIOn->POLARITY31_16` und `GPIOn->POLARITY15_0` ermöglichen für jeden Pin eine Auswahl der Flanke(n), die einen Interrupt erzeugen soll(en). Dabei stehen pro Pin zwei Bit zur Verfügung (weswegen für 32 Pins auch zwei Register nötig sind): 

* `00`: Deaktiviert
* `01`: steigende Flanke
* `10`: fallende Flanke
* `11`: beide Flanken

Dann setzt die Interruptlogik der GPIO-Ports zur jeweils ausgewählten Flanke ein dem Pin entsprechendes Bit im *Raw Interrupt Status* Register `GPIOn->CPU_INT.RIS`. Damit auch ein Interrupt-Request an den `NVIC` ausgelöst wird, muss der jeweilige Pin im *Interrupt Mask* Register `GPIOn->CPU_INT.IMASK` auch durch setzen des jeweiligen Bits zur Interrupterzeugung freigegeben werden.

Vgl. dazu auch das MSPM0-Manual und die Registerübersicht der zugelassenen Formelsammlung.

#### Aktivieren des Interrupts im NVIC

Jeder der Interrupts des `NVIC` muss im *Interrupt Service Enable* Register `NVIC->ISER` zunächst aktiviert werden, damit er an die CPU weitergegeben wird. Der `NVIC` verwaltet 32 Interrupts (IRQs). Für jeden IRQ gibt es ein entsprechendes Bit im `NVIC->ISER` Register.

**Beispiel**: Aktivieren von IRQ 10:

```C
NVIC->ISER = (1 << 10);
```

Da die meisten MSPM0G-Devices mehr als 32 Peripherieinterrupts benötigt, werden Interrupts teilweise in Gruppen zusammengefasst und gemeinsam auf einen NVIC-IRQ gemapped. 

Der `GPIOA`- und `GPIOB`-Interrupt sind dabei Teil der *Interrupt-Group* 1, die auf IRQ1 des `NVIC` liegt.

#### Programmieren des Interrupthandlers

Die im Projekt bereits angelegte Funktion `irq_handler_group1` ist in der Interrupt Vector Table bereits als Interrupthandler eingetragen und kann genutzt werden.

Im Group1-Handler muss noch unterschieden werden, welcher der gruppierten Interrupts tatsächlich ausgelöst wurde. Dazu kann das *Group 1 Interrupt Index* Register im CPU-Subsystem genutzt werden. Es ist zugänglich über `CPUSS->INTGRP[1].IIDX`. Der Index von `GPIOA` (`GPIOB`) ist `1` (`2`).

**Beispiel**: Unterscheidung zwischen GPIOA und GPIOB

```C
void irq_handler_group1()
{
        if (CPUSS->INTGRP[1].IIDX == 1) {
                /* IIDX == 1 means GPIOA IRQ */
                irq_handler_gpioa();
        } else if (CPUSS->INTGRP[1].IIDX == 2) {
                /* IIDX == 1 means GPIOB IRQ */
                irq_handler_gpiob();
        }
}
```

Im GPIO-Interrupt-Handler, der dann ausgeführt wird, muss anschließend noch unterschieden werden, welcher Pin den Interrupt ausgelöst hat (es könnten ja unterschiedliche Pins zu unterschiedlichen Bedingungen Interrupts auslösen). Dazu kann im Handler das *Masked Interrupt Status* Register `GPIOn->CPU_INT.MIS` gelesen werden, welches für jeden Pin ein entsprechendes `1`-Bit enthält, wenn die für den Pin in `POLARITYx_y` eingestellte Flanke aufgetreten ist und der Interrupt in `IMASK` aktiviert wurde.

Die Bits in `MIS` bzw. `RIS` müssen manuell zurückgesetzt werden durch Schreiben der entsprechenden Bits in das *Interrupt Clear* Register `GPIOn->CPU_INT.ICLR` um  den Interrupt zu quittieren.

**Beispiel**: Interrupthandler für PB3 und PB4

```C
void irq_handler_gpiob()
{
    int pins = GPIOB->CPU_INT.MIS;

    if (pins & (1 << 3)) {
        /* PB3 triggered interrupt */
    } 

    if (pins & (1 << 4)) {
        /* PB4 triggered interrupt */
    }

    /* Clear all interrupt requests */
    GPIOB->CPU_INT.ICLR = pins;
}
```

### SysTick-Timer

Der SysTick ist ein Core-interner 24-Bit Timer mit automatischem Reload der typischerweise dazu benutzt wird, periodische Interrupts zu erzeugen (z.B. für das Mitzählen der Zeit oder für zyklische Aufgaben).

#### Konfiguration und Periodendauer

Die Periodendauer des Timers kann über das *LOAD*-Register `SYSTICK->LOAD` konfiguriert werden. Der SysTick beginnt bei diesem Wert zu zählen, zählt mit der Systemtaktfrequenz (*System Clock*, hier 32 MHz) herunter und löst bei Erreichen von Null einen Interrupt aus. Danach beginnt er automatisch wieder bei dem in `LOAD` gespeicherten Wert von vorne.

Der Zusammenhang zwischen der Periodendauer der zyklischen Interrupts `T`, dem `LOAD`-Wert und der System-Clock-Frequenz `f_clk` ist dabei:

```
LOAD = T * f_clk - 1
```

Das zweite Register ist das *Control* Register `SYSTICK->CTRL`. Über dieses kann der Timer gestartet und gestoppt werden (Bit 0, `ENABLE`) sowie die Interrupterzeugung ein- und ausgeschaltet werden (Bit 1, `INTEN`). Bit 3 `CLKCRC` wählt aus zwei möglichen Clockquellen aus und muss beim MSPM0G immer auf `1` gesetzt werden.  

#### Interrupthandler

Der SysTick löst als Teil des Prozessors eine Core-Exception aus, die durch den Prozessor selbst verarbeitet wird und nicht über den `NVIC` läuft. Daher muss auch nichts im `NVIC` aktiviert werden. Sobald das `INTEN`-Bit in `SYSTICK->CTRL` gesetzt ist, ist die Interrupterzeugung aktiv. Der SysTick besitzt Vektornummer 15. Eine entsprechende Funktion `systick_irq_handler` ist bereits in der Vektortabelle eingetragen und steht im Projekt zur Verfügung.

## Softwarekonzept

### Pulsweitenmodulation (PWM)

#### Was ist PWM?

PWM ist eine Methode, die mittlere Leistungsaufnahme eines Aktors (z.B. LED, DC-Motor, ...) durch schnelles Ein- und Ausschalten eines binäres Signals zu steuern. Bei einem Motor stellt sich dadurch eine höhere oder geringere Drehzahl ein, bei einer LED verändert sich die wahrgenommene Helligkeit.

Ein PWM-Signal besteht aus einer festen Periodendauer. Innerhalb dieser Periode wird das Signal für einen bestimmten Anteil der Zeit auf logisch High gesetzt:

![PWM Duty Cycle](./img/pmc_pwm.png)

Das Verhältnis von Einschaltzeit zur gesamten Periodendauer wird als **Duty Cycle** bezeichnet. Bei ausreichend hoher Frequenz erscheint eine LED für das menschliche Auge umso heller, je größer der Duty Cycle ist.

RGB-LEDs bestehen aus drei einzelnen LEDs (Rot, Grün und Blau). Durch unterschiedliche Duty Cycles der drei Kanäle können beliebige Farben erzeugt werden:

- Orange: 100% Rot, 40% Grün, 0% Blau (`#ff6600`)
- Cyan: 6% Rot, 65% Grün, 72% Blau (`#10a5b7`)

*Meist werden PWM-Signale - anders als in diesem Versuch - in Hardware durch einen dafür geeigneten Timer erzeugt, der direkt einen Pin ansteuern und zu gewissen Zeitpunkten in der Timerperiode (zu Beginn und zu einem festgelegten Schwellwert) togglen kann.*

#### PWM mit dem SysTick-Timer 

In diesem Versuch sollen die PWM-Signale für die RGB-LED in Software (also durch Togglen der Bits in `GPIO->DOUT`) mit dem SysTick-Timer als Zeitbasis erzeugt werden.

Die Helligkeit wird als 8-Bit-Wert (0..255) dargestellt, wobei ein Wert von 0 einem Duty-Cycle von 0 % entspricht, und ein Wert von 255 einem Duty-Cycle von 100 %. Dazu wird eine PWM-Periode in 256 Schritte unterteilt. Die Schrittdauer wird durch den SysTick-Interrupt realisiert. Zu Beginn der Periode (*Schritt 0*) wird der PWM-Ausgang auf `1` gesetzt (LED an). Mit jedem SysTick-Interrupt wird der Schritt weitergezählt.

Ist der gespeicherte Helligkeitswert in Schritten erreicht (z.B. 153) wird der Pin wieder auf `0` gesetzt (LED aus). Nach *Schritt 255* beginnt der PWM-Zyklus von vorne. Je größer der Helligkeitswert, desto länger leuchtet die LED und desto höher ist die wahrgenommene Helligkeit.

Für eine RGB-LED kann nun für jeden Farbkanal ein 8-Bit-Helligkeitswert gespeichert werden, bei dem innerhalb des PWM-Zyklus die entsprechende LED ausgeschaltet wird. Dies passt auch zur üblichen Darstellung von RGB-Farben als 24-Bit mit 8-Bit pro Kanal.

**Beispiel**: `#00ff99`: Rot `0`, Grün `255` und Blau `153`, entsprechend Tastverhältnissen 0%, 100% und 60% (153/255) für R, G und B.

Für diesen Versuch soll der `SysTick` eine Tick-Rate von 10 kHz erzeugen, also alle 100 us einen Interrupt. Damit ergibt sich eine PWM-Periode von 100 us * 256 = 25.6 ms, bzw. eine PWM-Frequenz von 40 Hz. Dies ist gerade noch schnell genug, um kein Flackern wahrzunehmen.

Eine globale Variable `ticks` kann im Interrupt-Handler inkrementiert werden und dient als Systemzeit. 

```C
volatile uint32_t ticks;
```

Diese Variable kann zu mehreren Zwecken verwendet werden:

- Zeitbasis für die Erzeugung der PWM-Signale: ein Tick ist ein Zeitschritt in der PWM-Periode, 256 Ticks sind eine vollständige PWM-Periode.
- Zeitzähler zum Entprellen der Encodersignale (siehe weiter unten).

Aufgrund der mehrfachen Nutzung empfiehlt es sich, `ticks` nicht nach jeder PWM-Periode zurückzusetzen, sondern für die PWM-Erzeugung `ticks % 256` zu verwenden. Dieser Ausdruck bestimmt den Rest der Division `ticks / 256` und durchläuft innerhalb einer Periode die Werte (0..255). 

```C
if ((ticks % 256) == 0) {
    /* PWM period begins */
} else if ((ticks % 256) == pwm_red) {
    /* pwm_red holds the value [0..255] within the current period
       at which the red LED should be turned off.

       Since (ticks % 256) is the remainder of (ticks / 256), it
       represents the current value [0..255] within the PWM period. */
}
/* ... */
```

Das Schalten der PWM-Pins kann entweder direkt im Interrupt-Handler des `SysTick` oder in einer Endlosschleife in `main` durchgeführt werden, die einmal pro Tick ausgeführt wird. 

### Drehgeber (Encoder)

Auf dem RapidIO-Board ist ein Drehgeber verbaut, der als einfaches Input-Device zur Steuerung der RGB-Farbe benutzt werden kann. Drehen nach rechts oder links soll die Helligkeit des gewählten Kanals erhöhen bzw. verringern. Ein Drücken des Knopfes soll zyklisch zwischen den Kanälen R, G und B umschalten. Ein längeres Drücken (> 1 s) soll alle Farben auf 0 zurücksetzen.

#### Funktionsprinzip und Zählen der Encoderschritte

Im Gegensatz zu Potentiometern liefern mechanische Drehgeber keine analoge Spannung. Stattdessen erzeugen sie digitale Signale.

Der auf dem RapidIO-Board verwendete Drehgeber besitzt zwei Signale (PHA und PHB), die über GPIO-Pins eingelesen werden können. Zwischen zwei Raststellungen erzeugen beide Signale jeweils einen kurzen Low-Pegel. Welches Signal zuerst wechselt, hängt von der Drehrichtung ab.

Beispielhaft ergibt sich folgendes Timing:

![Encodersignale](./img/pmc_encoder.png)

Durch Auswertung der Signalreihenfolge kann die Drehrichtung bestimmt werden. Zusätzlich verfügt der Encoder über eine Tastenfunktion, die durch einen dritten GPIO-Pin ausgewertet werden kann.

**Hinweis**: Mechanische Kontakte prellen. Ohne geeignete Entprellung können dadurch Schritte mehrfach erkannt werden oder vollständig verloren gehen.

In diesem Versuch soll der Drehgeber durch einen GPIO-Interrupt des Pins PHA ausgewertet werden. Im Interrupt-Handler kann dann anhand des Zustands von PHB die Drehrichtung bestimmt werden und eine globale Variable `encsteps` entsprechend inkrementiert oder dekrementiert werden. Durch Auswertung von `encsteps` kann dann eine einfache Nutzerinteraktion implementiert werden. 

Die Tasterfunktion kann durch Polling oder ebenfalls durch einen GPIO-Interrupt implementiert werden.

#### Entprellen der Encodersignale

PHA und Tastersignal müssen entprellt werden um die Eingaben zuverlässig zu erkennen. Zum Entprellen von PHA soll nur dann auf eine Flanke reagiert werden, wenn die letzte erkannte Flanke mindestens eine festgelegte `DEBOUNCE_TIME` lang her ist.

```C
/* Ignore events that come within DEBOUNCE_TIME */
if (ticks <= ticks_lastedge + DEBOUNCE_TIME) {
    return;
}
```

Die Tasterfunktion kann entweder genau wie PHA entprellt werden falls ein Interrupt dafür genutzt wird, oder durch eine geeignete Polling-Rate im Thread. Auch für das Polling kann `ticks` als Zeitbasis genutzt werden:

```C
if ((ticks % POLL_INTVL) == 0) {
    int encbtn = enc_btn_poll();
}
```

Beachten Sie hierzu, dass ihre Schleife im Thread pro Tick ggf. mehrfach laufen kann. Sie können dies verhindern, indem Sie die Schleife nur bei Veränderung von `ticks` durchführen:

```C
uint32_t old_ticks = 0;
while (1) {
    if (ticks != old_ticks) {
        /* ... */
    }
    /* ... */
}
```

... oder `wfi` (*Wait for Interrupt*) nutzen:

```C
while (1) {
    /* ... */
    __asm("wfi");
}
```

## Anforderungen

Implementieren Sie einen RGB-Farbmischer mit folgenden Eigenschaften:

- Die RGB-LED zeigt die aktuell eingestellte Farbe an.
- Jeder Farbkanal besitzt einen 8-Bit-Helligkeitswert von 0 bis 255.
- Der SysTick zählt die Variable `ticks` alle 100 us hoch.
- Die PWM-Periode daurt 256 `ticks`.
- Durch Drehen des Encoders wird der aktuell ausgewählte Farbkanal verändert.
- Eine kurze Betätigung des Encoder-Tasters schaltet zyklisch zwischen den Farbkanälen um (Rot → Grün → Blau → Rot → ...)
- Eine lange Betätigung (mindestens 1 s) setzt alle drei Farbkanäle auf den Wert 0 zurück.
- Der Encoder muss zuverlässig entprellt werden.
- Keine Drehbewegung darf mehrfach gezählt werden.
- Drehbewegungen dürfen nicht verloren gehen.

## Durchführung

Die Initialisierung der RGB-LED können Sie aus dem vorherigen Versuch übernehmen.

### Erzeugung der Zeitbasis

Initialisieren Sie zunächst den SysTick so, dass er alle 100 us einen Interrupt erzeugt und legen Sie eine globale Variable `ticks` an, die hochgezählt wird.

### PWM

Implementieren Sie nun die weiter oben beschriebene Logik um die drei PWM-Signale für Rot, Grün und Blau zu erzeugen. Dies kann im SysTick-Handler oder im Thread gemacht werden.

Testen Sie die Implementierung, indem Sie R, G und B mit verschiedenen Helligkeiten ansteuern und mit dem Debugger nachvollziehen ob Ihre Software so funktioniert wie gedacht.

### Drehgeber einlesen

Ermitteln Sie anhand des Schaltplans die Anschlüsse von PHA und PHB sowie für den Encodertaster und initialisieren Sie die Pins in `IOMUX` entsprechend ihrer Beschaltung. 

Implementieren Sie anschließend einen Interrupt-Handler für PHA, in dem eine globale Variable `encsteps` abhängig von der Drehrichtung hoch- bzw. heruntergezählt wird.

Schreiben Sie außerdem eine Funktion zum Einlesen des Encodertasters (z.B. `enc_btn_poll()` wenn Sie pollen oder einen entsprechenden Interrupt-Handler der eine globale Variable `enc_btnstate` setzt).

### Encoder entprellen

Implementieren Sie eine geeignete Entprellung wie weiter oben beschrieben.

Geben Sie den aktuellen Encoderzählerwert auf der LED-Leiste aus, um die Funktionsfähigkeit Ihrer Implementierung zu überprüfen. Der bereits in V1 verwendete Treiber für den I/O-Expander steht hierfür wieder zur Verfügung. Die API ist `ioexp.h` zu finden.

### Bedienkonzept implementieren

Eine kurze Betätigung des Encoder-Tasters soll den aktiven Kanal wechseln. Eine lange Betätigung des Tasters (mindestens 1 s) soll alle drei Helligkeitswerte auf 0 zurücksetzen. Drehbewegungen des Encoders sollen jeweils den aktuell ausgewählten Kanal verändern (zwischen 0 und 255).

## Abgabe

Zur Abgabe müssen Sie Ihre Implementierung vorführen und den Code erklären.

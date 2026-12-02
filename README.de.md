# Textzeile

Eine Zeile Text auf einer Kachel, so groß wie du willst: in einer der Schriftgrößen des Bildschirms oder der größten,
die passt, weiter skaliert in Prozent, **fett**, unterstrichen, links, mittig oder rechts, in der normalen, der grauen
oder der Akzentfarbe des Bildschirms, auf einer Kachel in der Farbe deiner Wahl.

## Einrichten

1. Füge das Plugin in Tessera einem Bildschirm hinzu. Der Bildschirm wird einmal neu gebaut.
2. Lege unter Layout die Kachel **Textzeile** aus der Gruppe Plugins der Bibliothek an. Sie kann von 1×1 bis zum ganzen
   Raster des Bildschirms groß sein (auf den 10-Zoll-Bildschirmen 5×5) oder eine Seite allein füllen.
3. Trag im Inspektor den **Text** ein (bis 64 Zeichen) und wähle, wie er aussieht:

| Option | Was sie tut |
|---|---|
| **Größe** | Auto (die größte, die in die Kachel passt) oder S, M, L, XL, XXL: die fünf Schriften des Bildschirms |
| **Skalierung** | 50 bis 300 %, zusätzlich zur Größe. Über 100 % werden die Buchstaben etwas weicher, weil sie größer gezeichnet werden, als die Schrift gemacht ist |
| **Fett** | kräftigere Striche |
| **Unterstrichen** | eine Linie unter dem Text |
| **Ausrichtung** | links, Mitte, rechts |
| **Farbe** | Normal, Grau, Akzent |
| **Hintergrund** | die Farbe der Kachel: Standard, Rot, Orange, Gelb, Grün, Mint, Blau, Lila, Pink, Grau. Eine Textfarbe, die darauf schlecht zu lesen wäre, wird Normal |
| **Entität für {state}** | optional: ihr Zustand ersetzt `{state}` im Text (`Draußen {state} °C`) oder steht allein, wenn der Text leer ist |

## Gut zu wissen

- Getestet auf dem CrowPanel Advanced 10.1 ESP32-P4.
- Der Bildschirm hat feste Schriften, und ein Plugin bringt keine eigenen mit. Fett wird deshalb gezeichnet, indem
  derselbe Text zweimal minimal versetzt erscheint. Das klappt in jeder Größe und bei jeder Skalierung.
- Eine Zeile wird nie größer als ihre Kachel: Eine Skalierung, die sie zu hoch machen würde, wird so weit verringert,
  dass sie passt, und zu langer Text wird mit „…“ abgeschnitten.
- Es braucht ein Tessera mit Plugin-API 0.26 oder neuer (für den Hintergrund).
- Die Kachel hat eine Zeile. Für mehrere Zeilen, Überschriften und Farben in einer Kachel passt Tesseras eigene Kachel
  **Vorlage** (Template) besser.

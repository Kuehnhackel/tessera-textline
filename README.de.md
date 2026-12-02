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

## Ein Hobbyprojekt

Ich mache dieses Plugin in meiner Freizeit, privat und nicht für Geld, und teile es kostenlos als Open Source unter der
[MIT-Lizenz](LICENSE). Es bleibt kostenlos: Es gibt keine bezahlte Version, keine bezahlten Funktionen und keinen
bezahlten Support.

Fehlermeldungen und Ideen sind willkommen. Bitte bedenke dabei:

- Es gibt keinen Support und keine zugesagte Antwortzeit. Ich antworte, wenn ich Zeit habe, und das kann Tage oder
  Wochen dauern.
- Nicht jeder Wunsch wird umgesetzt. Ich baue ein, was zum Plugin passt und was ich auf Dauer pflegen kann.
- Pull Requests sind willkommen. Für eine größere Änderung öffne bitte zuerst ein Issue, damit wir uns über den Weg
  einig werden.

### Keine Gewährleistung, keine Haftung

Das Plugin wird so bereitgestellt, wie es ist, ohne Gewährleistung und ohne zugesagten Support, Updates oder
Fehlerbehebungen. Du nutzt es auf eigenes Risiko. Soweit gesetzlich zulässig, hafte ich nicht für Schäden oder
Datenverlust durch seine Nutzung. Die vollständigen Bedingungen stehen in der [MIT-Lizenz](LICENSE).

### Spendier mir einen Kaffee

Wenn dir das Plugin nützt und du Danke sagen möchtest, kannst du mir einen Kaffee spendieren. Das ist ganz freiwillig:
ein Dankeschön, keine Bezahlung. Es kauft keinen Support, keine Funktion und keine Antwortzeit, und das Plugin ist für
alle gleich, ob sie etwas geben oder nicht.

[![Buy me a coffee](https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20coffee&emoji=%E2%98%95&slug=kuehnhackel&button_colour=FFDD00&font_colour=000000&font_family=Cookie&outline_colour=000000&coffee_colour=ffffff)](https://buymeacoffee.com/kuehnhackel)

☕ [buymeacoffee.com/kuehnhackel](https://buymeacoffee.com/kuehnhackel)

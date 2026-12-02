# Text line

One line of text on a tile, as large as you like: one of the screen's text sizes or the largest that fits, scaled
further in percent, **bold**, underlined, left, centred or right, in the screen's normal, grey or accent colour, on a tile of the colour you choose.

## Set up

1. Add the plugin to a screen in Tessera. The screen is built again once.
2. Under Layout, add the tile **Text line** from the Plugins group of the library. It can be anything from 1×1 to the
   screen's whole grid (5×5 on the 10-inch screens), or fill a page alone.
3. In the inspector, type the **Text** (up to 64 characters) and choose how it looks:

| Option | What it does |
|---|---|
| **Size** | Auto (the largest that fits the tile), or S, M, L, XL, XXL: the screen's five text fonts |
| **Scale** | 50 to 300 %, on top of the size. Above 100 % the letters get a little softer, since they are drawn larger than the font was made |
| **Bold** | heavier strokes |
| **Underlined** | a line under the text |
| **Alignment** | left, centre, right |
| **Colour** | normal, grey, accent |
| **Background** | the tile's colour: default, red, orange, yellow, green, mint, blue, purple, pink, grey. A text colour that would be hard to read on it shows as normal |
| **Entity for {state}** | optional: its state replaces `{state}` in the text (`Outside {state} °C`), or stands alone when the text is empty |

## Good to know

- Tried on the CrowPanel Advanced 10.1 ESP32-P4.
- The screen has a fixed set of fonts and a plugin brings none, so bold is drawn as the same words twice, a hair apart.
  It works in every size and at every scale.
- A line never grows past its tile: a scale that would make it taller is taken down to fit, and a text that is too
  long is cut with dots.
- It needs a Tessera with plugin API 0.26 or newer (for the background).
- The tile keeps one line. For several lines, headings and colours in one tile, Tessera's own **Template** tile is the
  better fit.

## A hobby project

I make this plugin in my spare time, privately and not for money, and share it free as open source under the
[MIT License](LICENSE). It stays free: there is no paid version, no paid feature and no paid support.

Bug reports and ideas are welcome. Please keep in mind:

- There is no support and no promised response time. I answer when I can, and that may take days or weeks.
- Not every wish gets built. I add what fits the plugin and what I can keep working for a long time.
- Pull requests are welcome. For a larger change, please open an issue first, so we can agree on the way.

### No warranty, no liability

The plugin comes "as is", without any warranty and without promised support, updates or fixes. You use it at your own
risk. As far as the law allows, I am not liable for any damage or loss of data from using it. The full terms are in
the [MIT License](LICENSE).

### Buy me a coffee

If the plugin is useful to you and you would like to say thank you, you can buy me a coffee. It is entirely voluntary:
a thank-you, not a payment. It buys no support, no feature and no response time, and the plugin is the same for
everyone, whether they give or not.

[![Buy me a coffee](https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20coffee&emoji=%E2%98%95&slug=kuehnhackel&button_colour=FFDD00&font_colour=000000&font_family=Cookie&outline_colour=000000&coffee_colour=ffffff)](https://buymeacoffee.com/kuehnhackel)

☕ [buymeacoffee.com/kuehnhackel](https://buymeacoffee.com/kuehnhackel)

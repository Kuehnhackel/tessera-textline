#include "textline.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>

namespace esphome::textline {

using tessera::Font;
namespace ui = tessera::ui;

// The screen's text fonts. Which is larger differs per board only in pixels, not in order, but the tile measures them
// anyway: size S is the smallest line height, XXL the largest.
static constexpr Font TEXT_FONTS[] = {Font::BODY, Font::BODY_LARGE, Font::TITLE, Font::HEADLINE, Font::VALUE};
static constexpr int FONT_COUNT = sizeof(TEXT_FONTS) / sizeof(TEXT_FONTS[0]);

enum class Align : uint8_t { LEFT, CENTER, RIGHT };

// The fonts from the smallest line to the largest, as this board has them.
static void fonts_by_size(Font out[FONT_COUNT]) {
  std::copy(TEXT_FONTS, TEXT_FONTS + FONT_COUNT, out);
  std::stable_sort(out, out + FONT_COUNT, [](Font a, Font b) { return ui::line_height(a) < ui::line_height(b); });
}

// "auto" is -1, "s" to "xxl" are 0 to 4.
static int size_of(const char *value) {
  static const char *const NAMES[] = {"s", "m", "l", "xl", "xxl"};
  for (int i = 0; i < FONT_COUNT; i++)
    if (strcmp(value, NAMES[i]) == 0) return i;
  return -1;
}

// The card's colour by the option's value; NONE leaves the card the person chose (the plain one).
static tessera::CardColor card_of(const char *value) {
  using tessera::CardColor;
  static const struct { const char *name; CardColor color; } COLORS[] = {
      {"red", CardColor::RED},     {"orange", CardColor::ORANGE}, {"yellow", CardColor::YELLOW},
      {"green", CardColor::GREEN}, {"mint", CardColor::MINT},     {"blue", CardColor::BLUE},
      {"purple", CardColor::PURPLE}, {"pink", CardColor::PINK},   {"gray", CardColor::GRAY}};
  for (const auto &c : COLORS)
    if (strcmp(value, c.name) == 0) return c.color;
  return CardColor::NONE;
}

// How light a colour looks, 0 to 255 (LVGL's own measure, as the core uses it).
static int lightness(lv_color_t c) { return lv_color_brightness(c); }

static void copy(char *to, size_t room, const char *from) {
  strncpy(to, from ? from : "", room - 1);
  to[room - 1] = '\0';
}

class LineTile : public tessera::Tile {
 public:
  explicit LineTile(TextLine *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override {
    width_ = c.width;
    height_ = c.height;
    copy(text_, sizeof(text_), c.options["text"] | "");
    size_ = size_of(c.options["size"] | "auto");
    scale_ = std::clamp(static_cast<int>(c.options["scale"] | 100.0f), 50, 300);  // a number may come as 100.0
    bold_ = c.options["bold"] | false;
    underline_ = c.options["underline"] | false;
    const char *align = c.options["align"] | "center";
    align_ = strcmp(align, "left") == 0 ? Align::LEFT : strcmp(align, "right") == 0 ? Align::RIGHT : Align::CENTER;
    const char *color = c.options["color"] | "ink";
    chosen_ = strcmp(color, "muted") == 0 ? theme::MUTED : strcmp(color, "accent") == 0 ? theme::ACCENT : theme::INK;
    card_ = card_of(c.options["background"] | "auto");
    const char *source = c.options["source"] | "";
    has_source_ = source[0] != '\0';

    // Bold: the same words a second time, a hair to the right, under the first. The screen's fonts have no bold face
    // in every size, so this is the one way that works in all five and at every scale.
    if (bold_) shadow_ = ui::label(c.parent, Font::BODY, theme::INK);
    label_ = ui::label(c.parent, Font::BODY, theme::INK);
    paint_colors();
    for (lv_obj_t *part : {shadow_, label_}) {
      if (!part) continue;
      lv_obj_set_style_text_decor(part, underline_ ? LV_TEXT_DECOR_UNDERLINE : LV_TEXT_DECOR_NONE, 0);
      lv_obj_set_style_text_align(part, LV_TEXT_ALIGN_LEFT, 0);
    }
    layout();
  }

  void on_state(JsonObjectConst data) override {
    if (!has_source_) return;
    JsonObjectConst source = data["entities"]["source"];
    char state[sizeof(state_)];
    copy(state, sizeof(state), source.isNull() ? "" : (source["state"] | ""));
    if (strcmp(state, state_) == 0) return;
    copy(state_, sizeof(state_), state);
    layout();
  }

  void on_theme() override { paint_colors(); }

 protected:
  // The card in its colour, and the words in theirs: the grey or the accent where it stands out from the card, else
  // the ink, which every card of the screen is made for. Called in create() and on_theme(), calls of the tile, as
  // ui::set_card_color asks; a change of the look gives every colour another value.
  void paint_colors() {
    if (card_ != tessera::CardColor::NONE) ui::set_card_color(card_);
    theme::Role role = chosen_;
    if (role != theme::INK && std::abs(lightness(ui::color(role)) - lightness(ui::card_color())) < 70) role = theme::INK;
    for (lv_obj_t *part : {shadow_, label_})
      if (part) ui::set_color(part, role);
  }

  // What the line says: the text with {state} filled in, the state alone when there is no text, and a word that asks
  // for a text when there is neither.
  std::string shown() const {
    std::string text = text_;
    const std::string mark = "{state}";
    for (size_t at = text.find(mark); at != std::string::npos; at = text.find(mark, at + strlen(state_)))
      text.replace(at, mark.size(), state_);
    if (text.empty()) text = state_;
    if (text.empty() && !has_source_) text = plugin_->text("empty");
    return text;
  }

  // The font of the line: the chosen size, or for "auto" the largest whose line fits the tile at the chosen scale.
  Font font_for(const std::string &text, float scale) const {
    Font fonts[FONT_COUNT];
    fonts_by_size(fonts);
    if (size_ >= 0) return fonts[size_];
    for (int i = FONT_COUNT - 1; i > 0; i--) {
      const Font f = fonts[i];
      if (ui::text_width(text, f) * scale <= width_ && ui::line_height(f) * scale <= height_) return f;
    }
    return fonts[0];
  }

  void layout() {
    const std::string text = shown();
    float scale = scale_ / 100.0f;
    const Font font = font_for(text, scale);
    const int line = std::max(1, ui::line_height(font));
    // A line never stands out of its tile: a scale that would make it taller than the tile is taken down to fit.
    scale = std::min(scale, static_cast<float>(height_) / line);
    const int offset = bold_ ? std::max(1, line / 22) : 0;  // how far the bold copy stands to the right

    // Unscaled widths: the label's own, at most what fits the tile once scaled (a longer text is cut with dots).
    const int room = std::max(1, static_cast<int>(width_ / scale) - offset);
    const int wide = std::max(1, std::min(ui::text_width(text, font) + 1, room));
    const int scaled = static_cast<int>((wide + offset) * scale);

    int middle;  // where the middle of the line stands, in the tile
    switch (align_) {
      case Align::LEFT: middle = scaled / 2; break;
      case Align::RIGHT: middle = width_ - scaled / 2; break;
      default: middle = width_ / 2; break;
    }
    const int x = middle - (wide + offset) / 2;
    const int y = height_ / 2 - line / 2;
    const int32_t zoom = static_cast<int32_t>(LV_SCALE_NONE * scale);

    place(label_, font, text, x, y, wide, line, zoom, (wide + offset) / 2);
    place(shadow_, font, text, x + offset, y, wide, line, zoom, (wide + offset) / 2 - offset);
  }

  // One label at its place, scaled around the middle of the whole line (the bold copy shares that middle).
  static void place(lv_obj_t *part, Font font, const std::string &text, int x, int y, int w, int h, int32_t zoom,
                    int pivot_x) {
    if (!part) return;
    ui::set_font(part, font);
    ui::set_text(part, text);
    lv_obj_set_size(part, w, h);
    lv_obj_set_pos(part, x, y);
    lv_obj_set_style_transform_pivot_x(part, pivot_x, 0);
    lv_obj_set_style_transform_pivot_y(part, h / 2, 0);
    lv_obj_set_style_transform_scale(part, zoom, 0);
  }

  TextLine *plugin_;
  int width_ = 0, height_ = 0;
  char text_[260] = "";  // 64 characters, of up to 4 bytes each
  char state_[56] = "";
  int size_ = -1;      // -1 auto, 0 to 4 S to XXL
  int scale_ = 100;    // percent
  bool bold_ = false, underline_ = false, has_source_ = false;
  Align align_ = Align::CENTER;
  theme::Role chosen_ = theme::INK;                   // the colour of the words the editor chose
  tessera::CardColor card_ = tessera::CardColor::NONE;  // the card's own colour, NONE for the person's
  lv_obj_t *label_{}, *shadow_{};
};

void TextLine::setup() {
  add_tile("line", [this]() { return new LineTile(this); });
}

}  // namespace esphome::textline

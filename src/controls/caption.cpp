// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/controls/caption.hpp"

#include <cmath>

namespace uwd {

void Caption::set_text(Label text) {
  text_ = std::move(text);
  data_changed();
}

void Caption::set_size(float size) {
  if (!(std::isfinite(size) && size > 0) || size == size_) return;
  size_ = size;
  invalidate();
  relayout();
}

void Caption::set_align(Align align) {
  align_ = align;
  invalidate();
}

void Caption::set_bold(bool bold) {
  bold_ = bold;
  invalidate();
}

void Caption::set_ink(Ink ink) {
  ink_ = ink;
  invalidate();
}

void Caption::draw(Frame& frame) {
  const auto text = text_.in(frame.language());
  frame.readout(text);
  const auto& area = bounds();
  const float x = align_ == Align::left ? area.x : align_ == Align::right ? area.right() : area.x + area.width / 2;
  frame.paint.text(text, {x, area.y + area.height / 2}, size_, ink_.in(frame.theme), align_, bold_, area.width);
}

} // namespace uwd

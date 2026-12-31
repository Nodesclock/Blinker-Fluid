// Copyright 2026 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
#ifndef CONTENT_BROWSER_RENDERER_HOST_IOS_IME_CONTEXT_H_
#define CONTENT_BROWSER_RENDERER_HOST_IOS_IME_CONTEXT_H_

#include <algorithm>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace content {
// UIKit queries the document synchronously, before Blink acknowledges each
// composition. Both APIs count UTF-16 code units, not rendered glyphs.
struct IOSImeContext {
  std::u16string value;
  size_t start;
  size_t length;
  size_t selection_start;
  size_t selection_end;

  void Update(std::u16string_view marked, size_t location, size_t count) {
    value.replace(start, length, marked);
    length = marked.size();
    location = std::min(location, length);
    selection_start = start + location;
    selection_end = selection_start + std::min(count, length - location);
  }

  static std::optional<size_t> Move(size_t position, ptrdiff_t delta,
                                    size_t limit) {
    if (position > limit ||
        (delta < 0 ? size_t{0} - static_cast<size_t>(delta) > position
                   : static_cast<size_t>(delta) > limit - position)) {
      return std::nullopt;
    }
    return position + static_cast<size_t>(delta);
  }
};
}  // namespace content

#endif  // CONTENT_BROWSER_RENDERER_HOST_IOS_IME_CONTEXT_H_

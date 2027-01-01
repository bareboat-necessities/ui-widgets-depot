// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include <cstdio>

// Counts failures and carries on. main() returns test::result().
namespace test {
inline int failures = 0;
inline int result() {
  if (failures > 0) std::fprintf(stderr, "%d checks failed\n", failures);
  return failures > 0 ? 1 : 0;
}
} // namespace test

#define CHECK(...)                                                                     \
  do {                                                                                 \
    if (!(__VA_ARGS__)) {                                                              \
      std::fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #__VA_ARGS__);   \
      ++test::failures;                                                                \
    }                                                                                  \
  } while (false)

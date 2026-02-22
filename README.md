# bitset_utils

Bit manipulation utilities for modern C++.

bitset_utils provides small, fast helpers for bit flags, masks, bit
extraction, popcount and low-level bit operations.

It is header-only, constexpr-friendly and designed for performance-
sensitive systems.

Perfect for:

-   Flag management
-   Protocol parsing
-   Bit packing
-   Embedded systems
-   ECS systems
-   Permission masks
-   Network headers

## Why bitset_utils?

Working directly with bitwise operators is powerful but error-prone.

This library provides:

-   Clear helper functions instead of manual bit shifting
-   Safe mask generation
-   Efficient popcount
-   Extract and insert helpers
-   Power-of-two checks
-   Compiler intrinsic usage when available

You get readable code without sacrificing performance.

## Installation

### Using Vix Registry

``` bash
vix add gaspardkirira/bitset_utils
vix deps
```

### Manual

Clone the repository:

``` bash
git clone https://github.com/GaspardKirira/bitset_utils.git
```

Add the `include/` directory to your project.

## Quick Example

``` cpp
#include <bitset_utils/bitset_utils.hpp>
#include <iostream>
#include <cstdint>

int main()
{
  using namespace bitset_utils;

  std::uint32_t flags = 0;

  flags = set(flags, 1);
  flags = set(flags, 3);

  if (test(flags, 1))
    std::cout << "Bit 1 is set\n";

  std::cout << "Bits set: "
            << popcount(flags) << "\n";
}
```

## Bit Packing Example

``` cpp
#include <bitset_utils/bitset_utils.hpp>
#include <iostream>
#include <cstdint>

int main()
{
  using namespace bitset_utils;

  std::uint32_t value = 0;

  // Layout:
  // bits 0-3  : version
  // bits 4-7  : type
  // bits 8-15 : flags

  value = insert<std::uint32_t>(value, 2, 0, 3);
  value = insert<std::uint32_t>(value, 5, 4, 7);
  value = insert<std::uint32_t>(value, 0xAA, 8, 15);

  std::cout << "Version: "
            << extract(value, 0, 3) << "\n";
}
```

## Features

-   Header-only
-   C++17 compatible
-   constexpr-friendly helpers
-   Compiler intrinsics for popcount and ctz
-   Works with all integral types
-   No global state
-   Zero dependencies

## API Overview

``` cpp
test(value, pos);
set(value, pos);
clear(value, pos);
toggle(value, pos);

mask<T>(pos);
mask_range<T>(from, to);

popcount(value);
is_power_of_two(value);
ctz(value);

extract(value, from, to);
insert(value, bits, from, to);
```

## Performance Notes

-   Uses compiler intrinsics (`__builtin_popcount`, `__builtin_ctz`)
    when available
-   Falls back to portable bit tricks otherwise
-   All helpers are inline
-   No dynamic allocation
-   No runtime overhead abstractions

## Type Requirements

All functions require integral types:

``` cpp
static_assert(std::is_integral_v<T>);
```

Floating point types are not supported.

## Tests

Run:

``` bash
vix build
vix tests
```

## License

MIT License
Copyright (c) Gaspard Kirira


#include <bitset_utils/bitset_utils.hpp>
#include <iostream>
#include <cstdint>

int main()
{
  using namespace bitset_utils;

  std::uint32_t packed = 0;

  // Layout:
  // bits 0-3   = version
  // bits 4-7   = type
  // bits 8-15  = flags

  packed = insert<std::uint32_t>(packed, 3, 0, 3);
  packed = insert<std::uint32_t>(packed, 5, 4, 7);
  packed = insert<std::uint32_t>(packed, 0xAB, 8, 15);

  std::cout << "Packed value: " << packed << "\n";

  std::cout << "Version: "
            << extract(packed, 0, 3) << "\n";

  std::cout << "Type: "
            << extract(packed, 4, 7) << "\n";

  std::cout << "Flags: "
            << extract(packed, 8, 15) << "\n";

  return 0;
}

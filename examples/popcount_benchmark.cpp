#include <bitset_utils/bitset_utils.hpp>
#include <iostream>
#include <cstdint>

int main()
{
  using namespace bitset_utils;

  std::uint64_t mask = 0;

  for (int i = 0; i < 64; i += 2)
    mask = set(mask, i);

  std::cout << "Mask: " << mask << "\n";
  std::cout << "Bits set: "
            << popcount(mask) << "\n";

  if (is_power_of_two(mask))
    std::cout << "Power of two\n";
  else
    std::cout << "Not power of two\n";

  return 0;
}

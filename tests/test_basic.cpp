#include <bitset_utils/bitset_utils.hpp>
#include <cassert>
#include <cstdint>

int main()
{
  using namespace bitset_utils;

  std::uint32_t v = 0;

  v = set(v, 3);
  assert(test(v, 3));
  assert(popcount(v) == 1);

  v = toggle(v, 3);
  assert(!test(v, 3));

  v = insert<std::uint32_t>(v, 0b101, 4, 6);
  assert(extract(v, 4, 6) == 0b101);

  assert(is_power_of_two<std::uint32_t>(8));
  assert(!is_power_of_two<std::uint32_t>(10));

  return 0;
}

#include <bitset_utils/bitset_utils.hpp>
#include <iostream>
#include <cstdint>

int main()
{
  using namespace bitset_utils;

  std::uint32_t permissions = 0;

  permissions = set(permissions, 0); // read
  permissions = set(permissions, 1); // write

  if (test(permissions, 0))
    std::cout << "Read allowed\n";

  if (test(permissions, 1))
    std::cout << "Write allowed\n";

  permissions = clear(permissions, 1);

  std::cout << "Permission bits set: "
            << popcount(permissions) << "\n";

  return 0;
}

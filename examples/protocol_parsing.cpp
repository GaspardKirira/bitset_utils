#include <bitset_utils/bitset_utils.hpp>
#include <iostream>
#include <cstdint>

int main()
{
  using namespace bitset_utils;

  // Fake 32-bit header
  // bit 31: urgent
  // bits 16-30: length
  // bits 0-15: id

  std::uint32_t header = 0;

  header = set(header, 31);
  header = insert<std::uint32_t>(header, 512, 16, 30);
  header = insert<std::uint32_t>(header, 42, 0, 15);

  bool urgent = test(header, 31);
  std::uint32_t length = extract(header, 16, 30);
  std::uint32_t id = extract(header, 0, 15);

  std::cout << "Urgent: " << urgent << "\n";
  std::cout << "Length: " << length << "\n";
  std::cout << "ID: " << id << "\n";

  return 0;
}

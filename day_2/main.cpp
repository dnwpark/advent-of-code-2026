#include <algorithm>
#include <array>
#include <fstream>
#include <print>
#include <string>
#include <unordered_map>

using Distance = int;
using CountType = int;

constexpr std::array<Distance, 128> ai_offsets = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 4, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 1,
  0, 0, 0, 0, 0, 0, 5, 0, 0, 2, 0, 0, 0, 0, 0, 0,
};

int
main()
{
  // read input
  std::ifstream file("day_2/input.txt");
  std::string z_line;
  std::getline(file, z_line);

  // part 1
  Distance i_distance = 0;
  Distance i_offset = 0;

  for (const char c_target : z_line)
  {
    const Distance i_next_offset = ai_offsets[(int)c_target];
    i_distance += (i_next_offset + 5 - i_offset) % 6 + 1;
    i_offset = i_next_offset;
  };

  std::println("part 1: {}", i_distance);

  // part 2
  std::array<CountType, 6> ai_counts = {0};

  for (const char c_target : z_line)
  {
    ++ai_counts[ai_offsets[(int)c_target]];
  };

  const CountType i_total_count =
    std::ranges::fold_left(ai_counts, 0, std::plus{})
    ;
  const CountType i_shift =
    ai_counts.end() - std::find_if(
      ai_counts.begin() + 1,
      ai_counts.end(),
      [](auto i_count){return i_count != 0;}
      )
    ;

  std::println("part 2: {}", i_total_count * 6 - i_shift);

  return 0;
}


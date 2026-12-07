#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <vector>

int
process(const std::string& z_line)
{
  for (std::size_t i_length = 1; i_length < z_line.size(); ++i_length)
  {
    std::vector<char> ac_constraint(i_length, '?');

    bool b_valid = true;
    for (const auto [i_pos, c_letter] : z_line | std::views::enumerate)
    {
      const std::size_t i_offset = i_pos % i_length;
      if (ac_constraint[i_offset] == c_letter || c_letter == '?')
      {
        continue;
      }
      else if (ac_constraint[i_offset] == '?' && c_letter != '?')
      {
        ac_constraint[i_offset] = c_letter;
      }
      else
      {
        b_valid = false;
        break;
      }
    }

    if (b_valid)
    {
      return i_length;
    }
  }

  return z_line.length();
}

int
main()
{
  std::ifstream file("day_4/input.txt");
  std::string z_line;

  std::string z_combined;

  int i_result_1 = 0;
  while (std::getline(file, z_line))
  {
    i_result_1 += process(z_line);
    z_combined += z_line;
  }

  const int i_result_2 = process(z_combined);

  std::println("part 1: {}", i_result_1);
  std::println("part 2: {}", i_result_2);

  return 0;
}


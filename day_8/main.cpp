#include <cmath>
#include <fstream>
#include <print>
#include <string>

// part 1

std::string
part_1(const std::string& z_seed, std::size_t i_start, std::size_t i_length)
{
  const std::size_t i_goal = i_start + i_length - 1;
  std::string z_data = z_seed;
  z_data.reserve(i_goal);

  auto iter_window = z_data.crend();
  std::size_t i_count = 1;
  while (z_data.size() < i_goal)
  {
    auto iter_window_begin =
      iter_window
      - (z_data.size() + i_count > i_goal) * (z_data.size() + i_count - i_goal)
      ;
    auto iter_window_end = iter_window - i_count;

    z_data.insert(z_data.end(), iter_window_end, iter_window_begin);

    ++i_count;
    --iter_window;
  }

  return z_data.substr(i_start - 1);
}

// part 2

std::size_t
calc_triangle_count(std::size_t i_number)
{
  // how many triangle numbers to exceed i_number
  // i < 0.5 * N^2 + 0.5 * N
  // 0 < 0.5 * N^2 + 0.5 * N - i
  // N > -0.5 + sqrt(0.25 + 2 * i))
  return std::ceil(-0.5 + std::sqrt(0.25 + 2 * (i_number + 1)));
}

std::size_t
original_index(std::size_t i_seed_length, std::size_t i_index)
{
  while (i_index >= i_seed_length)
  {
    const std::size_t i_triangle_count =
      calc_triangle_count(i_index - i_seed_length)
      ;
    const std::size_t i_tail_length =
      i_triangle_count * (i_triangle_count + 1) / 2
      ;
    const std::size_t i_offset = i_seed_length + i_tail_length - i_index - 1;
    i_index = i_triangle_count - 1 + i_offset;
  }

  return i_index;
}

std::string
part_2(const std::string& z_seed, std::size_t i_start, std::size_t i_length)
{
  std::string z_result(i_length, '!');
  for (std::size_t i_index = 0; i_index < i_length; ++i_index)
  {
    z_result[i_index] = z_seed[original_index(z_seed.size(), i_start + i_index - 1)];
  }
  return z_result;
}

// main

int
main()
{
  std::ifstream file("day_8/input.txt");
  std::string z_line;

  // load data
  std::string z_seed;
  std::size_t i_start = 0;
  std::size_t i_length = 0;

  std::getline(file, z_line);
  z_seed = z_line.substr(6);
  std::getline(file, z_line);
  std::from_chars(z_line.data() + 16, z_line.data() + z_line.size(), i_start);
  std::getline(file, z_line);
  std::from_chars(z_line.data() + 17, z_line.data() + z_line.size(), i_length);


  std::println("part 1: {}", part_1(z_seed, i_start, i_length));

  const std::size_t i_big = 100000000000000;
  std::println("part 2: {}", part_2(z_seed, i_start + i_big, i_length));

  return 0;
}


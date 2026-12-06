#include <algorithm>
#include <fstream>
#include <print>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

void part_1();
void part_2();

int
main()
{
  part_1();
  part_2();

  return 0;
}

using Coord = std::size_t;

// part 1

struct Horizontal
{
  Coord i_left;
  Coord i_size;

  auto operator<=>(const Horizontal& other) const = default;
};

void
part_1()
{
  std::ifstream file("day_3/input.txt");
  std::string z_line;

  std::unordered_map<Coord,std::vector<Horizontal>> aai_candidates;

  int i_count = 0;

  Coord i_row = 0;
  while(std::getline(file, z_line))
  {
    const auto iter_row_candidates = aai_candidates.find(i_row);
    const std::vector<Horizontal>* pa_row_candidates =
      iter_row_candidates != aai_candidates.end() ?
        &iter_row_candidates->second :
        nullptr
      ;

    std::vector<Coord> ai_lefts;
    for (std::size_t i_right = 0; i_right < z_line.size(); ++i_right)
    {
      if (z_line[i_right] != '#')
        continue;

      for (const Coord i_left : ai_lefts)
      {
        const Horizontal horizontal = {i_left, i_right - i_left};

        // Check current row candidates
        if (pa_row_candidates &&
            std::ranges::binary_search(*pa_row_candidates, horizontal)
           )
        {
          ++i_count;
        }

        // Add as candidate for future rows.
        std::vector<Horizontal>& ai_candidates =
          aai_candidates[i_row + horizontal.i_size]
          ;
        ai_candidates.insert(
          std::ranges::lower_bound(ai_candidates, horizontal),
          horizontal
          );
      }

      ai_lefts.push_back(i_right);
    }

    aai_candidates.erase(i_row);
    ++i_row;
  }

  std::println("part 1: {}", i_count);
}

// part 2

using Signed = std::ptrdiff_t;

struct Point
{
  Signed i_row;
  Signed i_col;

  auto operator<=>(const Point& other) const = default;
};

struct Diagonal
{
  Point corner;
  Point offset;

  auto operator<=>(const Diagonal& other) const = default;
};

void
part_2()
{
  std::ifstream file("day_3/input.txt");
  std::string z_line;

  std::vector<Point> a_prev_corners;
  std::set<Diagonal> a_candidates; // too lazy to define hash

  int i_count = 0;

  Signed i_row = 0;
  while(std::getline(file, z_line))
  {
    for (Signed i_col = 0; i_col < (Signed)z_line.size(); ++i_col)
    {
      if (z_line[i_col] != '#')
        continue;

      const Point curr = {i_row, i_col};

      for (const Point& prev : a_prev_corners)
      {
        const Point offset = {
          prev.i_row - curr.i_row,
          prev.i_col - curr.i_col
          };

        if (offset.i_col >= 0)
          continue;

        const Diagonal diagonal = {curr, offset};
        const Diagonal candidate = {
          {curr.i_row - offset.i_col, curr.i_col + offset.i_row},
          offset
          };

        if (a_candidates.contains(diagonal))
        {
          ++i_count;
        }

        a_candidates.insert(candidate);
      }

      a_prev_corners.push_back(curr);
    }

    ++i_row;
  }

  std::println("part 2: {}", i_count);
}


#include <algorithm>
#include <array>
#include <fstream>
#include <map>
#include <print>
#include <ranges>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Coord
{
  int i_x;
  int i_y;

  // too lazy to hash
  auto operator<=>(const Coord&) const = default;

  std::optional<Coord>
  move(std::size_t i_dir) const
  {
    if (i_dir == 0)
      return {{i_x + 1, i_y}};
    if (i_dir == 1)
      return {{i_x, i_y - 1}};
    if (i_dir == 2)
      return {{i_x - 1, i_y}};
    if (i_dir == 3)
      return {{i_x, i_y + 1}};
    return {};
  };
};

enum class Constraint
{
  Unknown,
  Connected,
  Blocked
};

const std::unordered_map<char, std::array<Constraint, 4>>
  aae_trace_constraints = {
    {
      '#',
      {
        Constraint::Blocked,
        Constraint::Blocked,
        Constraint::Blocked,
        Constraint::Blocked
        }
      },
    {
      '.',
      {
        Constraint::Unknown,
        Constraint::Unknown,
        Constraint::Unknown,
        Constraint::Unknown
        }
      },
    {
      '-',
      {
        Constraint::Connected,
        Constraint::Blocked,
        Constraint::Connected,
        Constraint::Blocked
        }
      },
    {
      '|',
      {
        Constraint::Blocked,
        Constraint::Connected,
        Constraint::Blocked,
        Constraint::Connected
        }
      },
    {
      'F',
      {
        Constraint::Connected,
        Constraint::Blocked,
        Constraint::Blocked,
        Constraint::Connected
        }
      },
    {
      '7',
      {
        Constraint::Blocked,
        Constraint::Blocked,
        Constraint::Connected,
        Constraint::Connected
        }
      },
    {
      'L',
      {
        Constraint::Connected,
        Constraint::Connected,
        Constraint::Blocked,
        Constraint::Blocked
        }
      },
    {
      'J',
      {
        Constraint::Blocked,
        Constraint::Connected,
        Constraint::Connected,
        Constraint::Blocked
        }
      },
    };

using Cost = std::uint64_t;
const std::unordered_map<char, Cost> ai_trace_costs = {
  {'#', 0},
  {'.', 0},
  {'|', 2},
  {'-', 3},
  {'F', 5},
  {'7', 7},
  {'L', 11},
  {'J', 13},
  };

// a sequence of continuous traces
// head and tail are the coords just beyond the elements
struct Path
{
  using Id = int;
  Coord head;
  Coord tail;
  std::set<Coord> a_elements;

  static Path
  from_single(Coord coord, char c_trace)
  {
    const std::array<Constraint, 4> ae_trace_constraints =
      aae_trace_constraints.at(c_trace)
      ;

    std::size_t i_count = 0;
    std::array<Coord, 2> a_adjacents;
    for (std::size_t i_dir = 0; i_dir < 4; ++i_dir)
    {
      const Constraint& e_constraint = ae_trace_constraints[i_dir];
      if (e_constraint == Constraint::Connected)
      {
        a_adjacents[i_count] = *coord.move(i_dir);
        ++i_count;
      }
    }

    return {
      a_adjacents[0],
      a_adjacents[1],
      {coord}
      };
  }

  void
  add(const Coord& tip, char c_trace)
  {
    const std::array<Constraint, 4> ae_trace_constraints =
      aae_trace_constraints.at(c_trace)
      ;

    Coord& target = tip == head ? head : tail;

    a_elements.insert(target);

    for (std::size_t i_dir = 0; i_dir < 4; ++i_dir)
    {
      const Constraint& e_constraint = ae_trace_constraints[i_dir];
      if (e_constraint != Constraint::Connected)
        continue;

      const Coord adjacent = *tip.move(i_dir);
      if (a_elements.contains(adjacent))
        continue;

      target = adjacent;
      break;
    }
  }

  void
  extend(const Path& other)
  {
    Coord& middle = head == other.head || head == other.tail ? head : tail;

    a_elements.insert(middle);
    a_elements.insert(other.a_elements.begin(), other.a_elements.end());

    middle = middle == other.head ? other.tail : other.head;
  }
};

int
main()
{
  std::ifstream file("day_9/input.txt");
  std::string z_line;

  // load data
  std::vector<std::string> az_lines;
  while (std::getline(file, z_line))
  {
    az_lines.push_back(z_line);
  }

  const int i_width = az_lines[0].size();
  const int i_height = az_lines.size();

  auto x_on_board = [&](Coord coord) -> bool
  {
    return
      0 <= coord.i_x && coord.i_x < i_width &&
      0 <= coord.i_y && coord.i_y < i_height
      ;
  };

  int i_unknown_count = 0;
  for (const std::string& z_line : az_lines)
  {
    i_unknown_count += std::ranges::count(z_line, '.');
  }

  // init constraints
  std::vector<Constraint> ae_constraints(
    (i_width + 1) * i_height + (i_height + 1) * i_width,
    Constraint::Unknown
    );

  auto x_adjacent_constraints =
    [&](const Coord& coord) -> std::array<std::size_t, 4>
    {
      const int& i_x = coord.i_x;
      const int& i_y = coord.i_y;
      return {
        (std::size_t)((i_width + 1) * i_y + i_x + 1),
        (std::size_t)((i_width + 1) * i_height + (i_height + 1) * i_x + i_y),
        (std::size_t)((i_width + 1) * i_y + i_x),
        (std::size_t)((i_width + 1) * i_height + (i_height + 1) * i_x + i_y + 1)
        };
    };

  auto x_adjacent_coords =
    [&](std::size_t i_constraint_index) -> std::array<Coord, 2>
    {
      if (i_constraint_index < (std::size_t)((i_width + 1) * i_height))
      {
        int i_y = i_constraint_index / (i_width + 1);
        int i_x = i_constraint_index % (i_width + 1);
        return {Coord{i_x - 1, i_y}, Coord{i_x, i_y}};
      }
      else
      {
        i_constraint_index -= (i_width + 1) * i_height;
        int i_x = i_constraint_index / (i_height + 1);
        int i_y = i_constraint_index % (i_height + 1);
        return {Coord{i_x, i_y - 1}, Coord{i_x, i_y}};
      }
    };

  std::array<std::set<Coord>, 5> aa_connected_count_coords;
  std::array<std::set<Coord>, 5> aa_blocked_count_coords;
  std::map<Coord, int> ai_coord_connected_counts;
  std::map<Coord, int> ai_coord_blocked_counts;
  std::set<Coord> a_ready;
  auto x_add_constraint = [&](
    std::size_t i_constraint_index,
    Constraint e_constraint
    )
  {
    Constraint& e_target = ae_constraints[i_constraint_index];
    if (e_target != Constraint::Unknown)
      return;

    e_target = e_constraint;

    const bool b_is_connected = e_constraint == Constraint::Connected;
    std::array<std::set<Coord>, 5>& aa_constraint_count_coords =
      b_is_connected ? aa_connected_count_coords : aa_blocked_count_coords
      ;
    std::map<Coord, int>& ai_coord_constraint_counts =
      b_is_connected ? ai_coord_connected_counts : ai_coord_blocked_counts
      ;

    for (const Coord& adjacent : x_adjacent_coords(i_constraint_index))
    {
      if (!x_on_board(adjacent))
        continue;

      int& i_adjacent_constraint_count = ai_coord_constraint_counts[adjacent];
      aa_constraint_count_coords[i_adjacent_constraint_count].erase(adjacent);
      ++i_adjacent_constraint_count;
      aa_constraint_count_coords[i_adjacent_constraint_count].insert(adjacent);

      if (
        i_adjacent_constraint_count == 2 &&
        az_lines[adjacent.i_y][adjacent.i_x] == '.'
        )
      {
        a_ready.insert(adjacent);
      }
    }
  };

  for (int i_y = 0; i_y < i_height; ++i_y)
  {
    x_add_constraint((i_width + 1) * i_y, Constraint::Blocked);
    x_add_constraint((i_width + 1) * i_y + i_width, Constraint::Blocked);
  }
  for (int i_x = 0; i_x < i_width; ++i_x)
  {
    const std::size_t i_offset = (i_width + 1) * i_height;
    x_add_constraint(i_offset + (i_height + 1) * i_x, Constraint::Blocked);
    x_add_constraint(
      i_offset + (i_height + 1) * i_x + i_height,
      Constraint::Blocked
      );
  }

  auto x_add_trace_constraints = [&](const Coord& coord, char c_trace)
  {
    const std::array<std::size_t, 4> ai_adjacent =
      x_adjacent_constraints(coord)
      ;
    const std::array<Constraint, 4>& ae_trace_constraints =
      aae_trace_constraints.at(c_trace)
      ;

    for (std::size_t i_dir = 0; i_dir < 4; ++i_dir)
    {
      x_add_constraint(ai_adjacent[i_dir], ae_trace_constraints[i_dir]);
    }
  };

  for (int i_y = 0; i_y < i_height; ++i_y)
  {
    const std::string& z_line = az_lines[i_y];
    for (int i_x = 0; i_x < i_width; ++i_x)
    {
      const char& c_trace = z_line[i_x];
      if (c_trace == '.')
        continue;

      x_add_trace_constraints({i_x, i_y}, c_trace);
    }
  }

  // find paths
  Path::Id i_next_path_id = 0;
  std::map<Coord, std::unordered_set<Path::Id>> aai_tip_path_ids;
  std::unordered_map<Path::Id, Path> a_paths;

  auto x_remove_path = [&](Path::Id i_path_id)
  {
    Path path = std::move(a_paths[i_path_id]);

    aai_tip_path_ids[path.head].erase(i_path_id);
    if (aai_tip_path_ids[path.head].empty())
    {
      aai_tip_path_ids.erase(path.head);
    }
    aai_tip_path_ids[path.tail].erase(i_path_id);
    if (aai_tip_path_ids[path.tail].empty())
    {
      aai_tip_path_ids.erase(path.tail);
    }
    a_paths.erase(i_path_id);

    return path;
  };

  auto x_add_path = [&](const Coord& coord, char c_trace)
  {
    auto iter_tip_path_ids = aai_tip_path_ids.find(coord);
    if (iter_tip_path_ids == aai_tip_path_ids.end())
    {
      Path path = Path::from_single(coord, c_trace);

      aai_tip_path_ids[path.head].insert(i_next_path_id);
      aai_tip_path_ids[path.tail].insert(i_next_path_id);
      a_paths[i_next_path_id] = path;
      ++i_next_path_id;
    }
    else
    {
      std::unordered_set<Path::Id> ai_tip_path_ids =
        std::move(iter_tip_path_ids->second)
        ;
      const Path::Id i_base_path_id = *ai_tip_path_ids.begin();
      Path base_path = x_remove_path(i_base_path_id);
      if (ai_tip_path_ids.size() == 1)
      {
        base_path.add(coord, c_trace);
      }
      else
      {
        const Path::Id i_other_path_id = *(std::next(ai_tip_path_ids.begin()));
        base_path.extend(x_remove_path(i_other_path_id));
      }
      a_paths[i_base_path_id] = base_path;
      aai_tip_path_ids[base_path.head].insert(i_base_path_id);
      aai_tip_path_ids[base_path.tail].insert(i_base_path_id);

      // add path constraints
      for (std::size_t i_dir = 0; i_dir < 4; ++i_dir)
      {
        if (base_path.head.move(i_dir) == base_path.tail)
        {
          x_add_constraint(
            x_adjacent_constraints(base_path.head)[i_dir],
            i_unknown_count > 2 ?
              Constraint::Blocked :
              Constraint::Connected
            );
        }
      }
    }
  };

  for (int i_y = 0; i_y < i_height; ++i_y)
  {
    for (int i_x = 0; i_x < i_width; ++i_x)
    {
      char c_trace = az_lines[i_y][i_x];
      if (c_trace == '#' || c_trace == '.')
        continue;
      x_add_path({i_x, i_y}, c_trace);
    }
  }
  
  // apply constraints
  while (!a_ready.empty())
  {
    const Coord ready = *a_ready.begin();
    a_ready.erase(a_ready.begin());

    const std::array<std::size_t, 4> ai_adjacent =
      x_adjacent_constraints(ready)
      ;

    char& c_ready_trace = az_lines[ready.i_y][ready.i_x];

    for (const auto& [c_trace, ae_trace_constraints] : aae_trace_constraints)
    {
      if (c_trace == '#' || c_trace == '.')
        continue;

      bool b_mismatch = false;
      int i_matched_connected = 0;
      int i_matched_blocked = 0;
      std::array<bool, 4> ab_unknown_dirs = {false, false, false, false};
      for (std::size_t i_dir = 0; i_dir < 4; ++i_dir)
      {
        const Constraint& e_adjacent_constraint =
          ae_constraints[ai_adjacent[i_dir]]
          ;
        const Constraint& e_trace_constraint = ae_trace_constraints[i_dir];
        if (e_adjacent_constraint != Constraint::Unknown)
        {
          if (e_adjacent_constraint != e_trace_constraint)
          {
            b_mismatch = true;
            break;
          }
          else
          {
            (
              e_adjacent_constraint == Constraint::Connected ?
                i_matched_connected :
                i_matched_blocked
              ) += 1;
          }
        }
        else
        {
          ab_unknown_dirs[i_dir] = true;
        }
      }

      if (b_mismatch || (i_matched_connected < 2 && i_matched_blocked < 2))
        continue;

      c_ready_trace = c_trace;
      --i_unknown_count;

      x_add_trace_constraints(ready, c_trace);

      // comment this out for part 1
      x_add_path(ready, c_trace);
    }
  }

  Cost i_result = 0;
  for (int i_y = 0; i_y < i_height; ++i_y)
  {
    for (int i_x = 0; i_x < i_width; ++i_x)
    {
      const Cost i_factor = 1 + i_y + 1000 * i_x;
      const char c_trace = az_lines[i_y][i_x];
      const Cost i_base_cost = ai_trace_costs.at(c_trace);
      i_result += i_factor * i_base_cost;
    }
  }

  std::println("result: {}", i_result);

  return 0;
}


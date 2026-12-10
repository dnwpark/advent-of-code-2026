#include <algorithm>
#include <array>
#include <fstream>
#include <cmath>
#include <print>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int
main()
{
  std::unordered_map<int, std::unordered_set<int>> aai_node_edges;
  std::array<std::unordered_set<int>, 5> aai_edge_count_nodes;

  auto x_add_node = [&](const int i_node, std::unordered_set<int> ai_add_edges)
  {
    for (int i_linked : ai_add_edges)
    {
      std::unordered_set<int>& ai_linked_edges = aai_node_edges[i_linked];
      const std::size_t i_linked_edge_count = ai_linked_edges.size();
      ai_linked_edges.insert(i_node);
      aai_edge_count_nodes[i_linked_edge_count].erase(i_linked);
      aai_edge_count_nodes[i_linked_edge_count + 1].insert(i_linked);
    }

    const std::size_t i_add_edge_count = ai_add_edges.size();

    auto iter_node = aai_node_edges.find(i_node);
    if (iter_node != aai_node_edges.end())
    {
      std::unordered_set<int>& ai_edges = iter_node->second;
      const std::size_t i_old_edge_count = ai_edges.size();
      ai_edges.insert(ai_add_edges.begin(), ai_add_edges.end());
      aai_edge_count_nodes[i_old_edge_count].erase(i_node);
      aai_edge_count_nodes[i_old_edge_count + i_add_edge_count].insert(i_node);
    }
    else
    {
      aai_node_edges[i_node] = std::move(ai_add_edges);
      aai_edge_count_nodes[i_add_edge_count].insert(i_node);
    }
  };

  auto x_remove_node = [&](const int i_node)
  {
    auto iter_node = aai_node_edges.find(i_node);
    const std::unordered_set<int>& ai_edges = iter_node->second;
    const std::size_t i_edge_count = ai_edges.size();

    for (int i_linked : ai_edges)
    {
      std::unordered_set<int>& ai_linked_edges = aai_node_edges[i_linked];
      const std::size_t i_linked_edge_count = ai_linked_edges.size();
      ai_linked_edges.erase(i_node);
      aai_edge_count_nodes[i_linked_edge_count].erase(i_linked);
      aai_edge_count_nodes[i_linked_edge_count - 1].insert(i_linked);
    }

    aai_node_edges.erase(iter_node);
    aai_edge_count_nodes.at(i_edge_count).erase(i_node);
  };

  {
    // load data

    std::ifstream file("day_6/input.txt");
    std::string z_line;

    while (std::getline(file, z_line))
    {
      std::size_t i_pos = z_line.find('-');

      int i_node = 0;

      std::from_chars(
        z_line.data(),
        z_line.data() + i_pos,
        i_node
        );

      std::unordered_set<int> ai_edges;

      while (i_pos < z_line.size())
      {
        const std::size_t i_next = z_line.find(',', i_pos + 1);

        int i_linked = 0;
        std::from_chars(
          z_line.data() + i_pos + 1,
          z_line.data() + i_next,
          i_linked
          );
        ai_edges.insert(i_linked);

        i_pos = i_next;
      }

      x_add_node(i_node, std::move(ai_edges));
    }
  }

  const std::size_t i_total_side_length = std::sqrt(aai_node_edges.size());

  // process nodes from the outer ring inwards
  int i_ring_number = 0;
  std::vector<std::array<int, 4>> aai_corners;
  std::unordered_map<int, std::pair<int, int>> aai_positions;

  while (aai_node_edges.size() > 1)
  {
    const int i_side_length = i_total_side_length - i_ring_number * 2 - 1;

    std::unordered_set<int> ai_ring;
    for (std::size_t i_edge_count = 1; i_edge_count < 4; ++i_edge_count)
    {
      std::unordered_set<int>& ai_nodes = aai_edge_count_nodes[i_edge_count];
      ai_ring.insert(ai_nodes.begin(), ai_nodes.end());
    }

    auto x_walk = [&](int i_prev, int i_curr)
    {
      return *std::ranges::find_if(
        aai_node_edges[i_curr],
        [&](int i_linked)
        {
          return i_linked != i_prev && ai_ring.contains(i_linked);
        }
        );
    };

    if (aai_corners.empty())
    {
      // pick an arbitrary orientation for outermost corners
      std::array<int, 4> ai_corners;
      ai_corners[0] = *aai_edge_count_nodes[2].begin();

      std::size_t i_corner_index = 1;
      int i_prev = ai_corners[0];
      int i_curr = *aai_node_edges[i_prev].begin();
      while(i_corner_index < 4)
      {
        if (aai_edge_count_nodes[2].contains(i_curr))
        {
          ai_corners[i_corner_index] = i_curr;
          ++i_corner_index;
        }

        const int i_next = x_walk(i_prev, i_curr);
        i_prev = i_curr;
        i_curr = i_next;
      }

      aai_corners.push_back(std::move(ai_corners));
    }

    auto x_get_position = [&](int i_target) -> std::pair<int, int>
    {
      const std::array<int, 4>& ai_corners = aai_corners.back();
      int i_prev = ai_corners[0];
      int i_curr = *aai_node_edges[i_prev].begin();

      int i_direction = 0;
      int i_steps = 0;
      if (i_prev != i_target)
      {
        int i_step_number = 1;
        while (i_direction == 0 || i_steps == 0)
        {
          if (i_curr == i_target)
          {
            i_steps = i_step_number;
          }
          if (i_direction == 0)
          {
            if (i_curr == ai_corners[1])
            {
              i_direction = 1;
            }
            else if (i_curr == ai_corners[3])
            {
              i_direction = -1;
            }
          }

          const int i_next = x_walk(i_prev, i_curr);
          i_prev = i_curr;
          i_curr = i_next;

          ++i_step_number;
        }
      }

      if (i_direction < 0)
      {
        i_steps = i_side_length * 4 - i_steps;
      }

      int i_x = i_ring_number;
      int i_y = i_ring_number;
      // bot
      if (i_steps < i_side_length)
      {
        i_x += i_steps;
        return {i_x, i_y};
      }
      i_x += i_side_length;
      i_steps -= i_side_length;
      // right
      if (i_steps < i_side_length)
      {
        i_y += i_steps;
        return {i_x, i_y};
      }
      i_y += i_side_length;
      i_steps -= i_side_length;
      // top
      if (i_steps < i_side_length)
      {
        i_x -= i_steps;
        return {i_x, i_y};
      }
      i_x -= i_side_length;
      i_steps -= i_side_length;
      // left
      i_y -= i_steps;
      return {i_x, i_y};
    };

    if (ai_ring.contains(1))
    {
      aai_positions[1] = x_get_position(1);
    }
    if (ai_ring.contains(2))
    {
      aai_positions[2] = x_get_position(2);
    }
    if (ai_ring.contains(3))
    {
      aai_positions[3] = x_get_position(3);
    }
    if (ai_ring.contains(2026))
    {
      aai_positions[2026] = x_get_position(2026);
    }

    {
      // find the next corners
      std::array<int, 4> ai_next_corners;
      for (std::size_t i_corner_index = 0; i_corner_index < 4; ++i_corner_index)
      {
        const int i_corner = aai_corners.back().at(i_corner_index);
        const int i_adjacent = *aai_node_edges.at(i_corner).begin();
        const int i_next_corner = *std::ranges::find_if(
          aai_node_edges.at(i_adjacent),
          [&](int i_linked)
          {
            return !ai_ring.contains(i_linked);
          }
          );
        ai_next_corners[i_corner_index] = i_next_corner;
      }
      aai_corners.push_back(std::move(ai_next_corners));
    }

    // remove the ring nodes
    for (int i_ring : ai_ring)
    {
      x_remove_node(i_ring);
    }

    ++i_ring_number;
  }

  // last remaining node is the center
  std::println("part 1: {}", *aai_edge_count_nodes[0].begin());

  // solve the system
  // dx2 * a + dx3 * b = dx2026
  // dy2 * a + dy3 * b = dy2026
  // a = (dx2026 - dy2026 * dx3 / dy3) / (dx2 - dy2 * dx3 / dy3)
  // b = (dx2026 - dx2 * a) / dx3
  const double f_x1 = aai_positions[1].first;
  const double f_y1 = aai_positions[1].second;
  const double f_x2 = aai_positions[2].first;
  const double f_y2 = aai_positions[2].second;
  const double f_x3 = aai_positions[3].first;
  const double f_y3 = aai_positions[3].second;
  const double f_x2026 = aai_positions[2026].first;
  const double f_y2026 = aai_positions[2026].second;
  const double f_dx2 = f_x2 - f_x1;
  const double f_dy2 = f_y2 - f_y1;
  const double f_dx3 = f_x3 - f_x1;
  const double f_dy3 = f_y3 - f_y1;
  const double f_dx2026 = f_x2026 - f_x1;
  const double f_dy2026 = f_y2026 - f_y1;
  const double f_a =
    (f_dx2026 - f_dy2026 * f_dx3 / f_dy3) / (f_dx2 - f_dy2 * f_dx3 / f_dy3)
    ;
  const double f_b = (f_dx2026 - f_dx2 * f_a) / f_dx3;
  const double f_result_x = 47 + (29 - 47) * f_a + (56 - 47) * f_b;
  const double f_result_y = 30 + (59 - 30) * f_a + (35 - 30) * f_b;
  std::println("part 2: {} {}", f_result_x, f_result_y);

  return 0;
}


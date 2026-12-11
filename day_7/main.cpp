#include <fstream>
#include <print>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

struct At
{
  int i_x;
  int i_y;
};

struct Between
{
  std::string z_first;
  std::string z_second;
};

struct Beyond
{
  std::string z_origin;
  std::string z_midpoint;
};

struct From
{
  std::string z_origin;
  int i_dx;
  int i_dy;
};

using Instruction = std::variant<At, Between, Beyond, From>;

int
main()
{
  std::vector<std::string> az_target_names;
  std::vector<Instruction> au_instructions;
  std::unordered_map<
    std::string,
    std::unordered_set<std::size_t>
    > aai_used_by;
  std::unordered_map<std::size_t, int> ai_wait_count;
  std::unordered_set<std::size_t> ai_ready;

  // constraints from overlapping Between instructions
  std::unordered_map<std::string, std::vector<std::string>> aaz_common;
  auto x_add_constraint = [&](
    const std::string& z_key,
    const std::string& z_value
    )
  {
    auto iter_common = aaz_common.find(z_key);
    if (iter_common != aaz_common.end())
    {
      for (const std::string& z_common : iter_common->second)
      {
        const std::size_t i_forward_index = au_instructions.size();
        az_target_names.push_back(z_value);
        au_instructions.emplace_back(From{z_common, 0, 0});
        aai_used_by[z_common].insert(i_forward_index);
        ai_wait_count[i_forward_index] = 1;

        const std::size_t i_backward_index = au_instructions.size();
        az_target_names.push_back(z_common);
        au_instructions.emplace_back(From{z_value, 0, 0});
        aai_used_by[z_value].insert(i_backward_index);
        ai_wait_count[i_backward_index] = 1;
      }

      iter_common->second.push_back(z_value);
    }
    else
    {
      aaz_common[z_key] = {z_value};
    }
  };

  {
    std::ifstream file("day_7/input.txt");
    std::string z_line;

    // load data
    while (std::getline(file, z_line))
    {
      const std::size_t i_name_end = z_line.find(' ');
      const std::string z_name = std::string(z_line.data(), i_name_end);

      if (z_line.at(i_name_end + 4) == 'a')
      {
        int i_x = 0;
        int i_y = 0;

        const std::size_t i_x_end = z_line.find(',', i_name_end + 7);

        std::from_chars(
          z_line.data() + i_name_end + 7,
          z_line.data() + i_x_end,
          i_x
          );
        std::from_chars(
          z_line.data() + i_x_end + 1,
          z_line.data() + z_line.size(),
          i_y
          );

        const std::size_t i_instruction_index = au_instructions.size();
        az_target_names.push_back(z_name);
        au_instructions.emplace_back(At{i_x, i_y});
        ai_wait_count[i_instruction_index] = 0;
        ai_ready.insert(i_instruction_index);
      }
      else if (z_line.at(i_name_end + 4) == 'b')
      {
        const std::size_t i_first_end = z_line.find(' ', i_name_end + 12);
        const std::string z_first = std::string(
          z_line.data() + i_name_end + 12,
          i_first_end - i_name_end - 12
          );
        const std::string z_second = std::string(
          z_line.data() + i_first_end + 5,
          z_line.size() - i_first_end - 5
          );

        const std::size_t i_between_index = au_instructions.size();
        az_target_names.push_back(z_name);
        au_instructions.emplace_back(Between{z_first, z_second});
        aai_used_by[z_first].insert(i_between_index);
        aai_used_by[z_second].insert(i_between_index);
        ai_wait_count[i_between_index] = 2;

        const std::size_t i_first_beyond_index = au_instructions.size();
        az_target_names.push_back(z_first);
        au_instructions.emplace_back(Beyond{z_second, z_name});
        aai_used_by[z_second].insert(i_first_beyond_index);
        aai_used_by[z_name].insert(i_first_beyond_index);
        ai_wait_count[i_first_beyond_index] = 2;

        const std::size_t i_second_beyond_index = au_instructions.size();
        az_target_names.push_back(z_second);
        au_instructions.emplace_back(Beyond{z_first, z_name});
        aai_used_by[z_first].insert(i_second_beyond_index);
        aai_used_by[z_name].insert(i_second_beyond_index);
        ai_wait_count[i_second_beyond_index] = 2;

        x_add_constraint(z_first + ',' + z_second, z_name);
        x_add_constraint(z_second + ',' + z_first, z_name);
        x_add_constraint(z_second + ',' + z_name, z_first);
        x_add_constraint(z_first + ',' + z_name, z_second);
      }
      else
      {
        int i_sx = 0;
        int i_dx = 0;
        int i_sy = 0;
        int i_dy = 0;
        
        i_sx = z_line.at(i_name_end + 4) == '+' ? 1 : -1;

        const std::size_t i_dx_end = z_line.find(',', i_name_end + 5);
        std::from_chars(
          z_line.data() + i_name_end + 5,
          z_line.data() + i_dx_end,
          i_dx
          );
        i_dx *= i_sx;

        i_sy = z_line.at(i_dx_end + 1) == '+' ? 1 : -1;
        const std::size_t i_dy_end = z_line.find(' ', i_dx_end + 2);
        std::from_chars(
          z_line.data() + i_dx_end + 2,
          z_line.data() + i_dy_end,
          i_dy
          );
        i_dy *= i_sy;

        const std::string z_origin = std::string(
          z_line.data() + i_dy_end + 6,
          z_line.size() - i_dy_end - 6
          );

        const std::size_t i_forward_index = au_instructions.size();
        az_target_names.push_back(z_name);
        au_instructions.emplace_back(From{z_origin, i_dx, i_dy});
        aai_used_by[z_origin].insert(i_forward_index);
        ai_wait_count[i_forward_index] = 1;

        const std::size_t i_backward_index = au_instructions.size();
        az_target_names.push_back(z_origin);
        au_instructions.emplace_back(From{z_name, -i_dx, -i_dy});
        aai_used_by[z_name].insert(i_backward_index);
        ai_wait_count[i_backward_index] = 1;
      }
    }
  }

  // part 1
  std::unordered_map<std::string, std::pair<int, int>> aai_coords;
  while (!ai_ready.empty())
  {
    const std::size_t i_instruction_index = *ai_ready.begin();
    const std::string& z_name = az_target_names[i_instruction_index];

    if (aai_coords.contains(z_name))
    {
      ai_ready.erase(i_instruction_index);
      continue;
    }

    const Instruction& u_instruction = au_instructions[i_instruction_index];

    if (std::holds_alternative<At>(u_instruction))
    {
      const At& instruction = std::get<At>(u_instruction);
      std::println(". at");

      aai_coords[z_name] = {instruction.i_x, instruction.i_y};
    }
    else if (std::holds_alternative<Between>(u_instruction))
    {
      const Between& instruction = std::get<Between>(u_instruction);

      const std::pair<int,int>& ai_first = aai_coords.at(instruction.z_first);
      const std::pair<int,int>& ai_second = aai_coords.at(instruction.z_second);
      aai_coords[z_name] = {
        (ai_first.first + ai_second.first) / 2,
        (ai_first.second + ai_second.second) / 2
        };
    }
    else if (std::holds_alternative<Beyond>(u_instruction))
    {
      const Beyond& instruction = std::get<Beyond>(u_instruction);

      const std::pair<int,int>& ai_origin = aai_coords.at(instruction.z_origin);
      const std::pair<int,int>& ai_midpoint = aai_coords.at(instruction.z_midpoint);
      aai_coords[z_name] = {
        ai_origin.first + (ai_midpoint.first - ai_origin.first) * 2,
        ai_origin.second + (ai_midpoint.second - ai_origin.second) * 2
        };
      std::println("");
    }
    else if (std::holds_alternative<From>(u_instruction))
    {
      const From& instruction = std::get<From>(u_instruction);

      const std::pair<int,int>& ai_origin = aai_coords.at(instruction.z_origin);
      aai_coords[z_name] = {
        ai_origin.first + instruction.i_dx,
        ai_origin.second + instruction.i_dy
        };
    }

    auto iter_used_by = aai_used_by.find(z_name);
    if (iter_used_by != aai_used_by.end())
    {
      for (const std::size_t& i_used_by : iter_used_by->second)
      {
        if (--ai_wait_count[i_used_by] == 0)
        {
          ai_ready.insert(i_used_by);
        }
      }
    }

    ai_ready.erase(i_instruction_index);
  }

  std::println("part 1: {}", aai_coords.at("SHOVEL"));

  /* part 2
   * 
   * pretty sure i need a better way to deal with constraints
   * currently
   *   given
   *     X --- (A,B) --- Y
   *   if
   *     A is between X and Y
   *     B is between X and Y
   *   then
   *     `A is +0,+0 from B`
   *
   * however we also need things like
   *   given
   *     A --- B --- C --- D --- E
   *   if
   *     B is between A and C
   *     C is between B and D
   *     D is between C and E
   *   then
   *     C is between A and E
   *
   * constraints like this can actually involve an arbitrary number of
   * instructions, and can combine existing "blocks" of constraints.
   *
   * are there 2d planar constraints too? eg.
   *   given
   *     A --- - --- B --- - --- C
   *       \           \         |
   *         \           \       |
   *           \           D     |
   *             \           \   |
   *               \           \ |
   *                 E           F
   *                   \         |
   *                     \       |
   *                       \     |
   *                         \   |
   *                           \ |
   *                             G
   *   if
   *     B is between A and C
   *     F is between C and G
   *     D is between B and F
   *     E is between E and G
   *   then
   *     D is between C and E
   */

  return 0;
}


#include <algorithm>
#include <fstream>
#include <numeric>
#include <print>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

struct Append
{
  int i_value;

  int
  apply(int i_input) const
  {
    return i_input * 10 + i_value;
  }
};

struct Multiply
{
  int i_value;

  int
  apply(int i_input) const
  {
    return i_input * i_value;
  }
};

struct Divide
{
  int i_value;

  int
  apply(int i_input) const
  {
    return i_input / i_value;
  }
};

struct Replace
{
  int i_from;
  int i_to;

  int
  apply(int i_input) const
  {
    if (!i_input && !i_from)
      return i_to;

    int i_result = 0;
    int i_factor = 1;
    while (i_input)
    {
      const int i_digit = i_input % 10;
      i_result += i_factor * (i_digit == i_from ? i_to : i_digit);

      i_factor *= 10;
      i_input /= 10;
    }
    return i_result;
  }
};

struct Octal
{
  int
  apply(int i_input) const
  {
    int i_result = 0;
    for (char c_digit : (std::ostringstream() << std::oct << i_input).str())
    {
      i_result = i_result * 10 + (c_digit - '0');
    }
    return i_result;
  }
};

struct Backspace
{
  int
  apply(int i_input) const
  {
    return i_input / 10;
  }
};

using Operation = std::variant<
  Append,
  Multiply,
  Divide,
  Replace,
  Octal,
  Backspace
  >;

int
apply_operation(const Operation& u_operation, int i_input)
{
  return std::visit(
    [&](const auto& operation)
    {
      return operation.apply(i_input);
    },
    u_operation
    );
};

void part_1(const std::vector<Operation>& au_operations);
void part_2(const std::vector<Operation>& au_operations);

int
main()
{
  std::ifstream file("day_5/input.txt");
  std::string z_line;
  std::getline(file, z_line);

  std::vector<Operation> au_operations;

  {
    std::size_t i_pos = z_line.find('[');
    while (i_pos < z_line.size())
    {
      const char c_first = z_line[i_pos + 1];
      const char c_second = z_line[i_pos + 2];

      if ('0' <= c_first && c_first <= '9')
      {
        if (c_second != '-')
        {
          au_operations.emplace_back(Append{c_first - '0'});
        }
        else
        {
          au_operations.emplace_back(Replace{
            c_first - '0',
            z_line[i_pos + 4] - '0'
            });
        }
      }
      else if (c_first == '*')
      {
        au_operations.emplace_back(Multiply{c_second - '0'});
      }
      else if (c_first == '/')
      {
        au_operations.emplace_back(Divide{c_second - '0'});
      }
      else if (c_first == 'o')
      {
        au_operations.emplace_back(Octal{});
      }
      else if (c_first == 'b')
      {
        au_operations.emplace_back(Backspace{});
      }

      i_pos = z_line.find('[', i_pos+1);
    }
  }

  part_1(au_operations);
  part_2(au_operations);

  return 1;
}

void
part_1(const std::vector<Operation>& au_operations)
{
  std::unordered_set<int> ai_values;
  
  const int i_operation_count = au_operations.size();
  const int i_variation_count =
    i_operation_count * i_operation_count * i_operation_count
    ;

  for (
    int i_variation = 0;
    i_variation < i_variation_count;
    ++i_variation
    )
  {
    int i_value = 0;

    i_value = apply_operation(
      au_operations[i_variation % i_operation_count],
      i_value
      );
    i_value = apply_operation(
      au_operations[i_variation / i_operation_count % i_operation_count],
      i_value
      );
    i_value = apply_operation(
      au_operations[i_variation / i_operation_count / i_operation_count],
      i_value
      );

    ai_values.insert(i_value);
  }

  const int i_result_1 = std::ranges::fold_left(ai_values, 0, std::plus{});

  std::println("part 1: {}", i_result_1);
}

void
part_2(const std::vector<Operation>& au_operations)
{
  std::vector<std::pair<int, std::size_t>> ai_boundary;

  auto x_add_boundary = [&](int i_value)
  {
    for (
      std::size_t i_operation = 0;
      i_operation < au_operations.size();
      ++i_operation
      )
    {
      ai_boundary.emplace_back(i_value, i_operation);
    }
  };

  x_add_boundary(0);

  int i_result_2 = 0;

  std::unordered_set<int> ai_values;
  while (!ai_boundary.empty())
  {
    const int i_curr = ai_boundary.back().first;
    const std::size_t i_operation = ai_boundary.back().second;
    ai_boundary.pop_back();

    const int i_next = apply_operation(au_operations[i_operation], i_curr);
    if (i_next >= 10000 || ai_values.contains(i_next))
    {
      continue;
    }
    else
    {
      x_add_boundary(i_next);
      i_result_2 += i_next;
      ai_values.insert(i_next);
    }
  }

  std::println("part 2: {}", i_result_2);
}


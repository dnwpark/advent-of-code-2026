#include <algorithm>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>
#include <vector>

using IdType = int;
using CountType = int;

struct Entry
{
  IdType id;
  CountType count;
};

int
main()
{
  std::vector<Entry> a_entries;

  {
    std::ifstream file("day_1/input.txt");
    std::string z_line;

    // load data
    std::unordered_map<IdType, std::size_t> ai_id_to_entry;
    while (std::getline(file, z_line))
    {
      IdType i_id = 0;
      std::from_chars(z_line.data(), z_line.data() + z_line.size(), i_id);
      
      auto iter = ai_id_to_entry.find(i_id);
      if (iter == ai_id_to_entry.end())
      {
        ai_id_to_entry[i_id] = a_entries.size();
        a_entries.push_back({i_id, 1});
      }
      else
      {
        ++a_entries.at(iter->second).count;
      }
    }
  }

  // sort data
  std::ranges::sort(
    a_entries,
    [](const auto& lhs, const auto& rhs){return lhs.count < rhs.count;}
    );

  // process result
  const auto ai_sorted_ids = a_entries
    | std::views::transform([](const auto& entry){return entry.id;})
    ;

  const auto x_multiply_first_three =
    [](const auto& range)
    {
      return std::ranges::fold_left(
        range | std::views::take(3),
        1,
        std::multiplies{}
        );
    };

  std::println("part 1: {}", x_multiply_first_three(ai_sorted_ids | std::views::reverse));
  std::println("part 2: {}", x_multiply_first_three(ai_sorted_ids));

  return 0;
}


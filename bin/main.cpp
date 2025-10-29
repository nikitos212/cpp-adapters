#include "../lib/processing.h"
#include <expected>

struct Department {
  std::string name;
};

/* std::expected<Department, std::string> ParseDepartment(const std::string& str) {
  if (str.empty()) {
      return std::unexpected("Department name is empty");
  }
  if (str.contains(' ')) {
      return std::unexpected("Department name contains space");
  }
  return Department{str};
} */

int main() {
  auto f = [](const std::filesystem::path& p) -> bool { 
      return p.extension() == ".txt"; 
  };
  std::vector<std::string> input{"abc", "pop", "notpop"};
  Dir("/home/littleking08/ProjectsC++/labwork8-nikitos212/bin", true) | Filter(f) | OpenFiles() | Split("$") | Out(std::cout);
  
  /* std::vector<int> input = {1, 2, 3, 4, 5};
  auto result = AsDataFlow(input) | AsVector();
  for (auto& i : result) {
    std::cout << i << " ";
  } */
 /*  std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split(" ") | Transform([](const std::string& str) { return std::stoi(str); }) | AsVector();
    for (auto& i : result) {
      std::cout << i << " ";
    }  */
    /* std::vector<KV<int, std::string>> left = {{0, "a"}, {1, "b"}, {2, "c"}, {3, "d"}, {1, "e"}};
    std::vector<KV<int, std::string>> right = {{0, "f"}, {1, "g"}, {3, "i"}};

    auto left_flow = AsDataFlow(left);
    auto right_flow = AsDataFlow(right);
    auto result = left_flow | Join(right_flow) | AsVector();
    for (auto& i : result) {
      std::cout << i.left_value << " " << *i.right_value  << " "<< '\n';
    } */
  
  
    /* std::vector<std::stringstream> files(1);
    files[0] << "good-department|bad department||another-good-department";

    auto [unexpected_flow, good_flow] = AsDataFlow(files) | Split("|") | Transform(ParseDepartment) | SplitExpected();

    

    auto expected_result = good_flow | AsVector();
    auto unexpected_result = unexpected_flow | AsVector();

      for (auto& i : expected_result) {
        std::cout << (*i).name << '\n';
      }

      std::cout << "\n";
  
      for (auto& i : unexpected_result) {
        std::cout << i << '\n';
      } */

      /* std::vector<std::string> input = {"name4", "name0", "name1", "name0", "name2", "name0", "name1"};

      auto result =
          AsDataFlow(input)
              | AggregateByKey(
                  std::size_t{0},
                  [](const std::string&, std::size_t& accumulated) { ++accumulated; },
                  [](const std::string& token) { return token; }
              )
              | AsVector();

      for (auto& i : result) {
        std::cout << i.first << " " << i.second << '\n';
      } */


  return 0;
}

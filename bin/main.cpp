#include "processing.h"

int main() {
  auto f = [](const std::filesystem::path& p) -> bool { 
      return p.extension() == ".txt"; 
  };
  //std::vector<std::string> input{"abc", "pop", "notpop"};
  //Dir("/home/littleking08/ProjectsC++/labwork8-nikitos212/bin", true) | Filter(f) | OpenFiles() | Split("$") | Out(std::cout);
  /* auto data = AsDataFlow(input) | AsVector();
  for (auto& i : data) {
    std::cout << i << " ";
  } */
  /* std::vector<int> input = {1, 2, 3, 4, 5};
  auto result = AsDataFlow(input) | AsVector();
  for (auto& i : result) {
    std::cout << i << " ";
  } */
  std::vector<std::stringstream> files(2);
    files[0] << "1 2 3 4 5";
    files[1] << "6 7 8 9 10";
    auto result = AsDataFlow(files) | Split(" ") | Transform([](const std::string& str) { return std::stoi(str); }) | AsVector();
    for (auto& i : result) {
      std::cout << i << " ";
    } 

  return 0;
}

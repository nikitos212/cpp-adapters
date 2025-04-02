#include <format>
#include <iostream>
#include "processing.h"
#include "./Dir.cpp"
#include "./Filter.cpp"
#include "./Split.cpp"
#include "./Out.cpp"

int main() {
  auto f = [](const std::filesystem::path& p) -> bool { 
      return p.extension() == ".txt"; 
  };
  auto direct = Dir("/home/littleking08/ProjectsC++/labwork8-nikitos212/bin", true) | Filter(f) | Split("\n ,.;") | Out(std::cout, '\n');

  return 0;
}

#include "../lib/processing.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(DirTestCorrect, DirTest) {
    auto f = [](const std::filesystem::path& p) -> bool { 
        return p.extension() == ".txt"; 
    };
    std::stringstream stream;
    Dir("/home/littleking08/ProjectsC++/labwork8-nikitos212/bin", true) | Filter(f) | OpenFiles() | Split("$") | Write(stream,'\n');
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(stream, line)) {
        lines.push_back(line);
    }
    auto result = AsDataFlow(lines) | AsVector();

    ASSERT_THAT(result, testing::ElementsAre("add_executable(", "{PROJECT_NAME} main.cpp)", "target_include_directories(", "{PROJECT_NAME} PUBLIC", "{PROJECT_SOURCE_DIR})"));
}

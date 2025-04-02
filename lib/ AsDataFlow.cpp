#include "./processing.h"

class AsDataFlow {
public:
    explicit AsDataFlow(const fs::path& directory, bool recursive = false) {
    }
    auto begin() const { return tokens.begin(); }
    auto end() const { return tokens.end(); }

    template <typename T>
    AsDataFlow& operator|(T&& other) {
        other.action(files, isOpen, tokens);
        return *this;
    }


private:
    std::vector<std::string> tokens;
    std::vector<fs::path> files;
    bool isOpen = false;
};
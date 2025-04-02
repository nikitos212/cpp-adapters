#include "./processing.h"

class OpenFiles {
public:
    explicit OpenFiles();

    void action(std::vector<fs::path>& v, bool& isOpen, std::vector<std::string>& tokens) {
        isOpen = true;
    }
        
};
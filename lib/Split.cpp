#include "./processing.h"

class Split {
public:
    explicit Split(const std::string& delimiters) : delimiters_(delimiters) {};

    void action(std::vector<fs::path>& streams, bool isOpen, std::vector<std::string>& tokens) const {
        for (auto& stream : streams) {
            std::string line;
            std::ifstream cur_stream = std::ifstream(stream);
            while (std::getline(cur_stream, line)) {
                split_line(line, tokens);
            }
        }
    }

private:
    std::string delimiters_;

    void split_line(const std::string& line, std::vector<std::string>& tokens) const {
        std::string token;
        for (char ch : line) {
            if (std::find(delimiters_.begin(), delimiters_.end(), ch) != delimiters_.end()) {
                tokens.push_back(token);
                token.clear();
            } else {
                token += ch;
            }
        }
        tokens.push_back(token);
    }
};
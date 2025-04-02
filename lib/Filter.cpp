#include "./processing.h"

template <typename Func>
class Filter {
public:
    explicit Filter(const Func& f) : f_(f) {}

    void action(std::vector<fs::path>& v, bool& isOpen, std::vector<std::string>& tokens) const {
        v.erase(std::remove_if(v.begin(), v.end(), 
               [this](const fs::path& p) { return !std::invoke(f_, p); }), v.end());
    }

private:
    Func f_;
};
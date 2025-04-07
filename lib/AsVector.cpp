#include <vector>

class AsVector {
    public:
        explicit AsVector() {}
    
        template<typename Input>
        auto operator()(const Input& input) const {
            using ValueType = typename std::remove_reference<decltype(*input.begin())>::type;
            std::vector<ValueType> data;
            for (const auto& i : input) {
                data.push_back(i);
            }
            return data;
        }
    };
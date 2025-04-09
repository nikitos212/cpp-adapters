#include <optional>

template <typename Left, typename Right>
struct JoinResult {
    Left left_value;
    std::optional<Right> right_value;
    
    bool operator==(const JoinResult& other) const {
        return left_value == other.left_value && right_value == other.right_value;
    }
};
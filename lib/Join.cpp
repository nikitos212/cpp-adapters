#include <utility>
#include <optional>
#include <vector>
#include <unordered_map>
#include "JoinResult.cpp"
#include "KV.cpp"

template <typename Range, typename LeftKeyFunc = void*, typename RightKeyFunc = void*>
class Join {
public:
    explicit Join(Range range) : range_(std::move(range)) {}
    explicit Join(Range range, LeftKeyFunc func1, RightKeyFunc func2) : range_(std::move(range)), func1_(std::move(func1)), func2_(std::move(func2)) {}

    template <typename Input>
    class JoinWrapperKV {
    public:
        using LeftValue = typename Input::value_type;
        using RightValue = typename Range::value_type;
        using KeyType = typename LeftValue::first_type;
        using LeftResult = typename LeftValue::second_type;
        using RightResult = typename RightValue::second_type;
        using ResultType = JoinResult<LeftResult, RightResult>;

        JoinWrapperKV(Input input, Range range)
            : input_(std::move(input)), range_(std::move(range)) {
            for (const auto& kv : range_) {
                right_map_[kv.first].push_back(kv.second);
            }
        }

        class Iterator {
        public:
            using UnderlyingIt = decltype(std::declval<Input>().begin());

            Iterator(UnderlyingIt current, 
                    UnderlyingIt end,
                     const std::unordered_map<KeyType, std::vector<RightResult>>& right_map)
                : current_(current), end_(end), right_map_(right_map) {}

            ResultType operator*() const {
                KeyType key = (*current_).first;
                auto it = right_map_.find(key);
                
                if (it != right_map_.end() && !it->second.empty()) {
                    return {(*current_).second, it->second.front()};
                }
                return {(*current_).second, std::nullopt};
            }

            Iterator& operator++() {
                ++current_;
                return *this;
            }

            bool operator!=(const Iterator& other) const {
                return current_ != other.current_;
            }

        private:
            UnderlyingIt current_, end_;
            const std::unordered_map<KeyType, std::vector<RightResult>>& right_map_;
        };

        auto begin() const {
            return Iterator(input_.begin(), input_.end(), right_map_);
        }

        auto end() const {
            return Iterator(input_.end(), input_.end(), right_map_);
        }

        template <typename NextAdapter>
        auto operator|(NextAdapter&& next) const {
            return next(*this);
        }

    private:
        Input input_;
        Range range_;
        std::unordered_map<KeyType, std::vector<RightResult>> right_map_;
    };

    template <typename Input>
    class JoinWrapperLambda {
    public:
        using LeftValue = typename Input::value_type;
        using RightValue = typename Range::value_type;
        
        using LeftKeyType = std::invoke_result_t<LeftKeyFunc, LeftValue>;
        using RightKeyType = std::invoke_result_t<RightKeyFunc, RightValue>;
        
        static_assert(std::is_same_v<LeftKeyType, RightKeyType>,"Key types must be the same for joining");
        
        using KeyType = LeftKeyType;
        using LeftResult = LeftValue;
        using RightResult = RightValue;
        using ResultType = JoinResult<LeftValue, RightValue>;

        JoinWrapperLambda(Input input, Range range, LeftKeyFunc func1, RightKeyFunc func2)
            : input_(std::move(input)), range_(std::move(range)), 
            func1_(std::move(func1)), func2_(std::move(func2)) 
        {
            for (const auto& item : range_) {
                right_map_[func2_(item)].push_back(item);
            }
        }

        class Iterator {
        public:
            using UnderlyingIt = decltype(std::declval<Input>().begin());

            Iterator(UnderlyingIt current, UnderlyingIt end, 
                    const std::unordered_map<KeyType, std::vector<RightValue>>& right_map,
                    LeftKeyFunc func1)
                : current_(current), end_(end), right_map_(right_map), func1_(func1) {}

            ResultType operator*() const {
                auto key = func1_(*current_);
                auto it = right_map_.find(key);
                
                if (it != right_map_.end() && !it->second.empty()) {
                    return {*current_, it->second.front()};
                }
                return {*current_, std::nullopt};
            }

            Iterator& operator++() {
                ++current_;
                return *this;
            }

            bool operator!=(const Iterator& other) const {
                return current_ != other.current_;
            }

        private:
            UnderlyingIt current_, end_;
            const std::unordered_map<KeyType, std::vector<RightValue>>& right_map_;
            LeftKeyFunc func1_;
        };

        auto begin() const {
            return Iterator(input_.begin(), input_.end(), right_map_, func1_);
        }

        auto end() const {
            return Iterator(input_.end(), input_.end(), right_map_, func1_);
        }

        template <typename NextAdapter>
        auto operator|(NextAdapter&& next) const {
            return next(*this);
        }

    private:
        Input input_;
        Range range_;
        LeftKeyFunc func1_;
        RightKeyFunc func2_;
        std::unordered_map<KeyType, std::vector<RightValue>> right_map_;
    };

    template <typename Input>
    auto operator()(Input&& input) const {
        if constexpr (std::is_same_v<LeftKeyFunc, void*> || std::is_same_v<RightKeyFunc, void*>) {
            return JoinWrapperKV<std::decay_t<Input>>(std::forward<Input>(input), range_);
        } else {
            return JoinWrapperLambda<std::decay_t<Input>>(std::forward<Input>(input), range_, func1_, func2_);
        }
    }

private:
    Range range_;
    LeftKeyFunc func1_;
    RightKeyFunc func2_;
};
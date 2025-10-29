#include <optional>
#include <utility>

class DropNullopt {
public:
    explicit DropNullopt() {}

    template <typename Input>
    class DropNulloptWrapper {
    public:
        DropNulloptWrapper(Input input)
            : input_(std::move(input)) {}

        class Iterator {
        public:
            using UnderlyingIt = decltype(std::declval<Input>().begin());

            Iterator(UnderlyingIt begin, UnderlyingIt end)
                : current_(begin), end_(end) {
                step();
            }

            auto& operator*() { return *current_; }
            Iterator& operator++() { ++current_; step(); return *this; }
            bool operator!=(const Iterator& other) const { return current_ != other.end_; }

        private:
            UnderlyingIt current_, end_;

            void step() {
                while (current_ != end_ && *current_ == std::nullopt) {
                    ++current_;
                }
            }
        };

        auto begin() const { return Iterator(input_.begin(), input_.end()); }
        auto end() const { return Iterator(input_.end(), input_.end()); }

        template <typename NextAdapter>
        auto operator|(NextAdapter&& next) const {
            return next(*this);
        }

    private:
        Input input_;
    };

    template <typename Input>
    auto operator()(Input&& input) const {
        return DropNulloptWrapper<std::decay_t<Input>>(std::forward<Input>(input));
    }
};
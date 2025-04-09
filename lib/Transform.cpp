#include <utility>

template <typename Func>
class Transform {
public:
    explicit Transform(Func func) : func_(std::move(func)) {}

    template <typename Input>
    class TransformWrapper {
    public:
        TransformWrapper(Input input, Func func)
            : input_(std::move(input)), func_(std::move(func)) {}

        class Iterator {
        public:
            using UnderlyingIt = decltype(std::declval<Input>().begin());

            Iterator(UnderlyingIt begin, UnderlyingIt end, Func func)
                : current_(begin), end_(end), func_(func) {
            }

            auto operator*() { return func_(*current_); }
            auto operator*() const { return func_(*current_); }
            Iterator& operator++() { ++current_; return *this; }
            bool operator!=(const Iterator& other) const { return current_ != other.end_; }

        private:
            UnderlyingIt current_, end_;
            Func func_;
        };

        auto begin() const { return Iterator(input_.begin(), input_.end(), func_); }
        auto end() const { return Iterator(input_.end(), input_.end(), func_); }

        template <typename NextAdapter>
        auto operator|(NextAdapter&& next) const {
            return next(*this);
        }

    private:
        Input input_;
        Func func_;
    };

    template <typename Input>
    auto operator()(Input&& input) const {
        return TransformWrapper<std::decay_t<Input>>(std::forward<Input>(input), func_);
    }

private:
    Func func_;
};
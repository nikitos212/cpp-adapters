#include <utility>

template <typename Object>
class AsDataFlow {
public:
    using value_type = typename Object::value_type;
    
    explicit AsDataFlow(Object& obj) 
    : obj_(obj) {}

    class Iterator {
    public:
        using UnderlyingIt = decltype(std::declval<Object>().begin());

        Iterator(UnderlyingIt begin, UnderlyingIt end)
            : current_(begin), end_(end) {
        }

        auto& operator*() { return *current_; }
        const auto& operator*() const { return *current_; }
        Iterator& operator++() { ++current_; return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.end_; }

    private:
        UnderlyingIt current_, end_;
    };

    auto begin() const { return Iterator( obj_.begin(), obj_.end()); }
    auto end() const { return Iterator( obj_.end(), obj_.end()); }

    template <typename NextAdapter>
    auto operator|(NextAdapter&& next) const {
        return next(*this);
    }

private:
    Object& obj_;
};
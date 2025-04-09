template <typename It>
class Data {
public:
    
    explicit Data(It begin, It end) 
    : begin_(begin), end_(end) {}
    
    class Iterator {
    public:

        Iterator(It begin, It end)
            : current_(begin), end_(end) {
        }

        auto operator*() { return *current_; }
        const auto& operator*() const { return *current_; }
        Iterator& operator++() { ++current_; return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.end_; }

    private:
        It current_, end_;
    };

    auto begin() const { return Iterator( begin_, end_); }
    auto end() const { return Iterator( begin_, end_); }

    template <typename NextAdapter>
    auto operator|(NextAdapter&& next) const {
        return next(*this);
    }

private:
    It begin_;
    It end_;
};
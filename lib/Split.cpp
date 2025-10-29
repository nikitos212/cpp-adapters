#include <string>
#include <cstddef>

class Split {
public:
    explicit Split(const std::string& delimiters) : delimiters_(delimiters) {};

    template <typename Input>
    class SplitWrapper {
    public:
        SplitWrapper(Input input, const std::string& delimiters)
            : input_(std::move(input)), delimiters_(std::move(delimiters)) {}

        class Iterator {
        public:
            using UnderlyingIt = decltype(std::declval<Input>().begin());

            Iterator(UnderlyingIt begin, UnderlyingIt end, const std::string& delimiters)
                : current_(std::move(begin)), end_(std::move(end)), delimiters_(delimiters) {
                step();
            }

            auto& operator*() { return cur_str; }
            auto& operator*() const{ return cur_str; }
            Iterator& operator++() { step(); return *this; }
            bool operator!=(const Iterator& other) const { return current_ != other.end_; }

        private:
            UnderlyingIt current_, end_;
            std::string cur_str;
            const std::string delimiters_;
            std::string line;
            bool isEndofString = true;
            size_t save_pos = 0;

            void split_line() {
                cur_str.clear();
                for (; save_pos < line.size(); ++save_pos) {
                    if (delimiters_.find(line[save_pos]) != std::string::npos) {
                        ++save_pos;
                        if (save_pos >= line.size()) isEndofString = true;
                        return;
                    }
                    cur_str += line[save_pos];
                }
                isEndofString = true;
            }

            void step() {
                cur_str.clear();
                
                if (isEndofString) {
                    while (current_ != end_) {
                        if (std::getline(*current_, line)) {
                            save_pos = 0;
                            isEndofString = false;
                            break;
                        }
                        ++current_;

                    }
                }
                
                if (!(current_ != end_)) {
                    isEndofString = true;
                    return;
                }
                
                split_line();
            }
        };

        auto begin() const { return Iterator(input_.begin(), input_.end(), delimiters_); }
        auto end() const { return Iterator(input_.end(), input_.end(), delimiters_); }

        template <typename NextAdapter>
        auto operator|(NextAdapter&& next) const {
            return next(*this);
        }

    private:
        Input input_;
        const std::string delimiters_;
    };

    template <typename Input>
    auto operator()(Input&& input) const {
        return SplitWrapper<std::decay_t<Input>>(std::forward<Input>(input), delimiters_);
    }

private:
    const std::string delimiters_;
};
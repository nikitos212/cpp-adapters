#include <utility>
#include <expected>
#include <vector>
#include <memory>
#include "Data.cpp"

class SplitExpected {
public:
    SplitExpected() = default;

    template<typename Input>
    class SplitExpectedWrapper {
    public:
        using UnderlyingIt = decltype(std::declval<Input>().begin());
        using ValueType = decltype(*std::declval<UnderlyingIt>());
        using BufferType = std::vector<ValueType>;
        using BufferIteratorType = decltype(std::declval<BufferType>().begin());

        SplitExpectedWrapper(Input input) : input_(std::move(input)) {}

        class UnexpectedIterator {
        public:
            UnexpectedIterator(UnderlyingIt it, UnderlyingIt end, std::shared_ptr<BufferType> buffer)
                : it_(it), end_(end), buffer_(buffer) { skip_expected(); }

            auto operator*() const { 
                return (*it_).error(); 
            }
            
            UnexpectedIterator& operator++() { 
                ++it_; 
                skip_expected(); 
                return *this; 
            }

            bool operator!=(const UnexpectedIterator& other) const { 
                return it_ != other.it_; 
            }

        private:
            void skip_expected() {
                while (it_ != end_ && (*it_).has_value()) {
                    buffer_->push_back(*it_);
                    ++it_;
                }
            }

            UnderlyingIt it_, end_;
            std::shared_ptr<BufferType> buffer_;
        };

        auto split() {
            auto buffer = std::make_shared<BufferType>();
            

            return std::make_pair(Data<UnexpectedIterator>(
                UnexpectedIterator(input_.begin(), input_.end(), buffer),
                UnexpectedIterator(input_.end(), input_.end(), buffer)
            ), Data<BufferIteratorType>(
                buffer->begin(),
                buffer->end()
            ));
        }

    private:
        Input input_;
        std::shared_ptr<BufferType> buffer_;
    };

    template<typename Input>
    auto operator()(Input&& input) const {
        return SplitExpectedWrapper<std::decay_t<Input>>(
            std::forward<Input>(input)).split();
    }
};
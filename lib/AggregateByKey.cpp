#include <memory>
#include <vector>
#include <unordered_map>

template<typename InitialValue, typename Accumulator, typename KeyExtractor>
class AggregateByKey {
public:
    AggregateByKey(InitialValue initial, Accumulator accumulator, KeyExtractor extractor)
        : initial_(std::move(initial)),
          accumulator_(std::move(accumulator)),
          extractor_(std::move(extractor)) {}

    template<typename Input>
    class AggregateWrapper {
    public:
        using InputIterator = decltype(std::begin(std::declval<Input>()));
        using ItemType = decltype(*std::declval<InputIterator>());
        using KeyType = decltype(std::declval<KeyExtractor>()(std::declval<ItemType>()));
        using ValueType = std::pair<KeyType, InitialValue>;

        AggregateWrapper(Input input, InitialValue initial, Accumulator accumulator, KeyExtractor extractor)
            : input_(std::move(input)),
              initial_(std::move(initial)),
              accumulator_(std::move(accumulator)),
              extractor_(std::move(extractor)) {}

        class Iterator {
        public:
            using iterator_category = std::forward_iterator_tag;
            using value_type = ValueType;
            using difference_type = std::ptrdiff_t;
            using pointer = value_type*;
            using reference = value_type&;

            Iterator(typename std::vector<ValueType>::const_iterator it) : it_(it) {}

            value_type operator*() const { return *it_; }
            Iterator& operator++() { ++it_; return *this; }
            bool operator!=(const Iterator& other) const { return it_ != other.it_; }

        private:
            typename std::vector<ValueType>::const_iterator it_;
        };

        auto begin() const {
            auto& result = get_aggregated_result();
            return Iterator(result.begin());
        }

        auto end() const {
            auto& result = get_aggregated_result();
            return Iterator(result.end());
        }

        template<typename NextAdapter>
        auto operator|(NextAdapter&& next) const {
            return next(*this);
        }

    private:
        const std::vector<ValueType>& get_aggregated_result() const {
            if (!result_cache_) {
                std::unordered_map<KeyType, InitialValue> map;
                std::vector<KeyType> order;

                for (const auto& item : input_) {
                    auto key = extractor_(item);
                    if (map.find(key) == map.end()) {
                        map[key] = initial_;
                        order.push_back(key);
                    }
                    accumulator_(item, map[key]);
                }

                std::vector<ValueType> result;
                for (const auto& key : order) {
                    result.emplace_back(key, map[key]);
                }
                
                result_cache_ = std::make_unique<std::vector<ValueType>>(std::move(result));
            }
            return *result_cache_;
        }

        Input input_;
        InitialValue initial_;
        Accumulator accumulator_;
        KeyExtractor extractor_;
        mutable std::unique_ptr<std::vector<ValueType>> result_cache_;
    };

    template<typename Input>
    auto operator()(Input&& input) const {
        return AggregateWrapper<std::decay_t<Input>>(
            std::forward<Input>(input), initial_, accumulator_, extractor_);
    }

private:
    InitialValue initial_;
    Accumulator accumulator_;
    KeyExtractor extractor_;
};
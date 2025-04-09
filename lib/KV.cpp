template <typename value1, typename value2>
struct KV {
    using first_type = value1;
    using second_type = value2;
    
    value1 first;
    value2 second;

    bool operator==(const KV& other) const = default;
};
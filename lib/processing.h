#pragma once

#include <filesystem>
#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <optional>
#include <functional>
#include <fstream>

namespace fs = std::filesystem;

class Dir;

template <typename Func>
class Filter;

class OpenFiles;

class Split;

class Out;

class AsDataFlow;

template <typename Func>
class Transform {
public:
    explicit Transform(Func func);
    template <typename Range>
    auto operator()(Range&& range) const;

private:
    Func func;
};

class Write {
public:
    explicit Write(std::ostream& os, const std::string& separator);
    template <typename Range>
    void operator()(const Range& range) const;

private:
    std::ostream& os;
    std::string separator;
};

class AsVector {
public:
    template <typename Range>
    auto operator()(Range&& range) const;
};

template <typename Key, typename Value1, typename Value2>
class Join {
public:
    explicit Join();
    auto operator()(const std::vector<std::pair<Key, Value1>>& left, const std::vector<std::pair<Key, Value2>>& right) const;
};

template <typename Key, typename Value>
struct KV {
    Key key;
    Value value;
};

template <typename Base, typename Joined>
struct JoinResult {
    Base base;
    std::optional<Joined> joined;
};

class DropNullopt {
public:
    template <typename Range>
    auto operator()(Range&& range) const;
};

class SplitExpected {
public:
    template <typename Range, typename FuncSuccess, typename FuncFailure>
    void operator()(Range&& range, FuncSuccess successHandler, FuncFailure failureHandler) const;
};

template <typename Value, typename Aggregator, typename KeyExtractor>
class AggregateByKey {
public:
    explicit AggregateByKey(Value initial, Aggregator aggregator, KeyExtractor keyExtractor);
    template <typename Range>
    auto operator()(Range&& range) const;

private:
    Value initial;
    Aggregator aggregator;
    KeyExtractor keyExtractor;
};
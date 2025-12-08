#ifndef INDIVIDUAL_PROJECT_PLAYROOM_STRINGUTILITIES_H
#define INDIVIDUAL_PROJECT_PLAYROOM_STRINGUTILITIES_H

#include <algorithm>
#include <concepts>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T>
concept SupportsInternalToString = requires(const T t)
{
    { t.toString() } -> std::same_as<std::string>;
};

template <typename T, bool Supports>
class InternalToStringWrapperImpl;

template <typename T>
class InternalToStringWrapperImpl<T, true>
{
private:
    std::string value;
public:
    explicit InternalToStringWrapperImpl(const T& input) : value(input.toString()) { }

    operator std::string()
    {
        return std::move(value);
    }
};

template <typename T>
class InternalToStringWrapperImpl<T, false>
{
public:
    explicit InternalToStringWrapperImpl(const T&) { }

    operator std::string()
    {
        throw std::domain_error("Internal string conversion not supported for " + std::string(typeid(T).name()));
    }
};

template <typename T>
using InternalToStringWrapper = InternalToStringWrapperImpl<T, SupportsInternalToString<T>>;

template <typename T>
concept SupportsExternalToString = requires(const T t)
{
    { std::to_string(t) } -> std::same_as<std::string>;
};

template <typename T, bool Supports>
class ExternalToStringWrapperImpl;

template <typename T>
class ExternalToStringWrapperImpl<T, true>
{
private:
    std::string value;
public:
    explicit ExternalToStringWrapperImpl(const T& input) : value(std::to_string(input)) {}

    operator std::string()
    {
        return std::move(value);
    }
};

template <typename T>
class ExternalToStringWrapperImpl<T, false>
{
public:
    explicit ExternalToStringWrapperImpl(const T&) { }

    operator std::string()
    {
        throw std::domain_error("External string conversion not supported for " + std::string(typeid(T).name()));
    }
};

template <typename T>
using ExternalToStringWrapper = ExternalToStringWrapperImpl<T, SupportsExternalToString<T>>;

template <typename T>
concept CanConstructStringFrom = requires(const T)
{
    requires std::constructible_from<std::string, T>;
};

template <typename T, bool Supports>
class StringConstructorWrapperImpl;

template <typename T>
class StringConstructorWrapperImpl<T, true>
{
private:
    std::string value;
public:
    explicit StringConstructorWrapperImpl(const T& input) : value(input) { }

    operator std::string()
    {
        return std::move(value);
    }
};

template <typename T>
class StringConstructorWrapperImpl<T, false>
{
public:
    explicit StringConstructorWrapperImpl(const T&) { }

    operator std::string()
    {
        throw std::domain_error("Can't construct string from " + std::string(typeid(T).name()));
    }
};

template <typename T>
using StringConstructorWrapper = StringConstructorWrapperImpl<T, CanConstructStringFrom<T>>;

template <typename T>
concept CanGetStringOutOf = SupportsInternalToString<T>
    || SupportsExternalToString<T>
    || CanConstructStringFrom<T>;

template <typename  T>
std::string getStringFrom(T&& arg)
{
    if (SupportsInternalToString<T>)
        return InternalToStringWrapper<T>(std::forward<T>(arg));
    if (SupportsExternalToString<T>)
        return ExternalToStringWrapper<T>(std::forward<T>(arg));
    if (CanConstructStringFrom<T>)
        return StringConstructorWrapper<T>(std::forward<T>(arg));

    throw std::domain_error("Can't construct string from " + std::string(typeid(T).name()));
}

template <typename T, bool Supports>
class ConstructFromStringWrapperImpl;

template <typename T>
class ConstructFromStringWrapperImpl<T, false>
{
public:
    explicit ConstructFromStringWrapperImpl(const std::string&) { }

    operator T() const
    {
        throw std::domain_error("Can't construct " + std::string(typeid(T).name()) + " from string");
    }
};

template <typename T>
class ConstructFromStringWrapperImpl<T, true>
{
    std::string value_;
public:
    explicit ConstructFromStringWrapperImpl(const std::string& value) : value_(value) { }

    operator T() const
    {
        return T(value_);
    }
};

template <typename T>
using ConstructFromStringWrapper = ConstructFromStringWrapperImpl<T, std::constructible_from<T, std::string>>;

template <typename T>
T constructFromString(const std::string& input)
{
    return ConstructFromStringWrapper<T>(input);
}

[[nodiscard]] std::vector<std::string> split(const std::string &str, const std::string& sep);

[[nodiscard]] std::vector<std::string> split(const std::string &str, char sep);

bool tryConvertToInt(const std::string& str, int& out);

template <CanConstructStringFrom T>
[[nodiscard]] std::string toLower(T&& value)
{
    std::string res = std::forward<T>(value);
    std::transform(res.begin(), res.end(), res.begin(), tolower);
    return res;
}

template <CanConstructStringFrom T>
[[nodiscard]] std::string toUpper(T&& value)
{
    {
        std::string res = std::forward<T>(value);
        std::transform(res.begin(), res.end(), res.begin(), toupper);
        return res;
    }
}

#endif // INDIVIDUAL_PROJECT_PLAYROOM_STRINGUTILITIES_H

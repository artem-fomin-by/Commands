#ifndef COMMANDS_ARGOPTIONS_H
#define COMMANDS_ARGOPTIONS_H

#include <functional>
#include <memory>

#include "StringUtilities.h"
#include "TypeUtilities.h"

using Recognise = std::function<bool(Ref<std::string const>)>;

template <typename T>
using FromString = std::function<bool(Ref<std::string const>, Ref<T>&)>;

template <typename T>
using ToString = std::function<bool(Ref<T const>, Ref<std::string>&)>;

template <typename T>
struct ArgOptions : std::enable_shared_from_this<ArgOptions<T>>
{
    std::string argType;
    std::string consoleName;
    Ref<FromString<T>> fromString;
    Ref<ToString<T>> toString;
    Ref<Recognise> recognise;
    Ref<T> defaultValue;

    explicit ArgOptions(
        std::string argType_ = typeid(T).name(),
        std::string consoleName_ = "",
        Ref<FromString<T>> fromString_ = nullptr,
        Ref<ToString<T>> toString_ = nullptr,
        Ref<Recognise> recognise_ = nullptr,
        Ref<T> defaultValue_ = nullptr
        ) : argType(std::move(argType_)),
            consoleName(std::move(consoleName_)),
            defaultValue(std::move(defaultValue_))
    {
        if (fromString_ != nullptr)
            fromString = std::move(fromString_);
        else
            fromString = std::make_shared<FromString<T>>([](const std::string& str, T* res) {
                if (res != nullptr)
                    *res = constructFromString<T>(str);

                return std::constructible_from<T, std::string>;
            });

        if (toString_ != nullptr)
            toString = std::move(toString_);
        else
            toString = std::make_shared<ToString<T>>([](const T& obj, std::string& res) {
                if (CanGetStringOutOf<T>)
                    res = getStringFrom(obj);

                return CanGetStringOutOf<T>;
            });

        if (recognise_ != nullptr)
            recognise = std::move(recognise_);
        else
            recognise = std::make_shared<Recognise>([fromString = this->fromString](const std::string& str) {
                return fromString(str, nullptr);
            });
    }
};

#endif // COMMANDS_ARGOPTIONS_H

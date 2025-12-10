#ifndef COMMANDS_ARGOPTIONS_H
#define COMMANDS_ARGOPTIONS_H

#include <functional>
#include <memory>

#include "StringUtilities.h"

using Recognise = std::function<bool(std::shared_ptr<std::string const>)>;

template <typename T>
using FromString = std::function<bool(std::shared_ptr<std::string const>, std::shared_ptr<T>&)>;

template <typename T>
using ToString = std::function<bool(std::shared_ptr<T const>, std::shared_ptr<std::string>&)>;

template <typename T>
struct ArgOptions
{
    std::string argType;
    std::string consoleName;
    std::shared_ptr<FromString<T>> fromString;
    std::shared_ptr<ToString<T>> toString;
    std::shared_ptr<Recognise> recognise;
    std::shared_ptr<T> defaultValue;

    explicit ArgOptions(
        std::string argType_ = typeid(T).name(),
        std::string consoleName_ = "",
        std::shared_ptr<FromString<T>> fromString_ = nullptr,
        std::shared_ptr<ToString<T>> toString_ = nullptr,
        std::shared_ptr<Recognise> recognise_ = nullptr,
        std::shared_ptr<T> defaultValue_ = nullptr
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

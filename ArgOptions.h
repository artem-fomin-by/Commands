#ifndef COMMANDS_ARGOPTIONS_H
#define COMMANDS_ARGOPTIONS_H

#include <functional>
#include <memory>

#include "StringUtilities.h"
#include "TypeUtilities.h"

namespace std {
class any;
}

using Recognise = std::function<bool(Ref<std::string>)>;

template <typename T>
using FromString = std::function<bool(Ref<std::string>, Ref<T>&)>;

template <typename T>
using ToString = std::function<bool(Ref<T>, Ref<std::string>&)>;

template <typename T>
struct ArgOptions : public std::enable_shared_from_this<ArgOptions<T>>
{
    Ref<std::string> argType;
    Ref<std::string> consoleName;
    Ref<FromString<T>> fromString;
    Ref<ToString<T>> toString;
    Ref<Recognise> recognise;
    Ref<std::any> defaultValue;

    explicit ArgOptions(
        Ref<std::string> argType_ = MakeRef<std::string>(typeid(T).name()),
        Ref<std::string> consoleName_ = MakeRef<std::string>(""),
        Ref<FromString<T>> fromString_ = nullptr,
        Ref<ToString<T>> toString_ = nullptr,
        Ref<Recognise> recognise_ = nullptr,
        Ref<std::any> defaultValue_ = nullptr
        ) : argType(std::move(argType_)),
            consoleName(std::move(consoleName_)),
            fromString(fromString_),
            toString(toString_),
            recognise(recognise_),
            defaultValue(defaultValue_)
    {
        if (fromString == nullptr)
            fromString = MakeRef<FromString<T>>([](Ref<std::string> str, Ref<T>& res) {
                if (std::constructible_from<T, std::string>)
                    res = MakeRef<T>(std::move(constructFromString<T>(str)));
                return std::constructible_from<T, std::string>;
            });

        if (toString == nullptr)
            toString = MakeRef<ToString<T>>([](Ref<T> obj, Ref<std::string>& res) {
                if (CanGetStringOutOf<T>)
                    res = MakeRef<std::string>(getStringFrom(obj.value()));

                return CanGetStringOutOf<T>;
            });

        if (recognise == nullptr)
            recognise = MakeRef<Recognise>([fromString = this->fromString](Ref<std::string> str) {
                Ref<T> dummy;
                return fromString(str, dummy);
            });
    }
};

#endif // COMMANDS_ARGOPTIONS_H

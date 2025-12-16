#ifndef COMMANDS_CONCRETECOMMANDARG_H
#define COMMANDS_CONCRETECOMMANDARG_H

#include "AbstractCommandArg.h"
#include "ArgOptions.h"
#include "TypeUtilities.h"

template <typename T>
class ConcreteCommandArg : public AbstractCommandArg
{
    Ref<FromString<T>> fromString_;
    Ref<ToString<T>> toString_;
    Ref<Recognise> recognise_;
public:
    explicit ConcreteCommandArg(Ref<ArgOptions<T>> options);

    bool fromString(Ref<std::string> str) override;
    bool toString(Ref<std::string> &res) override;
    bool recognise(Ref<std::string> str) override;
};

template <typename T>
ConcreteCommandArg<T>::ConcreteCommandArg(Ref<ArgOptions<T>> options)
    : AbstractCommandArg(options->argType, options->consoleName, options->defaultValue),
      fromString_(options->fromString), toString_(options->toString), recognise_(options->recognise) {}

template <typename T> bool ConcreteCommandArg<T>::fromString(Ref<std::string> str)
{
    Ref<T> value;
    if (fromString_(str, value)) {
        if (value_ == nullptr)
            value_ = MakeRef<std::any>(value.value());
        else
            value_.value() = value.value();

        return true;
    }
    else
        return false;
}

template <typename T> bool ConcreteCommandArg<T>::toString(Ref<std::string> &res)
{
    return toString_(getValue<T>(), res);
}

template <typename T> bool ConcreteCommandArg<T>::recognise(Ref<std::string> str)
{
    return recognise_(str);
}

#endif // COMMANDS_CONCRETECOMMANDARG_H

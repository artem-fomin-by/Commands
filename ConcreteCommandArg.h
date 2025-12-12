#ifndef COMMANDS_CONCRETECOMMANDARG_H
#define COMMANDS_CONCRETECOMMANDARG_H

#include "AbstractCommandArg.h"
#include "ArgOptions.h"

template <typename T>
class ConcreteCommandArg : public AbstractCommandArg
{
    std::shared_ptr<FromString<T>> fromString_;
    std::shared_ptr<ToString<T>> toString_;
    std::shared_ptr<Recognise> recognise_;
public:
    explicit ConcreteCommandArg(std::shared_ptr<ArgOptions<T>> options);

    bool fromString(std::shared_ptr<std::string> str) override;
    bool toString(std::shared_ptr<std::string> &res) override;
    bool recognise(std::shared_ptr<std::string> str) override;
};

template <typename T>
ConcreteCommandArg<T>::ConcreteCommandArg(std::shared_ptr<ArgOptions<T>> options)
    : AbstractCommandArg(options->argType, options->consoleName, options->defaultValue),
      fromString_(options->fromString), toString_(options->toString), recognise_(options->recognise) {}

template <typename T> bool ConcreteCommandArg<T>::fromString(std::shared_ptr<std::string> str)
{
    return (*fromString_)(str, value_);
}

template <typename T> bool ConcreteCommandArg<T>::toString(std::shared_ptr<std::string> &res)
{
    return (*toString_)(getValue<T>(), res);
}

template <typename T> bool ConcreteCommandArg<T>::recognise(std::shared_ptr<std::string> str)
{
    return (*recognise_)(str);
}

#endif // COMMANDS_CONCRETECOMMANDARG_H

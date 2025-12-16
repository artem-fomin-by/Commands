#ifndef COMMANDS_COMMANDBUILDER_H
#define COMMANDS_COMMANDBUILDER_H

#include <list>

#include "ArgOptions.h"
#include "Command.h"
#include "ConcreteCommandArg.h"
#include "TypeUtilities.h"

class CommandBuilder : public std::enable_shared_from_this<CommandBuilder>
{
private:
    Ref<std::list<Ref<ReturningAction>>> actions_ = MakeRef<std::list<Ref<ReturningAction>>>();
    Ref<CommandArgsProvider> argsProvider_ = MakeRef<CommandArgsProvider>();
    Ref<std::string> commandName_ = MakeRef<std::string>();
    Ref<CommandStructure> structure_ = MakeRef<CommandStructure>();
public:
    template <typename T>
    Ref<CommandBuilder> addArgument(Ref<FromString<T>> = nullptr, Ref<ToString<T>> = nullptr);

    template <typename T>
    Ref<CommandBuilder> addNamedArgument(Ref<std::string> consoleName, Ref<FromString<T>> fromString = nullptr, Ref<ToString<T>> toString = nullptr);

    template <typename T>
    Ref<CommandBuilder> addArgument(Ref<ArgOptions<T>> options);

    Ref<CommandBuilder> setCommandName(Ref<std::string> commandName);

    Ref<CommandBuilder> addAction(Ref<ArgslessAction> action);

    Ref<CommandBuilder> addAction(Ref<Action> action);

    Ref<CommandBuilder> addAction(Ref<ReturningAction> action);

    Ref<Command> finish();
};

template <typename T>
Ref<CommandBuilder> CommandBuilder::addArgument(Ref<FromString<T>> fromString, Ref<ToString<T>> toString)
{
    return addArgument(MakeRef<ArgOptions<T>>(
        MakeRef<std::string>(typeid(T).name()),
        MakeRef<std::string>(""),
        fromString,
        toString
    ));
}

template <typename T>
Ref<CommandBuilder> CommandBuilder::addNamedArgument(Ref<std::string> consoleName,
                                                     Ref<FromString<T>> fromString,
                                                     Ref<ToString<T>> toString)
{
    return addArgument(MakeRef<ArgOptions<T>>(
        MakeRef<std::string>(typeid(T).name()),
        consoleName,
        fromString,
        toString
    ));
}

template <typename T> Ref<CommandBuilder> CommandBuilder::addArgument(Ref<ArgOptions<T>> options)
{
    auto argument = MakeRef<ConcreteCommandArg<T>>(options);
    argsProvider_->addArg(staticRefCast<AbstractCommandArg>(argument));
    structure_->addArg(staticRefCast<AbstractCommandArg>(argument));

    return Ref(shared_from_this());
}

#endif // COMMANDS_COMMANDBUILDER_H

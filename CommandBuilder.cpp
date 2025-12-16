#include "CommandBuilder.h"

Ref<CommandBuilder> CommandBuilder::setCommandName(Ref<std::string> commandName)
{
    commandName_ = commandName;
    structure_->addCommandName();

    return Ref(shared_from_this());
}

Ref<CommandBuilder> CommandBuilder::addAction(Ref<ArgslessAction> action)
{
    actions_->push_back(MakeRef<ReturningAction>([&action](Ref<CommandArgsProvider>, Ref<ActionResults>&) {
        action();
    }));

    return Ref(shared_from_this());
}

Ref<CommandBuilder> CommandBuilder::addAction(Ref<Action> action)
{
    actions_->push_back(MakeRef<ReturningAction>([&action](Ref<CommandArgsProvider> provider, Ref<ActionResults>&) {
        action(provider);
    }));

    return Ref(shared_from_this());
}

Ref<CommandBuilder> CommandBuilder::addAction(Ref<ReturningAction> action)
{
    actions_->push_back(action);

    return Ref(shared_from_this());
}

Ref<Command> CommandBuilder::finish()
{
    auto res = MakeRef<Command>(actions_, argsProvider_, structure_, commandName_);

    actions_ = MakeRef<std::list<Ref<ReturningAction>>>();
    argsProvider_ = MakeRef<CommandArgsProvider>();
    structure_ = MakeRef<CommandStructure>();
    commandName_ = MakeRef<std::string>();

    return res;
}

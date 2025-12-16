#ifndef COMMANDS_COMMAND_H
#define COMMANDS_COMMAND_H

#include <functional>
#include <list>
#include <string>

#include "ActionResults.h"
#include "CommandArgsProvider.h"
#include "CommandStructure.h"

using Action = std::function<void(Ref<CommandArgsProvider>)>;
using ArgslessAction = std::function<void()>;
using ReturningAction = std::function<void(Ref<CommandArgsProvider>, Ref<ActionResults>&)>;

class Command : public std::enable_shared_from_this<Command>
{
public:
    using Recognise = std::function<bool(Ref<std::string>)>;
private:
    Ref<std::list<Ref<ReturningAction>>> actions_;
    Ref<CommandArgsProvider> provider_;
    Ref<CommandStructure> structure_;

    Ref<std::string> name_;

    bool isReady() const;
    bool prepare(Ref<std::string> line);
    bool defaultRecognise(Ref<std::string> line);

    Ref<Recognise> recognise_;
public:
    Command(Ref<std::list<Ref<ReturningAction>>> actions, Ref<CommandArgsProvider> provider, Ref<CommandStructure> structure, Ref<std::string> name);
    Command(Ref<std::list<Ref<ReturningAction>>> actions, Ref<CommandArgsProvider> provider, Ref<CommandStructure> structure, Ref<std::string> name, Recognise recognise);

    bool recognise(Ref<std::string> line);
    bool capture(Ref<std::string> line);
    void reset();

    bool execute() const;
};

#endif // COMMANDS_COMMAND_H

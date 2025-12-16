#include "CommandPool.h"

void CommandPool::addCommand(Ref<Command> command)
{
    commands_->push_back(command);
}

Ref<std::vector<Ref<Command>>> CommandPool::recogniseAll(Ref<std::string> line)
{
    auto res = MakeRef<std::vector<Ref<Command>>>();
    std::copy_if(commands_->begin(), commands_->end(), std::back_inserter(res.value()), [&line](auto& command) {
        return command->recognise(line);
    });
    std::transform(res->begin(), res->end(), res->begin(), [](Ref<Command> command) {
        return CopyRef(command);
    });
    return res;
}

Ref<Command> CommandPool::recogniseFirst(Ref<std::string> line)
{
    auto it = std::find_if(commands_->begin(), commands_->end(), [&line](auto& command) {
        return command->recognise(line);
    });

    if (it == commands_.end())
        return nullptr;

    return CopyRef(*it);
}

void CommandPool::reset()
{
    std::for_each(commands_->begin(), commands_->end(), [](auto& command){ command->reset(); });
}
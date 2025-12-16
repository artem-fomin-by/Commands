#ifndef COMMANDS_COMMANDPOOL_H
#define COMMANDS_COMMANDPOOL_H

#include <vector>

#include "TypeUtilities.h"
#include "Command.h"

class CommandPool : public std::enable_shared_from_this<CommandPool>
{
private:
    Ref<std::vector<Ref<Command>>> commands_ = MakeRef<std::vector<Ref<Command>>>();
public:
    void addCommand(Ref<Command> command);

    Ref<std::vector<Ref<Command>>> recogniseAll(Ref<std::string> line);
    Ref<Command> recogniseFirst(Ref<std::string> line);

    void reset();
};

#endif // COMMANDS_COMMANDPOOL_H

#ifndef COMMANDS_COMMANDSTRUCTURE_H
#define COMMANDS_COMMANDSTRUCTURE_H

#include <vector>
#include "AbstractCommandArg.h"

enum class StructureElement
{
    Arg,
    Name
};

class CommandStructure : public std::enable_shared_from_this<CommandStructure>
{
public:
    using ElementsCollection = std::vector<StructureElement>;
private:
    Ref<ElementsCollection> elements_ = MakeRef<ElementsCollection>();
public:
    void addCommandName();
    void addArg(Ref<AbstractCommandArg> arg);

    StructureElement operator[](size_t index);

    ElementsCollection::const_iterator begin() const;
    ElementsCollection::const_iterator end() const;

    size_t size() const;
};

#endif // COMMANDS_COMMANDSTRUCTURE_H

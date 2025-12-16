#ifndef COMMANDS_COMMANDARGSPROVIDER_H
#define COMMANDS_COMMANDARGSPROVIDER_H

#include <map>
#include <vector>

#include "AbstractCommandArg.h"
#include "TypeUtilities.h"

class CommandArgsProvider
{
public:
    using ArgsCollection = std::vector<Ref<AbstractCommandArg>>;
    using NamedArgsCollection = std::map<Ref<std::string>, Ref<AbstractCommandArg>>;
private:
    Ref<ArgsCollection> unnamedArgs_ = MakeRef<ArgsCollection>();
    Ref<NamedArgsCollection> namedArgs_ = MakeRef<NamedArgsCollection>();
public:
    CommandArgsProvider() = default;

    void addArg(Ref<AbstractCommandArg> arg);

    void reset();

    Ref<AbstractCommandArg> operator[](size_t index);

    Ref<AbstractCommandArg> operator[](Ref<std::string> name);

    Ref<AbstractCommandArg> at(size_t index);

    Ref<AbstractCommandArg> at(Ref<std::string> name);

    size_t unnamedArgsCount() const;
    size_t namedArgsCount() const;

    ArgsCollection::const_iterator unnamedArgsBegin() const;
    ArgsCollection::const_iterator unnamedArgsEnd() const;

    NamedArgsCollection::const_iterator namedArgsBegin() const;
    NamedArgsCollection::const_iterator namedArgsEnd() const;
};

#endif // COMMANDS_COMMANDARGSPROVIDER_H

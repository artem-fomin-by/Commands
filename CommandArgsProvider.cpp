#include "CommandArgsProvider.h"

#include <algorithm>

void CommandArgsProvider::addArg(Ref<AbstractCommandArg> arg)
{
    if (arg->consoleName()->empty())
        unnamedArgs_->push_back(arg);
    else
        namedArgs_->emplace(arg->consoleName(), arg);
}

void CommandArgsProvider::reset()
{
    std::for_each(unnamedArgs_->begin(), unnamedArgs_->end(), [](auto& arg){ arg->reset(); });
    std::for_each(namedArgs_->begin(), namedArgs_->end(), [](auto& arg){ arg.second->reset(); });
}

Ref<AbstractCommandArg> CommandArgsProvider::operator[](size_t index) {
    return at(index);
}

Ref<AbstractCommandArg> CommandArgsProvider::operator[](Ref<std::string> name) {
    return at(name);
}


Ref<AbstractCommandArg> CommandArgsProvider::at(size_t index)
{
    return unnamedArgs_->at(index);
}

Ref<AbstractCommandArg> CommandArgsProvider::at(Ref<std::string> name)
{
    if (auto it = namedArgs_->find(name); it != namedArgs_->end())
        return it->second;

    return nullptr;
}

size_t CommandArgsProvider::unnamedArgsCount() const
{
    return unnamedArgs_->size();
}

size_t CommandArgsProvider::namedArgsCount() const
{
    return namedArgs_->size();
}

std::vector<Ref<AbstractCommandArg>>::const_iterator CommandArgsProvider::unnamedArgsBegin() const
{
    return unnamedArgs_->cbegin();
}

std::vector<Ref<AbstractCommandArg>>::const_iterator CommandArgsProvider::unnamedArgsEnd() const
{
    return unnamedArgs_->cend();
}

std::map<Ref<std::string>, Ref<AbstractCommandArg>>::const_iterator
CommandArgsProvider::namedArgsBegin() const
{
    return namedArgs_->cbegin();
}

std::map<Ref<std::string>, Ref<AbstractCommandArg>>::const_iterator
CommandArgsProvider::namedArgsEnd() const
{
    return namedArgs_->cend();
}
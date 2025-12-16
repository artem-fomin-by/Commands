#include "CommandStructure.h"

void CommandStructure::addCommandName()
{
    elements_->push_back(StructureElement::Name);
}

void CommandStructure::addArg(Ref<AbstractCommandArg> arg)
{
    if (arg->consoleName()->empty())
        elements_->push_back(StructureElement::Arg);
}

StructureElement CommandStructure::operator[](size_t index) {
    return elements_->at(index);
}

std::vector<StructureElement>::const_iterator CommandStructure::begin() const
{
    return elements_->cbegin();
}

std::vector<StructureElement>::const_iterator CommandStructure::end() const
{
    return elements_->cend();
}

size_t CommandStructure::size() const
{
    return elements_->size();
}

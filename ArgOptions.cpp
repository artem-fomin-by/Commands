#include "ArgOptions.h"

bool NoneTypeT::operator==(const NoneTypeT &) const
{
    return true;
}

bool NoneTypeT::operator!=(const NoneTypeT &) const
{
    return false;
}

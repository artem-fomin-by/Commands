#include "ActionResults.h"

void ActionResults::addVoidResult()
{
    resultTypes_->push_back(ActionResultType::Void);
}

ActionResults::ResultCollection::const_iterator ActionResults::begin() const
{
    return results_->begin();
}

ActionResults::ResultCollection::const_iterator ActionResults::end() const
{
    return results_->end();
}

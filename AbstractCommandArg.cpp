#include "AbstractCommandArg.h"

AbstractCommandArg::AbstractCommandArg(
    Ref<std::string> type,
    Ref<std::string> consoleName,
    Ref<std::any> defaultValue)
        : type_(type),
          consoleName_(consoleName),
          defaultValue_(defaultValue) { }

Ref<std::string const> AbstractCommandArg::type() const
{
    return type_;
}

Ref<std::string const> AbstractCommandArg::consoleName() const
{
    return consoleName_;
}

void AbstractCommandArg::reset()
{
    value_ = nullptr;
}

bool AbstractCommandArg::isSet() const
{
    return wasSet() || hasDefaultValue();
}

bool AbstractCommandArg::hasDefaultValue() const
{
    return defaultValue_ != nullptr && defaultValue_->has_value();
}

bool AbstractCommandArg::wasSet() const
{
    return value_ != nullptr && value_->has_value();
}
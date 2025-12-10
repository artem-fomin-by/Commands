#include "AbstractCommandArg.h"

AbstractCommandArg::AbstractCommandArg(
    std::shared_ptr<std::string> type,
    std::shared_ptr<std::string> consoleName,
    std::shared_ptr<std::any> defaultValue)
        : type_(std::move(type)),
          consoleName_(std::move(consoleName)),
          defaultValue_(std::move(defaultValue)) { }

std::shared_ptr<std::string const> AbstractCommandArg::type() const
{
    return type_;
}

std::shared_ptr<std::string const> AbstractCommandArg::consoleName() const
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
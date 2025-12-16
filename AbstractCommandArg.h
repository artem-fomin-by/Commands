#ifndef COMMANDS_ABSTRACTCOMMANDARG_H
#define COMMANDS_ABSTRACTCOMMANDARG_H

#include <any>
#include <string>
#include <memory>

#include "TypeUtilities.h"

class AbstractCommandArg : std::enable_shared_from_this<AbstractCommandArg>
{
protected:
    Ref<std::any> value_ = nullptr;

    Ref<std::string> type_;
    Ref<std::string> consoleName_;

    Ref<std::any> defaultValue_;

    AbstractCommandArg(
        Ref<std::string> type,
        Ref<std::string> consoleName,
        Ref<std::any> defaultValue = nullptr);

public:
    virtual ~AbstractCommandArg() = default;

    virtual bool fromString(Ref<std::string> str) = 0;
    virtual bool toString(Ref<std::string>& res) = 0;
    virtual bool recognise(Ref<std::string> str) = 0;

    template <typename T>
    Ref<T> getValue() const;

    Ref<std::string const> type() const;
    Ref<std::string const> consoleName() const;

    virtual void reset();
    bool isSet() const;
    bool hasDefaultValue() const;
    bool wasSet() const;
};

template <typename T>
Ref<T> AbstractCommandArg::getValue() const
{
    if (!isSet())
        throw std::out_of_range("Can't get value from the argument cause it's not set");

    return std::make_shared<T>(wasSet() ? std::any_cast<T>(*value_) : std::any_cast<T>(*defaultValue_));
}

#endif // COMMANDS_ABSTRACTCOMMANDARG_H

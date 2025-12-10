#ifndef COMMANDS_ABSTRACTCOMMANDARG_H
#define COMMANDS_ABSTRACTCOMMANDARG_H

#include <any>
#include <string>
#include <memory>

class AbstractCommandArg : std::enable_shared_from_this<AbstractCommandArg>
{
protected:
    std::shared_ptr<std::any> value_ = nullptr;

    std::shared_ptr<std::string> type_;
    std::shared_ptr<std::string> consoleName_;

    std::shared_ptr<std::any> defaultValue_;

    AbstractCommandArg(
        std::shared_ptr<std::string> type,
        std::shared_ptr<std::string> consoleName,
        std::shared_ptr<std::any> defaultValue = nullptr);

public:
    virtual ~AbstractCommandArg() = default;

    virtual bool fromString(std::shared_ptr<std::string> str) = 0;
    virtual bool toString(std::shared_ptr<std::string>& res) = 0;
    virtual bool recognise(std::shared_ptr<std::string> str) = 0;

    template <typename T>
    std::shared_ptr<T> getValue() const;

    std::shared_ptr<std::string const> type() const;
    std::shared_ptr<std::string const> consoleName() const;

    virtual void reset();
    bool isSet() const;
    bool hasDefaultValue() const;
    bool wasSet() const;
};

template <typename T>
std::shared_ptr<T> AbstractCommandArg::getValue() const
{
    if (!isSet())
        throw std::out_of_range("Can't get value from the argument cause it's not set");

    return std::make_shared<T>(wasSet() ? std::any_cast<T>(*value_) : std::any_cast<T>(*defaultValue_));
}

#endif // COMMANDS_ABSTRACTCOMMANDARG_H

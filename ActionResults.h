#ifndef COMMANDS_ACTIONRESULTS_H
#define COMMANDS_ACTIONRESULTS_H

#include <vector>
#include <memory>
#include <map>
#include <any>
#include <string>
#include <stdexcept>

#include "TypeUtilities.h"

enum class ActionResultType
{
    Void,
    NonVoid
};

enum class GetResult
{
    NotFound,
    CouldNotCast,
    Ok
};

class ActionResults : public std::enable_shared_from_this<ActionResults>
{
public:
    using ResultCollection = std::map<size_t, Ref<std::any>>;
private:
    Ref<std::vector<ActionResultType>> resultTypes_ = MakeRef<std::vector<ActionResultType>>();
    Ref<ResultCollection> results_ = MakeRef<ResultCollection>();
    Ref<std::map<Ref<std::string>, size_t>> namedResults_ = MakeRef<std::map<Ref<std::string>, size_t>>();

public:
    template <typename T>
    void addResult(Ref<T> result);

    template <typename T>
    bool addNamedResult(Ref<std::string> name, Ref<T> result);

    void addVoidResult();

    template <typename T>
    Ref<T> operator[](size_t index);

    template <typename T>
    Ref<T> operator[](Ref<std::string> str);

    template <typename T>
    GetResult tryGetResult(size_t index, Ref<T>& result);

    template <typename T>
    GetResult tryGetNamedResult(Ref<std::string>, Ref<T>& result);

    ResultCollection::const_iterator begin() const;
    ResultCollection::const_iterator end() const;
};

template <typename T> GetResult ActionResults::tryGetResult(size_t index, Ref<T>& result)
{
    auto it = results_->find(index);
    if (it == results_->end())
        return GetResult::NotFound;

    auto res = std::any_cast<T>(&it->second.value());
    if (res == nullptr)
        return GetResult::CouldNotCast;

    result = Ref<T>(std::make_shared<T>(*res));

    return GetResult::Ok;
}

template <typename T>
GetResult ActionResults::tryGetNamedResult(Ref<std::string> str, Ref<T>& result)
{
    auto it = namedResults_->find(str);
    if (it == namedResults_->end())
        return GetResult::NotFound;

    return tryGetResult(it->second, result);
}

template <typename T> void ActionResults::addResult(Ref<T> result)
{
    resultTypes_->push_back(ActionResultType::NonVoid);
    results_->emplace(resultTypes_->size() - 1, result);
}

template <typename T>
bool ActionResults::addNamedResult(Ref<std::string> name, Ref<T> result)
{
    if (namedResults_->contains(name))
        return false;

    addResult(result);
    namedResults_->emplace(name, result);

    return true;
}

template <typename T> Ref<T> ActionResults::operator[](size_t index) {
    Ref<T> result;

    std::string description;
    switch (tryGetResult(index, result)) {
        case GetResult::Ok:
            return result;
        case GetResult::CouldNotCast:
            description = "couldn't cast to " + static_cast<std::string>(typeid(T).name());
            break;
        case GetResult::NotFound:
            description = "couldn't find result with this index";
            break;
        default:
            description = "of unknown reasons";
            break;
    }

    throw std::out_of_range("Couldn't get result under " + std::to_string(index) + " because " + description);
}

template <typename T> Ref<T> ActionResults::operator[](Ref<std::string> str)
{
    Ref<T> result;

    std::string description;
    switch (tryGetNamedResult(str, result)) {
        case GetResult::Ok:
            return result;
        case GetResult::CouldNotCast:
            description = "couldn't cast to " + static_cast<std::string>(typeid(T).name());
            break;
        default:
            description = "of unknown reasons";
            break;
    }

    throw std::out_of_range("Couldn't get result under " + str.value() + " because " + description);
}

#endif // COMMANDS_ACTIONRESULTS_H

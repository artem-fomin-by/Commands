#include "Command.h"

#include <set>

#include "StringUtilities.h"

bool Command::isReady() const
{
    if (std::any_of(provider_->namedArgsBegin(), provider_->namedArgsEnd(), [](const auto& pair) {
            return !pair.second->isSet();
        }))
        return false;

    if (std::any_of(provider_->unnamedArgsBegin(), provider_->unnamedArgsEnd(), [](auto arg) {
        return !arg->isSet();
    }))
        return false;

    return true;
}

bool Command::prepare(Ref<std::string> line)
{
    auto rawWords = split(line.value(), ' ');
    auto last = std::remove(rawWords.begin(), rawWords.end(), "");
    rawWords.erase(last, rawWords.end());
    Ref<std::vector<Ref<std::string>>> words = MakeRef<std::vector<Ref<std::string>>>();
    std::transform(rawWords.begin(), rawWords.end(), std::back_inserter(words.value()), [](auto& word) {
        return MakeRef<std::string>(word);
    });

    size_t structureI = 0;
    size_t unnamedArgI = 0;
    std::set<std::string> recognisedArgNames;
    size_t i = 0;

    for (; i < words->size(); ++i) {
        if (structureI >= structure_->size())
            break;

        if (structure_[structureI] == StructureElement::Name) {
            if (words[i] != name_)
                return false;

            structureI++;
            continue;
        }

        if (auto arg = provider_[words[i]]; arg != nullptr && !recognisedArgNames.contains(words[i]) && i + 1 < words->size()) {
            if (!arg->fromString(words[i + 1]))
                return false;

            recognisedArgNames.emplace(words[i]);
            i += 2;
            continue;
        }

        if (unnamedArgI >= provider_->unnamedArgsCount())
            return false;

        if (words[i]->front() == '\"' && words[i]->back() == '\"')
            words[i] = words[i]->substr(1, words[i]->size() - 2);

        if (!provider_[unnamedArgI]->fromString(words[i]))
            return false;

        unnamedArgI++;
        structureI++;
    }

    for (; i < words->size(); ++i) {
        if (auto arg = provider_[words[i]]; arg != nullptr && !recognisedArgNames.contains(words[i]) && i + 1 < words->size()) {
            if (!arg->fromString(words[i + 1]))
                return false;

            recognisedArgNames.emplace(words[i]);
            i += 2;
            continue;
        }

        return false;
    }

    return isReady();
}

bool Command::defaultRecognise(Ref<std::string> line)
{
    auto rawWords = split(line.value(), ' ');
    auto last = std::remove(rawWords.begin(), rawWords.end(), "");
    rawWords.erase(last, rawWords.end());
    Ref<std::vector<Ref<std::string>>> words = MakeRef<std::vector<Ref<std::string>>>();
    std::transform(rawWords.begin(), rawWords.end(), std::back_inserter(words.value()), [](auto& word) {
        return MakeRef<std::string>(word);
    });

    size_t structureI = 0;
    size_t unnamedArgI = 0;
    std::set<std::string> recognisedArgNames;
    size_t i = 0;

    for (; i < words->size(); ++i) {
        if (structureI >= structure_->size())
            break;

        if (structure_[structureI] == StructureElement::Name) {
            if (words[i] != name_)
                return false;

            structureI++;
            continue;
        }

        if (auto arg = provider_[words[i]]; arg != nullptr && !recognisedArgNames.contains(words[i]) && i + 1 < words->size()) {
            if (!arg->recognise(words[i + 1]))
                return false;

            recognisedArgNames.emplace(words[i]);
            i += 2;
            continue;
        }

        if (unnamedArgI >= provider_->unnamedArgsCount())
            return false;

        if (words[i]->front() == '\"' && words[i]->back() == '\"')
            words[i] = words[i]->substr(1, words[i]->size() - 2);

        if (!provider_[unnamedArgI]->recognise(words[i]))
            return false;

        unnamedArgI++;
        structureI++;
    }

    for (; i < words->size(); ++i) {
        if (auto arg = provider_[words[i]]; arg != nullptr && !recognisedArgNames.contains(words[i]) && i + 1 < words->size()) {
            if (!arg->recognise(words[i + 1]))
                return false;

            recognisedArgNames.emplace(words[i]);
            i += 2;
            continue;
        }

        return false;
    }

    if (std::any_of(provider_->namedArgsBegin(), provider_->namedArgsEnd(), [&recognisedArgNames](const auto& pair) {
        return !recognisedArgNames.contains(pair.first.value()) && !pair.second->hasDefaultValue();
    }))
        return false;

    if (std::any_of(provider_->unnamedArgsBegin() + unnamedArgI, provider_->unnamedArgsEnd(), [](auto arg) {
        return !arg->hasDefaultValue();
    }))
        return false;

    return true;
}

Command::Command(Ref<std::list<Ref<ReturningAction>>> actions, Ref<CommandArgsProvider> provider,
                 Ref<CommandStructure> structure, Ref<std::string> name)
                     : actions_(actions), provider_(provider), structure_(structure), name_(name)
{
    recognise_ = MakeRef<Recognise>([this](Ref<std::string> line) {
        return defaultRecognise(line);
    });
}

Command::Command(Ref<std::list<Ref<ReturningAction>>> actions, Ref<CommandArgsProvider> provider,
                 Ref<CommandStructure> structure, Ref<std::string> name, Recognise recognise)
                     : Command(actions, provider, structure, name)
{
    recognise_ = recognise;
}

bool Command::recognise(Ref<std::string> line)
{
    auto res = recognise_(line);
    provider_->reset();
    return res;
}

bool Command::capture(Ref<std::string> line)
{
    if (!recognise_(line)) {
        provider_->reset();
        return false;
    }

    auto res = prepare(line);
    if (!res)
        provider_->reset();

    return res;
}

void Command::reset()
{
    provider_->reset();
}

bool Command::execute() const
{
    if (!isReady())
        return false;

    auto results = MakeRef<ActionResults>();
    for (const auto& action : actions_)
        action(provider_, results);

    return true;
}

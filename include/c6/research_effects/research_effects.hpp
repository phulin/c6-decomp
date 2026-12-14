#pragma once

#include "c6/civics/civics.hpp"
#include "c6/modifiers/modifiers.hpp"

namespace c6::great_people { class GreatPeoplePoints; }

namespace c6::research_effects {

using modifiers::Id;
using modifiers::Object;

struct Player {
    const research::GameTechs& technologies;
    const civics::GameCulture& civics;
    research::PlayerTechs& techs;
    civics::PlayerCulture& culture;
    const research::ResearchEffects& effects;
    Random& gameplay;
    Id era = -1;
    civics::CultureTurn turn{};
};

// The player interface is queried again on each call. Null denotes a missing player.
using Resolve = std::function<Player*(const Object&)>;

// The caller supplies argument processor outputs, including resolved definition indexes.
struct Arguments {
    Id amount_q8 = 0;
    Id tech_type = research::no_tech;
    Id start_era_type = -1, end_era_type = -1;
    bool grant_tech_if_boosted = false;
    bool apply_immediately = false;
};

struct GrantBoostWithGreatPerson {
    Id person_class = -1;
    bool tech_boost = true, other_players = true;
    bool Initialize(Id type = -1, bool technology = true, bool others = true);
    bool Apply(great_people::GreatPeoplePoints&) const;
    bool Remove(great_people::GreatPeoplePoints&) const;

};

struct AdjustCivicBoost {
    Object owner{};
    Id amount = 0;
    bool Initialize(const Object&, const Arguments&);
    void AttachModifier(Id) const;
    void DetachModifier(Id) const;
    void BeforeUpdate(Id) const;
    void AfterUpdate(Id) const;
    bool Apply(const Resolve&) const;
    bool Remove(const Resolve&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustTechnologyBoost {
    Object owner{};
    Id amount = 0;
    bool Initialize(const Object&, const Arguments&);
    void AttachModifier(Id) const;
    void DetachModifier(Id) const;
    void BeforeUpdate(Id) const;
    void AfterUpdate(Id) const;
    bool Apply(const Resolve&) const;
    bool Remove(const Resolve&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustFreeCivicBoostWonderEra {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustFreeTechBoostWonderEra {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantPlayerRandomCivic {
    Id count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player*) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantPlayerRandomTechnology {
    Id count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player*) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantPlayerSpecificTechBoostGreatPerson {
    Object owner{};
    Id tech = research::no_tech;
    bool grant_tech_if_boosted = false;
    bool Initialize(const Object&, const Arguments&);
    void AttachModifier(Id) const;
    void DetachModifier(Id) const;
    void BeforeUpdate(Id) const;
    void AfterUpdate(Id) const;
    bool Apply(const Resolve&) const;
    bool Remove(const Resolve&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantPlayerSpecificTechnology {
    Id tech = research::no_tech;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantAllTechnologyBoostByEra {
    Id first = -1, last = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantRandomCivicBoostByEra {
    Id first = -1, last = -1, count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantRandomTechnologyBoostByEra {
    Id first = -1, last = -1, count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantRandomCivicBoostsOnNewEra {
    Id count = 0;
    bool immediate = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

};

struct GrantRandomTechnologyBoostsOnNewEra {
    Id count = 0;
    bool immediate = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

};

// Local adapters for DynamicModifier. Only the owner effects retain the original context.
template<class T>
modifiers::Effect BindOwner(T effect, Resolve resolve) {
    auto instance = std::make_shared<T>(std::move(effect));
    return {
        [instance](Id id) { instance->AttachModifier(id); },
        [instance](Id id) { instance->DetachModifier(id); },
        [instance](Id id) { instance->BeforeUpdate(id); },
        [instance](Id id) { instance->AfterUpdate(id); },
        [instance, resolve](const Object&, Id) { return instance->Apply(resolve); },
        [instance, resolve](const Object&, Id) { return instance->Remove(resolve); }
    };
}

template<class T>
modifiers::Effect BindSubject(T effect, Resolve resolve) {
    modifiers::Effect result;
    result.apply = [effect, resolve](const Object& subject, Id) {
        auto* player = resolve(subject);
        if constexpr (requires { effect.Apply(player); }) return effect.Apply(player);
        else return player && effect.Apply(*player);
    };
    result.remove = [effect, resolve](const Object& subject, Id) {
        if constexpr (requires(Player& player) { effect.Remove(player); }) {
            auto* player = resolve(subject);
            return player && effect.Remove(*player);
        }
        return false;
    };
    return result;
}

} // namespace c6::research_effects

#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <string>

namespace GameCore::Player { class GreatPeoplePoints; }

namespace Simulation::ResearchEffects {

using Modifiers::Id;
using Modifiers::Object;

struct Player {
    const GameCore::Game::Techs& technologies;
    const GameCore::Game::Culture& civics;
    GameCore::Player::Techs& techs;
    GameCore::Player::Culture& culture;
    const Research::ResearchEffects& effects;
    GameCore::Random& gameplay;
    Id era = -1;
    Simulation::Civics::CultureTurn turn{};
};

// The player interface is queried again on each call. Null denotes a missing player.
using Resolve = std::function<Player*(const Object&)>;

// The caller supplies argument processor outputs, including resolved definition indexes.
struct Arguments {
    Id amount_q8 = 0;
    Id tech_type = Research::no_tech;
    Id start_era_type = -1, end_era_type = -1;
    bool grant_tech_if_boosted = false;
    bool apply_immediately = false;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436d10
struct GrantBoostWithGreatPerson {
    Simulation::ResearchEffects::Id person_class = -1;
    bool tech_boost = true, other_players = true;
    bool Initialize(Simulation::ResearchEffects::Id type = -1, bool technology = true, bool others = true);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a09b0
    static void Construct();
};

// Linux XP2 RVA 0x2431790 0x24317b0
struct AdjustCivicBoost {
    Simulation::ResearchEffects::Object owner{};
    Simulation::ResearchEffects::Id amount = 0;
    bool Initialize(const Simulation::ResearchEffects::Object&, const Simulation::ResearchEffects::Arguments&);
    void AttachModifier(Simulation::ResearchEffects::Id) const;
    void DetachModifier(Simulation::ResearchEffects::Id) const;
    void BeforeUpdate(Simulation::ResearchEffects::Id) const;
    void AfterUpdate(Simulation::ResearchEffects::Id) const;
    bool Apply(const Simulation::ResearchEffects::Resolve&) const;
    bool Remove(const Simulation::ResearchEffects::Resolve&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349b80
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x247f840
    static void Construct();
};

// Linux XP2 RVA 0x2432a30 0x2432a50
struct AdjustTechnologyBoost {
    Simulation::ResearchEffects::Object owner{};
    Simulation::ResearchEffects::Id amount = 0;
    bool Initialize(const Simulation::ResearchEffects::Object&, const Simulation::ResearchEffects::Arguments&);
    void AttachModifier(Simulation::ResearchEffects::Id) const;
    void DetachModifier(Simulation::ResearchEffects::Id) const;
    void BeforeUpdate(Simulation::ResearchEffects::Id) const;
    void AfterUpdate(Simulation::ResearchEffects::Id) const;
    bool Apply(const Simulation::ResearchEffects::Resolve&) const;
    bool Remove(const Simulation::ResearchEffects::Resolve&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23547a0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x24acf60
    static void Construct();
};

// Linux XP2 RVA 0x2431ce0
struct AdjustFreeCivicBoostWonderEra {
    Simulation::ResearchEffects::Id amount = 0;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player&) const;
    bool Remove(Simulation::ResearchEffects::Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248b520
    static void Construct();
};

// Linux XP2 RVA 0x2431d20
struct AdjustFreeTechBoostWonderEra {
    Simulation::ResearchEffects::Id amount = 0;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player&) const;
    bool Remove(Simulation::ResearchEffects::Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248bfe0
    static void Construct();
};

// Linux XP2 RVA 0x24346b0
struct GrantPlayerRandomCivic {
    Simulation::ResearchEffects::Id count = 0;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player*) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ea1d0
    static void Construct();
};

// Linux XP2 RVA 0x24346d0
struct GrantPlayerRandomTechnology {
    Simulation::ResearchEffects::Id count = 0;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player*) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ea730
    static void Construct();
};

// Linux XP2 RVA 0x24eb240
struct GrantPlayerSpecificTechBoostGreatPerson {
    Simulation::ResearchEffects::Object owner{};
    Simulation::ResearchEffects::Id tech = Simulation::Research::no_tech;
    bool grant_tech_if_boosted = false;
    bool Initialize(const Simulation::ResearchEffects::Object&, const Simulation::ResearchEffects::Arguments&);
    void AttachModifier(Simulation::ResearchEffects::Id) const;
    void DetachModifier(Simulation::ResearchEffects::Id) const;
    void BeforeUpdate(Simulation::ResearchEffects::Id) const;
    void AfterUpdate(Simulation::ResearchEffects::Id) const;
    bool Apply(const Simulation::ResearchEffects::Resolve&) const;
    bool Remove(const Simulation::ResearchEffects::Resolve&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c1c0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x24eb1f0
    static void Construct();
};

// Linux XP2 RVA 0x2434710
struct GrantPlayerSpecificTechnology {
    Simulation::ResearchEffects::Id tech = Simulation::Research::no_tech;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player&) const;
    bool Remove(Simulation::ResearchEffects::Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24eb770
    static void Construct();
};

// Linux XP2 RVA 0x2434370
struct GrantAllTechnologyBoostByEra {
    Simulation::ResearchEffects::Id first = -1, last = -1;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player&) const;
    bool Remove(Simulation::ResearchEffects::Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e2460
    static void Construct();
};

// Linux XP2 RVA 0x24347e0
struct GrantRandomCivicBoostByEra {
    Simulation::ResearchEffects::Id first = -1, last = -1, count = 0;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player&) const;
    bool Remove(Simulation::ResearchEffects::Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ed460
    static void Construct();
};

// Linux XP2 RVA 0x2434820
struct GrantRandomTechnologyBoostByEra {
    Simulation::ResearchEffects::Id first = -1, last = -1, count = 0;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player&) const;
    bool Remove(Simulation::ResearchEffects::Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24edf20
    static void Construct();
};

// Linux XP2 RVA 0x2434800
struct GrantRandomCivicBoostsOnNewEra {
    Simulation::ResearchEffects::Id count = 0;
    bool immediate = false;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player&) const;
    bool Remove(Simulation::ResearchEffects::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ed9c0
    static void Construct();
};

// Linux XP2 RVA 0x2434840
struct GrantRandomTechnologyBoostsOnNewEra {
    Simulation::ResearchEffects::Id count = 0;
    bool immediate = false;
    bool Initialize(const Simulation::ResearchEffects::Arguments&);
    bool Apply(Simulation::ResearchEffects::Player&) const;
    bool Remove(Simulation::ResearchEffects::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ee480
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::ResearchEffects {

// Local adapters for DynamicModifier. Only the owner effects retain the original context.
template<class T>
Modifiers::Effect BindOwner(T effect, Resolve resolve) {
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
Modifiers::Effect BindSubject(T effect, Resolve resolve) {
    Modifiers::Effect result;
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

} // namespace Simulation::ResearchEffects

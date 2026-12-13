#pragma once

#include "c6/civics.hpp"
#include "c6/modifiers.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantBoostWithGreatPerson
public:
    // XP2 declaration 0x2436d10
    virtual ~GrantBoostWithGreatPerson();  // virtual slot 0
    // XP2 declaration 0x25a09b0
    GrantBoostWithGreatPerson();
    // XP2 declaration 0x23adf90
    static const char * GetTypeName();
    // XP2 declaration 0x23adfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCivicBoost
public:
    // XP2 declaration 0x247f840
    AdjustCivicBoost();
    // No separate body
    AdjustCivicBoost(const GameEffects::Effects::AdjustCivicBoost &);
    // No separate body
    AdjustCivicBoost(GameEffects::Effects::AdjustCivicBoost &&);
    // No separate body
    GameEffects::Effects::AdjustCivicBoost & operator=(const GameEffects::Effects::AdjustCivicBoost &);
    // No separate body
    GameEffects::Effects::AdjustCivicBoost & operator=(GameEffects::Effects::AdjustCivicBoost &&);
    // XP2 declaration 0x2431790
    // XP2 declaration 0x24317b0
    virtual ~AdjustCivicBoost();  // virtual slot 0
    // XP2 declaration 0x23499d0
    static const char * GetTypeName();
    // XP2 declaration 0x23499e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349b80
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
    // XP2 declaration 0x2349b90
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;  // virtual slot 9
    // XP2 declaration 0x2349ba0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;  // virtual slot 10
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTechnologyBoost
public:
    // XP2 declaration 0x24acf60
    AdjustTechnologyBoost();
    // No separate body
    AdjustTechnologyBoost(const GameEffects::Effects::AdjustTechnologyBoost &);
    // No separate body
    AdjustTechnologyBoost(GameEffects::Effects::AdjustTechnologyBoost &&);
    // No separate body
    GameEffects::Effects::AdjustTechnologyBoost & operator=(const GameEffects::Effects::AdjustTechnologyBoost &);
    // No separate body
    GameEffects::Effects::AdjustTechnologyBoost & operator=(GameEffects::Effects::AdjustTechnologyBoost &&);
    // XP2 declaration 0x2432a30
    // XP2 declaration 0x2432a50
    virtual ~AdjustTechnologyBoost();  // virtual slot 0
    // XP2 declaration 0x23545e0
    static const char * GetTypeName();
    // XP2 declaration 0x23545f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23547a0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
    // XP2 declaration 0x23547b0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;  // virtual slot 9
    // XP2 declaration 0x23547c0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;  // virtual slot 10
#endif // XP2 scaffold
};

struct AdjustFreeCivicBoostWonderEra {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeCivicBoostWonderEra
public:
    // XP2 declaration 0x2431ce0
    virtual ~AdjustFreeCivicBoostWonderEra();  // virtual slot 0
    // XP2 declaration 0x248b520
    AdjustFreeCivicBoostWonderEra();
    // XP2 declaration 0x234c6e0
    static const char * GetTypeName();
    // XP2 declaration 0x234c6f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustFreeTechBoostWonderEra {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeTechBoostWonderEra
public:
    // XP2 declaration 0x2431d20
    virtual ~AdjustFreeTechBoostWonderEra();  // virtual slot 0
    // XP2 declaration 0x248bfe0
    AdjustFreeTechBoostWonderEra();
    // XP2 declaration 0x234c8c0
    static const char * GetTypeName();
    // XP2 declaration 0x234c8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantPlayerRandomCivic {
    Id count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player*) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerRandomCivic
public:
    // XP2 declaration 0x24346b0
    virtual ~GrantPlayerRandomCivic();  // virtual slot 0
    // XP2 declaration 0x24ea1d0
    GrantPlayerRandomCivic();
    // XP2 declaration 0x236bcd0
    static const char * GetTypeName();
    // XP2 declaration 0x236bce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantPlayerRandomTechnology {
    Id count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player*) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerRandomTechnology
public:
    // XP2 declaration 0x24346d0
    virtual ~GrantPlayerRandomTechnology();  // virtual slot 0
    // XP2 declaration 0x24ea730
    GrantPlayerRandomTechnology();
    // XP2 declaration 0x236bdc0
    static const char * GetTypeName();
    // XP2 declaration 0x236bdd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson
public:
    // XP2 declaration 0x24eb1f0
    GrantPlayerSpecificTechBoostGreatPerson();
    // XP2 declaration 0x24eb240
    ~GrantPlayerSpecificTechBoostGreatPerson();
    // XP2 declaration 0x236bf90
    static const char * GetTypeName();
    // XP2 declaration 0x236bfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c1c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
    // XP2 declaration 0x236c1d0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;  // virtual slot 9
    // XP2 declaration 0x236c1e0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;  // virtual slot 10
#endif // XP2 scaffold
};

struct GrantPlayerSpecificTechnology {
    Id tech = research::no_tech;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerSpecificTechnology
public:
    // XP2 declaration 0x2434710
    virtual ~GrantPlayerSpecificTechnology();  // virtual slot 0
    // XP2 declaration 0x24eb770
    GrantPlayerSpecificTechnology();
    // XP2 declaration 0x236c1f0
    static const char * GetTypeName();
    // XP2 declaration 0x236c200
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantAllTechnologyBoostByEra {
    Id first = -1, last = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAllTechnologyBoostByEra
public:
    // XP2 declaration 0x2434370
    virtual ~GrantAllTechnologyBoostByEra();  // virtual slot 0
    // XP2 declaration 0x24e2460
    GrantAllTechnologyBoostByEra();
    // XP2 declaration 0x2369ac0
    static const char * GetTypeName();
    // XP2 declaration 0x2369ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantRandomCivicBoostByEra {
    Id first = -1, last = -1, count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomCivicBoostByEra
public:
    // XP2 declaration 0x24347e0
    virtual ~GrantRandomCivicBoostByEra();  // virtual slot 0
    // XP2 declaration 0x24ed460
    GrantRandomCivicBoostByEra();
    // XP2 declaration 0x236c920
    static const char * GetTypeName();
    // XP2 declaration 0x236c930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantRandomTechnologyBoostByEra {
    Id first = -1, last = -1, count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomTechnologyBoostByEra
public:
    // XP2 declaration 0x2434820
    virtual ~GrantRandomTechnologyBoostByEra();  // virtual slot 0
    // XP2 declaration 0x24edf20
    GrantRandomTechnologyBoostByEra();
    // XP2 declaration 0x236cc20
    static const char * GetTypeName();
    // XP2 declaration 0x236cc30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantRandomCivicBoostsOnNewEra {
    Id count = 0;
    bool immediate = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomCivicBoostsOnNewEra
public:
    // XP2 declaration 0x2434800
    virtual ~GrantRandomCivicBoostsOnNewEra();  // virtual slot 0
    // XP2 declaration 0x24ed9c0
    GrantRandomCivicBoostsOnNewEra();
    // XP2 declaration 0x236cb10
    static const char * GetTypeName();
    // XP2 declaration 0x236cb20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantRandomTechnologyBoostsOnNewEra {
    Id count = 0;
    bool immediate = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra
public:
    // XP2 declaration 0x2434840
    virtual ~GrantRandomTechnologyBoostsOnNewEra();  // virtual slot 0
    // XP2 declaration 0x24ee480
    GrantRandomTechnologyBoostsOnNewEra();
    // XP2 declaration 0x236ce10
    static const char * GetTypeName();
    // XP2 declaration 0x236ce20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

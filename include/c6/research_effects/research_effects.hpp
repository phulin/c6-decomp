#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x23adf90
    static const char * GetTypeName();
    // XP2 declaration 0x23adfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436d10
    void Destruct();
    // XP2 declaration 0x25a09b0
    static void Construct();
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

public:
    // XP2 declaration 0x23499d0
    static const char * GetTypeName();
    // XP2 declaration 0x23499e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349b80
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2349b90
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2349ba0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2431790
    // XP2 declaration 0x24317b0
    void Destruct();
    // XP2 declaration 0x247f840
    static void Construct();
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

public:
    // XP2 declaration 0x23545e0
    static const char * GetTypeName();
    // XP2 declaration 0x23545f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23547a0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x23547b0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23547c0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2432a30
    // XP2 declaration 0x2432a50
    void Destruct();
    // XP2 declaration 0x24acf60
    static void Construct();
};

struct AdjustFreeCivicBoostWonderEra {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x234c6e0
    static const char * GetTypeName();
    // XP2 declaration 0x234c6f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ce0
    void Destruct();
    // XP2 declaration 0x248b520
    static void Construct();
};

struct AdjustFreeTechBoostWonderEra {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x234c8c0
    static const char * GetTypeName();
    // XP2 declaration 0x234c8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431d20
    void Destruct();
    // XP2 declaration 0x248bfe0
    static void Construct();
};

struct GrantPlayerRandomCivic {
    Id count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player*) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236bcd0
    static const char * GetTypeName();
    // XP2 declaration 0x236bce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24346b0
    void Destruct();
    // XP2 declaration 0x24ea1d0
    static void Construct();
};

struct GrantPlayerRandomTechnology {
    Id count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player*) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236bdc0
    static const char * GetTypeName();
    // XP2 declaration 0x236bdd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24346d0
    void Destruct();
    // XP2 declaration 0x24ea730
    static void Construct();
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

public:
    // XP2 declaration 0x236bf90
    static const char * GetTypeName();
    // XP2 declaration 0x236bfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c1c0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x236c1d0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x236c1e0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x24eb1f0
    static void Construct();
    // XP2 declaration 0x24eb240
    void Destruct();
};

struct GrantPlayerSpecificTechnology {
    Id tech = research::no_tech;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236c1f0
    static const char * GetTypeName();
    // XP2 declaration 0x236c200
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434710
    void Destruct();
    // XP2 declaration 0x24eb770
    static void Construct();
};

struct GrantAllTechnologyBoostByEra {
    Id first = -1, last = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x2369ac0
    static const char * GetTypeName();
    // XP2 declaration 0x2369ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434370
    void Destruct();
    // XP2 declaration 0x24e2460
    static void Construct();
};

struct GrantRandomCivicBoostByEra {
    Id first = -1, last = -1, count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236c920
    static const char * GetTypeName();
    // XP2 declaration 0x236c930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24347e0
    void Destruct();
    // XP2 declaration 0x24ed460
    static void Construct();
};

struct GrantRandomTechnologyBoostByEra {
    Id first = -1, last = -1, count = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236cc20
    static const char * GetTypeName();
    // XP2 declaration 0x236cc30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434820
    void Destruct();
    // XP2 declaration 0x24edf20
    static void Construct();
};

struct GrantRandomCivicBoostsOnNewEra {
    Id count = 0;
    bool immediate = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    // XP2 declaration 0x236cb10
    static const char * GetTypeName();
    // XP2 declaration 0x236cb20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434800
    void Destruct();
    // XP2 declaration 0x24ed9c0
    static void Construct();
};

struct GrantRandomTechnologyBoostsOnNewEra {
    Id count = 0;
    bool immediate = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    // XP2 declaration 0x236ce10
    static const char * GetTypeName();
    // XP2 declaration 0x236ce20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434840
    void Destruct();
    // XP2 declaration 0x24ee480
    static void Construct();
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

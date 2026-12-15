#pragma once
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <string>

namespace Simulation::ResearchEffects {

using Modifiers::Id;
using Modifiers::Object;

struct Player {
    const GameCore::Game::Techs& technologies;
    GameCore::Player::Techs& techs;
    GameCore::Player::Culture& culture;
    const Research::ResearchEffects& effects;
};

// The player interface is queried again on each call. Null denotes a missing player.
using Resolve = std::function<Player*(const Object&)>;

// The caller supplies argument processor outputs, including resolved definition indexes.
struct Arguments {
    Id amount_q8 = 0;
    Id tech_type = Research::no_tech;
    bool grant_tech_if_boosted = false;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436d10
struct GrantBoostWithGreatPerson : PlayerEffect {
    GrantBoostWithGreatPerson();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;
    bool m_bTechBoost;
    bool m_bOtherPlayers;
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

// Linux XP2 RVA 0x2431ce0 0x248b520
struct AdjustFreeCivicBoostWonderEra : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2431d20 0x248bfe0
struct AdjustFreeTechBoostWonderEra : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24346b0
struct GrantPlayerRandomCivic : BaseEffect {
    GrantPlayerRandomCivic();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24346d0
struct GrantPlayerRandomTechnology : BaseEffect {
    GrantPlayerRandomTechnology();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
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
struct GrantPlayerSpecificTechnology : PlayerEffect {
    GrantPlayerSpecificTechnology();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::TechTypes m_TechType;
};

// Linux XP2 RVA 0x2434370
struct GrantAllTechnologyBoostByEra : PlayerEffect {
    GrantAllTechnologyBoostByEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::EraTypes m_StartEra;
    GameCore::EraTypes m_EndEra;
};

// Linux XP2 RVA 0x24347e0
struct GrantRandomCivicBoostByEra : PlayerEffect {
    GrantRandomCivicBoostByEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::EraTypes m_StartEra;
    GameCore::EraTypes m_EndEra;
    int m_Amount;
};

// Linux XP2 RVA 0x2434820
struct GrantRandomTechnologyBoostByEra : PlayerEffect {
    GrantRandomTechnologyBoostByEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::EraTypes m_StartEra;
    GameCore::EraTypes m_EndEra;
    int m_Amount;
};

// Linux XP2 RVA 0x2434800
struct GrantRandomCivicBoostsOnNewEra : PlayerEffect {
    GrantRandomCivicBoostsOnNewEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool m_ApplyImmediately;
};

// Linux XP2 RVA 0x2434840
struct GrantRandomTechnologyBoostsOnNewEra : PlayerEffect {
    GrantRandomTechnologyBoostsOnNewEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool m_ApplyImmediately;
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

} // namespace Simulation::ResearchEffects

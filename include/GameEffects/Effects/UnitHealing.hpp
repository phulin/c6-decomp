#pragma once

#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24330e0
struct AdjustUnitHeal {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Simulation::Combat::MeleeUnit&, Simulation::Combat::HealthEffects&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bc2d0
    static void Construct();
};

// Linux XP2 RVA 0x2433100
struct AdjustUnitHealingModifiers {
    std::int32_t amount = 0;
    Simulation::Combat::Territory territory = Simulation::Combat::Territory::none;
    bool Initialize(std::optional<std::int32_t> amount_q8, std::string_view type);
    bool Apply(Simulation::Combat::MeleeUnit*) const;
    bool Remove(Simulation::Combat::MeleeUnit*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bc830
    static void Construct();
};

// Linux XP2 RVA 0x2433120
struct AdjustUnitHealingReligionModifiers {
    std::int32_t amount = 0;
    Simulation::Combat::Territory territory = Simulation::Combat::Territory::none;
    bool Initialize(std::optional<std::int32_t> amount_q8, std::string_view type);
    bool Apply(Simulation::Combat::MeleeUnit*) const;
    bool Remove(Simulation::Combat::MeleeUnit*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bcd90
    static void Construct();
};

// Linux XP2 RVA 0x2435c10 0x257d850
struct AdjustCityReligiousHeal : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2435d60
struct AdjustDisableHealing {
    bool disable = false, foreign = false;
    bool Initialize(std::optional<bool> disable, std::optional<bool> foreign);
    bool Apply(Simulation::Combat::PlayerHealing&) const;
    bool Remove(Simulation::Combat::PlayerHealing&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2580910
    static void Construct();
};

// Linux XP2 RVA 0x2434630
struct GrantHealAfterAction {
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e8c50
    static void Construct();
};

// Linux XP2 RVA 0x24334d0
struct AdjustUnitPostCombatHeal {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c5400
    static void Construct();
};

} // namespace GameEffects::Effects

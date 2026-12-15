#pragma once

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Supply resolved modifier arguments. Numeric arguments use signed Q8.
// Linux XP2 RVA 0x24314a0
struct AdjustCitySpyBonus {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24789f0
    static void Construct();
};

// Linux XP2 RVA 0x24319e0
struct AdjustDistrictWithinOneHexEspionageDefenseBonus {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(Simulation::DistrictWork&) const;
    bool Remove(Simulation::DistrictWork&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2484ed0
    static void Construct();
};

// Linux XP2 RVA 0x2434880
struct GrantSpy {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24eef40
    static void Construct();
};

// Linux XP2 RVA 0x2432350
struct AdjustPlayerSpyBonus {
    Simulation::SpyOperations::Id amount = 0;
    bool offense = true;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0, bool offensive = true);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249c4d0
    static void Construct();
};

// Linux XP2 RVA 0x2432370 0x249ca30
struct AdjustPlayerStealTechBoosts : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2432000
struct AdjustPlayerCounterSpyYieldAwardPerLevel {
    Simulation::SpyOperations::Id yield = -1, amount = 0, per_levels = 0;
    bool Initialize(Simulation::SpyOperations::Id yield_index = -1, Simulation::SpyOperations::Id amount_q8 = 0, Simulation::SpyOperations::Id per_levels_q8 = 0);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2493c20
    static void Construct();
};

// Linux XP2 RVA 0x24323f0
struct AdjustPlayerTargetCitySpyYieldPercent {
    Simulation::SpyOperations::Id yield = -1, percent = 0;
    bool Initialize(Simulation::SpyOperations::Id yield_index = -1, Simulation::SpyOperations::Id percent_q8 = 0);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249d560
    static void Construct();
};

// Linux XP2 RVA 0x24329e0
struct AdjustSpyOperationChance {
    Simulation::SpyOperations::Hash operation = UINT32_MAX;
    bool offensive = true;
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Hash type = UINT32_MAX, Simulation::SpyOperations::Id amount_q8 = 0, bool offense = true);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ac4a0
    static void Construct();
};

// Linux XP2 RVA 0x2432a00
struct AdjustSpyOperationTime {
    Simulation::SpyOperations::Hash operation = UINT32_MAX;
    Simulation::SpyOperations::Id reduction = 0;
    bool Initialize(Simulation::SpyOperations::Hash type = UINT32_MAX, Simulation::SpyOperations::Id reduction_percent_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24aca00
    static void Construct();
};

// Linux XP2 RVA 0x2436410
struct AdjustSpyOffensiveOperationTime {
    Simulation::SpyOperations::Id reduction = 0;
    bool Initialize(Simulation::SpyOperations::Id reduction_percent_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2592210
    static void Construct();
};

// Linux XP2 RVA 0x2431ae0
struct AdjustEscapeBoost {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24879d0
    static void Construct();
};

// Linux XP2 RVA 0x2437510
struct AdjustBoostAllSpies {
    Simulation::SpyOperations::Id amount = 0;
    bool defense = false;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0, bool defensive = false);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e79e0
    static void Construct();
};

// Linux XP2 RVA 0x24329c0
struct AdjustSpyEstablishTime {
    Simulation::SpyOperations::Id reduction = 0;
    bool Initialize(Simulation::SpyOperations::Id reduction_percent_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24abf40
    static void Construct();
};

// Linux XP2 RVA 0x2438320
struct AdjustSpyCounterspyAdjacentLevelBoost {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260cd20
    static void Construct();
};

// Linux XP2 RVA 0x2438340
struct AdjustSpyCounterspyEntireCity {
    bool enabled = true;
    bool Initialize(bool entire_city = true);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260d280
    static void Construct();
};

// Linux XP2 RVA 0x2436dc0 0x2436df0
struct KillEmergencyTargetSpyInCity {
    Simulation::Modifiers::Object owner{};
    bool Initialize(Simulation::Modifiers::Object);
    bool Apply(GameCore::Rules::Espionage::Shared::Instance&, Simulation::Modifiers::Collections::DiplomaticRoster&, const GameCore::City::Instance&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a1f70
    static void Construct();
};

// The argument processor supplies the resolved UnitType index.
// Linux XP2 RVA 0x24349f0
struct GrantUnitTypeUnlimitedPromotionChoices {
    std::int32_t type = -1;
    bool Initialize(std::optional<std::int32_t> unit_type);
    bool Apply(Simulation::PlayerPromotions&) const;
    bool Remove(Simulation::PlayerPromotions&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f1a90
    static void Construct();
};

// Linux XP2 RVA 0x2434d10
struct PlayerUnitsGrantRandomBasePromotion {
    std::int32_t type = -1;
    bool Initialize(std::optional<std::int32_t> unit_type);
    bool Apply(Simulation::PlayerPromotions&, Simulation::Initialization::StartingGrants&, std::int32_t owner) const;
    bool Remove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f96c0
    static void Construct();
};

} // namespace GameEffects::Effects

#pragma once

#include "GameCore/Unit/Operations/Apostle.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437430
struct AdjustAnyoneCondemnsFavor {
    Simulation::ReligiousActions::Id amount = 1, type = -1;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8 = {}, Simulation::ReligiousActions::Id religion = -1);
    bool Apply(GameCore::Game::Religion&) const;
    bool Remove(GameCore::Game::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e5430
    static void Construct();
};

// Linux XP2 RVA 0x2437810
struct AdjustCondemnProhibited {
    bool prohibited = true;
    Simulation::ReligiousActions::Id type = -1;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> prohibited_q8 = {}, Simulation::ReligiousActions::Id religion = -1);
    bool Apply(GameCore::Game::Religion&) const;
    bool Remove(GameCore::Game::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25efaa0
    static void Construct();
};

// Linux XP2 RVA 0x24328e0
struct AdjustReligiousCombatLoss {
    Simulation::ReligiousActions::Id reduction = 0;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> reduction_q8 = {});
    bool Apply(GameCore::Player::Religion&) const;
    bool Remove(GameCore::Player::Religion&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a99a0
    static void Construct();
};

// Linux XP2 RVA 0x2435bf0 0x257d2f0
struct AdjustCityReligiousCombatBonus : CityEffect {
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

// Linux XP2 RVA 0x24386c0
struct AdjustUnitsReligiousStrengthByRelionType {
    Simulation::ReligiousActions::Id index = -1, amount = 0;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8 = {}, Simulation::ReligiousActions::Id religion_index = -1);
    bool Apply(GameCore::Player::Religion&) const;
    bool Remove(GameCore::Player::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2615900
    static void Construct();
};

// Linux XP2 RVA 0x2435b90
struct AdjustCityReligionIgnoreCombat {
    bool enable = false;
    bool Initialize(std::optional<bool> enabled = {});
    bool Apply(GameCore::City::Religion&) const;
    bool Remove(GameCore::City::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257c2d0
    static void Construct();
};

// Linux XP2 RVA 0x2436520
struct AdjustUnitDirectLoyaltyDamage {
    Simulation::ReligiousActions::Id amount = 0;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8 = {});
    bool Apply(Simulation::Movement::Unit&, Simulation::ReligiousActions::Id maximum = 30) const;
    bool Remove(Simulation::Movement::Unit&, Simulation::ReligiousActions::Id maximum = 30) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2594880
    static void Construct();
};

// Linux XP2 RVA 0x2435ed0
struct AdjustInquisitionStartCharges {
    Simulation::ApostleOperations::Id amount = -1;
    bool Initialize(std::optional<Simulation::Religion::Q8> amount_q8 = {});
    bool Apply(GameCore::Player::Religion&) const;
    bool Remove(GameCore::Player::Religion&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2583fd0
    static void Construct();
};

// Linux XP2 RVA 0x2432d40 0x2432d70
struct AdjustUnitConvertsBarbarians {
    Simulation::ApostleOperations::Id converts = 0;
    const GameEffects::ModifierObjectReference owner{};
    bool Initialize(std::optional<bool> value = {});
    bool Apply(Simulation::ApostleOperations::Unit&) const;
    bool Remove(Simulation::ApostleOperations::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b4710
    static void Construct();
};

} // namespace GameEffects::Effects

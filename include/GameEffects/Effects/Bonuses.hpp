#pragma once

#include "GameCore/Player/Bonuses.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431c50
struct AdjustFlatBonus {
    Simulation::PlayerEffects::Id amount = 0;
    Simulation::PlayerEffects::Hash bonus = 0;
    bool Initialize(Simulation::PlayerEffects::Id amount_q8 = 0, const std::string& bonus_type = {});
    bool Apply(Simulation::PlayerEffects::Bonuses&) const;
    bool Remove(Simulation::PlayerEffects::Bonuses&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2489fa0
    static void Construct();
};

// Linux XP2 RVA 0x2431fe0
struct AdjustPlayerCityTiles {
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24936c0
    static void Construct();
};

// Linux XP2 RVA 0x24365a0 0x24365d0
struct AdjustUnitPillageDistrictModifier {
    std::shared_ptr<const void> context{};
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2595e00
    static void Construct();
};

// Linux XP2 RVA 0x24365f0
struct AdjustUnitPillageImprovementModifier {
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2596360
    static void Construct();
};

// Linux XP2 RVA 0x2437e80
struct AdjustPlayerHealingFromDispersal {
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2600590
    static void Construct();
};

// Linux XP2 RVA 0x2438b00
struct FoundForeignContinentCityTradeRouteCapacity {
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261da60
    static void Construct();
};

// Linux XP2 RVA 0x2438b20
struct GoldenAgeTradeRouteCapacity {
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261dfc0
    static void Construct();
};

// Linux XP2 RVA 0x2438b80
struct GrantInfluenceTokenLevyMilitary {
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261efc0
    static void Construct();
};

// Linux XP2 RVA 0x2437e60
struct AdjustPlayerGreatPersonFavorModifier {
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2600030
    static void Construct();
};

// Linux XP2 RVA 0x2434430
struct GrantCombatAdjacency {
    bool enable = false;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e4460
    static void Construct();
};

// Linux XP2 RVA 0x2437830
struct AdjustDistrictAddNavalUnit {
    Simulation::PlayerEffects::Id district = -1;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f0000
    static void Construct();
};

// Linux XP2 RVA 0x2438300
struct AdjustSettledForeignContinentUnitClass {
    Simulation::PlayerEffects::Id promotion = -1;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260c7c0
    static void Construct();
};

// Linux XP2 RVA 0x2437d60
struct AdjustPlayerCapital {
    Simulation::PlayerEffects::Id district = -1, project = -1;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fd9d0
    static void Construct();
};

// Linux XP2 RVA 0x24385d0
struct AdjustUnitIgnoreStrategicResourceLevied {
    bool ignore = false;
    bool Initialize(const Simulation::PlayerEffects::BonusArguments& args);
    bool Apply(Simulation::PlayerEffects::Bonuses& target) const;
    bool Remove(Simulation::PlayerEffects::Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26138a0
    static void Construct();
};

} // namespace GameEffects::Effects

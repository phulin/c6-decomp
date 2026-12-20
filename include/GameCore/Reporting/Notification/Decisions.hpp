#pragma once

#include "Simulation/NotificationFactory.hpp"

#include "GameCore/Reporting/Notification/Instance.hpp"
#include "XP2/Types.hpp"

namespace Simulation { struct PlayerDecisions; }

namespace GameCore::Reporting::Notification {

struct PoolType;

struct CityRangeAttack : Instance {
    CityRangeAttack();
    // Linux XP2 RVA 0x2d2a660
    ~CityRangeAttack() = default;
    static void Initialize(Instance&);
    static bool IsExpired(const Simulation::PlayerDecisions&);
    static bool IsValidForPhase(const Simulation::PlayerDecisions&);

public:
    // XP2 declaration 0x2d2a580
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
    // XP2 declaration 0x2d2a5a0
    static void Register(Manager&);
};

struct ConsiderGovernmentChange : Instance {
    ConsiderGovernmentChange();
    // Linux XP2 RVA 0x2d2b6f0
    ~ConsiderGovernmentChange() = default;
    static void Initialize(Instance&);
    static bool IsExpired(const Simulation::PlayerDecisions&);
    static bool IsValidForPhase(const Simulation::PlayerDecisions&);

public:
    // XP2 declaration 0x2d2b610
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
    // XP2 declaration 0x2d2b630
    static void Register(Manager&);
};

struct FillCivicSlot : Instance {
    FillCivicSlot();
    // Linux XP2 RVA 0x2d2cb00
    ~FillCivicSlot() = default;
    static void Initialize(Instance& record);
    [[nodiscard]] static bool IsExpired(const Simulation::PlayerDecisions& player);
    [[nodiscard]] static bool IsValidForPhase(const Simulation::PlayerDecisions& player);

public:
    // XP2 declaration 0x2d2ca00
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
    // XP2 declaration 0x2d2ca20
    static void Register(Manager&);
};

struct ForeignCityBecameFreeCity : Instance {
    ForeignCityBecameFreeCity();
    // Linux XP2 RVA 0x2d2ccb0
    ~ForeignCityBecameFreeCity() = default;
    static void Unregister(PoolType& pool);

public:
    // XP2 declaration 0x2d2cbd0
    static void Register(Manager&);
    // XP2 declaration 0x2d2cc00
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
};

} // namespace GameCore::Reporting::Notification

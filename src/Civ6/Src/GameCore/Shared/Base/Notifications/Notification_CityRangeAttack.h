#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class CityRangeAttack : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a4b0
    CityRangeAttack();
    // XP2 declaration 0x2d2a500
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d2a540
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2a570
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2a4d0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2a5a0
    static void Register();
    // XP2 declaration 0x2d2a5d0
    static void Unregister();
protected:
    // XP2 declaration 0x2d2a580
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
private:
    GameCore::Player::Processor::UnitCounts GetUnitCounts() const;
};

} // namespace GameCore::Reporting::Notification

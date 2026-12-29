#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class CommandUnits : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a9c0
    CommandUnits();
    // XP2 declaration 0x2d2aa70
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d2aab0
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2aae0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2a9e0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2ab10
    static void Register();
    // XP2 declaration 0x2d2ab40
    static void Unregister();
protected:
    // XP2 declaration 0x2d2aaf0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
private:
    // XP2 declaration 0x2d2aa20
    GameCore::Player::Processor::UnitCounts GetUnitCounts() const;
};

} // namespace GameCore::Reporting::Notification

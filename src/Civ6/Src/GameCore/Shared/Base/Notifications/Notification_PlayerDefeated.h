#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class PlayerDefeated : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d313d0
    PlayerDefeated();
    // XP2 declaration 0x2d31420
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d31430
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d313f0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d314a0
    virtual void Activate(bool bByUser);
    // XP2 declaration 0x2d31440
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d31540
    static void Register();
    // XP2 declaration 0x2d31570
    static void Unregister();
protected:
    // XP2 declaration 0x2d31520
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline PlayerDefeated::PlayerDefeated() : Instance(Notifications::Types::NOTIFICATION_PLAYER_DEFEATED) {}
}

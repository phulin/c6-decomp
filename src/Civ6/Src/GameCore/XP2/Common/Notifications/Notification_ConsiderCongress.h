#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ConsiderCongress : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b0b0
    ConsiderCongress();
    // XP2 declaration 0x2d2b100
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2b1e0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2b0d0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2b210
    static void Register();
    // XP2 declaration 0x2d2b240
    static void Unregister();
protected:
    // XP2 declaration 0x2d2b1f0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ConsiderCongress::ConsiderCongress() : Instance(Notifications::Types::NOTIFICATION_WORLD_CONGRESS_SPECIAL_SESSION_BLOCKING) {}
}

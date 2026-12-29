#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ConsiderRazeCity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b710
    ConsiderRazeCity();
    // XP2 declaration 0x2d2b760
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2b820
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2b730
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2b850
    static void Register();
    // XP2 declaration 0x2d2b880
    static void Unregister();
protected:
    // XP2 declaration 0x2d2b830
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ConsiderRazeCity::ConsiderRazeCity() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_RAZE_CITY) {}
}

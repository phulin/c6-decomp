#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class PrideMomentRecorded : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d31620
    PrideMomentRecorded();
    // XP2 declaration 0x2d31640
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d316b0
    static void Register();
    // XP2 declaration 0x2d31700
    static void Unregister();
protected:
    // XP2 declaration 0x2d316e0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

inline PrideMomentRecorded::PrideMomentRecorded() : Instance(Notifications::Types::NOTIFICATION_PRIDE_MOMENT_RECORDED) {}
}

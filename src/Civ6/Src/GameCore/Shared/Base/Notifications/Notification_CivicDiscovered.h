#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class CivicDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a680
    CivicDiscovered();
    // XP2 declaration 0x2d2a6a0
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d2a730
    static void Register();
    // XP2 declaration 0x2d2a760
    static void Unregister();
protected:
    // XP2 declaration 0x2d2a710
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

inline CivicDiscovered::CivicDiscovered() : Instance(Notifications::Types::NOTIFICATION_CIVIC_DISCOVERED) {}
}

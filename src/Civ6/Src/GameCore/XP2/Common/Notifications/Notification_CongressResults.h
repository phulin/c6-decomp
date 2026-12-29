#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class CongressResults : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2af50
    CongressResults();
    // XP2 declaration 0x2d2aff0
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2b000
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2afd0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2af90
    static void Register();
    // XP2 declaration 0x2d2afc0
    static void Unregister();
protected:
    // XP2 declaration 0x2d2af70
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

inline GameCore::Reporting::Notification::CongressResults::CongressResults() : Instance(GameCore::Notifications::Types::NOTIFICATION_WORLD_CONGRESS_RESULTS) {}

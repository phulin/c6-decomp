#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ClaimGreatPerson : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a810
    ClaimGreatPerson();
    // XP2 declaration 0x2d2a860
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2a8b0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2a830
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2a8e0
    static void Register();
    // XP2 declaration 0x2d2a910
    static void Unregister();
protected:
    // XP2 declaration 0x2d2a8c0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ClaimGreatPerson::ClaimGreatPerson() : Instance(Notifications::Types::NOTIFICATION_CLAIM_GREAT_PERSON) {}
}

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ChooseArtifactPlayer : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d293a0
    ChooseArtifactPlayer();
    // XP2 declaration 0x2d293f0
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d294d0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d293c0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d29500
    static void Register();
    // XP2 declaration 0x2d29530
    static void Unregister();
protected:
    // XP2 declaration 0x2d294e0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseArtifactPlayer::ChooseArtifactPlayer() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_ARTIFACT_PLAYER) {}
}

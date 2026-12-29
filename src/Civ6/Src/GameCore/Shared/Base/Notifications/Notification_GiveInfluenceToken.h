#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class GiveInfluenceToken : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ccd0
    GiveInfluenceToken();
    // XP2 declaration 0x2d2cd20
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2cd80
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2ccf0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2cdb0
    static void Register();
    // XP2 declaration 0x2d2cde0
    static void Unregister();
protected:
    // XP2 declaration 0x2d2cd90
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline GiveInfluenceToken::GiveInfluenceToken() : Instance(Notifications::Types::NOTIFICATION_GIVE_INFLUENCE_TOKEN) {}
}

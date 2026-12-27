#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "GameCore/Notifications/Types.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class BoostCivic : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29070
    BoostCivic();
    // XP2 declaration 0x2d29090
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d29120
    static void Register();
    // XP2 declaration 0x2d29150
    static void Unregister();
protected:
    // XP2 declaration 0x2d29100
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

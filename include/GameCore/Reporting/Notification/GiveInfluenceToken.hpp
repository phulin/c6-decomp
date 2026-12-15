#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class GiveInfluenceToken : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ccd0
    GiveInfluenceToken();
protected:
    // XP2 declaration 0x2d2cd90
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d2cdb0
    static void Register();
    // XP2 declaration 0x2d2ce70
    virtual ~GiveInfluenceToken();
};

} // namespace GameCore::Reporting::Notification

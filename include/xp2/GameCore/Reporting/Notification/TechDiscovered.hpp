#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class TechDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d32070
    TechDiscovered();
protected:
    // XP2 declaration 0x2d32100
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d32120
    static void Register();
    // XP2 declaration 0x2d321e0
    virtual ~TechDiscovered();
};

} // namespace xp2::GameCore::Reporting::Notification

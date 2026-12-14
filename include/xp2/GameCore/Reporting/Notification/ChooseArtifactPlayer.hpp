#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class ChooseArtifactPlayer : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d293a0
    ChooseArtifactPlayer();
protected:
    // XP2 declaration 0x2d294e0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d29500
    static void Register();
    // XP2 declaration 0x2d295c0
    virtual ~ChooseArtifactPlayer();
};

} // namespace xp2::GameCore::Reporting::Notification

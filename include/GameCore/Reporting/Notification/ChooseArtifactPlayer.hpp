#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class ChooseArtifactPlayer : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d293a0
    ChooseArtifactPlayer();
protected:
    // XP2 declaration 0x2d294e0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d29500
    static void Register();
    // XP2 declaration 0x2d295c0
    virtual ~ChooseArtifactPlayer();
};

} // namespace GameCore::Reporting::Notification

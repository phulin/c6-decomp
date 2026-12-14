#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2d2ed70
    Manager();
    // XP2 declaration 0x2d2edb0
    // XP2 declaration 0x2d2ede0
    virtual ~Manager();
    // XP2 declaration 0x2d2ef30
    virtual void Reset();
    // XP2 declaration 0x2d2ef60
    virtual void RegisterNotifications();
    // XP2 declaration 0x2d2f650
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2d2f690
    virtual void RestoreVisualState(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f820
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d2f890
    virtual bool Write(Serialization::OStream & writeTo);
protected:
    // XP2 declaration 0x2d2f900
    virtual void RegisterParameters();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"GameCore::Reporting::Notification::Manager::PlayerNotificationsArray"> m_apPlayerNotifications;  // 0x18
};

} // namespace xp2::GameCore::Reporting::Notification

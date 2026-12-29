#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Reporting::Notification { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Reporting::Notification {

using NotificationCreatorFunc = GameCore::Reporting::Notification::Instance *(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, const ::Data::TypedVariantKeyedContainer *);

} // namespace GameCore::Reporting::Notification

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Reporting::Notification { class Instance; }
namespace GameCore::Reporting::Notification { class PlayerNotifications; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Reporting::Notification {

class Manager : public GameCore::Game::Component::IInstance {
    using PlayerNotificationsPtr = std::unique_ptr<GameCore::Reporting::Notification::PlayerNotifications, std::default_delete<GameCore::Reporting::Notification::PlayerNotifications> >;
    using PlayerNotificationsArray = eastl::fixed_vector<std::unique_ptr<GameCore::Reporting::Notification::PlayerNotifications, std::default_delete<GameCore::Reporting::Notification::PlayerNotifications> >, 64, true, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
    GameCore::Reporting::Notification::Manager::PlayerNotificationsArray m_apPlayerNotifications;
public:
    // XP2 declaration 0x2d2ec40
    static const GameCore::Reporting::Notification::Manager & Get();
    // XP2 declaration 0x2d2ec60
    static GameCore::Reporting::Notification::Manager & Edit();
    // XP2 declaration 0x2d2ec80
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d2ed00
    static GameCore::Reporting::Notification::Manager * CreateComponent();
    // XP2 declaration 0x2d2ed70
    Manager();
    // XP2 declaration 0x2d2edb0
    // XP2 declaration 0x2d2ede0
    virtual ~Manager();
    // XP2 declaration 0x2d2ee00
    using GameCore::Game::Component::IInstance::Update;
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2d2eef0
    virtual void Uninitialize();
    // XP2 declaration 0x2d2ef30
    virtual void Reset();
    // XP2 declaration 0x2d2f650
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2d2ef40
    virtual bool IsInitialized() const;
    // XP2 declaration 0x2d2ef60
    virtual void RegisterNotifications();
    // XP2 declaration 0x2d2ef70
    virtual void UnregisterNotifications();
    // XP2 declaration 0x2d2f000
    virtual bool AcceptsNotifications(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d2f040
    virtual GameCore::Player::ComponentID Send(GameCore::PlayerTypes ePlayer, const GameCore::Reporting::Notification::Instance & kEntry);
    // XP2 declaration 0x2d2f120
    virtual GameCore::Player::ComponentID Send(GameCore::PlayerTypes ePlayer, GameCore::Reporting::Notification::Instance * pkEntry);
    // XP2 declaration 0x2d2f1f0
    virtual GameCore::Player::ComponentID Send(GameCore::PlayerTypes ePlayer, GameCore::Notifications::Types eType, uint uiSubType);
    // XP2 declaration 0x2d2f270
    virtual bool Activate(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2d2f2d0
    virtual bool Dismiss(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2d2f360
    virtual void Update(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f330
    virtual GameCore::EndTurnBlockingTypes GetEndTurnBlocking(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d2f350
    virtual const GameCore::Reporting::Notification::PlayerNotifications & GetPlayerNotifications(const GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d2f3d0
    virtual GameCore::Reporting::Notification::Instance * Find(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2d2f430
    virtual GameCore::Reporting::Notification::Instance * FindEndTurnBlocking(GameCore::EndTurnBlockingTypes eBlockingType, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f450
    virtual bool HasEndTurnBlocking(GameCore::EndTurnBlockingTypes eBlockingType, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d2f480
    virtual GameCore::Reporting::Notification::Instance * FindType(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f700
    virtual GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2f7d0
    virtual bool Register(GameCore::Notifications::Types eType, GameCore::Reporting::Notification::NotificationCreatorFunc * pFunc);
    // XP2 declaration 0x2d2f690
    virtual void RestoreVisualState(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f820
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d2f890
    virtual bool Write(::Serialization::OStream & writeTo);
protected:
    // XP2 declaration 0x2d2f900
    virtual void RegisterParameters();
    // XP2 declaration 0x2d2fa90
    GameCore::Reporting::Notification::PlayerNotifications & EditPlayerNotifications(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2ef80
    virtual GameCore::Reporting::Notification::PlayerNotifications * CreatePlayerNotification();
    // XP2 declaration 0x2d2f4a0
    virtual void DismissExpired(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f4b0
    virtual void SendAutoNotify(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f5a0
    virtual void ProcessAutoActivate(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f640
    virtual void Cleanup(GameCore::PlayerTypes ePlayer);
};

inline PlayerNotifications& Manager::EditPlayerNotifications(PlayerTypes ePlayer) {
    return *m_apPlayerNotifications[uint(ePlayer)];
}
}

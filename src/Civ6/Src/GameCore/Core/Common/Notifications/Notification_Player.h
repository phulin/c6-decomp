#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::Reporting::Notification { class Instance; }
namespace GameCore::Reporting::Notification { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Reporting::Notification { class PlayerNotifications; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Reporting::Notification::PlayerNotifications &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Reporting::Notification::PlayerNotifications &);
}

namespace GameCore::Reporting::Notification {

class PlayerNotifications {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Reporting::Notification::PlayerNotifications &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Reporting::Notification::PlayerNotifications &);
    friend class Manager;
    using ListType = eastl::fixed_list<GameCore::Reporting::Notification::Instance *, 32, true, eastl::allocator>;
    GameCore::PlayerTypes m_ePlayer;
    uint m_uiNextID;
    GameCore::Reporting::Notification::PlayerNotifications::ListType m_lstNotifications;
public:
    // XP2 declaration 0x2722d50
    const GameCore::Reporting::Notification::PlayerNotifications::ListType & GetList() const;
    // XP2 declaration 0x2d30cd0
    const GameCore::Reporting::Notification::Instance * Find(uint uiID) const;
    // XP2 declaration 0x2d30940
    GameCore::Reporting::Notification::Instance * Find(uint uiID);
    // XP2 declaration 0x2d30d80
    GameCore::Reporting::Notification::Instance * FindEndTurnBlocking(GameCore::EndTurnBlockingTypes eBlockingType);
    // XP2 declaration 0x2d30e20
    bool HasEndTurnBlocking(GameCore::EndTurnBlockingTypes eBlockingType) const;
    // XP2 declaration 0x2d30ec0
    GameCore::Reporting::Notification::Instance * FindAutoActivate(GameCore::Notifications::Severity::Types eAtOrAbove);
    // XP2 declaration 0x2d30fd0
    GameCore::Reporting::Notification::Instance * FindType(GameCore::Notifications::Types eType);
    // XP2 declaration 0x2d31060
    GameCore::EndTurnBlockingTypes GetEndTurnBlocking() const;
private:
    // XP2 declaration 0x2d30840
    void Initialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d307a0
    void Uninitialize();
    // XP2 declaration 0x2d30850
    bool Dismiss(uint uiID);
    // XP2 declaration 0x2d30920
    bool CanUserDismiss(uint uiID);
    // XP2 declaration 0x2d309f0
    bool Activate(uint uiID, bool bByUser);
    // XP2 declaration 0x2d30ad0
    bool IsRedundant(const GameCore::Reporting::Notification::Instance & kEntry) const;
    // XP2 declaration 0x2d30b90
    GameCore::Player::ComponentID Add(GameCore::Reporting::Notification::Instance * pkEntry);
    // XP2 declaration 0x2d31130
    void DismissExpired();
    // XP2 declaration 0x2d30c40
    void ExpireAllSupersededBy(const GameCore::Reporting::Notification::Instance & kAddedEntry);
    // XP2 declaration 0x2d311e0
    void Cleanup();
    // XP2 declaration 0x2d312b0
    void RestoreVisualState();
};

// Linux XP2 RVA 0x2722d50
inline const PlayerNotifications::ListType & PlayerNotifications::GetList() const { return m_lstNotifications; }

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
namespace GameCore::Reporting::Notification {
inline const Instance* PlayerNotifications::Find(uint uiID) const {
    for (auto* entry : m_lstNotifications)
        if (entry->GetID().GetID() == uiID) return entry;
    return nullptr;
}
}

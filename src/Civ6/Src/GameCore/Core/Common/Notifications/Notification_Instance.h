#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Reporting::Notification { class Instance; }

namespace GameCore::Reporting::Notification {

class PoolType : public eastl::vector<GameCore::Reporting::Notification::Instance *, eastl::allocator> {
public:
    // XP2 declaration 0x2d2e670
    void Clear();
};

} // namespace GameCore::Reporting::Notification

namespace Data { class TypedVariantVectorMap; }

namespace GameCore::Reporting::Notification {

using ParameterMap = ::Data::TypedVariantVectorMap;

} // namespace GameCore::Reporting::Notification

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Reporting::Notification { class Manager; }
namespace GameCore::Reporting::Notification { class PlayerNotifications; }
namespace GameCore::Reporting::Notification { class PoolType; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Reporting::Notification {

class Instance {
    friend class PlayerNotifications;
    friend class Manager;
protected:
    GameCore::Player::NotificationID m_ID;
    GameCore::Notifications::Types m_eType;
    GameCore::Notifications::Severity::Types m_eSeverity;
    GameCore::Notifications::Group::Types m_eGroup;
    Localization::String m_szMessage;
    Localization::String m_szSummary;
    GameCore::PlotCoord m_kLocation;
    GameCore::Player::ComponentID m_kTarget;
    GameCore::EndTurnBlockingTypes m_eDefaultEndTurnBlockingType;
    GameCore::Reporting::Notification::PoolType * m_pkParent;
    GameCore::Reporting::Notification::ParameterMap m_kParameters;
    int m_iAddedOnTurn;
    int m_iExpireOnTurnDelta;
    int m_iCount;
    int m_iLockCount;
    bool m_bDismissed;
    bool m_bCanUserDismiss;
    bool m_bBlocksTurnAdvancement;
    bool m_bIsAutoNotify;
    bool m_bIsExpired;
    bool m_bIsAutoActivate;
    bool m_bHasBeenActivated;
public:
    // XP2 declaration 0x2d2d6a0
    Instance(GameCore::Notifications::Types eType);
    // XP2 declaration 0x2d2d780
    // XP2 declaration 0x2d2d7c0
    virtual ~Instance();
    // XP2 declaration 0x2d2e1e0
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2cd0560
    GameCore::PlayerTypes GetPlayerID() const;
    // XP2 declaration 0x2722e10
    GameCore::Player::NotificationID GetID() const;
    // XP2 declaration 0x2722dc0
    GameCore::Notifications::Types GetType() const;
    // XP2 declaration 0x2cd05c0
    GameCore::Notifications::Severity::Types GetSeverity() const;
    // XP2 declaration 0x2cd04f0
    GameCore::Notifications::Group::Types GetGroup() const;
    // XP2 declaration 0x2cd0420
    int GetCount() const;
    // XP2 declaration 0x2cd0640
    bool IsAutoNotify() const;
    // XP2 declaration 0x2d2e1f0
    bool IsAutoActivate() const;
    // XP2 declaration 0x2d313c0
    bool HasBeenActivated() const;
    // XP2 declaration 0x2d2e500
    bool IsVisibleInUI() const;
    // XP2 declaration 0x2d2e550
    bool IsIconDisplayable() const;
    // XP2 declaration 0x2cd0330
    const GameCore::Reporting::Notification::ParameterMap & GetParameters() const;
    // XP2 declaration 0x2cd0310
    Localization::String & GetMessageA() const;
    // XP2 declaration 0x2cd1450
    void SetMessage(const Localization::String & szMessage);
    // XP2 declaration 0x2cd0320
    Localization::String & GetSummary() const;
    // XP2 declaration 0x2cd1460
    void SetSummary(const Localization::String & szSummary);
    // XP2 declaration 0x2ab70e0
    bool IsLocked() const;
    int GetLockCount() const;
    // XP2 declaration 0x2d2e4d0
    int GetLock() const;
    // XP2 declaration 0x2d2e4e0
    int ReleaseLock() const;
    // XP2 declaration 0x2cd0650
    bool IsLocationValid() const;
    // XP2 declaration 0x2cd02f0
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2d28fe0
    virtual void SetLocation(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2cd0660
    bool IsTargetValid() const;
    // XP2 declaration 0x2cd0300
    const GameCore::Player::ComponentID & GetTarget() const;
    // XP2 declaration 0x2d28ff0
    virtual void SetTarget(const GameCore::Player::ComponentID & kTarget);
    // XP2 declaration 0x2722dd0
    bool IsDismissed() const;
    // XP2 declaration 0x2cd0410
    int GetAddedTurn() const;
    // XP2 declaration 0x2cd0490
    int GetExpireTurn() const;
    // XP2 declaration 0x2d2de80
    GameCore::Reporting::Notification::Instance & operator=(const GameCore::Reporting::Notification::Instance & rhs);
    // XP2 declaration 0x2d2de30
    virtual void Release();
    // XP2 declaration 0x2d2e250
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d29200
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2e290
    virtual bool IsNeeded() const;
    // XP2 declaration 0x2d2e2b0
    virtual bool AutoExpires() const;
    // XP2 declaration 0x2d2e2c0
    virtual bool CanUserDismiss() const;
    // XP2 declaration 0x2d2e3b0
    virtual GameCore::EndTurnBlockingTypes GetEndTurnBlocking() const;
    // XP2 declaration 0x2d2e2d0
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d2e4c0
    virtual void ExpireIfSupersededBy(const GameCore::Reporting::Notification::Instance & kCompareTo);
    // XP2 declaration 0x2d2df60
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d2e0b0
    virtual bool Write(::Serialization::OStream & writeTo) const;
    // XP2 declaration 0x2d2d7e0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAutoNotify, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2dd10
    virtual void InitializeText();
    // XP2 declaration 0x2d2dd80
    virtual void Activate(bool bByUser);
    // XP2 declaration 0x2d2e4a0
    void SetPool(GameCore::Reporting::Notification::PoolType * pkPool);
    // XP2 declaration 0x2d2e650
    static void RegisterDefault();
    // XP2 declaration 0x2d2e660
    static void UnregisterDefault();
protected:
    // XP2 declaration 0x2d2e4b0
    virtual void OnAdd();
    // XP2 declaration 0x2d2e630
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2e5b0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Reporting::Notification::Instance *(* fnCreator)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType * pkPool, GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2e450
    virtual void Dismiss();
    // XP2 declaration 0x2d2dd00
    void SetPlayerID(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2e3e0
    void SetID(GameCore::PlayerTypes ePlayer, uint uiID);
    // XP2 declaration 0x2d2e410
    void SetAddedTurn();
    // XP2 declaration 0x2d2e430
    void SetAddedTurn(int iTurn);
    // XP2 declaration 0x2d2e440
    void SetExpireTurnDelta(int iTurnDelta);
};

// Linux XP2 RVA 0x2cd0310
inline Localization::String & Instance::GetMessageA() const {
    return const_cast<Localization::String &>(m_szMessage);
}

// Linux XP2 RVA 0x2cd0320
inline Localization::String & Instance::GetSummary() const {
    return const_cast<Localization::String &>(m_szSummary);
}

// Linux XP2 RVA 0x2722dc0
inline GameCore::Notifications::Types Instance::GetType() const { return m_eType; }

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

inline GameCore::Notifications::Severity::Types GameCore::Reporting::Notification::Instance::GetSeverity() const { return m_eSeverity; }
inline int GameCore::Reporting::Notification::Instance::GetCount() const { return m_iCount; }
inline bool GameCore::Reporting::Notification::Instance::HasBeenActivated() const { return m_bHasBeenActivated; }
inline const GameCore::Reporting::Notification::ParameterMap & GameCore::Reporting::Notification::Instance::GetParameters() const { return m_kParameters; }
inline const GameCore::PlotCoord & GameCore::Reporting::Notification::Instance::GetLocation() const { return m_kLocation; }
inline const GameCore::Player::ComponentID & GameCore::Reporting::Notification::Instance::GetTarget() const { return m_kTarget; }
inline bool GameCore::Reporting::Notification::Instance::IsDismissed() const { return m_bDismissed; }
inline int GameCore::Reporting::Notification::Instance::GetAddedTurn() const { return m_iAddedOnTurn; }
namespace GameCore::Reporting::Notification {
inline PlayerTypes Instance::GetPlayerID() const {
    return m_ID.GetPlayer();
}
}
namespace GameCore::Reporting::Notification {
inline Player::NotificationID Instance::GetID() const {
    return m_ID;
}
}
namespace GameCore::Reporting::Notification {
inline void Instance::SetMessage(const Localization::String& szMessage) {
    m_szMessage = szMessage;
}
}
namespace GameCore::Reporting::Notification {
inline void Instance::SetSummary(const Localization::String& szSummary) {
    m_szSummary = szSummary;
}
}
namespace GameCore::Reporting::Notification {
inline bool Instance::IsLocked() const {
    return m_iLockCount > 0;
}
}
namespace GameCore::Reporting::Notification {
inline bool Instance::IsTargetValid() const {
    return m_kTarget.IsValid();
}
}

namespace GameCore::Reporting::Notification {
inline void Instance::SetLocation(const PlotCoord& kLocation) {
    m_kLocation = kLocation;
}
}
namespace GameCore::Reporting::Notification {
inline void Instance::SetTarget(const Player::ComponentID& kTarget) {
    m_kTarget = kTarget;
}
}

// Linux XP2 RVA 0x2d29200
inline bool GameCore::Reporting::Notification::Instance::IsValidForPhase() const { return true; }

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2cd0490
inline int Instance::GetExpireTurn() const {
    return m_iExpireOnTurnDelta + m_iAddedOnTurn;
}

// Linux XP2 RVA 0x2cd04f0
inline GameCore::Notifications::Group::Types Instance::GetGroup() const {
    return m_eGroup;
}

// Linux XP2 RVA 0x2cd0640
inline bool Instance::IsAutoNotify() const {
    return m_bIsAutoNotify;
}

// Linux XP2 RVA 0x2cd0650
inline bool Instance::IsLocationValid() const {
    return m_kLocation.IsValid();
}

} // namespace GameCore::Reporting::Notification

namespace Data { class TypedVariantVectorMap; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Reporting::Notification { struct Type; }
namespace GameCore::Reporting { class Value; }
namespace Localization { class String; }

namespace GameCore::Reporting::Notification {

// XP2 declaration 0x2d2d640
GameCore::Notifications::Severity::Types GetSeverityTypeFromHash(uint hSeverityType);

} // namespace GameCore::Reporting::Notification

#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Reporting::Notification {

class Instance {
public:
    // XP2 declaration 0x2722dc0
    GameCore::Notifications::Types GetType() const;
    // XP2 declaration 0x2cd0310
    // DWARF: Localization::String & GetMessageA() const;
    xp2::Type<"Localization::String"> & GetMessageA() const;
    // XP2 declaration 0x2cd0320
    // DWARF: Localization::String & GetSummary() const;
    xp2::Type<"Localization::String"> & GetSummary() const;
    // XP2 declaration 0x2cd0490
    int GetExpireTurn() const;
    // XP2 declaration 0x2cd04f0
    GameCore::Notifications::Group::Types GetGroup() const;
    // XP2 declaration 0x2cd0640
    bool IsAutoNotify() const;
    // XP2 declaration 0x2cd0650
    bool IsLocationValid() const;
    // XP2 declaration 0x2d2d780
    // XP2 declaration 0x2d2d7c0
    virtual ~Instance();
    // XP2 declaration 0x2d2df60
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d2e0b0
    virtual bool Write(Serialization::OStream & writeTo) const;
protected:
    // XP2 declaration 0x2d2e430
    void SetAddedTurn(int iTurn);
    // XP2 declaration 0x2d2e440
    void SetExpireTurnDelta(int iTurnDelta);
public:
    // XP2 declaration 0x2d2e4a0
    void SetPool(GameCore::Reporting::Notification::PoolType * pkPool);
    // XP2 declaration 0x2d2e500
    bool IsVisibleInUI() const;
    // XP2 declaration 0x2d2e550
    bool IsIconDisplayable() const;
protected:
    // XP2 declaration 0x2d2e630
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2e650
    static void RegisterDefault();
private:
    xp2::Type<"GameCore::Player::NotificationID"> m_ID;  // 0x8
    GameCore::Notifications::Types m_eType;  // 0x10
    GameCore::Notifications::Severity::Types m_eSeverity;  // 0x14
    GameCore::Notifications::Group::Types m_eGroup;  // 0x18
    xp2::Type<"Localization::String"> m_szMessage;  // 0x20
    xp2::Type<"Localization::String"> m_szSummary;  // 0xa0
    GameCore::PlotCoord m_kLocation;  // 0x120
    xp2::Type<"GameCore::Player::ComponentID"> m_kTarget;  // 0x128
    GameCore::EndTurnBlockingTypes m_eDefaultEndTurnBlockingType;  // 0x130
    GameCore::Reporting::Notification::PoolType * m_pkParent;  // 0x138
    GameCore::Reporting::Notification::ParameterMap m_kParameters;  // 0x140
    int m_iAddedOnTurn;  // 0x188
    int m_iExpireOnTurnDelta;  // 0x18c
    int m_iCount;  // 0x190
    int m_iLockCount;  // 0x194
    bool m_bDismissed;  // 0x198
    bool m_bCanUserDismiss;  // 0x199
    bool m_bBlocksTurnAdvancement;  // 0x19a
    bool m_bIsAutoNotify;  // 0x19b
    bool m_bIsExpired;  // 0x19c
    bool m_bIsAutoActivate;  // 0x19d
    bool m_bHasBeenActivated;  // 0x19e
};

} // namespace xp2::GameCore::Reporting::Notification

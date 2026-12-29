#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Diplomacy::Statement { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class DiplomacySession : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2bb10
    DiplomacySession();
    // XP2 declaration 0x2d2bbc0
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2be30
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2bb30
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2bfd0
    virtual void Activate(bool bByUser);
    // XP2 declaration 0x2d2be40
    virtual bool IsNeeded() const;
    // XP2 declaration 0x2d2bf30
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d2bf40
    virtual void ExpireIfSupersededBy(const GameCore::Reporting::Notification::Instance & kCompareTo);
    // XP2 declaration 0x2d2bb90
    GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x2d2bdd0
    GameCore::PlayerTypes GetFromPlayer() const;
    // XP2 declaration 0x2d2be00
    GameCore::PlayerTypes GetToPlayer() const;
    // XP2 declaration 0x2d2c0f0
    GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x2d2c060
    void ActivateStatement() const;
    // XP2 declaration 0x2d2bed0
    std::unique_ptr<GameCore::Diplomacy::Statement::Instance, std::default_delete<GameCore::Diplomacy::Statement::Instance> > CreateStatement() const;
    // XP2 declaration 0x2d2bda0
    GameCore::Diplomacy::Statement::Types::Type GetStatementType() const;
    // XP2 declaration 0x2d2c190
    static void DismissMatching(const GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x2d2c450
    static void Register();
    // XP2 declaration 0x2d2c480
    static void Unregister();
protected:
    // XP2 declaration 0x2d2c1c0
    static void DismissMatching(GameCore::PlayerTypes ePlayer, const GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x2d2c180
    virtual void OnAdd();
    // XP2 declaration 0x2d2c160
    GameCore::Diplomacy::SessionID GetSessionID() const;
    // XP2 declaration 0x2d2c430
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

inline GameCore::Reporting::Notification::DiplomacySession::DiplomacySession() : Instance(GameCore::Notifications::Types::NOTIFICATION_DIPLOMACY_SESSION) {}

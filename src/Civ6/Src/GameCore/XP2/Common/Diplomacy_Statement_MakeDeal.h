#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Diplomacy::Session { class Instance; }
namespace Localization { class String; }

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Statement {

class MakeDeal : public GameCore::Diplomacy::Statement::Instance {
protected:
    ::Data::TypedVariantVectorMap m_kDeal;
    GameCore::Diplomacy::Deal::ProposalAction m_eAction;
    GameCore::Diplomacy::Deal::ProposalAction m_eRespondingToAction;
public:
    // XP2 declaration 0x291a980
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession);
    // XP2 declaration 0x291af10
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x291af20
    virtual bool ActionRequiresResponse() const;
    // XP2 declaration 0x291af70
    virtual bool IsValid() const;
    // XP2 declaration 0x291af80
    virtual void SendNotification(const GameCore::Diplomacy::Session::Instance * pkSession, bool bIsProcessing) const;
    // XP2 declaration 0x291afc0
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291ac50
    virtual void ToVariants(GameCore::Diplomacy::Statement::ParameterMap & kMap, const GameCore::Diplomacy::Session::Instance * pkSession) const;
    // XP2 declaration 0x291ad10
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x291aee0
    void SetDeal(const GameCore::Diplomacy::Deal::Instance & kDeal);
    // XP2 declaration 0x291aef0
    void SetDealAction(GameCore::Diplomacy::Deal::ProposalAction eAction);
    // XP2 declaration 0x291af00
    void SetRespondingToDealAction(GameCore::Diplomacy::Deal::ProposalAction eAction);
    // XP2 declaration 0x2722df0
    GameCore::Diplomacy::Deal::ProposalAction GetDealAction() const;
    GameCore::Diplomacy::Deal::ProposalAction GetRespondingToDealAction() const;
    // XP2 declaration 0x291b100
    bool HasDealItems() const;
    // XP2 declaration 0x291ada0
    GameCore::Diplomacy::Statement::Instance * MakeResponse(GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::Diplomacy::Deal::ProposalAction eRespondingToAction, const GameCore::Diplomacy::Deal::Instance & kDeal) const;
    // XP2 declaration 0x291ade0
    void SetResponse(GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::Diplomacy::Deal::ProposalAction eRespondingToAction, const GameCore::Diplomacy::Deal::Instance & kDeal);
    // XP2 declaration 0x2722de0
    const ::Data::TypedVariantVectorMap & GetDealData() const;
    // XP2 declaration 0x291b120
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x291b200
    static GameCore::Diplomacy::Statement::MakeDeal * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x291b190
    static GameCore::Diplomacy::Statement::MakeDeal * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::Deal::Instance & kDeal, GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::Diplomacy::Deal::ProposalAction eRespondingToAction);
    // XP2 declaration 0x291b230
    static void Register();
protected:
    // XP2 declaration 0x291a930
    MakeDeal(GameCore::Diplomacy::Statement::Types::Type eType);
};

// Linux XP2 RVA 0x2722df0
inline Deal::ProposalAction MakeDeal::GetDealAction() const { return m_eAction; }

inline const ::Data::TypedVariantVectorMap& MakeDeal::GetDealData() const { return m_kDeal; }
}
namespace GameCore::Diplomacy::Statement {
inline MakeDeal* MakeDeal::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<MakeDeal*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}

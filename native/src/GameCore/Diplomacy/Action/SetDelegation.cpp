#include "FixedPointT.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290eb20
void SetDelegation::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290eb50
void SetDelegation::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto * state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

// Linux XP2 RVA 0x290eb90
void SetDelegation::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());

    if (from.GetID() == to.GetID())
        return;

    if (m_bState) {
        if (to.IsHuman() && ShowUI()) {
            GameCore::Diplomacy::Manager::RequestSession(
                GameCore::Diplomacy::Statement::Delegation::Create(
                    from.GetID(), to.GetID()));
            return;
        }

        GameCore::Diplomacy::Deal::ProposalAction result;
        if (!to.IsHuman()) {
            result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
            if (result != GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED)
                goto process_result;
        }

        {
            const int cost = GameCore::Rules::Economic::Get().GetDiplomaticActionCost(
                GameCore::Utilities::MakeHash("DIPLOACTION_DIPLOMATIC_DELEGATION"));
            const GameCore::FixedPoint goldBalance =
                from.GetTreasury().GetGoldBalance();
            const GameCore::FixedPoint fixedCost(cost);
            const bool hasGold = goldBalance >= fixedCost;
            result = GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
            if (hasGold) {
                from.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-cost));
                from.EditDiplomacy().SetHasDelegationAt(to.GetID(), true);
                from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
                to.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(cost));
            }
        }

process_result:
        if (!from.IsHuman())
            from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
        return;
    }

    from.EditDiplomacy().SetHasDelegationAt(to.GetID(), false);
    return from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
}

// Linux XP2 RVA 0x290edf0
bool SetDelegation::IsValid() const {
    const GameCore::Player::Instance * from =
        GameCore::Player::Manager::Get().GetValidPlayer(GetFromPlayer());
    const GameCore::Player::Instance * to =
        GameCore::Player::Manager::Get().GetValidPlayer(GetToPlayer());
    if (!from || !to)
        return false;
    if (from->GetID() == to->GetID())
        return false;
    if (!m_bState)
        return true;

    return !from->GetDiplomacy().IsAtWarWith(to->GetID());
}

// Linux XP2 RVA 0x290eea0
Instance * SetDelegation::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.cpp",
        124, 51, 0) SetDelegation(eStatementTypeID);
}

// Linux XP2 RVA 0x290ef10
SetDelegation * SetDelegation::Create(PlayerTypes eFromPlayer,
                                      PlayerTypes eToPlayer, bool bState) {
    SetDelegation * action = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.cpp",
        132, 51, 0) SetDelegation(Types::Type::SET_DELEGATION);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x290eb00
SetDelegation::SetDelegation(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290efb0
void SetDelegation::Register() {
    Manager::RegisterName("SET_DELEGATION");
    Manager::Register(Types::Type::SET_DELEGATION, &SetDelegation::Create);
}

} // namespace GameCore::Diplomacy::Action

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Action/SetDelegation.cpp.h"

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

    if (from.GetID() != to.GetID()) {
        if (m_bState) {
            if (to.IsHuman() && ShowUI()) {
                GameCore::Diplomacy::Manager::RequestSession(
                    GameCore::Diplomacy::Statement::Delegation::Create(
                        from.GetID(), to.GetID()));
            } else {
                auto result = GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
                if (!to.IsHuman()) {
                    result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
                }
                if (result == GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED) {
                    int cost = GameCore::Rules::Economic::Get().GetDiplomaticActionCost(
                        GameCore::Utilities::MakeHash("DIPLOACTION_DIPLOMATIC_DELEGATION"));
                    if (from.GetTreasury().GetGoldBalance() >= GameCore::FixedPoint(cost)) {
                        from.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-cost));
                        from.EditDiplomacy().SetHasDelegationAt(to.GetID(), true);
                        from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
                        to.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(cost));
                    }
                }

                if (!from.IsHuman())
                    from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
            }
        } else {
            from.EditDiplomacy().SetHasDelegationAt(to.GetID(), false);
            from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
        }
    }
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
    return m_bState ? !from->GetDiplomacy().IsAtWarWith(to->GetID()) : true;
}

// Linux XP2 RVA 0x290eea0
Instance * SetDelegation::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetDelegation.cpp"),
        124, 51, 0) SetDelegation(eStatementTypeID);
}

// Linux XP2 RVA 0x290ef10
SetDelegation * SetDelegation::Create(PlayerTypes eFromPlayer,
                                      PlayerTypes eToPlayer, bool bState) {
    SetDelegation * action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetDelegation.cpp"),
        132, 51, 0) SetDelegation(Types::Type::SET_DELEGATION);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x290efb0
void SetDelegation::Register() {
    Manager::RegisterName("SET_DELEGATION");
    Manager::Register(Types::Type::SET_DELEGATION, &SetDelegation::Create);
}

} // namespace GameCore::Diplomacy::Action

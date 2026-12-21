#include "FixedPointT.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290fd40
void SetOpenBorders::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());

    if (from.GetID() == to.GetID())
        return;

    if (m_bState) {
        GameCore::Diplomacy::Deal::ProposalAction result;
        if (to.IsHuman() && ShowUI()) {
            GameCore::Diplomacy::Manager::RequestSession(
                GameCore::Diplomacy::Statement::OpenBorders::Create(
                    from.GetID(), to.GetID()));
            return;
        }

        if (!to.IsHuman()) {
            result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
            if (result != GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED)
                goto process_result;
        }

        {
            const int cost = GameCore::Rules::Economic::Get().GetDiplomaticActionCost(
                GameCore::Utilities::MakeHash("DIPLOACTION_OPEN_BORDERS"));
            const GameCore::FixedPoint goldBalance =
                from.GetTreasury().GetGoldBalance();
            const GameCore::FixedPoint fixedCost(cost);
            const bool canAfford = goldBalance >= fixedCost;
            result = GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
            if (canAfford) {
                from.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-cost));
                from.EditDiplomacy().SetHasOpenBordersFrom(to.GetID(), true);
                to.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(cost));
            }
        }

process_result:
        if (!from.IsHuman())
            from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
        return;
    }

    from.EditDiplomacy().SetHasOpenBordersFrom(to.GetID(), false);
}

// Linux XP2 RVA 0x290ff50
bool SetOpenBorders::IsValid() const {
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

// Linux XP2 RVA 0x2910000
Instance * SetOpenBorders::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.cpp",
        121, 51, 0) SetOpenBorders(eStatementTypeID);
}

// Linux XP2 RVA 0x2910070
SetOpenBorders * SetOpenBorders::Create(PlayerTypes eFromPlayer,
                                        PlayerTypes eToPlayer, bool bState) {
    SetOpenBorders * action = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.cpp",
        129, 51, 0) SetOpenBorders(Types::Type::SET_OPEN_BORDERS);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x290fcb0
SetOpenBorders::SetOpenBorders(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x2910110
void SetOpenBorders::Register() {
    Manager::RegisterName("SET_OPEN_BORDERS");
    Manager::Register(Types::Type::SET_OPEN_BORDERS, &SetOpenBorders::Create);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290fcd0
void SetOpenBorders::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290fd00
void SetOpenBorders::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

} // namespace GameCore::Diplomacy::Action

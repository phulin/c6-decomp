#include "FixedPointT.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f6a0
bool SetEmbassy::IsValid() const { return true; }

// Linux XP2 RVA 0x290f440
void SetEmbassy::Process() {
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
                GameCore::Diplomacy::Statement::Embassy::Create(from.GetID(),
                                                                 to.GetID()));
            return;
        }

        if (!to.IsHuman()) {
            result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
            if (result != GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED)
                goto process_result;
        }

        {
            const int cost = GameCore::Rules::Economic::Get().GetDiplomaticActionCost(
                GameCore::Utilities::MakeHash("DIPLOACTION_RESIDENT_EMBASSY"));
            const GameCore::FixedPoint goldBalance =
                from.GetTreasury().GetGoldBalance();
            const GameCore::FixedPoint fixedCost(cost);
            result = GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
            if (goldBalance >= fixedCost) {
                from.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-cost));
                from.EditDiplomacy().SetHasEmbassyAt(to.GetID(), true);
                from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
                to.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(cost));
            }
        }

process_result:
        if (!from.IsHuman())
            from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
        return;
    }

    from.EditDiplomacy().SetHasEmbassyAt(to.GetID(), false);
    return from.EditDiplomacy().RecheckVisibilityOn(to.GetID());
}

// Linux XP2 RVA 0x290f3b0
SetEmbassy::SetEmbassy(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290f6b0
Instance * SetEmbassy::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.cpp",
        111, 51, 0) SetEmbassy(eStatementTypeID);
}

// Linux XP2 RVA 0x290f720
SetEmbassy * SetEmbassy::Create(PlayerTypes eFromPlayer,
                                PlayerTypes eToPlayer, bool bState) {
    SetEmbassy * action = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.cpp",
        119, 51, 0) SetEmbassy(Types::Type::SET_EMBASSY);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x290f7c0
void SetEmbassy::Register() {
    Manager::RegisterName("SET_EMBASSY");
    Manager::Register(Types::Type::SET_EMBASSY, &SetEmbassy::Create);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f3d0
void SetEmbassy::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290f400
void SetEmbassy::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

} // namespace GameCore::Diplomacy::Action

#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Action/SetFriend.cpp.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f820
void SetFriend::ToVariants(::Data::TypedVariantMap& fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
    fields.SetVariant(0xff452b8eu, m_bStopAsking);
}

// Linux XP2 RVA 0x290f870
void SetFriend::FromVariants(const ::Data::TypedVariantMap& fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
    if (const auto* stopAsking = fields.FindVariant(0xff452b8eu))
        m_bStopAsking = static_cast<bool>(*stopAsking);
}

// Linux XP2 RVA 0x290f8d0
void SetFriend::Process() {
    GameCore::Player::Instance& from =
        GameCore::Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance& to =
        GameCore::Context::Globals::GetPlayer(GetToPlayer());

    if (from.GetID() == to.GetID())
        return;

    if (m_bState) {
        if (to.IsHuman() && ShowUI()) {
            GameCore::Diplomacy::Manager::RequestSession(
                GameCore::Diplomacy::Statement::DeclareFriend::Create(
                    from.GetID(), to.GetID()));
            return;
        }

        GameCore::Diplomacy::Deal::ProposalAction result =
            m_bStopAsking
                ? GameCore::Diplomacy::Deal::ProposalAction::REJECTED_PERMANENT
                : GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
        if (!to.IsHuman())
            result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
        if (result == GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED) {
            from.EditDiplomacy().SetHasDeclaredFriendship(to.GetID(), true);
            to.EditDiplomacy().SetHasDeclaredFriendship(from.GetID(), true);
        }

        if (!from.IsHuman())
            from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
        return;
    }

    from.EditDiplomacy().SetHasDeclaredFriendship(to.GetID(), false);
    to.EditDiplomacy().SetHasDeclaredFriendship(from.GetID(), false);
}

// Linux XP2 RVA 0x290fa70
bool SetFriend::IsValid() const {
    const GameCore::Player::Instance* from =
        GameCore::Player::Manager::Get().GetValidPlayer(GetFromPlayer());
    const GameCore::Player::Instance* to =
        GameCore::Player::Manager::Get().GetValidPlayer(GetToPlayer());
    if (!from || !to)
        return false;
    if (from->GetID() == to->GetID())
        return false;
    if (!m_bState)
        return true;

    return from->GetDiplomacy().IsDiplomaticActionValid(
        GameCore::AI::DiplomaticActions::DIPLOACTION_DECLARE_FRIENDSHIP,
        to->GetID(), false, false, false, nullptr, true);
}

// Linux XP2 RVA 0x290fb30
Instance* SetFriend::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.cpp",
        118, 51, 0) SetFriend(eStatementTypeID);
}

// Linux XP2 RVA 0x290fba0
SetFriend* SetFriend::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer,
                             bool bState, bool bStopAsking) {
    SetFriend* action = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.cpp",
        126, 51, 0) SetFriend(Types::Type::DECLARE_FRIEND);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    action->m_bStopAsking = bStopAsking;
    return action;
}

// Linux XP2 RVA 0x290f800
SetFriend::SetFriend(Types::Type eType)
    : Instance(eType), m_bState(false), m_bStopAsking(false) {}

// Linux XP2 RVA 0x290fc50
void SetFriend::Register() {
    Manager::RegisterName("DECLARE_FRIEND");
    Manager::Register(Types::Type::DECLARE_FRIEND, &SetFriend::Create);
    auto& manager = GetVariantManager();
    manager.RegisterKey("StopAsking", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
}

} // namespace GameCore::Diplomacy::Action

#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Action/SetDenounced.cpp.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290eff0
SetDenounced::SetDenounced(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290f080
void SetDenounced::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::EditPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::EditPlayer(GetToPlayer());

    if (from.GetID() == to.GetID())
        return;

    const bool state = m_bState;
    GameCore::Player::Diplomacy & diplomacy = from.EditDiplomacy();
    const GameCore::PlayerTypes toID = to.GetID();
    if (!state)
        return diplomacy.SetHasDenounced(toID, false);

    diplomacy.SetHasDenounced(toID, true);
    if (to.IsHuman() && ShowUI())
        GameCore::Diplomacy::Manager::RequestSession(
            GameCore::Diplomacy::Statement::Denounce::Create(
                from.GetID(), to.GetID(), &GetAiState()));
}

// Linux XP2 RVA 0x290f160
bool SetDenounced::IsValid() const {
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

    return from->GetDiplomacy().IsDiplomaticActionValid(
        GameCore::AI::DiplomaticActions::DIPLOACTION_DENOUNCE, to->GetID(),
        false, false, false, nullptr, true);
}

// Linux XP2 RVA 0x290f220
GameCore::Diplomacy::Action::Instance * SetDenounced::Create(
    GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.cpp",
        95, 51, 0) SetDenounced(eStatementTypeID);
}

// Linux XP2 RVA 0x290f290
SetDenounced * SetDenounced::Create(
    GameCore::PlayerTypes from, GameCore::PlayerTypes to, bool state,
    const GameCore::Diplomacy::AI::AiStateInformation * info) {
    SetDenounced * action = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.cpp",
        103, 51, 0) SetDenounced(Types::Type::DENOUNCE);
    action->SetFromPlayer(from);
    action->SetToPlayer(to);
    if (info)
        action->SetAiState(*info);
    action->m_bState = state;
    return action;
}

// Linux XP2 RVA 0x290f350
void SetDenounced::Register() {
    Manager::RegisterName("DENOUNCE");
    Manager::Register(Types::Type::DENOUNCE, &SetDenounced::Create);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f010
void SetDenounced::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290f040
void SetDenounced::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

} // namespace GameCore::Diplomacy::Action

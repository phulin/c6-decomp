#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Statement/Denounce.cpp.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919740
void Denounce::Process(Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL) {
        if (GetInitiator() == GameCore::Context::Globals::GetLocalPlayer()) {
            Manager::SendAction(Action::SetDenounced::Create(
                GetFromPlayer(), GetToPlayer(), true, &GetAiInformation()), 1);
        }

        if (Player::Manager::GetInstance().GetPlayer(GetToPlayer()).IsAI()) {
            const auto idSession = GetSessionID();
            Manager::AddStatement(idSession, MakeResponse(ResponseTypes::Type::NONE, SubTypes::Type::NONE));
            return;
        }
    }
    Instance::Process(pkSession);
}

// Linux XP2 RVA 0x2919840
Action::Types::Type Denounce::GetActionType() const { return Action::Types::Type::DENOUNCE; }

// Linux XP2 RVA 0x2919850
bool Denounce::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x2919860
bool Denounce::IsValid() const { return true; }

// Linux XP2 RVA 0x2919870
Instance* Denounce::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Denounce.cpp",
        81, 51, 0) Denounce(eStatementTypeID);
}

// Linux XP2 RVA 0x29198e0
Denounce* Denounce::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, const AI::AiStateInformation* pkAiState) {
    auto* statement = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Denounce.cpp",
        89, 51, 0) Denounce(Types::Type::DENOUNCE);
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    if (pkAiState) statement->SetAiInformation(*pkAiState);
    statement->SetInitiator(eFromPlayer);
    return statement;
}

// Linux XP2 RVA 0x2919990
void Denounce::Register() { Manager::Register(Types::Type::DENOUNCE, &Denounce::Create); }

// Linux XP2 RVA 0x2919720
Denounce::Denounce(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x2919820
bool Denounce::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("DENOUNCE", kMessage, kSummary);
}

} // namespace GameCore::Diplomacy::Statement

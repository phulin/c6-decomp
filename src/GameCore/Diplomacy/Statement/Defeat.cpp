#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Statement/Defeat.cpp.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29192a0
void Defeat::Process(Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL &&
        Player::Manager::GetInstance().GetPlayer(GetToPlayer()).IsAI()) {
        const auto idSession = GetSessionID();
        Manager::AddStatement(idSession, MakeResponse(ResponseTypes::Type::NONE, SubTypes::Type::NONE));
        return;
    }
    Instance::Process(pkSession);
}

// Linux XP2 RVA 0x2919350
Action::Types::Type Defeat::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x2919360
bool Defeat::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x2919370
bool Defeat::IsValid() const { return true; }

// Linux XP2 RVA 0x2919380
Instance* Defeat::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.cpp",
        75, 51, 0) Defeat(eStatementTypeID);
}

// Linux XP2 RVA 0x29193f0
Defeat* Defeat::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, const AI::AiStateInformation* pkAiState) {
    auto* statement = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.cpp",
        83, 51, 0) Defeat(Types::Type::DEFEAT);
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    if (pkAiState) statement->SetAiInformation(*pkAiState);
    statement->SetInitiator(eFromPlayer);
    return statement;
}

// Linux XP2 RVA 0x29194a0
void Defeat::Register() { Manager::Register(Types::Type::DEFEAT, &Defeat::Create); }

// Linux XP2 RVA 0x2919280
Defeat::Defeat(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x2919330
bool Defeat::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("DEFEAT", kMessage, kSummary);
}

} // namespace GameCore::Diplomacy::Statement

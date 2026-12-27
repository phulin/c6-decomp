#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Diplomacy/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Statement/Response.cpp.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291c060
void Response::Process(Session::Instance* pkSession) {}

// Linux XP2 RVA 0x291c070
Action::Types::Type Response::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x291c080
bool Response::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291c090
bool Response::IsValid() const { return true; }

// Linux XP2 RVA 0x291c0b0
Instance* Response::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.cpp",
        58, 51, 0) Response(eStatementTypeID);
}

// Linux XP2 RVA 0x291c120
Response* Response::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    Response* pResponse = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.cpp",
        66, 51, 0) Response(Types::Type::RESPONSE);
    pResponse->SetFromPlayer(eFromPlayer);
    pResponse->SetToPlayer(eToPlayer);
    return pResponse;
}

// Linux XP2 RVA 0x291c1c0
void Response::Register() { Manager::Register(Types::Type::RESPONSE, &Response::Create); }

// Linux XP2 RVA 0x291c040
Response::Response(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x291c0a0
bool Response::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return false;
}

} // namespace GameCore::Diplomacy::Statement

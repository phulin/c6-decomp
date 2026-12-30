#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Statement_Response.cpp)", "XP2/Common/Diplomacy_Statement_Response.cpp");

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291c080
bool Response::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291c090
bool Response::IsValid() const { return true; }

// Linux XP2 RVA 0x291c0b0
Instance* Response::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        58, 51, 0) Response(eStatementTypeID);
}

// Linux XP2 RVA 0x291c1c0
void Response::Register() { Manager::Register(Types::Type::RESPONSE, &Response::Create); }

// Linux XP2 RVA 0x291c0a0
bool Response::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return false;
}

// Linux XP2 RVA 0x291c040
Response::Response(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x291c060
void Response::Process(Session::Instance* pkSession) {}

// Linux XP2 RVA 0x291c070
Action::Types::Type Response::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Statement {

Response* Response::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    Response* pResponse = new (Platform::GetMemBlockType(),
        kSourceFile,
        66, 51, 0) Response(Types::Type::RESPONSE);
    pResponse->SetFromPlayer(eFromPlayer);
    pResponse->SetToPlayer(eToPlayer);
    return pResponse;
}

} // namespace GameCore::Diplomacy::Statement

#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291c060
void Response::Process(Session::Instance* pkSession) {}

// Linux XP2 RVA 0x291c070
Action::Types::Type Response::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x291c080
bool Response::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291c090
bool Response::IsValid() const { return true; }

// Linux XP2 RVA 0x291c1c0
void Response::Register() { Manager::Register(Types::Type::RESPONSE, &Response::Create); }

// Linux XP2 RVA 0x291c040
Response::Response(Types::Type eType)
    : Instance(eType) {}

} // namespace GameCore::Diplomacy::Statement

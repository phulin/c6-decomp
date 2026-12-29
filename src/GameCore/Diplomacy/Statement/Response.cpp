#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Diplomacy/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Statement/Response.cpp.h"

namespace GameCore::Diplomacy::Statement {





// Linux XP2 RVA 0x291c080
bool Response::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291c090
bool Response::IsValid() const { return true; }

// Linux XP2 RVA 0x291c0b0
Instance* Response::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_Response.cpp"),
        58, 51, 0) Response(eStatementTypeID);
}



// Linux XP2 RVA 0x291c1c0
void Response::Register() { Manager::Register(Types::Type::RESPONSE, &Response::Create); }



// Linux XP2 RVA 0x291c0a0
bool Response::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return false;
}

} // namespace GameCore::Diplomacy::Statement

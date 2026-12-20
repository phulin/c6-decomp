#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291a590
Action::Types::Type Greeting::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x291a5a0
bool Greeting::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291a5b0
bool Greeting::IsValid() const { return true; }

// Linux XP2 RVA 0x291a680
Greeting* Greeting::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<Greeting*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x291a640
Greeting* Greeting::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<Greeting*>(Create(Types::Type::GREETING));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x291a6b0
void Greeting::Register() { Manager::Register(Types::Type::GREETING, &Greeting::Create); }

// Linux XP2 RVA 0x291a3c0
Greeting::Greeting(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x291a560
void Greeting::ToVariants(ParameterMap& kMap, const Session::Instance* pkSession) const { Instance::ToVariants(kMap, pkSession); }

// Linux XP2 RVA 0x291a570
void Greeting::FromVariants(const ParameterMap& kMap) { Instance::FromVariants(kMap); }

// Linux XP2 RVA 0x291a580
Instance* Greeting::MakeResponse(ResponseTypes::Type eResponseType, SubTypes::Type eSubType, Instance* pkDestination) const { return Instance::MakeResponse(eResponseType, eSubType, pkDestination); }

} // namespace GameCore::Diplomacy::Statement

#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291c910
bool Warning::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291c920
bool Warning::IsValid() const { return true; }

// Linux XP2 RVA 0x291ca50
void Warning::Register() {
    Manager::Register(Types::Type::WARNING_DONT_SETTLE_NEAR_ME, &Warning::Create);
    Manager::Register(Types::Type::WARNING_TOO_MANY_TROOPS_NEAR_ME, &Warning::Create);
    Manager::Register(Types::Type::WARNING_STOP_SPYING_ON_ME, &Warning::Create);
    Manager::Register(Types::Type::WARNING_STOP_DIGGING_UP_ARTIFACTS, &Warning::Create);
    Manager::Register(Types::Type::WARNING_STOP_CONVERTING_MY_CITIES, &Warning::Create);
    Manager::Register(Types::Type::DIPLOMATIC_KUDO, &Warning::Create);
    Manager::Register(Types::Type::DIPLOMATIC_WARNING, &Warning::Create);
    Manager::Register(Types::Type::DIPLOMATIC_HIDDEN_AGENDA_KUDO, &Warning::Create);
    Manager::Register(Types::Type::DIPLOMATIC_HIDDEN_AGENDA_WARNING, &Warning::Create);
}

// Linux XP2 RVA 0x291c200
Warning::Warning(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x291c8b0
Action::Types::Type Warning::GetActionType() const {
    if (GetType() == Types::Type::WARNING_DONT_SETTLE_NEAR_ME ||
        GetType() == Types::Type::WARNING_TOO_MANY_TROOPS_NEAR_ME ||
        GetType() == Types::Type::WARNING_STOP_SPYING_ON_ME ||
        GetType() == Types::Type::WARNING_STOP_DIGGING_UP_ARTIFACTS ||
        GetType() == Types::Type::WARNING_STOP_CONVERTING_MY_CITIES) {
        return Action::Types::Type::MAKE_PROMISE;
    }
    return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE;
}

} // namespace GameCore::Diplomacy::Statement

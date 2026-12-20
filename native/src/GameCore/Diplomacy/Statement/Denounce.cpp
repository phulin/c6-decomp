#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919840
Action::Types::Type Denounce::GetActionType() const { return Action::Types::Type::DENOUNCE; }

// Linux XP2 RVA 0x2919850
bool Denounce::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x2919860
bool Denounce::IsValid() const { return true; }

// Linux XP2 RVA 0x2919990
void Denounce::Register() { Manager::Register(Types::Type::DENOUNCE, &Denounce::Create); }

// Linux XP2 RVA 0x2919720
Denounce::Denounce(Types::Type eType)
    : Instance(eType) {}

} // namespace GameCore::Diplomacy::Statement

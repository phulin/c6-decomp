#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919350
Action::Types::Type Defeat::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x2919360
bool Defeat::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x2919370
bool Defeat::IsValid() const { return true; }

// Linux XP2 RVA 0x29194a0
void Defeat::Register() { Manager::Register(Types::Type::DEFEAT, &Defeat::Create); }

// Linux XP2 RVA 0x2919280
Defeat::Defeat(Types::Type eType)
    : Instance(eType) {}

} // namespace GameCore::Diplomacy::Statement

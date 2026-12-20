#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290eb00
SetDelegation::SetDelegation(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290efb0
void SetDelegation::Register() {
    Manager::RegisterName("SET_DELEGATION");
    Manager::Register(Types::Type::SET_DELEGATION, &SetDelegation::Create);
}

} // namespace GameCore::Diplomacy::Action

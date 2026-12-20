#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290eff0
SetDenounced::SetDenounced(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290f350
void SetDenounced::Register() {
    Manager::RegisterName("DENOUNCE");
    Manager::Register(Types::Type::DENOUNCE, &SetDenounced::Create);
}

} // namespace GameCore::Diplomacy::Action

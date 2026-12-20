#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290fcb0
SetOpenBorders::SetOpenBorders(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x2910110
void SetOpenBorders::Register() {
    Manager::RegisterName("SET_OPEN_BORDERS");
    Manager::Register(Types::Type::SET_OPEN_BORDERS, &SetOpenBorders::Create);
}

} // namespace GameCore::Diplomacy::Action

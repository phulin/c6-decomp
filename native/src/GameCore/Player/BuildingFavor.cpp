#include "GameCore/Player/BuildingFavor.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81900
BuildingFavor::BuildingFavor()
    : m_eBuilding(BuildingTypes(-1)), m_iFavorPerTurn(0) {}

} // namespace GameCore::Player

#include "GameCore/Barbarian/UniqueUnitClaimData.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263d6b0
UniqueUnitClaimData::UniqueUnitClaimData()
    : m_eUnitType(static_cast<UnitTypes>(-1)), m_iTribeIndex(-1), m_iTurnClaimed(-1) {}

} // namespace GameCore::Barbarian

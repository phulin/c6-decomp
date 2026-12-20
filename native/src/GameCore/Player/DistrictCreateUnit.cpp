#include "GameCore/Player/DistrictCreateUnit.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae4410
DistrictCreateUnit::DistrictCreateUnit()
    : m_eDistrict{-1}, m_eUnitTypeHash(Utilities::MakeHash("NO_UNIT")) {}

} // namespace GameCore::Player

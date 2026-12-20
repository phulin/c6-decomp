#include "GameCore/Game/Eras.hpp"
#include "GameCore/City/Buildings.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/BuildingYieldModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x2863e60
void GameCore::City::Buildings::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x2869290
GameCore::City::Instance & Buildings::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x28692a0
const GameCore::City::Instance & Buildings::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x2863bf0
void Buildings::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    Reset();
}

// Linux XP2 RVA 0x2863e70
bool Buildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    return eBuilding != BuildingTypes::NO_BUILDING && GetBuildingLocation(eBuilding) >= 0;
}

// Linux XP2 RVA 0x2863e90
int Buildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    return static_cast<uint>(eBuilding) < m_aiBuildingLoc.size() ? m_aiBuildingLoc[int(eBuilding)] : -1;
}

// Linux XP2 RVA 0x2864b60
bool Buildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    return int(eBuilding) >= 0 && int(eBuilding) < int(m_abPillaged.size()) && m_abPillaged[int(eBuilding)];
}

// Linux XP2 RVA 0x289c360
GameCore::EraTypes Buildings::GetEraCreated(GameCore::BuildingTypes eBuilding) const {
    return static_cast<EraTypes>(m_aeEraCreated[int(eBuilding)]);
}

// Linux XP2 RVA 0x28bcf50
void Buildings::SetEraCreated(GameCore::BuildingTypes eBuilding, GameCore::EraTypes eNewValue) {
    m_aeEraCreated[int(eBuilding)] = static_cast<short>(eNewValue);
}

// Linux XP2 RVA 0x1fe2700
int Buildings::GetNumUnitsSupported(GameCore::BuildingTypes eBuilding) const {
    return m_aiNumUnitsSupported[int(eBuilding)];
}

// Linux XP2 RVA 0x24214e0
void Buildings::ChangeNumUnitsSupported(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_aiNumUnitsSupported[int(eBuilding)] += iDelta;
}

// Linux XP2 RVA 0x2864f00
void Buildings::SetEraCreatedToGameEra(GameCore::BuildingTypes eBuilding) {
    m_aeEraCreated[int(eBuilding)] = static_cast<short>(Game::Eras::Get().GetCurrentEra());
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2002b20
const GameCore::City::GreatWorkBuildingArray & GameCore::City::Buildings::GetGreatWorkBuildings() const { return m_aGreatWorkBuildings; }

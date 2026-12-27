#pragma once
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Buildings.inl"
namespace GameCore::City {
inline GameCore::EraTypes Buildings::GetEraCreated(GameCore::BuildingTypes eBuilding) const {
    return static_cast<EraTypes>(m_aeEraCreated[int(eBuilding)]);
}
}
namespace GameCore::City {
inline void Buildings::SetEraCreated(GameCore::BuildingTypes eBuilding, GameCore::EraTypes eNewValue) {
    m_aeEraCreated[int(eBuilding)] = static_cast<short>(eNewValue);
}
}
namespace GameCore::City {
inline int Buildings::GetNumUnitsSupported(GameCore::BuildingTypes eBuilding) const {
    return m_aiNumUnitsSupported[int(eBuilding)];
}
}
namespace GameCore::City {
inline void Buildings::ChangeNumUnitsSupported(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_aiNumUnitsSupported[int(eBuilding)] += iDelta;
}
}

#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
namespace GameCore::Cache::Unit {
inline int Archaeology::GetArtifactIndex() const {
    return m_Variants.m_iArtifactIndex;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::GreatWorkListIndex Archaeology::GetGreatWorkIndex() const {
    return m_Variants.m_iGreatWorkIndex;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::IDType Archaeology::GetHomeCityID() const {
    return m_Variants.m_kHomeCityID;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::BuildingTypes Archaeology::GetHomeBuilding() const {
    return m_Variants.m_eHomeBuilding;
}
}

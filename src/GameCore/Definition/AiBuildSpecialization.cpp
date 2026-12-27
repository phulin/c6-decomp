#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "au/GameCore/Definition/AiBuildSpecialization.cpp.h"



















namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8510
void AiBuildSpecialization::SetBuildingYield(const char * buildingYield) {
    if (buildingYield) m_BuildingYield = buildingYield;
    else m_BuildingYield.Clear();
}













} // namespace GameCore::Definition

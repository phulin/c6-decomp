#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StartingBuilding.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "au/GameCore/Definition/StartingBuilding.cpp.h"











namespace GameCore::Definition {



// Linux XP2 RVA 0x2218760
void StartingBuilding::SetDistrict(const char * district) {
    if (district) m_District = district;
    else m_District.Clear();
}



// Linux XP2 RVA 0x22187e0
void StartingBuilding::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}



















} // namespace GameCore::Definition

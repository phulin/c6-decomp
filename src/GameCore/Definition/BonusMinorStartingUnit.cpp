#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BonusMinorStartingUnit.cpp.h"





















namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb310
void BonusMinorStartingUnit::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
        m_DistrictHash = GameCore::Utilities::MakeHash(district);
    } else {
        m_District.Empty();
        m_DistrictHash = 0;
    }
}



// Linux XP2 RVA 0x21eb370
void BonusMinorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

















} // namespace GameCore::Definition

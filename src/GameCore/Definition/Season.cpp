#include "String/BasicT.inl"
#include "GameCore/Definition/Season.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Season.cpp.h"







namespace GameCore::Definition {



// Linux XP2 RVA 0x2217650
void Season::SetSeasonType(const char * seasonType) {
    if (seasonType) {
        m_SeasonType = seasonType;
        m_SeasonTypeHash = GameCore::Utilities::MakeHash(seasonType);
    } else {
        m_SeasonType.Empty();
        m_SeasonTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231e340
const char * Season::GetTypeName() const {
    return m_SeasonType.c_str();
}

// Linux XP2 RVA 0x29651f0
const char * Season::GetDescription() const {
    return m_Description.c_str();
}



} // namespace GameCore::Definition

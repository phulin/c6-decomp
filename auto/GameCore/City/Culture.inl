#pragma once
#include "GameCore/City/Culture.hpp"
#include "GameCore/Player/Culture.hpp"
inline void GameCore::City::Culture::SetNoCultureBorderExpansion(bool bValue) {
    this->m_bNoCultureBorderExpansion = bValue;
}
inline int GameCore::City::Culture::GetNextPlot() const {
    return m_iNextBuyablePlot;
}
namespace GameCore::City {
inline int Culture::GetEnhancedTourismModifier() const {
    return m_iEnhancedTourismModifier;
}
}
namespace GameCore::City {
inline void Culture::SetMinEraEnhancedTourismModifier(GameCore::EraTypes eMinEra, int iModifier) {
    m_eMinEraEnhancedTourism = eMinEra;
    m_iEnhancedTourismModifier = iModifier;
}
}
namespace GameCore::City {
inline void Culture::ChangeImprovementTourismModifier(int iDelta) {
    m_iImprovementTourismModifier += iDelta;
}
}
namespace GameCore::City {
inline void Culture::ChangeNationalParkTourismModifier(int iDelta) {
    m_iNationalParkTourismModifier += iDelta;
}
}
namespace GameCore::City {
inline void Culture::ChangeTourismPerFeature(int iDelta) {
    m_iTourismPerFeature += iDelta;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint Culture::GetCurrentCityCulture() const {
    return m_xCulture;
}
}
namespace GameCore::City {
inline void Culture::ChangeBorderExpansionModifier(int iDelta) {
    m_iBorderExpansionModifier += iDelta;
}
}
namespace GameCore::City {
inline int Culture::GetLoyaltyFromGreatWorksCitizen() const {
    return m_iLoyaltyFromGreatWorksCitizenModifier;
}
}
namespace GameCore::City {
inline void Culture::ChangeLoyaltyFromGreatWorksCitizen(int iValue) {
    m_iLoyaltyFromGreatWorksCitizenModifier += iValue;
}
}
namespace GameCore::City {
inline void Culture::ChangeTourismFromGreenEnergyModifier(int iValue) {
    m_iTourismFromGreenEnergyModifier += iValue;
}
}
inline void GameCore::City::Culture::ChangeExpendedGreatPersonTiles(int value) { this->m_iExpendedGreatPersonTiles += value; }

#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Culture.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x242d6c0
void GameCore::City::Culture::SetNoCultureBorderExpansion(bool bValue) {
    this->m_bNoCultureBorderExpansion = bValue;
}

// Linux XP2 RVA 0x27155b0
int GameCore::City::Culture::GetNextPlot() const {
    return m_iNextBuyablePlot;
}

// Linux XP2 RVA 0x2882d30
bool GameCore::City::Culture::GetNoCultureBorderExpansion() const {
    return m_bNoCultureBorderExpansion;
}

namespace GameCore::City {

// Linux XP2 RVA 0x287fe50
Culture::~Culture() = default;

// Linux XP2 RVA 0x2882fa0
GameCore::City::Instance & Culture::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x2882cf0
const GameCore::City::Instance & Culture::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x2a81450
GameCore::EraTypes Culture::GetMinEraEnhancedTourism() const {
    return m_eMinEraEnhancedTourism;
}

// Linux XP2 RVA 0x2a81460
int Culture::GetEnhancedTourismModifier() const {
    return m_iEnhancedTourismModifier;
}

// Linux XP2 RVA 0x24204f0
void Culture::SetMinEraEnhancedTourismModifier(GameCore::EraTypes eMinEra, int iModifier) {
    m_eMinEraEnhancedTourism = eMinEra;
    m_iEnhancedTourismModifier = iModifier;
}

// Linux XP2 RVA 0x242b370
void Culture::ChangeImprovementTourismModifier(int iDelta) {
    m_iImprovementTourismModifier += iDelta;
}

// Linux XP2 RVA 0x242b390
void Culture::ChangeNationalParkTourismModifier(int iDelta) {
    m_iNationalParkTourismModifier += iDelta;
}

// Linux XP2 RVA 0x242b4f0
void Culture::ChangeTourismPerFeature(int iDelta) {
    m_iTourismPerFeature += iDelta;
}

// Linux XP2 RVA 0x2715590
GameCore::FixedPoint Culture::GetCurrentCityCulture() const {
    return m_xCulture;
}

// Linux XP2 RVA 0x241faf0
void Culture::ChangeBorderExpansionModifier(int iDelta) {
    m_iBorderExpansionModifier += iDelta;
}

// Linux XP2 RVA 0x2882d50
int Culture::GetBorderExpansionModifier() {
    return m_iBorderExpansionModifier;
}

// Linux XP2 RVA 0x2879190
int Culture::GetLoyaltyFromGreatWorksCitizen() const {
    return m_iLoyaltyFromGreatWorksCitizenModifier;
}

// Linux XP2 RVA 0x242bf30
void Culture::ChangeLoyaltyFromGreatWorksCitizen(int iValue) {
    m_iLoyaltyFromGreatWorksCitizenModifier += iValue;
}

// Linux XP2 RVA 0x28830b0
int Culture::GetTourismFromGreenEnergyModifier() const {
    return m_iTourismFromGreenEnergyModifier;
}

// Linux XP2 RVA 0x242b350
void Culture::ChangeTourismFromGreenEnergyModifier(int iValue) {
    m_iTourismFromGreenEnergyModifier += iValue;
}

// Linux XP2 RVA 0x287fe70
void Culture::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
}

// Linux XP2 RVA 0x287fea0
const GameCore::Player::Instance & Culture::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x287fee0
GameCore::Player::Instance & Culture::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28831f0
int GameCore::City::Culture::GetImprovementTourismModifier() const { return m_iImprovementTourismModifier; }

// Linux XP2 RVA 0x2882d70
int GameCore::City::Culture::GetNationalParkTourismModifier() const { return m_iNationalParkTourismModifier; }

// Linux XP2 RVA 0x2883200
int GameCore::City::Culture::GetTourismPerFeature() const { return m_iTourismPerFeature; }

// Linux XP2 RVA 0x2883150
int GameCore::City::Culture::GetExpendedGreatPersonTiles() const { return m_iExpendedGreatPersonTiles; }

// Linux XP2 RVA 0x241f8c0
void GameCore::City::Culture::ChangeExpendedGreatPersonTiles(int value) { this->m_iExpendedGreatPersonTiles += value; }

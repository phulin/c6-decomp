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
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline GameCore::City::Instance & Culture::EditCity() {
    return *m_pCity;
}
}
namespace GameCore::City {
inline const GameCore::City::Instance & Culture::GetCity() const {
    return *m_pCity;
}
}
inline bool GameCore::City::Culture::GetNoCultureBorderExpansion() const {
    return m_bNoCultureBorderExpansion;
}
namespace GameCore::City {
inline int Culture::GetBorderExpansionModifier() {
    return m_iBorderExpansionModifier;
}
}
namespace GameCore::City {
inline const GameCore::Player::Instance & Culture::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}
}
namespace GameCore::City {
inline GameCore::Player::Instance & Culture::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}
}
inline int GameCore::City::Culture::GetImprovementTourismModifier() const { return m_iImprovementTourismModifier; }
namespace GameCore::City {
inline int Culture::GetTourismFromGreenEnergy() const {
    int iReturn = 0;
    if (GetTourismFromGreenEnergyModifier() > 0) {
        const int iPower = GetCity().GetPower().GetFreePower().AsInt();
        if (iPower > 0) iReturn = GetTourismFromGreenEnergyModifier() * iPower / 100;
    }
    return iReturn;
}
}
namespace GameCore::City {
inline int Culture::GetTourismFromFeatureOnPlot(const Map::Plot::Instance* pPlot) const {
    int iReturnValue = 0;
    int iTourismPerFeature = GetTourismPerFeature();
    if (iTourismPerFeature > 0 && pPlot->GetFeatureType() != FeatureTypes(-1)) iReturnValue = iTourismPerFeature;
    return iReturnValue;
}
}
namespace GameCore::City {
inline AutoVariableString Culture::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_xCulture=%i, m_iPlotsAcquired=%i, m_iPlotsAcquiredFromCulture=%i, m_iBorderExpansionModifier=%i, m_iNextPlot=%i",
        m_xCulture.AsInt(), m_iPlotsAcquired, m_iPlotsAcquiredFromCulture,
        m_iBorderExpansionModifier, m_iNextBuyablePlot);
    return text;
}
}
#include "GameCore/Context/Globals.hpp"
namespace GameCore::City {
inline void Culture::AnnexPlot(int plotID) {
    auto* pkMap = Context::Globals::EditMap();
    const auto* pkAnnexPlot = pkMap->GetPlot(plotID);
    AnnexPlot(pkAnnexPlot->GetLocation());
}
}

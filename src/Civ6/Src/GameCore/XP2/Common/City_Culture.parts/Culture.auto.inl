#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
namespace GameCore::City {
inline void Culture::AnnexPlot(int plotID) {
    auto* pkMap = Context::Globals::EditMap();
    const auto* pkAnnexPlot = pkMap->GetPlot(plotID);
    AnnexPlot(pkAnnexPlot->GetLocation());
}
}

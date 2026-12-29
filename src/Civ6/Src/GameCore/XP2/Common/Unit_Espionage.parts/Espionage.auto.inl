#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
namespace GameCore::Unit {
inline void Espionage::ChangeEscapeBoost(int iDelta) {
    m_iEscapeBoost += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeEstablishInCityTimeReduction(int iDelta) {
    m_iEstablishInCityTimeReduction += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeBoostAllSpies(int iDelta) {
    m_iBoostAllSpies += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeNerfAllEnemySpies(int iDelta) {
    m_iNerfAllEnemySpies += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeCounterSpyAdjacentLevelBoost(int iDelta) {
    m_iCounterSpyAdjacentLevelBoost += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::SetCounterSpyEntireCity(bool bNewValue) {
    m_bCounterSpyEntireCity = bNewValue;
}
}
namespace GameCore::Unit {
inline PlotCoord Espionage::GetOperationEndDestination() const {
    return m_kOperationEndDestination;
}
}
namespace GameCore::Unit {
inline int Espionage::GetBoostAllSpies() const {
    return m_iBoostAllSpies;
}
}
namespace GameCore::Unit {
inline int Espionage::GetNerfAllEnemySpies() const {
    return m_iNerfAllEnemySpies;
}
}
namespace GameCore::Unit {
inline void Espionage::SetEscapeRoute(DistrictTypes eDistrict) {
    m_eEscapeRoute = eDistrict;
}
}
namespace GameCore::Unit {
inline bool Espionage::IsCounterspyEntireCity() const {
    return m_bCounterSpyEntireCity;
}
}
namespace GameCore::Unit {
inline DistrictTypes Espionage::GetEscapeRoute() const {
    return m_eEscapeRoute;
}
}
namespace GameCore::Unit {
inline int Espionage::GetSiphonedGold() const {
    return m_iSiphonedGold;
}
}
namespace GameCore::Unit {
inline int Espionage::GetStolenBoost() const {
    return static_cast<int>(m_eStolenBoost);
}
}
namespace GameCore::Unit {
inline GreatWorkListIndex Espionage::GetStolenGreatWork() const {
    return m_iStolenGreatWorkIndex;
}
}
namespace GameCore::Unit {
inline void Espionage::ChangeSiphonedGold(int iDelta) {
    m_iSiphonedGold += iDelta;
}
}
namespace GameCore::Unit {
inline void Espionage::SetStolenBoost(TechTypes eTech) {
    m_eStolenBoost = eTech;
}
}
namespace GameCore::Unit {
inline void Espionage::SetStolenGreatWork(GreatWorkListIndex iIndex) {
    m_iStolenGreatWorkIndex = iIndex;
}
}
namespace GameCore::Unit {
inline void Espionage::SetOperationEndDestination(PlotCoord kNewValue) {
    m_kOperationEndDestination = kNewValue;
}
}
namespace GameCore::Unit {
inline int Espionage::GetCounterSpyAdjacentLevelBoost() const {
    return m_iCounterSpyAdjacentLevelBoost;
}
}
namespace GameCore::Unit {
inline int Espionage::GetEscapeBoost() const {
    return m_iEscapeBoost;
}
}
namespace GameCore::Unit {
inline int Espionage::GetEstablishInCityTimeReduction() const {
    return m_iEstablishInCityTimeReduction;
}
}

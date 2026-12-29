#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
inline bool GameCore::Unit::Religion::IsNoForeignSpread() const {
    return m_bNoForeignSpread;
}
inline void GameCore::Unit::Religion::SetConvertsBarbarians(bool bNewValue) {
    this->m_bConvertsBarbarians = bNewValue;
}
inline void GameCore::Unit::Religion::SetNoForeignSpread(bool bNewValue) {
    this->m_bNoForeignSpread = bNewValue;
}
inline bool GameCore::Unit::Religion::IsConvertsBarbarians() const {
    return m_bConvertsBarbarians;
}
namespace GameCore::Unit {
inline int Religion::GetSpreadCharges() const {
    return m_iSpreadCharges;
}
}
namespace GameCore::Unit {
inline int Religion::GetEvictPercent() const {
    return m_iEvictPercent;
}
}
namespace GameCore::Unit {
inline void Religion::ChangeEvictPercent(int iDelta) {
    m_iEvictPercent += iDelta;
}
}
namespace GameCore::Unit {
inline void Religion::ChangeForeignSpreadModifier(int iDelta) {
    m_iForeignSpreadModifier += iDelta;
}
}
namespace GameCore::Unit {
inline void Religion::SetInitiationYield(YieldTypes eYield) {
    m_eInitiationYield = eYield;
}
}
namespace GameCore::Unit {
inline void Religion::SetInitiationAmount(int iNewValue) {
    m_iInitiationAmount = iNewValue;
}
}
namespace GameCore::Unit {
inline void Religion::AddLandVictorySpread() {
    ++m_iLandVictorySpread;
}
}
namespace GameCore::Unit {
inline void Religion::RemoveLandVictorySpread() {
    --m_iLandVictorySpread;
}
}
namespace GameCore::Unit {
inline void Religion::ChangeNWDeferredCharges(int iChange) {
    m_iNWDeferredCharges += iChange;
}
}
namespace GameCore::Unit {
inline void Religion::SetRelicUponDeath(RelicSource eSource) {
    m_eRelicSource = eSource;
}
}
namespace GameCore::Unit {
inline void Religion::ChangeDistrictFaithOnPlunder(int bNewValue) {
    m_iPlunderDistrictFaithYield += bNewValue;
}
}
namespace GameCore::Unit {
inline void Religion::ChangeImprovementFaithOnPlunder(int bNewValue) {
    m_iPlunderImprovementFaithYield += bNewValue;
}
}
namespace GameCore::Unit {
inline RelicSource Religion::IsRelicUponDeath() const {
    return m_eRelicSource;
}
}
namespace GameCore::Unit {
inline bool Religion::IsLandVictorySpread() const {
    return m_iLandVictorySpread > 0;
}
}
namespace GameCore::Unit {
inline int Religion::GetNWDeferredCharges() const {
    return m_iNWDeferredCharges;
}
}
namespace GameCore::Unit {
inline void Religion::ChangeReligiousStrength(int iChange) {
    m_iReligiousStrength += iChange;
}
}
namespace GameCore::Unit {
inline void Religion::SetEvictPercent(int iNewValue) {
    m_iEvictPercent = iNewValue;
}
}
namespace GameCore::Unit {
inline int Religion::GetForeignSpreadModifier() const {
    return m_iForeignSpreadModifier;
}
}
namespace GameCore::Unit {
inline void Religion::SetForeignSpreadModifier(int iNewValue) {
    m_iForeignSpreadModifier = iNewValue;
}
}

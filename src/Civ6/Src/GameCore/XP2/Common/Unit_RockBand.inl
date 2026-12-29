#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueDistrict(DistrictTypes eDistrict) const {
    return m_aiModifiedTourismBombValueDistrict[static_cast<int>(eDistrict)];
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedRockbandLevelImprovement(ImprovementTypes eImprovement) const {
    return m_aiModifiedRockbandLevelImprovement[static_cast<int>(eImprovement)];
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedRockbandLevelNationaPark() const {
    return m_iModifiedRockbandLevelNationalPark;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedRockbandLevelNaturalWonder() const {
    return m_iModifiedRockbandLevelNaturalWonder;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedRockbandLevelDistrict(DistrictTypes eDistrict, int iAmount) {
    m_aiModifiedRockbandLevelDistrict[static_cast<int>(eDistrict)] += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedRockbandLevelImprovement(ImprovementTypes eImprovement, int iAmount) {
    m_aiModifiedRockbandLevelImprovement[static_cast<int>(eImprovement)] += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedRockbandLevelNationalPark(int iAmount) {
    m_iModifiedRockbandLevelNationalPark += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedRockbandLevelNaturalWonder(int iAmount) {
    m_iModifiedRockbandLevelNaturalWonder += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueTargetPeace(int iAmount) {
    m_iModifiedTourismBombValueTargetPeace += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::AddTourismBombCityConvertCity() {
    ++m_iModifiedTourismBombConvertCity;
}
}
namespace GameCore::Unit {
inline void RockBand::RemoveTourismBombCityConvertCity() {
    --m_iModifiedTourismBombConvertCity;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueDistrict(DistrictTypes eDistrict, int iAmount) {
    m_aiModifiedTourismBombValueDistrict[static_cast<int>(eDistrict)] += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueNationalPark(int iAmount) {
    m_iModifiedTourismBombValueNationalPark += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueNaturalWonder(int iAmount) {
    m_iModifiedTourismBombValueNaturalWonder += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombPlayerRange(int iAmount) {
    m_iModifiedTourismBombPlayerRange += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueAtRange(int iAmount) {
    m_iModifiedTourismBombValueAtRange += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueImprovement(ImprovementTypes eImprovement, int iAmount) {
    m_aiModifiedTourismBombValueImprovement[static_cast<int>(eImprovement)] += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangePostTourismBombForeignLoyalty(int iDelta) {
    m_iPostTourismBombForeignLoyalty += iDelta;
}
}
namespace GameCore::Unit {
inline int RockBand::GetLevel() const {
    return m_iLevel;
}
}
namespace GameCore::Unit {
inline bool RockBand::IsMaxLevel() const {
    return m_bMaxLevel;
}
}
namespace GameCore::Unit {
inline bool RockBand::IsMaxPromotions() const {
    return m_bMaxPromotions;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueImprovement(ImprovementTypes eImprovement) const {
    return m_aiModifiedTourismBombValueImprovement[static_cast<int>(eImprovement)];
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueNationalPark() const {
    return m_iModifiedTourismBombValueNationalPark;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueNaturalWonder() const {
    return m_iModifiedTourismBombValueNaturalWonder;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeAlbumSales(int iChange) {
    m_iAlbumSales += iChange;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeLevel(int iChange) {
    m_iLevel += iChange;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeMaxLevel(bool bNewValue) {
    m_bMaxLevel = bNewValue;
}
}
namespace GameCore::Unit {
inline int RockBand::GetPostTourismBombForeignLoyalty() const {
    return m_iPostTourismBombForeignLoyalty;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombPlayerRange() const {
    return m_iModifiedTourismBombPlayerRange;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueAtRange() const {
    return m_iModifiedTourismBombValueAtRange;
}
}
namespace GameCore::Unit {
inline bool RockBand::IsTourismBombConvertCity() const {
    return m_iModifiedTourismBombConvertCity > 0;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedRockbandLevelDistrict(DistrictTypes eDistrict) const {
    return m_aiModifiedRockbandLevelDistrict[static_cast<int>(eDistrict)];
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeMaxPromotions(bool bNewValue) {
    m_bMaxPromotions = bNewValue;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueTargetPeace() const {
    return m_iModifiedTourismBombValueTargetPeace;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedYieldPerTourismBomb(YieldTypes eYield, int iDelta) {
    m_aModifiedYieldPerTourismBomb.edit()[static_cast<int>(eYield)] += iDelta;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedYieldPerTourismBomb(YieldTypes eYield) const {
    return m_aModifiedYieldPerTourismBomb.get()[static_cast<int>(eYield)];
}
}

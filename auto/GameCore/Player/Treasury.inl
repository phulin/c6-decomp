#pragma once
#include "GameCore/Player/Treasury.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Treasury.inl"
#include "FixedPointT.inl"
namespace GameCore::Player {
inline void Treasury::ChangeGoldDispersalForImprovement(GameCore::ImprovementTypes improvement, GameCore::FixedPoint delta) {
    m_axGoldDispersalChange.edit()[static_cast<long long>(improvement)] += delta;
}
}
namespace GameCore::Player {
inline void Treasury::ChangeGoldRateChange(GameCore::FixedPoint xDelta) {
    SetGoldRateChange(GetGoldRateChange() + xDelta);
}
}
namespace GameCore::Player {
inline void Treasury::ChangeGoldInterestPercent(GameCore::FixedPoint xPercent) {
    m_xGoldInterestPercent = m_xGoldInterestPercent.get() + xPercent;
    if (m_xGoldInterestPercent.get() >= FixedPointT<8>{0}) return;
    m_xGoldInterestPercent.edit() = 0;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Treasury::GetLastIncomeExcludingTrade() const {
    return m_xCachedNetIncomeExcludingTrade.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Treasury::GetGoldBalance() const {
    return m_xGoldBalance.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Treasury::GetLastIncome() const {
    return m_xCachedNetIncome.get();
}
}
namespace GameCore::Player {
inline void Treasury::ChangeUnitUpgradeDiscountPercent(int iDelta) {
    SetUnitUpgradeDiscountPercent(m_iUnitUpgradeDiscountPercent.get() + iDelta);
}
}
namespace GameCore::Player {
inline void Treasury::ChangeMaintDiscountPerUnit(int iDelta) {
    SetMaintDiscountPerUnit(m_iMaintDiscountPerUnit.get() + iDelta);
}
}
namespace GameCore::Player {
inline void Treasury::ChangeMaintDiscountPerWMDModifier(int iDelta) {
    m_iMaintDiscountPerWMDModifier = m_iMaintDiscountPerWMDModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Treasury::ChangeLeviedUnitUpgradeDiscountPercent(int iDelta) {
    SetLeviedUnitUpgradeDiscountPercent(m_iLeviedUnitUpgradeDiscountPercent.get() + iDelta);
}
}
namespace GameCore::Player {
inline int Treasury::GetBankruptcyAmenities() const {
    return m_iBankruptcyAmenities.get();
}
}
namespace GameCore::Player {
inline int Treasury::GetUnitUpgradeDiscountPercent() const {
    return m_iUnitUpgradeDiscountPercent.get();
}
}
namespace GameCore::Player {
inline int Treasury::GetLeviedUnitUpgradeDiscountPercent() const {
    return m_iLeviedUnitUpgradeDiscountPercent.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Treasury::GetGoldDispersalForImprovmenet(GameCore::ImprovementTypes improvement) const {
    return m_axGoldDispersalChange.get().at(static_cast<size_t>(improvement));
}
}

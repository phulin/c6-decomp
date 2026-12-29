#pragma once
#include "GameCore/Player/Treasury.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Treasury.inl"
#include "FixedPointT.inl"
namespace GameCore::Player {
inline void Treasury::ChangeGoldDispersalForImprovement(GameCore::ImprovementTypes improvement, GameCore::FixedPoint delta) {
    m_axGoldDispersalChange.edit()[static_cast<std::int64_t>(improvement)] += delta;
}
}
namespace GameCore::Player {
inline void Treasury::ChangeGoldRateChange(GameCore::FixedPoint xDelta) {
    SetGoldRateChange(GetGoldRateChange() + xDelta);
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Treasury::ChangeGoldInterestPercent(GameCore::FixedPoint xPercent) {
    m_xGoldInterestPercent += xPercent;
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
    m_iMaintDiscountPerWMDModifier += iDelta;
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
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
namespace GameCore::Player {
inline GameCore::Player::Instance & Treasury::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void Treasury::SetUnitUpgradeDiscountPercent(int iNewValue) {
    m_iUnitUpgradeDiscountPercent.edit() = iNewValue;
}
}
namespace GameCore::Player {
inline void Treasury::SetMaintDiscountPerUnit(int iNewValue) {
    m_iMaintDiscountPerUnit.edit() = iNewValue;
}
}
namespace GameCore::Player {
inline void Treasury::SetLeviedUnitUpgradeDiscountPercent(int iNewValue) {
    m_iLeviedUnitUpgradeDiscountPercent.edit() = iNewValue;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Treasury::GetGoldRateChange() const {
    return m_xGoldRateChange.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Treasury::GetGoldInterestPercent() const {
    return m_xGoldInterestPercent.get();
}
}

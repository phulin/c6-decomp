#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b9c7f0
const GameCore::Player::Instance & Treasury::GetPlayer() const {
    return *m_pPlayer;
}

GameCore::Player::Instance & Treasury::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "GameAttribute.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "TrackedValue.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b99a40
Treasury::~Treasury() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x206f350
GameCore::FixedPoint Treasury::GetLastIncomeExcludingTrade() const {
    return m_xCachedNetIncomeExcludingTrade.get();
}

// Linux XP2 RVA 0x206f700
GameCore::FixedPoint Treasury::GetGoldBalance() const {
    return m_xGoldBalance.get();
}

// Linux XP2 RVA 0x20a8d60
GameCore::FixedPoint Treasury::GetLastIncome() const {
    return m_xCachedNetIncome.get();
}

// Linux XP2 RVA 0x20a8db0
int Treasury::GetMaintDiscountPerUnit() const {
    return m_iMaintDiscountPerUnit.get();
}

// Linux XP2 RVA 0x2421c20
void Treasury::ChangeUnitUpgradeDiscountPercent(int iDelta) {
    SetUnitUpgradeDiscountPercent(m_iUnitUpgradeDiscountPercent.get() + iDelta);
}

// Linux XP2 RVA 0x2422c10
void Treasury::ChangeMaintDiscountPerUnit(int iDelta) {
    SetMaintDiscountPerUnit(m_iMaintDiscountPerUnit.get() + iDelta);
}

// Linux XP2 RVA 0x24290c0
void Treasury::ChangeMaintDiscountPerWMDModifier(int iDelta) {
    m_iMaintDiscountPerWMDModifier = m_iMaintDiscountPerWMDModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242c520
void Treasury::ChangeLeviedUnitUpgradeDiscountPercent(int iDelta) {
    SetLeviedUnitUpgradeDiscountPercent(m_iLeviedUnitUpgradeDiscountPercent.get() + iDelta);
}

// Linux XP2 RVA 0x243b490
void Treasury::SetUnitUpgradeDiscountPercent(int iNewValue) {
    m_iUnitUpgradeDiscountPercent.edit() = iNewValue;
}

// Linux XP2 RVA 0x243b960
void Treasury::SetMaintDiscountPerUnit(int iNewValue) {
    m_iMaintDiscountPerUnit.edit() = iNewValue;
}

// Linux XP2 RVA 0x243ce10
void Treasury::SetLeviedUnitUpgradeDiscountPercent(int iNewValue) {
    m_iLeviedUnitUpgradeDiscountPercent.edit() = iNewValue;
}

// Linux XP2 RVA 0x271a2d0
int Treasury::GetBankruptcyAmenities() const {
    return m_iBankruptcyAmenities.get();
}

// Linux XP2 RVA 0x2b3d410
GameCore::FixedPoint Treasury::GetGoldRateChange() const {
    return m_xGoldRateChange.get();
}

// Linux XP2 RVA 0x2b9c960
GameCore::FixedPoint Treasury::GetGoldInterestPercent() const {
    return m_xGoldInterestPercent.get();
}

// Linux XP2 RVA 0x2b9cdc0
int Treasury::GetMaintDiscountPerWMDModifier() const {
    return m_iMaintDiscountPerWMDModifier.get();
}

// Linux XP2 RVA 0x2bf5460
int Treasury::GetUnitUpgradeDiscountPercent() const {
    return m_iUnitUpgradeDiscountPercent.get();
}

// Linux XP2 RVA 0x2bf5480
int Treasury::GetLeviedUnitUpgradeDiscountPercent() const {
    return m_iLeviedUnitUpgradeDiscountPercent.get();
}

// Linux XP2 RVA 0x263dad0
GameCore::FixedPoint Treasury::GetGoldDispersalForImprovmenet(GameCore::ImprovementTypes improvement) const {
    return m_axGoldDispersalChange.get().at(static_cast<size_t>(improvement));
}

} // namespace GameCore::Player

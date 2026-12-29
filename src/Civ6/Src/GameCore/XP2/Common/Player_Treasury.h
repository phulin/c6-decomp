#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class GameAttribute;
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
class TrackedValue;

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player { class Treasury; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Treasury &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Treasury &);
}

namespace GameCore::Player {

class Treasury {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Treasury &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Treasury &);
    FAutoArchiveClassContainer<GameCore::Player::Treasury> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury> m_xGoldBalance;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury> m_xGoldRateChange;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury> m_xCachedNetIncome;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury> m_xGoldInterestPercent;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury> m_xCachedNetIncomeExcludingTrade;
    FAutoVariable<int, GameCore::Player::Treasury> m_iBankruptcyAmenities;
    FAutoVariable<int, GameCore::Player::Treasury> m_iMaintDiscountPerUnit;
    FAutoVariable<int, GameCore::Player::Treasury> m_iUnitUpgradeDiscountPercent;
    FAutoVariable<int, GameCore::Player::Treasury> m_iMaintDiscountPerWMDModifier;
    FAutoVariable<int, GameCore::Player::Treasury> m_iLeviedUnitUpgradeDiscountPercent;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Treasury> m_axGoldDispersalChange;
    FAutoVariable<::Types::Vector<std::pair<unsigned int, unsigned int>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Treasury> m_aiGoldDiplomaticDeals;
public:
    // XP2 declaration 0x2b99570
    Treasury(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b99a40
    ~Treasury();
    // XP2 declaration 0x2b99af0
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b99cf0
    void Uninitialize();
    // XP2 declaration 0x2b99b90
    void Reset();
    // XP2 declaration 0x2b9c7f0
    const GameCore::Player::Instance & GetPlayer() const;
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2b99d30
    void DoTaxForGold();
    // XP2 declaration 0x2b99ee0
    GameCore::FixedPoint ApplySiphonLosses();
    // XP2 declaration 0x2b9a450
    GameAttribute CalculateGoldYield(bool bIncludeSteps) const;
    // XP2 declaration 0x2b9a0c0
    GameCore::FixedPoint CalculateGoldYieldExcludingTrade();
    // XP2 declaration 0x2b99e90
    GameCore::FixedPoint GetGoldYield() const;
    // XP2 declaration 0x20a8d60
    GameCore::FixedPoint GetLastIncome() const;
    // XP2 declaration 0x2b3d410
    GameCore::FixedPoint GetGoldRateChange() const;
    // XP2 declaration 0x206f350
    GameCore::FixedPoint GetLastIncomeExcludingTrade() const;
    // XP2 declaration 0x2b35590
    void ChangeGoldRateChange(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2b9ac30
    void SetGoldRateChange(GameCore::FixedPoint xNewValue);
    // XP2 declaration 0x206f700
    GameCore::FixedPoint GetGoldBalance() const;
    // XP2 declaration 0x2b9a240
    void ChangeGoldBalance(GameCore::FixedPoint iDelta);
    // XP2 declaration 0x2b9ad80
    void MultiplyGoldBalance(GameCore::FixedPoint iDelta);
    // XP2 declaration 0x2b9a3a0
    void SetGoldBalance(GameCore::FixedPoint xNewValue);
    // XP2 declaration 0x2b9c960
    GameCore::FixedPoint GetGoldInterestPercent() const;
    // XP2 declaration 0x2b9ad00
    void ChangeGoldInterestPercent(GameCore::FixedPoint xPercent);
    // XP2 declaration 0x271a2d0
    int GetBankruptcyAmenities() const;
    // XP2 declaration 0x2b9a280
    void ApplyBankruptcyPenalties();
    // XP2 declaration 0x2b9ae00
    void DisbandUnit();
    // XP2 declaration 0x24212f0
    void ChangeGoldDispersalForImprovement(GameCore::ImprovementTypes improvement, GameCore::FixedPoint delta);
    // XP2 declaration 0x263dad0
    GameCore::FixedPoint GetGoldDispersalForImprovmenet(GameCore::ImprovementTypes improvement) const;
    // XP2 declaration 0x2b9b140
    void ChangeGoldDiplomaticDeal(uint dealId, uint dealItemId, bool addDeal);
    // XP2 declaration 0x2b9b1f0
    bool CanAffordUnit(uint uiCityID, GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eFormation) const;
    // XP2 declaration 0x2b9b270
    bool CanAffordBuilding(uint uiCityID, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2b9b2f0
    bool CanAffordPlot(uint uiCityID, GameCore::PlotCoord & location) const;
    // XP2 declaration 0x2b9b380
    bool CanAffordDistrict(uint uiCityID, GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2b9b400
    GameAttribute CalculateTotalMaintenance(bool bIncludeSteps) const;
    // XP2 declaration 0x2b9a070
    GameCore::FixedPoint GetTotalMaintenance() const;
    // XP2 declaration 0x2b9b6d0
    TrackedValue CalculateMaintenanceFromCities(bool bIncludeSteps) const;
    // XP2 declaration 0x2b9be00
    TrackedValue CalculateBuildingMaintenance(bool bIncludeSteps) const;
    // XP2 declaration 0x2b9c120
    int GetBuildingMaintenance() const;
    // XP2 declaration 0x2b9c180
    TrackedValue CalculateDistrictMaintenance(bool bIncludeSteps) const;
    // XP2 declaration 0x2b9c2b0
    int GetDistrictMaintenance() const;
    // XP2 declaration 0x2b9b940
    TrackedValue CalculateUnitMaintenance(bool bIncludeSteps) const;
    // XP2 declaration 0x2b9c310
    int GetUnitMaintenance() const;
    // XP2 declaration 0x2b9bc60
    TrackedValue CalculateWMDMaintenance(bool bIncludeSteps) const;
    // XP2 declaration 0x2b9c370
    int GetWMDMaintenance() const;
    // XP2 declaration 0x2b9cdc0
    int GetMaintDiscountPerWMDModifier() const;
    // XP2 declaration 0x24290c0
    void ChangeMaintDiscountPerWMDModifier(int iDelta);
    // XP2 declaration 0x20a8db0
    int GetMaintDiscountPerUnit() const;
    // XP2 declaration 0x2422c10
    void ChangeMaintDiscountPerUnit(int iDelta);
    // XP2 declaration 0x243b960
    void SetMaintDiscountPerUnit(int iNewValue);
    // XP2 declaration 0x2bf5460
    int GetUnitUpgradeDiscountPercent() const;
    // XP2 declaration 0x2421c20
    void ChangeUnitUpgradeDiscountPercent(int iDelta);
    // XP2 declaration 0x243b490
    void SetUnitUpgradeDiscountPercent(int iNewValue);
    // XP2 declaration 0x2bf5480
    int GetLeviedUnitUpgradeDiscountPercent() const;
    // XP2 declaration 0x243ce10
    void SetLeviedUnitUpgradeDiscountPercent(int iNewValue);
    // XP2 declaration 0x242c520
    void ChangeLeviedUnitUpgradeDiscountPercent(int iDelta);
};

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b9cdc0
inline int Treasury::GetMaintDiscountPerWMDModifier() const {
    return m_iMaintDiscountPerWMDModifier.get();
}

// Linux XP2 RVA 0x2b9c7f0
inline const GameCore::Player::Instance & Treasury::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player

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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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

namespace GameCore::Player {

// Linux XP2 RVA 0x20a8db0
inline int Treasury::GetMaintDiscountPerUnit() const {
    return m_iMaintDiscountPerUnit.get();
}

} // namespace GameCore::Player

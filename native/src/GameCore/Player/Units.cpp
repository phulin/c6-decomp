#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/Units.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include <EASTL/algorithm.h>
#include <algorithm>
#include <utility>

#include "GameCore/Unit/Placement.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance * Units::Find(GameCore::IDType id) const { return m_kUnits.Find(id); }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe4da0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::begin() {
    return m_kUnits.begin();
}

// Linux XP2 RVA 0x1fe4db0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::end() {
    return m_kUnits.end();
}

// Linux XP2 RVA 0x2036bb0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return m_kUnits.begin();
}

// Linux XP2 RVA 0x2036bc0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return m_kUnits.end();
}

// Linux XP2 RVA 0x20bd020
const GameCore::Player::Units::UnitList & Units::GetList() const {
    return m_kUnits;
}

// Linux XP2 RVA 0x24230f0
void Units::ChangeExtraSpreadCharges(int iChange) {
    m_iExtraSpreadCharges = m_iExtraSpreadCharges.get() + iChange;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2d9e7a0
bool GameCore::Player::Units::IsSettlingDisabled() const { return m_bNoSettlingCities.get(); }

// Linux XP2 RVA 0x2bf55a0
bool GameCore::Player::Units::IsNoForeignHeal() const { return m_bNoForeignHeal.get(); }

// Linux XP2 RVA 0x2bf55b0
bool GameCore::Player::Units::IsNoNeutralHeal() const { return m_bNoNeutralHeal.get(); }

// Linux XP2 RVA 0x2705c80
GameCore::YieldTypes GameCore::Player::Units::GetBannedProductionYield() const { return m_eBannedProductionYield.get(); }

// Linux XP2 RVA 0x285f7c0
GameCore::YieldTypes GameCore::Player::Units::GetFavoredProductionYield() const { return m_eFavoredProductionYield.get(); }

// Linux XP2 RVA 0x2c2c380
int GameCore::Player::Units::GetEmbarkedMovementModifier() const { return m_iEmbarkedMovementModifier.get(); }

// Linux XP2 RVA 0x2c45830
int GameCore::Player::Units::GetRockBandAlbumSalesModifier() const { return m_iRockBandAlbumSalesModifier.get(); }

// Linux XP2 RVA 0x24254a0
uint GameCore::Player::Units::GetPeakUnits() const { return m_uiPeakUnits; }

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe4ee0
uint Units::GetCount() const {
    return m_kUnits.Size();
}

// Linux XP2 RVA 0x24287a0
void Units::SetNoForeignHeal(bool bNewValue) {
    m_bNoForeignHeal = bNewValue;
}

// Linux XP2 RVA 0x24287c0
void Units::SetNoNeutralHeal(bool bNewValue) {
    m_bNoNeutralHeal = bNewValue;
}

// Linux XP2 RVA 0x2428830
void Units::SetSettlingDisabled(bool bNewValue) {
    m_bNoSettlingCities = bNewValue;
}

// Linux XP2 RVA 0x242c1e0
void Units::SetFavoredProductionYield(YieldTypes eNewYield) {
    m_eFavoredProductionYield = eNewYield;
}

// Linux XP2 RVA 0x2429640
void Units::SetBuildDisabled(UnitTypes eUnit, bool bNewValue) {
    m_bUnitBuildDisabled.edit()[static_cast<int>(eUnit)] = bNewValue;
}

// Linux XP2 RVA 0x285f7d0
FixedPoint Units::GetFavoredProductionYieldModifier() const {
    return m_xFavoredProductionModifier.get();
}

// Linux XP2 RVA 0x2c496a0
FixedPoint Units::GetUpgradeCostModifier() const {
    return m_xUpgradeCostModifier.get();
}

// Linux XP2 RVA 0x28e1160
bool Units::IsUpgradeMilitaryFormationOnCityConquest() const {
    return m_iUpgradeMilitaryFormationOnCityConquestCount.get() > 0;
}

// Linux XP2 RVA 0x21c1290
FixedPoint Units::GetUnitProductionMultiplier(UnitTypes eUnit) const {
    return m_axUnitProductionMultiplier.get()[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x21c12c0
int Units::GetExtraUnitCopy(UnitTypes eUnit) const {
    return m_aiExtraUnitCopy.get()[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2ba5960
int Units::GetCost(UnitTypes eUnit) const {
    return m_aCurrentUnitCost.get()[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2be2160
bool Units::GetEnableWallAttackWholeGamePromotionClass(UnitPromotionClassTypes ePromotionClass) const {
    return m_aiEnableWallAttackWholeGamePromotionClass.get()[static_cast<int>(ePromotionClass)] > 0;
}

// Linux XP2 RVA 0x2b74960
int Units::GetResourceDemandPerTurn(ResourceTypes eResource) const {
    return m_aiUnitFuelDemands.get()[static_cast<int>(eResource)];
}

// Linux XP2 RVA 0x242c200
void Units::ChangeFavoredProductionYieldModifier(int iDelta) {
    const FixedPoint delta(iDelta * 0.01f);
    FixedPoint result = m_xFavoredProductionModifier.get() + delta;
    m_xFavoredProductionModifier = std::move(result);
}

// Linux XP2 RVA 0x242ca60
void Units::ChangeUpgradeCostModifier(int iDelta) {
    const FixedPoint delta(iDelta * 0.01f);
    FixedPoint result = m_xUpgradeCostModifier.get() + delta;
    m_xUpgradeCostModifier = std::move(result);
}

// Linux XP2 RVA 0x2422f70
void Units::ChangeProductionModifier(UnitTypes eUnit, int iDelta) {
    m_axUnitProductionMultiplier.edit()[static_cast<int>(eUnit)] += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x2421070
void Units::ChangeExtraUnitCopy(UnitTypes eUnit, int iChange) {
    auto& copies = m_aiExtraUnitCopy.edit()[static_cast<int>(eUnit)];
    copies = static_cast<int>(static_cast<uint>(copies) + iChange);
}

// Linux XP2 RVA 0x242ce90
void Units::ChangeEnableWallAttackWholeGamePromotionClass(UnitPromotionClassTypes ePromotionClass, int iNewValue) {
    auto& count = m_aiEnableWallAttackWholeGamePromotionClass.edit()[static_cast<int>(ePromotionClass)];
    count = static_cast<int>(static_cast<uint>(count) + iNewValue);
}

// Linux XP2 RVA 0x2422550
void Units::ChangeExtraBuildCharges(UnitTypes eUnit, int iChange) {
    const auto& charges = m_aiExtraBuildCharges.get();
    const int size = static_cast<int>(charges.size());
    const int index = static_cast<int>(eUnit);
    if (index < 0 || index >= size) return;
    const int next = static_cast<int>(static_cast<uint>(charges[index]) + iChange);
    m_aiExtraBuildCharges.edit()[index] = next < 0 ? 0 : next;
}

// Linux XP2 RVA 0x2ba5680
int Units::GetNumUnitsOfType(UnitTypes eUnit) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if (it->GetType() == eUnit) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ba5e90
void Units::AddEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit != UnitTypes(-1)) m_aUnitEmbarkationPass.edit().push_back(eUnit);
}

// Linux XP2 RVA 0x2ba5ec0
void Units::RemoveEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit == UnitTypes(-1)) return;
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    for (auto unit : m_aUnitEmbarkationPass.get()) {
        if (!removed && unit == eUnit) removed = true;
        else kept.push_back(unit);
    }
    m_aUnitEmbarkationPass.edit() = kept;
}

// Linux XP2 RVA 0x2ba6230
void Units::AddUnlimitedPromotionChoiceUnitType(UnitTypes eUnit) {
    if (!UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) {
        m_kUnlimitedPromotionChoiceUnitTypes.edit().push_back(eUnit);
    }
}

// Linux XP2 RVA 0x2ba62e0
void Units::RemoveUnlimitedPromotionChoiceUnitType(UnitTypes eUnit) {
    if (!UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) return;
    auto& types = m_kUnlimitedPromotionChoiceUnitTypes;
    auto& entries = types.edit();
    auto first = types.edit().begin();
    auto removed = eastl::remove(first, types.edit().end(), eUnit);
    entries.erase(removed, types.edit().end());
}

// Linux XP2 RVA 0x2ba6680
bool Units::IsProposedPromotion(IDType iUnitID, UnitPromotionTypes ePromotion) const {
    const auto& promotions = m_ProposedPromotions.get();
    const auto found = eastl::find_if(promotions.begin(), promotions.end(),
        [&ePromotion, &iUnitID](const ProposedPromotion& row) {
            return row.m_iUnitID == iUnitID && row.m_ePromotion == ePromotion;
        });
    return found != promotions.end();
}

// Linux XP2 RVA 0x2ba68a0
void Units::SwapProposedPromotionUnitID(IDType iOldID, IDType iNewID) {
    for (auto& row : m_ProposedPromotions.edit()) {
        if (row.m_iUnitID == iOldID) row.m_iUnitID = iNewID;
    }
}

// Linux XP2 RVA 0x2ba6900
bool Units::HasProposedPromotions(IDType iID) const {
    for (const auto& row : m_ProposedPromotions.get()) {
        if (row.m_iUnitID == iID) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba6bf0
void Units::ChangeAddOnDistrictFounding(uint32 districtHash, uint32 unitHash, int iDelta) {
    m_aiAddOnDistrictFounding.edit()[districtHash][unitHash] += iDelta;
}

// Linux XP2 RVA 0x2ba6f70
bool Units::HasBasePromotion(UnitTypes eUnit, UnitPromotionTypes ePromotion) {
    for (const auto& row : m_BasePromotions.get()) {
        if (row.m_eUnit == eUnit && row.m_ePromotion == ePromotion) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba6fd0
void Units::AssignBasePromotionsToUnits() {
    if (!m_kUnits.Size()) return;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        const auto type = it->GetType();
        for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
            const auto entry = m_BasePromotions.edit()[i];
            if (entry.m_eUnit == type && entry.m_iCount > 0 &&
                !it->GetExperience().HasPromotion(entry.m_ePromotion)) {
                it->EditExperience().SetPromotion(entry.m_ePromotion);
            }
        }
    }
}

// Linux XP2 RVA 0x2ba71d0
void Units::AssignBasePromotions(Unit::Instance* pkUnit) {
    if (!pkUnit) return;
    const auto type = pkUnit->GetType();
    for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
        const auto entry = m_BasePromotions.edit()[i];
        if (entry.m_eUnit == type && entry.m_iCount > 0 &&
            !pkUnit->GetExperience().HasPromotion(entry.m_ePromotion)) {
            pkUnit->EditExperience().SetPromotion(entry.m_ePromotion);
        }
    }
}

// Linux XP2 RVA 0x2ba7290
uint Units::GetUnitIDs(Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}

// Linux XP2 RVA 0x2020c20
RecycledIDContainer<Unit::Instance, 8, 16>::iterator Units::Begin() {
    return m_kUnits.Begin();
}

// Linux XP2 RVA 0x2020c30
RecycledIDContainer<Unit::Instance, 8, 16>::iterator Units::End() {
    return m_kUnits.End();
}

// Linux XP2 RVA 0x2021450
RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator Units::Begin() const {
    return m_kUnits.Begin();
}

// Linux XP2 RVA 0x2021470
RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator Units::End() const {
    return m_kUnits.End();
}

// Linux XP2 RVA 0x2421000
void Units::ChangeEmbarkedMovementModifier(int iDelta) {
    m_iEmbarkedMovementModifier = static_cast<int>(
        static_cast<uint>(m_iEmbarkedMovementModifier.get()) + iDelta);
}

// Linux XP2 RVA 0x24282c0
void Units::ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange) {
    m_iUpgradeMilitaryFormationOnCityConquestCount = static_cast<int>(
        static_cast<uint>(m_iUpgradeMilitaryFormationOnCityConquestCount.get()) + iChange);
}

// Linux XP2 RVA 0x242c6f0
void Units::ChangeRockBandAlbumSalesModifier(int iDelta) {
    m_iRockBandAlbumSalesModifier = static_cast<int>(
        static_cast<uint>(m_iRockBandAlbumSalesModifier.get()) + iDelta);
}

// Linux XP2 RVA 0x242ce60
void Units::ChangeEnableWallAttackWholeGame(int iNewValue) {
    m_iEnableWallAttackWholeGame = static_cast<int>(
        static_cast<uint>(m_iEnableWallAttackWholeGame.get()) + iNewValue);
}

// Linux XP2 RVA 0x1fccc80
UnitTypes Units::GetBuildUnit(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index < 0 ? UnitTypes(-1) : m_unitBuildMap.get()[index];
}

// Linux XP2 RVA 0x21c10a0
bool Units::CanEverTrain(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index >= 0 && m_unitBuildMap.get()[index] == eUnit;
}

// Linux XP2 RVA 0x2ba5830
bool Units::FindFreePass(UnitTypes eUnit) const {
    const auto& entries = m_aUnitFreePass.get();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (*it == eUnit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba5e40
bool Units::HasEmbarkUnitPass(UnitTypes eUnit) const {
    for (auto type : m_aUnitEmbarkationPass.get()) {
        if (type == eUnit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba6270
bool Units::UnitTypeReceievesUnlimitedPromotionChoices(UnitTypes eUnit) {
    auto& types = m_kUnlimitedPromotionChoiceUnitTypes;
    auto first = types.edit().begin();
    auto found = eastl::find(first, types.edit().end(), eUnit);
    return found != types.edit().end();
}

// Linux XP2 RVA 0x2ba6950
CivicTypes Units::GetCorpsArmyUnlockCivic(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_eLandCorpsUnlockCivic.get();
        return m_eLandArmyUnlockCivic.get();
    }
    if (bCorps) return m_eNavalCorpsUnlockCivic.get();
    return m_eNavalArmyUnlockCivic.get();
}

// Linux XP2 RVA 0x2ba6990
void Units::SetCorpsArmyUnlockCivic(bool bLand, bool bCorps, CivicTypes eCivic) {
    if (bLand) {
        if (bCorps) m_eLandCorpsUnlockCivic = eCivic;
        else m_eLandArmyUnlockCivic = eCivic;
    } else if (bCorps) {
        m_eNavalCorpsUnlockCivic = eCivic;
    } else {
        m_eNavalArmyUnlockCivic = eCivic;
    }
}

// Linux XP2 RVA 0x2ba69d0
TechTypes Units::GetCorpsArmyUnlockTech(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_eLandCorpsUnlockTech.get();
        return m_eLandArmyUnlockTech.get();
    }
    if (bCorps) return m_eNavalCorpsUnlockTech.get();
    return m_eNavalArmyUnlockTech.get();
}

// Linux XP2 RVA 0x2ba6a10
void Units::SetCorpsArmyUnlockTech(bool bLand, bool bCorps, TechTypes eTech) {
    if (bLand) {
        if (bCorps) m_eLandCorpsUnlockTech = eTech;
        else m_eLandArmyUnlockTech = eTech;
    } else if (bCorps) {
        m_eNavalCorpsUnlockTech = eTech;
    } else {
        m_eNavalArmyUnlockTech = eTech;
    }
}

// Linux XP2 RVA 0x2ba6a50
void Units::SetModifiedArmyCorpsStrength(bool bLand, bool bCorps, int iAmount) {
    if (bLand) {
        if (bCorps) {
            m_iLandCorpsModifiedStrength = static_cast<int>(
                static_cast<uint>(m_iLandCorpsModifiedStrength.get()) + static_cast<uint>(iAmount));
        } else {
            m_iLandArmyModifiedStrength = static_cast<int>(
                static_cast<uint>(m_iLandArmyModifiedStrength.get()) + static_cast<uint>(iAmount));
        }
    } else if (bCorps) {
        m_iNavalCorpsModifiedStrength = static_cast<int>(
            static_cast<uint>(m_iNavalCorpsModifiedStrength.get()) + static_cast<uint>(iAmount));
    } else {
        m_iNavalArmyModifiedStrength = static_cast<int>(
            static_cast<uint>(m_iNavalArmyModifiedStrength.get()) + static_cast<uint>(iAmount));
    }
}

// Linux XP2 RVA 0x2ba6ab0
int Units::GetModifiedArmyCorpsStrength(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_iLandCorpsModifiedStrength.get();
        return m_iLandArmyModifiedStrength.get();
    }
    if (bCorps) return m_iNavalCorpsModifiedStrength.get();
    return m_iNavalArmyModifiedStrength.get();
}

// Linux XP2 RVA 0x21d5f00
int Units::GetExtraBuildCharges(UnitTypes eUnit) const {
    const auto& charges = m_aiExtraBuildCharges.get();
    const int size = static_cast<int>(charges.size());
    const int index = static_cast<int>(eUnit);
    return index >= 0 && index < size ? charges[index] : 0;
}

// Linux XP2 RVA 0x285fa00
bool Units::IsBuildDisabled(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index >= 0 ? m_bUnitBuildDisabled.get()[index] : false;
}

// Linux XP2 RVA 0x2ba54a0
Unit::Instance * Units::CreateAt(IDType listID) {
    return m_kUnits.AddAt(listID);
}

// Linux XP2 RVA 0x2ba5c00
void Units::RecomputeAllCosts() {
    for (const auto& unit : Definitions::GetUnitDefinitions()) {
        RecomputeCost(UnitTypes(unit->GetCollectionIndex()));
        RecomputeResourceCost(UnitTypes(unit->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2ba5b10
int Units::GetResourceCost(UnitTypes eUnit, MilitaryFormationTypes eMilitaryFormation) const {
    const int index = static_cast<int>(eUnit);
    uint cost = m_aiCurrentUnitResourceCost.get()[index];
    if (Definitions::GetUnitDefinitions().At(index)) {
        if (eMilitaryFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) cost *= 2;
        if (eMilitaryFormation == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) cost *= 3;
    }
    return static_cast<int>(cost);
}

// Linux XP2 RVA 0x2ba6160
int Units::GetNumUnitsFromCity(UnitTypes eUnitType, IDType cityID) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if (it->GetType() == eUnitType && it->GetArchaeology().GetHomeCityID() == cityID) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ba52c0
Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters,
                              const Unit::Placement::Parameters& placement) {
    auto* unit = Create(parameters);
    if (!unit) return nullptr;
    if (Unit::Placement::Set(unit, placement.m_kWhere, 1, 0)) return unit;
    Destroy(unit);
    return nullptr;
}

} // namespace GameCore::Player

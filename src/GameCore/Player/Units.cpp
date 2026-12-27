#include "GameCore/Unit/HeroAccess.inl"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Unit/IInstanceID.inl"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Utilities/WeightedVectorLifetime.inl"
#include "GameCore/Unit/EnvironmentalResistance.inl"
#include "GameCore/Unit/IInstance.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableArithmetic.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Units.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitPromotion.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/BuildQueue.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Unit/Instance.inl"
#include "Platform/Math.inl"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/WaterDamageParameters.inl"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include <EASTL/algorithm.h>
#include <EASTL/sort.h>
#include <algorithm>
#include <cstring>
#include <utility>
#include "fastdelegate/MakeDelegate.inl"

#include "GameCore/Unit/Placement.hpp"

namespace Types {
extern template const GameCore::UnitTypes& Vector<GameCore::UnitTypes, LinearAlloc::Default<1, 0>>::operator[](size_t) const;
extern template const bool& Vector<bool, LinearAlloc::Default<1, 0>>::operator[](size_t) const;
}

namespace Platform { int strcmp(const char*, const char*); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba2f90
Units::Units()
    : m_syncArchive(*this, AutoVariableString("Player::Units"), AutoVariable::GetSyncManager()),
      m_pkParent(),
      m_kUnits(),
      m_uiPeakUnits(0),
      m_kUnlimitedPromotionChoiceUnitTypes(AutoVariableString("m_kUnlimitedPromotionChoiceUnitTypes"), m_syncArchive),
      m_unitBuildMap(AutoVariableString("m_unitBuildMap"), m_syncArchive),
      m_bNoSettlingCities(AutoVariableString("m_bNoSettlingCities"), m_syncArchive),
      m_bNoForeignHeal(AutoVariableString("m_bNoForeignHeal"), m_syncArchive),
      m_bNoNeutralHeal(AutoVariableString("m_bNoNeutralHeal"), m_syncArchive),
      m_bUnitBuildDisabled(AutoVariableString("m_bUnitBuildDisabled"), m_syncArchive),
      m_aCurrentUnitCost(AutoVariableString("m_aCurrentUnitCost"), m_syncArchive),
      m_aiCurrentUnitResourceCost(AutoVariableString("m_aiCurrentUnitResourceCost"), m_syncArchive),
      m_axUnitProductionMultiplier(AutoVariableString("m_axUnitProductionMultiplier"), m_syncArchive),
      m_aiExtraUnitCopy(AutoVariableString("m_aiExtraUnitCopy"), m_syncArchive),
      m_aiEnableWallAttackWholeGamePromotionClass(
          AutoVariableString("m_aiEnableWallAttackWholeGamePromotionClass"), m_syncArchive),
      m_aUnitFreePass(AutoVariableString("m_aUnitFreePass"), m_syncArchive),
      m_aUnitEmbarkationPass(AutoVariableString("m_aUnitEmbarkationPass"), m_syncArchive),
      m_aiAddOnDistrictFounding(AutoVariableString("m_aiAddOnDistrictFounding"), m_syncArchive),
      m_iExtraBuildCharges(AutoVariableString("m_iExtraBuildCharges"), m_syncArchive, 0, false),
      m_aiExtraBuildCharges(AutoVariableString("m_aiExtraBuildCharges"), m_syncArchive),
      m_iExtraSpreadCharges(AutoVariableString("m_iExtraSpreadCharges"), m_syncArchive, 0, false),
      m_iEmbarkedMovementModifier(AutoVariableString("m_iEmbarkedMovementModifier"), m_syncArchive, 0, false),
      m_iUpgradeMilitaryFormationOnCityConquestCount(
          AutoVariableString("m_iUpgradeMilitaryFormationOnCityConquestCount"), m_syncArchive, 0, false),
      m_PromotionSelections(AutoVariableString("m_PromotionSelections"), m_syncArchive),
      m_ProposedPromotions(AutoVariableString("m_ProposedPromotions"), m_syncArchive),
      m_BasePromotions(AutoVariableString("m_BasePromotions"), m_syncArchive),
      m_eLandCorpsUnlockCivic(AutoVariableString("m_eLandCorpsUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eLandArmyUnlockCivic(AutoVariableString("m_eLandArmyUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eNavalCorpsUnlockCivic(AutoVariableString("m_eNavalCorpsUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eNavalArmyUnlockCivic(AutoVariableString("m_eNavalArmyUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eLandCorpsUnlockTech(AutoVariableString("m_eLandCorpsUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eLandArmyUnlockTech(AutoVariableString("m_eLandArmyUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eNavalCorpsUnlockTech(AutoVariableString("m_eNavalCorpsUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eNavalArmyUnlockTech(AutoVariableString("m_eNavalArmyUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_iLandCorpsModifiedStrength(AutoVariableString("m_iLandCorpsModifiedStrength"), m_syncArchive, 0, false),
      m_iLandArmyModifiedStrength(AutoVariableString("m_iLandArmyModifiedStrength"), m_syncArchive, 0, false),
      m_iNavalCorpsModifiedStrength(AutoVariableString("m_iNavalCorpsModifiedStrength"), m_syncArchive, 0, false),
      m_iNavalArmyModifiedStrength(AutoVariableString("m_iNavalArmyModifiedStrength"), m_syncArchive, 0, false),
      m_iEnableWallAttackWholeGame(AutoVariableString("m_iEnableWallAttackWholeGame"), m_syncArchive, 0, false),
      m_iRockBandAlbumSalesModifier(AutoVariableString("m_iRockBandAlbumSalesModifier"), m_syncArchive, 0, false),
      m_eBannedProductionYield(AutoVariableString("m_eBannedProductionYield"), m_syncArchive, YieldTypes(-1), false),
      m_eFavoredProductionYield(AutoVariableString("m_eFavoredProductionYield"), m_syncArchive, YieldTypes(-1), false),
      m_xFavoredProductionModifier(AutoVariableString("m_xFavoredProductionModifier"), m_syncArchive, FixedPoint(0), false),
      m_xUpgradeCostModifier(AutoVariableString("m_xUpgradeCostModifier"), m_syncArchive, FixedPoint(0), false),
      m_aiUnitFuelDemands(AutoVariableString("m_aiUnitFuelDemands"), m_syncArchive) {}

// Linux XP2 RVA 0x1fe4da0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::begin() {
    return m_kUnits.begin();
}

// Linux XP2 RVA 0x2ba40d0
Units::~Units() {
    Uninitialize();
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
    m_xFavoredProductionModifier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x242ca60
void Units::ChangeUpgradeCostModifier(int iDelta) {
    m_xUpgradeCostModifier += FixedPoint(iDelta * 0.01f);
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
            return row.m_ePromotion == ePromotion && row.m_iUnitID == iUnitID;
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

// Linux XP2 RVA 0x2ba5450
Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters,
                              int iX, int iY, const Unit::Placement::Parameters*) {
    auto* unit = Create(parameters);
    if (unit && !Unit::Placement::Set(unit, iX, iY, 1, 0)) {
        Destroy(unit);
        unit = nullptr;
    }
    return unit;
}

// Linux XP2 RVA 0x2ba4f30
Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters) {
    const auto* const unitReference =
        Definitions::GetUnitDefinitions().Find(parameters.m_eUnitTypeHash);
    if (!unitReference) return nullptr;

    Unit::Instance* unit = nullptr;
    IDType id = IDType(-1);
    if (parameters.m_uiID != IDType(-1)) {
        if (!m_kUnits.Find(parameters.m_uiID)) {
            unit = m_kUnits.AddAt(parameters.m_uiID);
            id = parameters.m_uiID;
        }
    } else {
        id = m_kUnits.Add(&unit);
    }

    if (unit) {
        PlayerTypes owner = m_pkParent->GetID();
        unit->m_id = id;
        unit->m_eOwner = owner;
        unit->m_eOriginalOwner = owner;
        unit->m_syncArchive.SetID(unit->GetComponentID().GetBits());

        if (!unit->Initialize(parameters, m_pkParent->IsScratch())) {
            m_kUnits.Remove(id);
            unit = nullptr;
        }
        if (unit) {
            m_uiPeakUnits = Platform::Max(m_uiPeakUnits, m_kUnits.Size());

            if (parameters.m_uiFormationID != static_cast<uint>(-1)) {
                auto* formation = m_pkParent->GetFormations().Find(parameters.m_uiFormationID);
                if (formation) formation->AddUnit(unit->GetID());
            }
            if (!unit->m_pkFormation) m_pkParent->EditFormations().Create(unit->GetID());
            if (unit->EditFormation()) unit->EditFormation()->RestoreMovement();

            if (!parameters.m_bDoNotName) {
                const auto& units = Definitions::GetUnitDefinitions();
                if ((units.At(static_cast<uint>(unit->GetType()))->IsSpy() ||
                     units.At(static_cast<uint>(unit->GetType()))->IsExtractsArtifacts()) &&
                    !m_pkParent->IsScratch()) {
                    auto random = fastdelegate::MakeDelegate(
                        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
                    unit->EditExperience().SetVeteranName(Unit::Experience::NameString(
                        m_pkParent->EditNameManager().GetNextCitizenName(
                            &random, static_cast<DiplomaticSourceTypes>(0))));
                }
            }
        }
    }

    auto* game = Context::Globals::GetGame();
    auto& createdSignal = game->GetSignals().OnUnitCreated;
    const auto* city = City::CManager::GetCity(parameters.m_CityID);
    createdSignal.Dispatch(unit, city);
    m_pkParent->GetSignals().OnUnitCreated.Dispatch(unit);
    return unit;
}

// Linux XP2 RVA 0x2ba5310
void Units::Destroy(Unit::Instance* unit) {
    if (!unit) return;

    if (!unit->IsDelayedDeath()) {
        unit->m_bDelayedDeath = true;
        Context::Globals::GetGame()->GetSignals().OnUnitDestroyed.Dispatch(unit);
    }

    const IDType unitID = unit->GetID();
    Unit::Placement::Remove(unit);
    auto* formation = unit->EditFormation();
    if (formation) {
        formation->RemoveUnit(unitID);
        if (formation->GetUnitCount() == 0) {
            m_pkParent->EditFormations().Destroy(formation);
        }
    }

    if (m_pkParent->IsHuman()) {
        auto* notification = static_cast<Reporting::Notification::PromoteUnit*>(
            Reporting::Notification::Manager::Edit().FindType(
                Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE, unit->GetOwner()));
        if (notification) {
            UnitID componentID = unit->GetComponentID();
            notification->RemovePromotableUnit(componentID);
        }
    }
    m_kUnits.Remove(unitID);
}

// Linux XP2 RVA 0x2ba54b0
void Units::DelayedDestroy(Unit::Instance* unit) {
    if (!unit || unit->m_bDelayedDeath.get()) return;

    unit->m_bDelayedDeath = true;
    Context::Globals::GetGame()->GetSignals().OnUnitDestroyed.Dispatch(unit);

    auto* formation = unit->EditFormation();
    if (formation && formation->GetUnitCount() >= 2) {
        formation->RemoveUnit(unit->GetID());
        m_pkParent->EditFormations().Create(unit->GetID());
    }
    (void)unit->GetID();
    Unit::Placement::Remove(unit);
}

// Linux XP2 RVA 0x2421ea0
void Units::ChangeFreePass(UnitTypes eBuildUnit) {
    m_aUnitFreePass.edit().push_back(eBuildUnit);
    SetCanEverTrain();
}

// Linux XP2 RVA 0x2ba4510
void Units::Uninitialize() {
    m_syncArchive.SetID(static_cast<uint>(-1));
    m_kUnits.Clear();
    m_aCurrentUnitCost.edit().clear();
    m_axUnitProductionMultiplier.edit().clear();
    m_aiExtraUnitCopy.edit().clear();
    m_aiExtraBuildCharges.edit().clear();
    m_aiEnableWallAttackWholeGamePromotionClass.edit().clear();
    m_aUnitFreePass.edit().clear();
    m_aUnitEmbarkationPass.edit().clear();
    m_aiCurrentUnitResourceCost.edit().clear();
    m_PromotionSelections.edit().clear();
    m_ProposedPromotions.edit().clear();
    m_aiUnitFuelDemands.edit().clear();
    m_BasePromotions.edit().clear();
}

// Linux XP2 RVA 0x2ba4620
void Units::Reset() {
    m_kUnits.Clear();
    SetCanEverTrain();

    const auto& units = Definitions::GetUnitDefinitions();
    const auto& unitPromotions = Definitions::GetUnitPromotionDefinitions();
    const auto& unitCommands = Definitions::GetUnitCommandDefinitions();
    const auto& promotionClasses = Definitions::GetUnitPromotionClassDefinitions();
    const auto& resources = Definitions::GetResourceDefinitions();
    m_bUnitBuildDisabled.edit().clear();
    m_bUnitBuildDisabled.edit().resize(units.GetCount(), false);
    m_bNoSettlingCities = false;
    m_bNoForeignHeal = false;
    m_bNoNeutralHeal = false;
    m_kUnlimitedPromotionChoiceUnitTypes.edit().clear();

    m_aCurrentUnitCost.edit().clear();
    m_aCurrentUnitCost.edit().resize(units.GetCount(), 0);
    m_aiCurrentUnitResourceCost.edit().clear();
    m_aiCurrentUnitResourceCost.edit().resize(units.GetCount(), 0);
    m_aiUnitFuelDemands.edit().clear();
    m_aiUnitFuelDemands.edit().resize(resources.GetCount(), 0);
    m_axUnitProductionMultiplier.edit().resize(units.GetCount(), FixedPoint(1));
    m_aiExtraUnitCopy.edit().resize(units.GetCount(), 0);
    m_aiExtraBuildCharges.edit().resize(units.GetCount(), 0);

    m_aUnitFreePass.edit().clear();
    m_aUnitEmbarkationPass.edit().clear();
    m_aiEnableWallAttackWholeGamePromotionClass.edit().resize(promotionClasses.GetCount(), 0);
    m_aUnitFreePass.edit().clear();
    m_aiAddOnDistrictFounding.edit().clear();
    m_PromotionSelections.edit().clear();
    m_ProposedPromotions.edit().clear();
    m_BasePromotions.edit().clear();

    m_iExtraBuildCharges = 0;
    m_iExtraSpreadCharges = 0;
    m_iEmbarkedMovementModifier = 0;
    m_iUpgradeMilitaryFormationOnCityConquestCount = 0;
    m_uiPeakUnits = 0;

    const auto* corpsCommand = unitCommands.Find(Utilities::MakeHash("UNITCOMMAND_FORM_CORPS"));
    if (corpsCommand) {
        if (const auto* civic = corpsCommand->GetPrereqCivicReference()) {
            m_eLandCorpsUnlockCivic = CivicTypes(civic->GetCollectionIndex());
            m_eNavalCorpsUnlockCivic = CivicTypes(civic->GetCollectionIndex());
        }
        if (const auto* tech = corpsCommand->GetPrereqTechReference()) {
            m_eLandCorpsUnlockTech = TechTypes(tech->GetCollectionIndex());
            m_eNavalCorpsUnlockTech = TechTypes(tech->GetCollectionIndex());
        }
    }
    const auto* armyCommand = unitCommands.Find(Utilities::MakeHash("UNITCOMMAND_FORM_ARMY"));
    if (armyCommand) {
        if (const auto* civic = armyCommand->GetPrereqCivicReference()) {
            m_eLandArmyUnlockCivic = CivicTypes(civic->GetCollectionIndex());
            m_eNavalArmyUnlockCivic = CivicTypes(civic->GetCollectionIndex());
        }
        if (const auto* tech = armyCommand->GetPrereqTechReference()) {
            m_eLandArmyUnlockTech = TechTypes(tech->GetCollectionIndex());
            m_eNavalArmyUnlockTech = TechTypes(tech->GetCollectionIndex());
        }
    }

    m_iLandCorpsModifiedStrength = 0;
    m_iNavalCorpsModifiedStrength = 0;
    m_iLandArmyModifiedStrength = 0;
    m_iNavalArmyModifiedStrength = 0;
    m_iEnableWallAttackWholeGame = 0;
    m_eBannedProductionYield = YieldTypes(-1);
    m_eFavoredProductionYield = YieldTypes(-1);
    m_xFavoredProductionModifier = FixedPoint(0);
    m_xUpgradeCostModifier = FixedPoint(0);

    for (auto* const& unit : units) {
        UnitTypes index = static_cast<UnitTypes>(unit->GetCollectionIndex());

        FixedPoint startingCostMultiplier(1);
        const auto* configuration = Context::Globals::GetConfiguration();
        const EraTypes startEra = Types::GetIndex(configuration->GetStartEra());
        if (startEra != EraTypes::NO_ERA) {
            FixedPoint productionRate(
                GameCore::Player::Initializer::GetProductionRate(*configuration));
            startingCostMultiplier = (FixedPoint(100) - productionRate) / FixedPoint(100);
        }
        int cost = Rules::Economic::Get().AdjustForGameSpeed(unit->GetCost());
        m_aCurrentUnitCost.edit()[static_cast<int>(index)] = (FixedPoint(cost) * startingCostMultiplier).AsInt();

        if (unit->GetNumRandomChoices() > 0) {
            for (auto* const& it : unitPromotions) {
                if (std::strcmp(it->GetPromotionClass(), unit->GetPromotionClass()) == 0) {
                    RandomPromotionSelection selection;
                    selection.m_ePromotion = UnitPromotionTypes(it->GetCollectionIndex());
                    selection.m_iTimesSelected = 0;
                    m_PromotionSelections.edit().push_back(selection);
                }
            }
        }
    }
    InitializeResourceCosts();
}

// Linux XP2 RVA 0x2ba4e90
void Units::Initialize(GameCore::Player::Instance* pkParent) {
    m_pkParent = pkParent;
    if (pkParent->IsParticipant()) {
        ComponentID componentID(m_pkParent->GetID(), 0, ComponentID::PLAYER_UNITS);
        m_syncArchive.SetID(componentID.GetBits());
    } else {
        m_syncArchive.SetID(static_cast<uint>(-1));
    }
    Reset();
}

// Linux XP2 RVA 0x2ba4dd0
void Units::InitializeResourceCosts() {
    const auto& units = Definitions::GetUnitDefinitions();
    auto it = units.begin();
    auto end = units.end();
    for (; it != end; ++it) {
        const int index = static_cast<int>((*it)->GetCollectionIndex());
        const auto* xp2 = Definitions::GetUnit_XP2Definitions().Find((*it)->GetTypeHash());
        int resourceCost = 0;
        if (xp2) {
            resourceCost = xp2->GetResourceCost();
            resourceCost = Rules::Economic::Get().AdjustForGameSpeed(resourceCost);
        }
        m_aiCurrentUnitResourceCost.edit()[index] = resourceCost;
    }
}

// Linux XP2 RVA 0x2ba5b60
int Units::RecomputeResourceCost(UnitTypes eUnit) {
    const int index = static_cast<int>(eUnit);
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(index));
    int resourceCost = 0;
    if (unit->GetStrategicResource()) {
        const auto* xp2 = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
        if (xp2) {
            const int baseCost = xp2->GetResourceCost();
            const int adjustedCost = Rules::Economic::Get().AdjustForGameSpeed(baseCost);
            if (baseCost <= 0) resourceCost = adjustedCost;
            else resourceCost = adjustedCost > 0 ? adjustedCost : 1;
        }
    }
    m_aiCurrentUnitResourceCost.edit()[static_cast<unsigned long long>(index)] = resourceCost;
    return resourceCost;
}

// Linux XP2 RVA 0x2ba5980
int Units::RecomputeCost(UnitTypes eUnit) {
    const Definition::UnitCollection& units = Definitions::GetUnitDefinitions();
    const Definition::UnitReference kUnitInfo = units.At(static_cast<uint>(eUnit));
    CostProgressionModels eModel = Definition::Utility::NameToCostProgressionModel(
        kUnitInfo->GetCostProgressionModelHash());
    int iBaseCost = units.At(static_cast<uint>(eUnit))->GetCost();
    int iUpdatedCost = iBaseCost;
    int iParam1 = kUnitInfo->GetCostProgressionParam1();

    switch (eModel) {
    case CostProgressionModels::COST_PROGRESSION_PREVIOUS_COPIES:
    case CostProgressionModels::COST_PROGRESSION_EXP_COPIES_PLUS_TECH: {
        int iData1 = m_pkParent->GetStats().GetNumUnitsConstructed(eUnit);
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
        break;
    }
    case CostProgressionModels::COST_PROGRESSION_CURRENT_COPIES: {
        int iData1 = m_pkParent->GetStats().GetNumUnitsOfType(
            eUnit, MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false, false);
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
        break;
    }
    case CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS: {
        int iData1 = std::max(m_pkParent->GetTechs().GetPercentCompleteAllTechs(),
                              m_pkParent->GetCulture().GetPercentCompleteAllCivics());
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
        break;
    }
    default:
        break;
    }

    iUpdatedCost = Rules::Economic::Get().AdjustForGameSpeed(iUpdatedCost);
    m_aCurrentUnitCost.edit()[static_cast<unsigned long long>(eUnit)] = iUpdatedCost;
    return iUpdatedCost;
}

// Linux XP2 RVA 0x2ba2a30
void Units::SetCanEverTrain() {
    const auto& units = Definitions::GetUnitDefinitions();
    m_unitBuildMap.edit().clear();
    auto& buildMap = m_unitBuildMap.edit();
    const uint unitCount = units.GetCount();
    const UnitTypes noUnit = static_cast<UnitTypes>(-1);
    buildMap.resize(unitCount, noUnit);

    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    const auto& playerConfiguration = configuration.GetPlayerConfiguration(
        static_cast<uint>(m_pkParent->GetID()));
    const auto civilizationType = playerConfiguration.GetCivilizationTypeID();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    auto civilizationLevelType = m_pkParent->GetLevel();
    const auto* civilizationLevel = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint>(civilizationLevelType));
    const auto& leaderConfiguration = configuration.GetPlayerConfiguration(
        static_cast<uint>(m_pkParent->GetID()));
    const auto leaderType = leaderConfiguration.GetLeaderTypeID();
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(leaderType));

    for (auto* const& unit : units) {
        if (FindFreePass(static_cast<UnitTypes>(unit->GetCollectionIndex()))) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = static_cast<UnitTypes>(unit->GetCollectionIndex());
            continue;
        }
        if (m_unitBuildMap.get()[unit->GetCollectionIndex()] != noUnit) continue;

        m_unitBuildMap.edit()[unit->GetCollectionIndex()] =
            static_cast<UnitTypes>(unit->GetCollectionIndex());
        switch (civilizationLevelType) {
        case CivilizationLevelTypes::CIVILIZATION_LEVEL_TRIBE: {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0x36816838u);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            }
            break;
        }
        case CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE: {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0xcfccbbbeu);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            }
            break;
        }
        case CivilizationLevelTypes::CIVILIZATION_LEVEL_FREE_CITIES: {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0xa536e7ceu);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            }
            break;
        }
        case CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV: {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0x29fc499u);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            }
            break;
        }
        default:
            break;
        }
        if (!unit->IsCanTrain()) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            continue;
        }
        if (unit->IsFoundCity() && civilizationLevel &&
            !civilizationLevel->IsCanFoundCities()) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            continue;
        }

        if (!unit->GetTraitReference()) continue;
        m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
        bool canBuild = m_pkParent->IsBarbarian() && unit->IsAllowBarbarians();
        if (civilization && !canBuild) {
            for (const auto& trait : civilization->GetTraitCollection()) {
                if (trait == unit->GetTraitReference()) {
                    canBuild = true;
                    break;
                }
            }
        }
        const auto* currentLeader = leader;
        while (!canBuild && currentLeader) {
            for (const auto& trait : currentLeader->GetTraitCollection()) {
                if (trait == unit->GetTraitReference()) {
                    canBuild = true;
                    break;
                }
            }
            currentLeader = currentLeader->GetInheritLeaderReference();
        }
        if (canBuild) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] =
                static_cast<UnitTypes>(unit->GetCollectionIndex());

            const auto& replaces = unit->GetReplacesCollection();
            for (const auto& replacement : replaces) {
                if (!replacement) continue;
                const auto* baseUnit = replacement->GetBaseUnitReference();
                if (baseUnit) {
                    const uint baseUnitIndex = baseUnit->GetCollectionIndex();
                    const auto replacementType = static_cast<UnitTypes>(unit->GetCollectionIndex());
                    m_unitBuildMap.edit()[baseUnitIndex] = replacementType;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance * Units::Find(GameCore::IDType id) const { return m_kUnits.Find(id); }

// Linux XP2 RVA 0x2ba5590
Unit::Instance* Units::Find(UnitTypes type) const {
    auto it = std::find_if(m_kUnits.Begin(), m_kUnits.End(), [&type](const Unit::Instance& unit) {
        return unit.GetType() == type;
    });
    if (it != m_kUnits.End()) return const_cast<Unit::Instance*>(&*it);
    return nullptr;
}

// Linux XP2 RVA 0x2ba5c70
bool Units::CanEmbark(UnitTypes eUnit) const {
    if (m_pkParent->IsBarbarian()) return false;
    if (Context::Globals::GetParameters()->UNLOCK_EMBARKATION() || HasEmbarkUnitPass(eUnit)) {
        return true;
    }

    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    if (!unit) return false;

    const auto& technologies = Definitions::GetTechnologyDefinitions();
    for (auto it = technologies.begin(); it != technologies.end(); ++it) {
        if (!m_pkParent->GetTechs().HasTech(TechTypes((*it)->GetCollectionIndex()))) continue;
        if ((*it)->IsEmbarkAll()) return true;
        if ((*it)->GetEmbarkUnitType() &&
            std::strcmp((*it)->GetEmbarkUnitType(), unit->GetUnitType()) == 0) return true;
    }

    const auto& civics = Definitions::GetCivicDefinitions();
    for (auto it = civics.begin(); it != civics.end(); ++it) {
        if (!m_pkParent->GetCulture().HasCivic(CivicTypes((*it)->GetCollectionIndex()))) continue;
        if ((*it)->IsEmbarkAll()) return true;
        if ((*it)->GetEmbarkUnitType() &&
            std::strcmp((*it)->GetEmbarkUnitType(), unit->GetUnitType()) == 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba5720
int Units::GetNumUnitsOfPromotionClass(const char* promotionClass) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        const char* unitPromotionClass = it->GetDefinition()->GetPromotionClass();
        if (!it->IsDelayedDeath() && unitPromotionClass &&
            Platform::strcmp(unitPromotionClass, promotionClass) == 0) {
            const MilitaryFormationTypes formationType = it->GetMilitaryFormation();
            if (formationType != MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
                if (formationType == MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                    count += 3;
                else
                    count += 1;
            } else {
                count += 2;
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x2ba5fa0
void Units::SetBannedProductionYield(YieldTypes eNewYield) {
    m_eBannedProductionYield = eNewYield;
    if (m_eBannedProductionYield == YieldTypes::OLD_YIELD_PRODUCTION) {
        auto& cities = m_pkParent->EditCities();
        auto it = cities.begin();
        auto end = cities.end();
        for (; it != end; ++it) {
            auto& city = *it;
            const UnitTypes unit = city.GetBuildQueue().GetCurrentProductionUnit();
            if (unit != UnitTypes(-1)) {
                const auto* definition = Definitions::GetUnitDefinitions().At(
                    static_cast<uint>(unit));
                if (Definition::Utility::NameToFormationClassType(
                        definition->GetFormationClassHash()) != FormationClassTypes(2)) {
                    city.EditBuildQueue().PopFront();
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2ba6af0
const UnitHashCountHashMap* Units::GetAddOnDistrictFounding(
    uint32 districtHash, uint32* foundDistrictHash) const {
    const auto& addOnDistrictFounding = m_aiAddOnDistrictFounding.get();
    auto found = addOnDistrictFounding.find(districtHash);
    if (found != addOnDistrictFounding.end()) {
        if (foundDistrictHash) *foundDistrictHash = districtHash;
        return &found->second;
    }
    const auto* districtReplace = Definitions::GetDistrictReplaceDefinitions().Find(districtHash);
    if (districtReplace) {
        const uint baseDistrictHash = Utilities::MakeHash(districtReplace->GetReplacesDistrictType());
        found = addOnDistrictFounding.find(baseDistrictHash);
        if (found != addOnDistrictFounding.end()) {
            if (foundDistrictHash) *foundDistrictHash = baseDistrictHash;
            return &found->second;
        }
    }
    if (foundDistrictHash) *foundDistrictHash = static_cast<uint32>(-1);
    return nullptr;
}

// Linux XP2 RVA 0x2ba60b0
void Units::ChangeExtraUnitCopyTag(std::string sTag, int iChange) {
    const auto& units = Definitions::GetUnitDefinitions();
    for (auto it = units.begin(); it != units.end(); ++it) {
        const uint unitHash = (*it)->GetTypeHash();
        const int unitIndex = static_cast<int>((*it)->GetCollectionIndex());
        auto* tags = Context::Globals::GetTags();
        if (tags->HasTag(unitHash, sTag)) {
            m_aiExtraUnitCopy.edit()[unitIndex] += iChange;
        }
    }
}

// Linux XP2 RVA 0x2ba6c30
uint Units::GetNextExtractingArchaeologistID() const {
    RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator it;
    it = Begin();
    const Unit::Instance* unit = nullptr;
    for (; it != End(); it++) {
        const Unit::Instance& currentUnit = *it;
        if (currentUnit.GetArchaeology().IsChoosingArtifact()) {
            unit = &currentUnit;
            break;
        }
    }
    return unit ? unit->GetID() : static_cast<uint>(-1);
}

// Linux XP2 RVA 0x2ba6d00
bool Units::ChangeBasePromotionCount(UnitTypes eUnit, UnitPromotionTypes ePromotion, int iDelta) {
    if (eUnit == UnitTypes(-1) || ePromotion == UnitPromotionTypes(-1)) return false;

    bool found = false;
    for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
        BasePromotion entry = m_BasePromotions.edit()[i];
        if (entry.m_eUnit == eUnit && entry.m_ePromotion == ePromotion) {
            entry.m_iCount += iDelta;
            found = true;
            if (entry.m_iCount <= 0) {
                m_BasePromotions.edit().erase(&entry);
                break;
            }
        }
    }

    if (iDelta > 0 && !found) {
        BasePromotion entry;
        entry.m_eUnit = eUnit;
        entry.m_ePromotion = ePromotion;
        entry.m_iCount = iDelta;
        m_BasePromotions.edit().push_back(entry);
        found = true;
    }
    return found;
}

// Linux XP2 RVA 0x2ba6e10
bool Units::AddRandomBasePromotion(UnitTypes eUnit) {
    if (eUnit == UnitTypes(-1)) return false;
    const Definition::Unit* unitDefinition = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(eUnit));
    const uint promotionClass = unitDefinition->GetPromotionClassHash();
    eastl::vector<UnitPromotionTypes, eastl::allocator> candidates;
    for (const auto* promotion : Definitions::GetUnitPromotionDefinitions()) {
        if (promotionClass == promotion->GetPromotionClassHash()) {
            if (!HasBasePromotion(eUnit, static_cast<UnitPromotionTypes>(
                    promotion->GetCollectionIndex()))) {
                candidates.push_back(static_cast<UnitPromotionTypes>(promotion->GetCollectionIndex()));
            }
        }
    }
    UnitPromotionTypes promotion = UnitPromotionTypes(-1);
    const int iNumPromotionsInClass = static_cast<int>(candidates.size());
    if (iNumPromotionsInClass > 0) {
        promotion = candidates[GameCore::Context::Globals::GetGame()->GetRandNum(
            static_cast<unsigned short>(iNumPromotionsInClass), "Random Base Promotion")];
    }
    const bool added = ChangeBasePromotionCount(eUnit, promotion, 1);
    if (added) AssignBasePromotionsToUnits();
    return added;
}

// Linux XP2 RVA 0x2ba6370
void Units::GenerateRandomPromotions(UnitTypes eUnit, IDType iUnitID) {
    const Definition::UnitCollection& units = Definitions::GetUnitDefinitions();
    auto random = fastdelegate::MakeDelegate(Context::Globals::GetGame(),
                                             &Game::Instance::GetRandNum);
    const auto* unit = units.At(static_cast<uint>(eUnit));
    const int numChoices = unit->GetNumRandomChoices();
    eastl::vector<UnitPromotionTypes, eastl::allocator> promotions;

    if (UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) {
        for (const auto& selection : m_PromotionSelections.get()) {
            if (Rules::Combat::Get().IsPromotionOfValidClass(eUnit, selection.m_ePromotion)) {
                promotions.push_back(selection.m_ePromotion);
            }
        }
    } else {
        Utilities::WeightedVector<RandomPromotionSelection, 20> weighted;
        for (const auto& selection : m_PromotionSelections.get()) {
            if (Rules::Combat::Get().IsPromotionOfValidClass(eUnit, selection.m_ePromotion)) {
                weighted.push_back(selection, 1);
            }
        }

        eastl::vector<RandomPromotionSelection, eastl::allocator> selected;
        while (weighted.size() != 0) {
            selected.push_back(weighted.RemoveAtRandom(&random, "Random Promotion"));
        }
        eastl::sort(selected.begin(), selected.end(),
                    [](RandomPromotionSelection a, RandomPromotionSelection b) {
                        return a.m_iTimesSelected < b.m_iTimesSelected;
                    });

        for (uint i = 0; promotions.size() < static_cast<uint>(numChoices) &&
                        i < selected.size(); ++i) {
            promotions.push_back(static_cast<UnitPromotionTypes>(selected[i].m_ePromotion));
        }
    }

    for (auto& promotion : promotions) {
        ProposedPromotion proposed;
        proposed.m_ePromotion = promotion;
        proposed.m_iUnitID = iUnitID;
        m_ProposedPromotions.edit().push_back(proposed);
    }
}

// Linux XP2 RVA 0x2ba6730
void Units::SetPromotionSelected(IDType iUnitID, UnitPromotionTypes ePromotion,
                                 bool bClearProposals) {
    auto found = eastl::find_if(m_PromotionSelections.edit().begin(),
                                m_PromotionSelections.edit().end(),
                                [&ePromotion](const RandomPromotionSelection& selection) {
                                    return selection.m_ePromotion == ePromotion;
                                });
    if (found != m_PromotionSelections.edit().end()) ++found->m_iTimesSelected;

    if (bClearProposals) {
        eastl::vector<ProposedPromotion, eastl::allocator> proposals = m_ProposedPromotions.get();
        m_ProposedPromotions.edit().clear();
        auto it = proposals.begin();
        const auto end = proposals.end();
        for (; it != end; ++it) {
            if (it->m_iUnitID != iUnitID) m_ProposedPromotions.edit().push_back(*it);
        }
    }
}

// Linux XP2 RVA 0x2ba7120
eastl::vector<UnitPromotionTypes, eastl::allocator> Units::GetUnitBasePromotions(UnitTypes eUnit) {
    eastl::vector<UnitPromotionTypes, eastl::allocator> result;
    if (eUnit != UnitTypes(-1) &&
        Definitions::GetUnitDefinitions().GetCount() > static_cast<uint>(eUnit)) {
        for (const auto promotion : m_BasePromotions.get()) {
            if (promotion.m_eUnit == eUnit) result.push_back(promotion.m_ePromotion);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2ba7290
uint Units::GetUnitIDs(Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}

// Linux XP2 RVA 0x2ba7360
void Units::DoTurnActivate() {
    Definitions::GetUnitDefinitions();
    const auto& resources = Definitions::GetResourceDefinitions();
    m_aiUnitFuelDemands.edit().clear();
    m_aiUnitFuelDemands.edit().resize(resources.GetCount(), 0);

    for (auto& unit : m_kUnits) {
        unit.m_bHiddenVisibilityForfeited = false;
        if (unit.GetIgnoreResourceMaintenance()) continue;

        const auto eUnit = unit.GetType();
        const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
        if (!pUnitInfo) continue;
        const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
        if (!pUnitXP2Info) continue;
        const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
        if (!fuel) continue;

        const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
        if (strategic) {
            m_aiUnitFuelDemands.edit()[strategic->GetCollectionIndex()] +=
                pUnitXP2Info->GetResourceMaintenanceAmount();
        }
    }

    Reporting::Event::BeginBlock(0x1153df52);
    if (m_pkParent->IsMajor()) {
        auto& kPlayerResources = Context::Globals::EditPlayer(m_pkParent->GetID()).EditResources();
        for (uint i = 0; i < m_aiUnitFuelDemands.get().size(); ++i) {
            const int iFuelDemand = m_aiUnitFuelDemands.get()[i];
            if (iFuelDemand <= 0) continue;

            const ResourceTypes eFuelType = static_cast<ResourceTypes>(i);
            const int availableFuel = kPlayerResources.GetResourceAmount(
                eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (iFuelDemand > availableFuel) {
                kPlayerResources.ChangeResourceAmount(
                    eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -availableFuel);
                Game::Climate::Manager::Edit().ConsumeResource(
                    m_pkParent->GetID(), eFuelType, availableFuel, ResourceUsageType::RESOURCE_USAGE_UNIT);

                const int iDeficit = iFuelDemand - availableFuel;
                const int iPercentDeficit = iDeficit * 100 / iFuelDemand;
                const FixedPoint xMaxReduction(
                    Context::Globals::GetParameters()->UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES());
                const FixedPoint xPercentDeficit(static_cast<float>(iPercentDeficit) * 0.01f);
                const FixedPoint xReduction = xPercentDeficit * xMaxReduction;

                for (auto& unit : m_kUnits) {
                    const auto eUnit = unit.GetType();
                    const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                    if (!pUnitInfo) continue;
                    const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
                    if (!pUnitXP2Info) continue;
                    const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
                    if (!fuel) continue;
                    const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
                    if (!strategic || strategic->GetCollectionIndex() != i) continue;

                    unit.EditCombatModifiers().SetFuelStrengthReductionModifier(xReduction.AsInt());
                    if (Context::Globals::ObserverCanSeePlayer(unit.GetOwner())) {
                        const auto* resource = pUnitXP2Info->GetResourceReference();
                        if (resource) {
                            Localization::String szMessage = Localization::Lookup(
                                "LOC_WORLD_UNIT_LOW_FUEL_WARNING_FLOATER");
                            szMessage << Localization::Lookup(resource->GetName());
                            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6),
                                                   unit.GetComponentID(), unit.GetLocation(), szMessage);
                        }
                    }
                }
            } else {
                kPlayerResources.ChangeResourceAmount(
                    eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iFuelDemand);
                Game::Climate::Manager::Edit().ConsumeResource(
                    m_pkParent->GetID(), eFuelType, iFuelDemand, ResourceUsageType::RESOURCE_USAGE_UNIT);

                for (auto& unit : m_kUnits) {
                    const auto eUnit = unit.GetType();
                    const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                    if (!pUnitInfo) continue;
                    const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
                    if (!pUnitXP2Info) continue;
                    const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
                    if (!fuel) continue;
                    const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
                    if (!strategic || strategic->GetCollectionIndex() != i) continue;

                    unit.EditCombatModifiers().SetFuelStrengthReductionModifier(0);
                }
            }
        }
    }
    Reporting::Event::EndBlock(0x1153df52);
}

// Linux XP2 RVA 0x2ba79e0
void Units::DoEndTurn() {
    if (!m_kUnits.Size()) return;

    int waterDamageBase = Context::Globals::GetParameters()->PLOT_WATER_DAMAGE_BASE();
    ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> destroyUnits;
    for (auto itr = m_kUnits.Begin(); itr != m_kUnits.End(); ++itr) {
        if ((*itr).IsDelayedDeath()) {
            destroyUnits.push_back(&*itr);
            continue;
        }
        if (m_pkParent->IsBarbarian()) continue;

        Unit::Instance* pUnit = Find(itr->GetID());
        const PlayerTypes eOwner = pUnit->GetOwner();
        const PlotCoord& kLocation = pUnit->GetLocation();
        const Map::Plot::Instance* pkPlot = Context::Globals::GetMap()->GetPlot(kLocation);
        if (pkPlot) {
            if (Game::Fallout::Manager::GetInstance().GetFalloutTurnsRemaining(pkPlot->GetIndex()) > 0) {
                const auto* delayedDamageVariant = pkPlot->GetDynamicProperties().FindVariant(0x170a779fu);
                if (!delayedDamageVariant || static_cast<int>(*delayedDamageVariant) <
                        Context::Globals::GetGame()->GetCurrentGameTurn()) {
                    int iContaminationDamage = Game::Fallout::Manager::GetInstance().GetFalloutDamage();
                    int iFalloutResistPercent = pUnit->GetCombatModifiers().GetWMDFalloutResistance();
                    if (iFalloutResistPercent > 0) {
                        const int reduction = (FixedPoint(static_cast<float>(iFalloutResistPercent) * 0.01f) *
                            FixedPoint(iContaminationDamage)).AsInt();
                        iContaminationDamage -= reduction;
                    }

                    Unit::Manager::Edit().ChangeDamage(pUnit, iContaminationDamage, PlayerTypes(-1));
                    if (pUnit->IsDead()) {
                        Reporting::Event::Send(Reporting::Event::Type(0x705fc8ec),
                                               pUnit->GetComponentID(), static_cast<int>(pUnit->GetType()));
                        Reporting::Event::Send(Reporting::Event::Type(0x754cbd1b), pUnit->GetComponentID());
                        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                        Localization::String szSummary =
                            Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_TO_RADIATION_POISONING");
                        szSummary << Unit::CManager::GetTypeName(pUnit);
                        Reporting::Notification::Send(eOwner, Reporting::Notification::Type(0x3f11d594),
                                                      kLocation, szMessage, szSummary);
                    }
                    pUnit->SetEligibleToHeal(false);
                }
            }

            if (waterDamageBase != 0 && pkPlot->IsWater()) {
                int curWaterDamage = waterDamageBase;
                int waterDamageResistPercent = pUnit->GetCombatModifiers().GetWaterDamageResistance();
                if (waterDamageResistPercent > 0) {
                    const int reduction = (FixedPoint(static_cast<float>(waterDamageResistPercent) * 0.01f) *
                        FixedPoint(curWaterDamage)).AsInt();
                    curWaterDamage -= reduction;
                }

                Unit::Manager::Edit().ChangeDamage(pUnit, curWaterDamage, PlayerTypes(-1));
                if (pUnit->IsDead()) {
                    Reporting::Event::Send(Reporting::Event::Type(0x754cbd1b), pUnit->GetComponentID());
                    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                    Localization::String szSummary =
                        Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_TO_WATER_DAMAGE");
                    szSummary << Unit::CManager::GetTypeName(pUnit);
                    Reporting::Notification::Send(eOwner, Reporting::Notification::Type(0x3f11d594),
                                                  kLocation, szMessage, szSummary);
                }
                pUnit->SetEligibleToHeal(false);
            }
        }

        const Data::TypedVariant *const pkLifespanProp =
            pUnit->GetDynamicProperties().FindVariant(0xb16c65f9u);
        if (pkLifespanProp) {
            int iLifespanRemaining = static_cast<int>(*pkLifespanProp);
            if (iLifespanRemaining > 0) {
                --iLifespanRemaining;
                pUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iLifespanRemaining);
                Context::Globals::GetGame()->GetSignals().OnUnitPropertyChanged.Dispatch(pUnit, 0xb16c65f9u);
            }

            if (iLifespanRemaining <= 0) {
                Reporting::Event::Send(Reporting::Event::Type(0x35c46e9e), pUnit->GetComponentID());
                Localization::String szMessage("");
                Localization::String szSummary("");
                if (pUnit->IsHero()) {
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_LOST_LIFESPAN_EXPIRED_MESSAGE");
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_LOST_LIFESPAN_EXPIRED_SUMMARY");
                    szSummary << Unit::CManager::GetTypeName(pUnit);

                    Data::TypedVariantVectorMap kVarMap;
                    kVarMap.SetVariant(0x53777b05u, kLocation.x);
                    kVarMap.SetVariant(0x4a6c4a44u, kLocation.y);
                    kVarMap.SetVariant(0x79677747u, static_cast<int>(pUnit->GetHero().GetClass()));
                    Reporting::Notification::Send(eOwner, Reporting::Notification::Type(0xd1b78a2b),
                                                  szMessage, szSummary, kVarMap);
                } else {
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_LIFESPAN_EXPIRED_MESSAGE");
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_LIFESPAN_EXPIRED_SUMMARY");
                    szSummary << Unit::CManager::GetTypeName(pUnit);
                    Reporting::Notification::Send(eOwner, Reporting::Notification::Type(0x3f11d594),
                                                  kLocation, szMessage, szSummary);
                }
                pUnit->SetEligibleToHeal(false);
                Unit::Manager::Edit().Kill(pUnit, true, PlayerTypes(-1));
            }
        }

        {
            const auto* pLastTile = pUnit->GetDynamicProperties().FindVariant(0xa281ca07u);
            if (pUnit->GetPlot() &&
                (!pLastTile || static_cast<int>(*pLastTile) != pUnit->GetPlot()->GetIndex())) {
                Rules::Improvements::Get().UnitTakeMovementDamage(
                    pUnit, pUnit->GetPlot()->GetLocation());
            }
            pLastTile = pUnit->GetDynamicProperties().FindVariant(0xa281ca07u);
            if (pLastTile && pUnit->GetPlot() &&
                static_cast<int>(*pLastTile) == pUnit->GetPlot()->GetIndex()) {
                pUnit->SetEligibleToHeal(false);
            }
            pUnit->EditDynamicProperties().SetVariant(0xa281ca07u, -1);
        }

        if (pUnit->IsHero()) pUnit->EditHero().DoEndTurn();
        Unit::Manager::Edit().Heal(pUnit);

        UnitActivityTypes eActivityType = pUnit->GetActivityType();
        if (eActivityType == UnitActivityTypes::ACTIVITY_HOLD) {
            if (!pUnit->IsHuman() && pUnit->GetFortifyTurns()) continue;
            Unit::Operations::Manager::Edit().SetActivityType(pUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        } else if (eActivityType == UnitActivityTypes::ACTIVITY_HEAL) {
            if (pUnit->IsHuman() && !pUnit->IsAutomated() && pUnit->GetDamage()) continue;
            Unit::Operations::Manager::Edit().SetActivityType(pUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        }
    }

    for (auto unit : destroyUnits) Destroy(unit);
}

// Linux XP2 RVA 0x2ba8410
void Units::DoTechUpdates() {
    if (!m_kUnits.Size()) return;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if ((*it).IsDelayedDeath()) continue;
        auto* unit = Find(it->GetID());
        if (!unit) continue;
        auto* formation = unit->EditFormation();
        if (formation) formation->UpdateTechUnlocks();
    }
}

} // namespace GameCore::Player

#pragma once
#include "GameCore/Player/Units.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Units.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
namespace GameCore::Player {
inline void Units::AddEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit != UnitTypes(-1)) m_aUnitEmbarkationPass.edit().push_back(eUnit);
}
}
namespace GameCore::Player {
inline bool Units::FindFreePass(UnitTypes eUnit) const {
    const auto& entries = m_aUnitFreePass.get();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (*it == eUnit) return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline bool Units::HasEmbarkUnitPass(UnitTypes eUnit) const {
    for (auto type : m_aUnitEmbarkationPass.get()) {
        if (type == eUnit) return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::begin() {
    return m_kUnits.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::end() {
    return m_kUnits.end();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return m_kUnits.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return m_kUnits.end();
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraSpreadCharges(int iChange) {
    m_iExtraSpreadCharges += iChange;
}
}
inline bool GameCore::Player::Units::IsSettlingDisabled() const { return m_bNoSettlingCities.get(); }
inline bool GameCore::Player::Units::IsNoForeignHeal() const { return m_bNoForeignHeal.get(); }
inline bool GameCore::Player::Units::IsNoNeutralHeal() const { return m_bNoNeutralHeal.get(); }
inline GameCore::YieldTypes GameCore::Player::Units::GetBannedProductionYield() const { return m_eBannedProductionYield.get(); }
inline GameCore::YieldTypes GameCore::Player::Units::GetFavoredProductionYield() const { return m_eFavoredProductionYield.get(); }
inline int GameCore::Player::Units::GetEmbarkedMovementModifier() const { return m_iEmbarkedMovementModifier.get(); }
inline int GameCore::Player::Units::GetRockBandAlbumSalesModifier() const { return m_iRockBandAlbumSalesModifier.get(); }
namespace GameCore::Player {
inline uint Units::GetCount() const {
    return m_kUnits.Size();
}
}
namespace GameCore::Player {
inline void Units::SetNoForeignHeal(bool bNewValue) {
    m_bNoForeignHeal = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetNoNeutralHeal(bool bNewValue) {
    m_bNoNeutralHeal = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetSettlingDisabled(bool bNewValue) {
    m_bNoSettlingCities = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetFavoredProductionYield(YieldTypes eNewYield) {
    m_eFavoredProductionYield = eNewYield;
}
}
namespace GameCore::Player {
inline void Units::SetBuildDisabled(UnitTypes eUnit, bool bNewValue) {
    m_bUnitBuildDisabled.edit()[static_cast<int>(eUnit)] = bNewValue;
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetFavoredProductionYieldModifier() const {
    return m_xFavoredProductionModifier.get();
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetUpgradeCostModifier() const {
    return m_xUpgradeCostModifier.get();
}
}
namespace GameCore::Player {
inline bool Units::IsUpgradeMilitaryFormationOnCityConquest() const {
    return m_iUpgradeMilitaryFormationOnCityConquestCount.get() > 0;
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetUnitProductionMultiplier(UnitTypes eUnit) const {
    return m_axUnitProductionMultiplier.get()[static_cast<int>(eUnit)];
}
}
namespace GameCore::Player {
inline int Units::GetExtraUnitCopy(UnitTypes eUnit) const {
    return m_aiExtraUnitCopy.get()[static_cast<int>(eUnit)];
}
}
namespace GameCore::Player {
inline bool Units::GetEnableWallAttackWholeGamePromotionClass(UnitPromotionClassTypes ePromotionClass) const {
    return m_aiEnableWallAttackWholeGamePromotionClass.get()[static_cast<int>(ePromotionClass)] > 0;
}
}
namespace GameCore::Player {
inline int Units::GetResourceDemandPerTurn(ResourceTypes eResource) const {
    return m_aiUnitFuelDemands.get()[static_cast<int>(eResource)];
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraUnitCopy(UnitTypes eUnit, int iChange) {
    auto& copies = m_aiExtraUnitCopy.edit()[static_cast<int>(eUnit)];
    copies = static_cast<int>(static_cast<uint>(copies) + iChange);
}
}
namespace GameCore::Player {
inline void Units::ChangeEnableWallAttackWholeGamePromotionClass(UnitPromotionClassTypes ePromotionClass, int iNewValue) {
    auto& count = m_aiEnableWallAttackWholeGamePromotionClass.edit()[static_cast<int>(ePromotionClass)];
    count = static_cast<int>(static_cast<uint>(count) + iNewValue);
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraBuildCharges(UnitTypes eUnit, int iChange) {
    const auto& charges = m_aiExtraBuildCharges.get();
    const int size = static_cast<int>(charges.size());
    const int index = static_cast<int>(eUnit);
    if (index < 0 || index >= size) return;
    const int next = static_cast<int>(static_cast<uint>(charges[index]) + iChange);
    m_aiExtraBuildCharges.edit()[index] = next < 0 ? 0 : next;
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::iterator Units::Begin() {
    return m_kUnits.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::iterator Units::End() {
    return m_kUnits.End();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator Units::Begin() const {
    return m_kUnits.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator Units::End() const {
    return m_kUnits.End();
}
}
namespace GameCore::Player {
inline void Units::ChangeEmbarkedMovementModifier(int iDelta) {
    m_iEmbarkedMovementModifier = static_cast<int>(
        static_cast<uint>(m_iEmbarkedMovementModifier.get()) + iDelta);
}
}
namespace GameCore::Player {
inline void Units::ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange) {
    m_iUpgradeMilitaryFormationOnCityConquestCount = static_cast<int>(
        static_cast<uint>(m_iUpgradeMilitaryFormationOnCityConquestCount.get()) + iChange);
}
}
namespace GameCore::Player {
inline void Units::ChangeRockBandAlbumSalesModifier(int iDelta) {
    m_iRockBandAlbumSalesModifier = static_cast<int>(
        static_cast<uint>(m_iRockBandAlbumSalesModifier.get()) + iDelta);
}
}
namespace GameCore::Player {
inline void Units::ChangeEnableWallAttackWholeGame(int iNewValue) {
    m_iEnableWallAttackWholeGame = static_cast<int>(
        static_cast<uint>(m_iEnableWallAttackWholeGame.get()) + iNewValue);
}
}
namespace GameCore::Player {
inline UnitTypes Units::GetBuildUnit(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index < 0 ? UnitTypes(-1) : m_unitBuildMap.get()[index];
}
}
namespace GameCore::Player {
inline bool Units::CanEverTrain(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index >= 0 && m_unitBuildMap.get()[index] == eUnit;
}
}
namespace GameCore::Player {
inline int Units::GetExtraBuildCharges(UnitTypes eUnit) const {
    const auto& charges = m_aiExtraBuildCharges.get();
    const int size = static_cast<int>(charges.size());
    const int index = static_cast<int>(eUnit);
    return index >= 0 && index < size ? charges[index] : 0;
}
}
namespace GameCore::Player {
inline bool Units::IsBuildDisabled(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index >= 0 ? m_bUnitBuildDisabled.get()[index] : false;
}
}
namespace GameCore::Player {
inline uint Units::GetUnitIDs(Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}
}
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "Types/Vector.inl"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Placement.hpp"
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
#include "FixedPointT.inl"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableArithmetic.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitPromotion.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/BuildQueue.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Platform/Math.inl"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Experience.hpp"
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
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/WaterDamageParameters.inl"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "AutoVariableBodies.hpp"
namespace GameCore::Player {
inline void Units::RemoveEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit == UnitTypes(-1)) return;
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    for (auto unit : m_aUnitEmbarkationPass.get()) {
        if (!removed && unit == eUnit) removed = true;
        else kept.push_back(unit);
    }
    m_aUnitEmbarkationPass.edit() = kept;
}
}
namespace GameCore::Player {
inline void Units::ChangeFavoredProductionYieldModifier(int iDelta) {
    m_xFavoredProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::Player {
inline void Units::ChangeUpgradeCostModifier(int iDelta) {
    m_xUpgradeCostModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::Player {
inline void Units::ChangeProductionModifier(UnitTypes eUnit, int iDelta) {
    m_axUnitProductionMultiplier.edit()[static_cast<int>(eUnit)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::Player {
inline bool Units::HasBasePromotion(UnitTypes eUnit, UnitPromotionTypes ePromotion) {
    for (const auto& row : m_BasePromotions.get()) {
        if (row.m_eUnit == eUnit && row.m_ePromotion == ePromotion) return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters,
                              const Unit::Placement::Parameters& placement) {
    auto* unit = Create(parameters);
    if (!unit) return nullptr;
    if (Unit::Placement::Set(unit, placement.m_kWhere, 1, 0)) return unit;
    Destroy(unit);
    return nullptr;
}
}
namespace GameCore::Player {
inline void Units::ChangeFreePass(UnitTypes eBuildUnit) {
    m_aUnitFreePass.edit().push_back(eBuildUnit);
    SetCanEverTrain();
}
}
namespace GameCore::Player {
inline void Units::SetPromotionSelected(IDType iUnitID, UnitPromotionTypes ePromotion,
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
}
namespace GameCore::Player {
inline eastl::vector<UnitPromotionTypes, eastl::allocator> Units::GetUnitBasePromotions(UnitTypes eUnit) {
    eastl::vector<UnitPromotionTypes, eastl::allocator> result;
    if (eUnit != UnitTypes(-1) &&
        Definitions::GetUnitDefinitions().GetCount() > static_cast<uint>(eUnit)) {
        for (const auto promotion : m_BasePromotions.get()) {
            if (promotion.m_eUnit == eUnit) result.push_back(promotion.m_ePromotion);
        }
    }
    return result;
}
}

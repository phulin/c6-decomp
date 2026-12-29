#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"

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

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Reconstruction/src/GameCore/Utilities/WeightedVectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PromoteUnit.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Reconstruction/inc/AutoVariableBodies.hpp"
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

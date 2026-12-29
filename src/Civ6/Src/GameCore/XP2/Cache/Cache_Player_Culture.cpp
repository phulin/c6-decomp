#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ca140
void Culture::Uninitialize() {
    m_kValues.m_kCivicsQueue.clear();
}

// Linux XP2 RVA 0x27ca470
void Culture::Update(const GameCore::Cache::PlayerCulture::EventStream::Entry & event, bool) {
    m_kValues = event.m_kValues;
    m_kValues.m_kCivicsQueue = event.m_kValues.m_kCivicsQueue;
    m_TurnsLeftForCivic = event.m_TurnsLeftForCivic;
}

// Linux XP2 RVA 0x27ca5e0
int Culture::GetStaycationers() const {
    return m_kValues.m_Variants.m_iStaycationers;
}

// Linux XP2 RVA 0x27ca5f0
int Culture::GetTouristsTo() const {
    return m_kValues.m_Variants.m_iTouristsTo;
}

// Linux XP2 RVA 0x27ca6d0
int Culture::GetCurrentGovernment() const {
    return m_kValues.m_Variants.m_iCurrentGovernment;
}

// Linux XP2 RVA 0x27ca6e0
bool Culture::IsInAnarchy() const {
    return m_kValues.m_Variants.m_bAnarchy;
}

// Linux XP2 RVA 0x27ca6f0
int Culture::GetNumPolicySlots() const {
    return m_kValues.m_Variants.m_iNumPolicySlots;
}

// Linux XP2 RVA 0x27ca700
int Culture::GetNumPolicySlotsOpen() const {
    return m_kValues.m_Variants.m_iNumPolicySlotsOpen;
}

// Linux XP2 RVA 0x27ca710
int Culture::GetNumPoliciesUnlocked() const {
    return m_kValues.m_Variants.m_iNumPoliciesUnlocked;
}

// Linux XP2 RVA 0x27cada0
int Culture::GetProgressingCivic() const {
    return static_cast<int>(m_kValues.m_Variants.m_iProgressingCivic);
}

// Linux XP2 RVA 0x27cadb0
int Culture::GetTurnsLeft(GameCore::CivicTypes civic) const {
    const int index = static_cast<int>(civic);
    if (index < 0 || index >= static_cast<int>(m_TurnsLeftForCivic.size())) return -1;
    return m_TurnsLeftForCivic[index];
}

// Linux XP2 RVA 0x27cb030
bool Culture::DoesLockExist(GameCore::PolicyTypes) const {
    return true;
}

// Linux XP2 RVA 0x27cb040
bool Culture::DoesLockExist(GameCore::GovernmentTypes) const {
    return true;
}

// Linux XP2 RVA 0x27ca580
GameCore::FixedPoint Culture::GetCultureYield() const {
    return m_kValues.m_CultureYield.Value();
}

// Linux XP2 RVA 0x27ca5c0
GameCore::FixedPoint Culture::GetLifetimeCulture() const {
    return m_kValues.m_Variants.m_xLifetimeCulture;
}

// Linux XP2 RVA 0x27ca080
Culture::Culture(GameCore::Cache::Player::Instance* pkPlayer) : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27ca4d0
void Culture::Fill(const GameCore::Player::Culture * pkCulture, GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) {
    pkBuffer->m_xLifetimeCulture = pkCulture->GetLifetimeCulture();
    pkBuffer->m_iStaycationers = pkCulture->GetStaycationers();
    pkBuffer->m_iTouristsTo = pkCulture->GetTouristsTo();
    pkBuffer->m_iCurrentGovernment = static_cast<int>(pkCulture->GetCurrentGovernment());
    pkBuffer->m_bAnarchy = pkCulture->IsInAnarchy();
    pkBuffer->m_iNumPolicySlots = pkCulture->GetNumPolicySlots();
    pkBuffer->m_iNumPolicySlotsOpen = pkCulture->GetNumPolicySlotsOpen();
    pkBuffer->m_iNumPoliciesUnlocked = pkCulture->GetNumPoliciesUnlocked();
    pkBuffer->m_iProgressingCivic = pkCulture->GetProgressingCivic();
    pkBuffer->m_iTurnsLeft = pkCulture->GetTurnsLeftOnCurrentCivic();
    pkBuffer->m_iExtraTradeRouteTourismModifier = pkCulture->GetExtraTradeRouteTourismModifier();
}

// Linux XP2 RVA 0x27ca3f0
void Culture::GetTurnsLeftForCivics(const GameCore::Player::Culture * pkCulture, std::vector<int> & rTurnsLeftForCivic, GameCore::FixedPoint xCultureYield) {
    const uint count = GameCore::Game::Culture::Get().GetNumCivics();
    rTurnsLeftForCivic.resize(count);
    for (uint i = 0; i < count; ++i)
        rTurnsLeftForCivic[i] = pkCulture->GetTurnsLeft(static_cast<CivicTypes>(i), xCultureYield);
}

} // namespace GameCore::Cache::Player

#include <cstring>
#include "Reconstruction/inc/GameCore/Definitions/GetGovernmentDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetPolicyDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ca1f0
void Culture::Fill(const GameCore::Player::Culture * pkCulture, Culture::Values & kValues) {
    Fill(pkCulture, &kValues.m_Variants);

    const auto count = pkCulture->GetCivicQueue().GetSize();
    kValues.m_kCivicsQueue.resize(count);
    std::memcpy(kValues.m_kCivicsQueue.data(), pkCulture->GetCivicQueue().Front(), count * sizeof(GameCore::CivicTypes));

    {
        const auto civicCount = pkCulture->m_uiCivicArraySize.get();
        kValues.m_abHasCivic.resize(civicCount);
        std::memcpy(kValues.m_abHasCivic.data(), pkCulture->m_abHasCivic.get().data(), civicCount);
    }

    {
        const auto civicCount = pkCulture->m_uiCivicArraySize.get();
        kValues.m_abCivicRevealed.resize(civicCount);
        for (uint i = 0; i < civicCount; ++i) {
            kValues.m_abCivicRevealed[i] = pkCulture->IsCivicRevealed(static_cast<GameCore::CivicTypes>(i));
        }
    }

    const auto boostCount = pkCulture->m_abBoostTriggered.get().size();
    kValues.m_abBoostTriggered.resize(boostCount);
    std::memcpy(kValues.m_abBoostTriggered.data(), pkCulture->m_abBoostTriggered.get().data(), boostCount);

    {
        const auto civicCount = pkCulture->m_uiCivicArraySize.get();
        kValues.m_abCanTriggerBoost.resize(civicCount);
        for (uint i = 0; i < civicCount; ++i) {
            kValues.m_abCanTriggerBoost[i] = pkCulture->CanTriggerBoost(static_cast<GameCore::CivicTypes>(i));
        }
    }

    kValues.m_CultureYield = pkCulture->CalculateCultureYield(true);
    kValues.m_axCulturalProgress = pkCulture->m_axCulturalProgress.get();
    kValues.m_aActivePolicies = pkCulture->m_aActivePolicies.get();
}

// Linux XP2 RVA 0x27ca7f0
bool Culture::IsPolicyObsolete(GameCore::HashID ePolicyHash) const {
    const auto policy = GameCore::Types::GetIndexT<GameCore::PolicyTypes>(ePolicyHash);
    if (policy != static_cast<GameCore::PolicyTypes>(-1)) {
        const auto & culture = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture();
        if (culture.IsPolicyObsolete(policy)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x27ca960
bool Culture::RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const {
    const auto policy = GameCore::Types::GetIndexT<GameCore::PolicyTypes>(ePolicyHash);
    if (policy == static_cast<GameCore::PolicyTypes>(-1) || !GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned int>(policy))) return false;
    if (!m_pkPlayer->IsTurnActive()) return false;
    GameCore::Messages::CivicsCommand message(
        m_pkPlayer->GetID(), GameCore::Messages::CivicsCommand::ENACT_POLICY,
        static_cast<int>(policy), iSlotIndex);
    GameCore::Messages::Manager::BroadcastMessage(message);
    return true;
}

// Linux XP2 RVA 0x27ca9f0
bool Culture::RequestPolicyChanges(const Culture::SlotArray & kClear, const Culture::SlotValueArray & kAdd) const {
    if (m_pkPlayer->IsTurnActive()) {
        GameCore::Messages::CivicsCommand message(
            m_pkPlayer->GetID(), GameCore::Messages::CivicsCommand::MULTI_POLICY_CHANGE, kClear, kAdd);
        GameCore::Messages::Manager::BroadcastMessage(message);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x27caa70
bool Culture::RequestClearSlot(int iSlotIndex) const {
    const auto player = m_pkPlayer->GetID();
    if (m_pkPlayer->IsTurnActive()) {
        GameCore::Messages::CivicsCommand message(
            player, GameCore::Messages::CivicsCommand::CLEAR_POLICY_SLOT, iSlotIndex, -1);
        GameCore::Messages::Manager::BroadcastMessage(message);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x27cab40
bool Culture::CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const {
    const auto policy = GameCore::Types::GetIndexT<GameCore::PolicyTypes>(ePolicyHash);
    return policy != static_cast<GameCore::PolicyTypes>(-1) &&
           GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().CanSlotPolicy(policy, iSlotIndex);
}

// Linux XP2 RVA 0x27cabf0
int Culture::GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetAnarchyTurns(eGovernment);
}

// Linux XP2 RVA 0x27cac20
int Culture::GetAnarchyEndTurn() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetAnarchyEndTurn();
}

// Linux XP2 RVA 0x27cac80
bool Culture::CanChangeGovernment(GameCore::HashID governmentHash) const {
    const auto government = GameCore::Types::GetIndexT<GameCore::GovernmentTypes>(governmentHash);
    return government != static_cast<GameCore::GovernmentTypes>(-1) &&
           GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().CanChangeGovernment(government);
}

// Linux XP2 RVA 0x27cacd0
bool Culture::CanChangeGovernmentAtAll() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().CanChangeGovernmentAtAll();
}

// Linux XP2 RVA 0x27cad00
bool Culture::RequestChangeGovernment(GameCore::HashID governmentHash) const {
    const auto government = GameCore::Types::GetIndexT<GameCore::GovernmentTypes>(governmentHash);
    if (government != static_cast<GameCore::GovernmentTypes>(-1)) {
        const auto governmentInfo = GameCore::Definitions::GetGovernmentDefinitions().At(static_cast<unsigned int>(government));
        if (governmentInfo) {
            const auto player = m_pkPlayer->GetID();
            if (m_pkPlayer->IsTurnActive()) {
                GameCore::Messages::CivicsCommand message(
                    player, GameCore::Messages::CivicsCommand::CHANGE_GOVERNMENT,
                    static_cast<int>(government), -1);
                GameCore::Messages::Manager::BroadcastMessage(message);
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x27cae20
bool Culture::CanProgress(GameCore::CivicTypes eCivic) const {
    if (eCivic != static_cast<GameCore::CivicTypes>(-1)) return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().CanProgress(eCivic);
    return false;
}

// Linux XP2 RVA 0x27cae50
bool Culture::CivicCompletedThisTurn() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().CivicCompletedThisTurn();
}

// Linux XP2 RVA 0x27cae80
GameCore::CivicTypes Culture::GetCivicCompletedThisTurn() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetCivicCompletedThisTurn();
}

// Linux XP2 RVA 0x27caeb0
bool Culture::CivicUnlocksGovernment(GameCore::CivicTypes eCivic) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().CivicUnlocksGovernment(eCivic);
}

// Linux XP2 RVA 0x27caee0
bool Culture::PolicyChangeMade() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().PolicyChangeMade();
}

// Linux XP2 RVA 0x27caf10
bool Culture::GovernmentChangeMade() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GovernmentChangeMade();
}

// Linux XP2 RVA 0x27caf40
int Culture::GetCostToUnlockPolicies() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetCostToUnlockPolicies();
}

// Linux XP2 RVA 0x27caf70
bool Culture::GovernmentChangeConsidered() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GovernmentChangeConsidered();
}

// Linux XP2 RVA 0x27cafa0
void Culture::SetGovernmentChangeConsidered(bool bNewValue) {
    GameCore::Context::Globals::EditPlayer(m_pkPlayer->GetID()).EditCulture().SetGovernmentChangeConsidered(bNewValue);
}

Culture::~Culture() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cb120
GameCore::BuildingTypes Culture::GetAutoThemedBuilding() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetAutoThemedBuilding();
}

// Linux XP2 RVA 0x27cade0
int Culture::GetCultureCost(GameCore::CivicTypes eCivic) const {
    if (eCivic != static_cast<GameCore::CivicTypes>(-1)) return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetCultureCost(eCivic);
    return -1;
}

// Linux XP2 RVA 0x27cafd0
int Culture::GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const {
    return GameCore::Player::Bonuses::Get(m_pkPlayer->GetID()).GetFlatBonus(eBonus);
}

// Linux XP2 RVA 0x27cb180
void Culture::GetGreatWorksInCity(uint cityID, GameCore::Player::Culture::GreatWorkList & kList) {
    GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetGreatWorksInCity(cityID, kList);
}

// Linux XP2 RVA 0x27cac50
int Culture::GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetPolicyToUnlock(eBuilding);
}

// Linux XP2 RVA 0x27cb0c0
int Culture::GetTourismAt(int iPlotIndex) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetTourismAt(iPlotIndex, nullptr);
}

// Linux XP2 RVA 0x27cb080
Localization::String Culture::GetTourismTooltipAt(int iPlotIndex) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetTourismTooltipAt(iPlotIndex);
}

// Linux XP2 RVA 0x27cb050
int Culture::GetTouristsAt(int iPlotIndex) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetTouristsAt(iPlotIndex);
}

// Linux XP2 RVA 0x27ca600
int Culture::GetTouristsFrom(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetTouristsFrom(ePlayer);
}

// Linux XP2 RVA 0x27ca630
Localization::String Culture::GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetTouristsFromTooltip(ePlayer);
}

// Linux XP2 RVA 0x27ca670
int Culture::GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetTurnsUntilDominant(ePlayer);
}

// Linux XP2 RVA 0x27ca6a0
int Culture::GetTurnsUntilVictory() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().GetTurnsUntilVictory();
}

// Linux XP2 RVA 0x27cb150
bool Culture::IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().IsEverAutoThemable(eBuilding);
}

// Linux XP2 RVA 0x27ca780
bool Culture::CanPolicyBeSlotted(GameCore::HashID ePolicyHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::PolicyTypes>(ePolicyHash);
    auto& culture = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture();
    if (indexT == static_cast<GameCore::PolicyTypes>(-1) || (culture.DoesLockExist(indexT) && !culture.CanPolicyBeSlotted(indexT, culture.GetCurrentGovernment()))) return false;
    return true;
}

// Linux XP2 RVA 0x27caaf0
int Culture::GetEnactPolicyCost(GameCore::HashID ePolicyHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::PolicyTypes>(ePolicyHash);
    if (indexT != static_cast<GameCore::PolicyTypes>(-1)) {
        auto& culture = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture();
        return culture.GetEnactPolicyCost(indexT);
    }
    return 0;
}

// Linux XP2 RVA 0x27ca920
GameCore::PolicyTypes Culture::GetSlotPolicy(int iSlotIndex) const {
    if (m_kValues.m_aActivePolicies.size() > iSlotIndex) return m_kValues.m_aActivePolicies[iSlotIndex].m_ePolicyType;
    return static_cast<GameCore::PolicyTypes>(-1);
}

// Linux XP2 RVA 0x27ca8e0
GameCore::GovernmentSlotTypes Culture::GetSlotType(int iSlotIndex) const {
    if (m_kValues.m_aActivePolicies.size() > iSlotIndex) return m_kValues.m_aActivePolicies[iSlotIndex].m_eSlotType;
    return static_cast<GameCore::GovernmentSlotTypes>(-1);
}

// Linux XP2 RVA 0x27cab90
bool Culture::IsGovernmentUnlocked(GameCore::HashID governmentHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernmentTypes>(governmentHash);
    auto& culture = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture();
    if (indexT == static_cast<GameCore::GovernmentTypes>(-1) || (culture.DoesLockExist(indexT) && !culture.IsGovernmentUnlocked(indexT))) return false;
    return true;
}

// Linux XP2 RVA 0x27ca890
bool Culture::IsPolicyBanned(GameCore::HashID ePolicyHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::PolicyTypes>(ePolicyHash);
    auto& culture = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture();
    if (indexT == static_cast<GameCore::PolicyTypes>(-1) || !culture.IsPolicyBanned(indexT)) return false;
    return true;
}

// Linux XP2 RVA 0x27ca720
bool Culture::IsPolicyUnlocked(GameCore::HashID ePolicyHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::PolicyTypes>(ePolicyHash);
    auto& culture = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture();
    if (indexT == static_cast<GameCore::PolicyTypes>(-1) || (culture.DoesLockExist(indexT) && !culture.IsPolicyUnlocked(indexT))) return false;
    return true;
}

// Linux XP2 RVA 0x27caff0
int Culture::GetIncrementingBonus(GameCore::GovernmentBonusTypes eBonus) const {
    return 0;
}

// Linux XP2 RVA 0x27cb010
int Culture::GetIncrementingBonusIncrement(GameCore::GovernmentBonusTypes eBonus) const {
    return 0;
}

// Linux XP2 RVA 0x27cb000
int Culture::GetIncrementingBonusInterval(GameCore::GovernmentBonusTypes eBonus) const {
    return 1;
}

// Linux XP2 RVA 0x27cb020
int Culture::GetIncrementingBonusTurnsUntilNext(GameCore::GovernmentBonusTypes eBonus) const {
    return 1;
}

} // namespace GameCore::Cache::Player

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"

namespace GameCore::Cache::Player {

bool Culture::IsDominantOver(PlayerTypes player) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().IsDominantOver(player);
}

bool Culture::IsPolicyActive(HashID hash) const {
    const auto policy = GameCore::Types::GetIndexT<PolicyTypes>(hash);
    if (policy == PolicyTypes(-1)) return false;
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetCulture().IsPolicyActive(policy);
}

} // namespace GameCore::Cache::Player
#endif

#ifdef _MSC_VER

namespace GameCore::Cache::Player {

std::string Culture::GetCultureYieldToolTip() const {
    return m_kValues.m_CultureYield.GenerateToolTip();
}

} // namespace GameCore::Cache::Player
#endif

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ca0d0
void Culture::Initialize(const GameCore::Player::Culture* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27ca0e0
void Culture::Update(const GameCore::Player::Culture* pkCulture, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCulture, m_kValues);
    Fill(pkCulture, m_kValues);
    GetTurnsLeftForCivics(pkCulture, m_TurnsLeftForCivic, m_kValues.m_CultureYield.Value());
}

// Linux XP2 RVA 0x27ca150
void Culture::Check(const GameCore::Player::Culture* pkCulture, const Values& kValues) {
    Values kCurrent;
    Fill(pkCulture, kCurrent);
    const auto sOld = kValues.m_CultureYield.GenerateToolTip();
    const auto sNew = kCurrent.m_CultureYield.GenerateToolTip();
}

} // namespace GameCore::Cache::Player

using Heap = ::Types::LinearAlloc::Default<1, 0>;
using VisibilityList = ::Types::Vector<GameCore::DiplomaticVisibilityTypes, Heap>;
using CityResourceList = ::Types::Vector<GameCore::Player::CityResource, Heap>;

template class ::Types::LinearAlloc::DefaultInline<unsigned int, 256, 1, 0>;

template class ::Types::LinearAlloc::DefaultInlineStatic<unsigned int, 256, Platform::StaticHeapAllocator<1, 0>>;

template GameCore::DiplomaticVisibilityTypes& Types::StaticArray<GameCore::DiplomaticVisibilityTypes, 64>::operator[](size_t);
template GameCore::AI::DiplomaticTrust& Types::StaticArray<GameCore::AI::DiplomaticTrust, 64>::operator[](size_t);
template GameCore::AI::DiplomaticThreat& Types::StaticArray<GameCore::AI::DiplomaticThreat, 64>::operator[](size_t);

template GameCore::DiplomaticVisibilityTypes& VisibilityList::operator[](size_t);
template const GameCore::DiplomaticVisibilityTypes& VisibilityList::at(size_t) const;
template const GameCore::AgendaTypes& ::Types::Vector<GameCore::AgendaTypes, Heap>::at(size_t) const;

template GameCore::Player::CityResource* CityResourceList::data();
template const GameCore::Player::CityResource* CityResourceList::data() const;
template void CityResourceList::resize(size_t);

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x294d890
OStream& operator<<(OStream& stream, const GameCore::FreeCities::Manager& value) {
    const int version = 3;
    stream << version;
    if (value.m_player.get()) {
        stream << value.m_player->GetID();
    } else {
        stream << -1;
    }
    EnumToStream(stream, value.m_priority.get());
    stream << value.m_freeCities;
    return stream;
}

// Linux XP2 RVA 0x294d930
IStream& operator>>(IStream& stream, GameCore::FreeCities::Manager& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player = static_cast<GameCore::PlayerTypes>(-1);
    ReadVersioned(stream, player, version, 2, static_cast<GameCore::PlayerTypes>(62));
    if (GameCore::Player::Manager::GetInstance().IsValid(player)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    } else {
        value.m_player = nullptr;
    }
    if (version >= 3) EnumFromStream(stream, value.m_priority.edit());
    stream >> value.m_freeCities;
    value.InitializeSignals();
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.inl"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"

namespace GameCore::FreeCities {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x294da20
void Manager::InitializeSignals() {
    UninitializeSignals();
    if (!m_player.get()) return;

    auto& gameSignals = static_cast<GameCore::Game::Instance*>(m_pkParent)->GetSignals();
    m_cityTransferredHandle = gameSignals.OnCityTransferred.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnCityTransferred));
    m_improvementPillagedHandle = gameSignals.OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementPillaged));
    m_buildingPillagedHandle = gameSignals.OnBuildingPillageChanged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnBuildingPillaged));
    m_districtPillagedHandle = gameSignals.OnDistrictPillaged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnDistrictPillaged));
    m_combatOccurredHandle = gameSignals.OnCombatOccurred.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnCombatOccurred));
    auto& playerSignals = m_player->GetSignals();
    m_cityLocationHandle = playerSignals.RequestCampLocation.Subscribe(
        GameCore::Message::Slot(this, &Manager::GetFreeCityLocation));
}

// Linux XP2 RVA 0x294dd50
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(GameCore::Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x294dd70
Manager& Manager::Edit() {
    return *static_cast<Manager*>(GameCore::Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x294dd90
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = GameCore::Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x294de10
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("FreeCities_Manager.cpp"),
        70, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x294de80
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("FreeCities:Manager"), AutoVariable::GetSyncManager()),
      m_priority(AutoVariableString("m_priority"), m_syncArchive,
                 GameCore::AI::Control::ControlPriority(4), false),
      m_freeCities(AutoVariableString("m_freeCities"), m_syncArchive),
      m_player(nullptr) {}

// Linux XP2 RVA 0x294e0b0
void Manager::Initialize(GameCore::Game::IInstance* pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x294e150
void Manager::Uninitialize() {
    Reset();
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x294e0c0
void Manager::Reset() {
    UninitializeSignals();
    m_player = nullptr;
}

// Linux XP2 RVA 0x294e170
void Manager::InitializePlayer(GameCore::Player::Instance* freeCitiesPlayer) {
    if (!freeCitiesPlayer->IsFreeCities()) return;

    m_player = freeCitiesPlayer;
    GameCore::Context::Globals::EditPlayerVisibility().RevealAllPlots(m_player->GetID());
    InitializeSignals();
}

// Linux XP2 RVA 0x294e1f0
void Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (!firstActivation) return;
    if (priority != m_priority.get()) return;
    if (m_player != nullptr) {
        for (auto& freeCity : m_freeCities.edit()) freeCity.OnTurnActivate();
    }
}

// Linux XP2 RVA 0x294e290
void Manager::OnCityTransferred(const GameCore::City::Instance* oldCity,
                                GameCore::PlayerTypes newOwner,
                                GameCore::CityTransferTypes transfer) {
    if (oldCity->GetOwner() != m_player->GetID() && newOwner == m_player->GetID()) {
        int cityIndex = static_cast<int>(m_freeCities.get().size());
        const GameCore::Player::Instance& oldOwner =
            GameCore::Player::Manager::GetInstance().GetPlayer(oldCity->GetOwner());
        auto& freeCity = m_freeCities.edit().emplace_back();
        return freeCity.Initialize(m_player.edit(), oldCity, cityIndex);
    }

    if (oldCity->GetOwner() == m_player->GetID() && newOwner != m_player->GetID()) {
        GameCore::PlotCoord cityLocation = oldCity->GetLocation();
        for (auto& freeCity : m_freeCities.edit()) {
            if (freeCity.m_cityLocation == cityLocation) freeCity.SetAlive(false);
        }
    }
}

// Linux XP2 RVA 0x294e400
void Manager::OnImprovementPillaged(GameCore::Map::Plot::Instance* plot,
                                    GameCore::ImprovementTypes improvement) {
    if (plot->GetOwner() == m_player->GetID()) {
        auto* map = GameCore::Context::Globals::GetMap();
        GameCore::Map::ComponentIDFixedVector plotUnits =
            map->GetUnits().GetUnits(plot->GetLocation(), static_cast<uint>(0));
        GameCore::PlayerTypes pillager = GameCore::PlayerTypes(-1);
        for (auto& unit : plotUnits) pillager = unit.GetOwner();

        const GameCore::City::Instance* const city =
            GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
        if (city && pillager != GameCore::PlayerTypes(-1)) {
            RetaliateForCityAt(city->GetLocation(), pillager);
        }
    }
}

// Linux XP2 RVA 0x294e530
void Manager::OnBuildingPillaged(const GameCore::City::Instance* city,
                                 GameCore::BuildingTypes building, bool pillaged) {
    if (city && pillaged && city->GetOwner() == m_player->GetID()) {
        auto* map = GameCore::Context::Globals::GetMap();
        GameCore::Map::ComponentIDFixedVector plotUnits =
            map->GetUnits().GetUnits(city->GetLocation(), static_cast<uint>(0));
        GameCore::PlayerTypes pillager = GameCore::PlayerTypes(-1);
        for (auto& unit : plotUnits) pillager = unit.GetOwner();
        if (pillager != GameCore::PlayerTypes(-1)) {
            RetaliateForCityAt(city->GetLocation(), pillager);
        }
    }
}

// Linux XP2 RVA 0x294e630
void Manager::OnDistrictPillaged(GameCore::District::Instance* district) {
    if (district && district->GetOwner() == m_player->GetID()) {
        auto* map = GameCore::Context::Globals::GetMap();
        GameCore::Map::ComponentIDFixedVector plotUnits =
            map->GetUnits().GetUnits(district->GetLocation(), static_cast<uint>(0));
        GameCore::PlayerTypes pillager = GameCore::PlayerTypes(-1);
        for (auto& unit : plotUnits) pillager = unit.GetOwner();
        if (pillager != GameCore::PlayerTypes(-1)) {
            RetaliateForCityAt(district->GetCity()->GetLocation(), pillager);
        }
    }
}

// Linux XP2 RVA 0x294e740
void Manager::OnCombatOccurred(const GameCore::Combat::Results& combat) {
    const GameCore::Combat::Member* defender = combat.GetCombatMember(GameCore::Combat::MEMBER_DEFENDER);
    if (defender->GetPlayer() == m_player->GetID() &&
        combat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER) &&
        combat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER)->GetCity()) {
        RetaliateForCityAt(
            combat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER)->GetCity()->GetLocation(),
            combat.GetCombatMember(GameCore::Combat::MEMBER_ATTACKER)->GetPlayer());
    }
}

// Linux XP2 RVA 0x294e7f0
GameCore::PlotCoord Manager::GetFreeCityLocation(GameCore::PlayerTypes player, int cityNumber) {
    if (player != m_player->GetID() || cityNumber < 0 || cityNumber >= static_cast<int>(m_freeCities.get().size())) return GameCore::PlotCoord();
    return m_freeCities.get()[cityNumber].m_cityLocation;
}

// Linux XP2 RVA 0x294e870
void Manager::RetaliateForCityAt(const GameCore::PlotCoord& location,
                                 GameCore::PlayerTypes target) {
    for (auto& freeCity : m_freeCities.edit()) {
        if (freeCity.m_living && freeCity.m_cityLocation == location) {
            freeCity.StartRetaliationBehaviorTree(target);
            return;
        }
    }
}

// Linux XP2 RVA 0x294e8f0
const GameCore::FreeCities::Instance* Manager::GetFreeCityAt(const GameCore::PlotCoord& location) const {
    if (!location.IsValid()) return nullptr;
    const GameCore::FreeCities::Instance* freeCity = nullptr;
    for (auto it = m_freeCities.get().begin(); it != m_freeCities.get().end(); ++it) {
        if (it->m_living && it->m_cityLocation == location) {
            freeCity = it;
            break;
        }
    }
    return freeCity;
}

} // namespace GameCore::FreeCities

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::FreeCities {

// Linux XP2 RVA 0x294e100
void Manager::UninitializeSignals() {
    m_cityTransferredHandle.Unsubscribe();
    m_improvementPillagedHandle.Unsubscribe();
    m_buildingPillagedHandle.Unsubscribe();
    m_districtPillagedHandle.Unsubscribe();
    m_combatOccurredHandle.Unsubscribe();
    m_cityLocationHandle.Unsubscribe();
}

} // namespace GameCore::FreeCities

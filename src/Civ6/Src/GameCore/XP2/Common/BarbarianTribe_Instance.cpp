#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
}

namespace Serialization {
template<class T, int N>
IStream& operator>>(IStream&, GameCore::Utilities::WeightedVector<T, N>&);
template<class T, int N>
OStream& operator<<(OStream&, const GameCore::Utilities::WeightedVector<T, N>&);
}
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace Serialization {

static const int CurrentVersion = 15;

// Linux XP2 RVA 0x2825230
OStream& operator<<(OStream& stream,
                    const GameCore::Barbarian::Instance::ClanPlayerStats& value) {
    stream << CurrentVersion;
    stream << value.m_iRaidCount;
    stream << value.m_iHireCount;
    stream << value.m_iBribeCount;
    stream << value.m_iInciteCount;
    stream << value.m_iRansomCount;
    stream << value.m_aUnitTypesHired;
    stream << value.m_iLastTurnRaided;
    stream << value.m_iLastTurnHired;
    stream << value.m_iLastTurnBribed;
    stream << value.m_iLastTurnIncited;
    stream << value.m_iLastTurnRansomed;
    return stream;
}

// Linux XP2 RVA 0x28252e0
IStream& operator>>(IStream& stream,
                    GameCore::Barbarian::Instance::ClanPlayerStats& value) {
    int version;
    stream >> version;
    stream >> value.m_iRaidCount;
    stream >> value.m_iHireCount;
    stream >> value.m_iBribeCount;
    stream >> value.m_iInciteCount;
    stream >> value.m_iRansomCount;
    stream >> value.m_aUnitTypesHired;
    ReadVersioned(stream, value.m_iLastTurnRaided, version, 15, -1);
    ReadVersioned(stream, value.m_iLastTurnHired, version, 15, -1);
    ReadVersioned(stream, value.m_iLastTurnBribed, version, 15, -1);
    ReadVersioned(stream, value.m_iLastTurnIncited, version, 15, -1);
    ReadVersioned(stream, value.m_iLastTurnRansomed, version, 15, -1);
    return stream;
}

// Linux XP2 RVA 0x2824c40
OStream& operator<<(OStream& stream, const GameCore::Barbarian::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_tribeName),
                     GameCore::Definitions::GetBarbarianTribeNameDefinitions());
    stream << value.m_tribeIndex;
    stream << value.m_campLocation;
    stream << value.m_living;
    stream << value.m_rampageTarget;
    stream << value.m_boldness;
    stream << value.m_maxNumScouts;
    stream << value.m_curNumScouts;
    stream << value.m_turnsSinceScoutDeath;
    stream << value.m_maxStandardMilitaryUnits;
    stream << value.m_numStandardMilitaryUnits;
    stream << value.m_turnsSinceLastWarriorSpawn;
    stream << value.m_percentRangedUnits;
    stream << value.m_turnsBetweenWarriorSpawn;
    stream << value.m_requiredMeleeSpawn;
    stream << value.m_requiredRangedSpawn;
    stream << value.m_requiredSiegeSpawn;
    stream << value.m_requiredSupportSpawn;
    stream << value.m_neededUnitTags;
    stream << value.m_scoutingBehaviorTree;
    stream << value.m_raidingBehaviorTree;
    stream << value.m_cityAttackBehaviorTree;
    stream << value.m_scoutedCities;
    stream << value.m_raidedCities;
    stream << value.m_raidingScore;
    stream << value.m_turnsInEnemyTerritory;
    stream << value.m_kProperties;
    stream << value.m_clanTechs;
    stream << value.m_iTechStealTurnsCooldown;
    stream << value.m_iConversionPoints;
    stream << value.m_aPlayerBribeTurnsRemaining;
    stream << value.m_aClanPlayerStats;
    stream << value.m_aInciteTargets;
    return stream;
}

// Linux XP2 RVA 0x2824e50
IStream& operator>>(IStream& stream, GameCore::Barbarian::Instance& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_tribeName = static_cast<GameCore::BarbarianNameTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBarbarianTribeNameDefinitions()));
    stream >> value.m_tribeIndex;
    stream >> value.m_campLocation;
    stream >> value.m_living;
    ReadVersioned(stream, value.m_rampageTarget, version, 8, GameCore::PlayerTypes(-1));
    stream >> value.m_boldness;
    stream >> value.m_maxNumScouts;
    stream >> value.m_curNumScouts;
    stream >> value.m_turnsSinceScoutDeath;
    ReadVersioned(stream, value.m_maxStandardMilitaryUnits, version, 6, 0);
    ReadVersioned(stream, value.m_numStandardMilitaryUnits, version, 6, 0);
    stream >> value.m_turnsSinceLastWarriorSpawn;
    stream >> value.m_percentRangedUnits;
    stream >> value.m_turnsBetweenWarriorSpawn;
    ReadVersioned(stream, value.m_requiredMeleeSpawn, version, 3, 0);
    ReadVersioned(stream, value.m_requiredRangedSpawn, version, 3, 0);
    ReadVersioned(stream, value.m_requiredSiegeSpawn, version, 3, 0);
    ReadVersioned(stream, value.m_requiredSupportSpawn, version, 3, 0);
    ReadVersioned(stream, value.m_neededUnitTags, version, 7, value.m_neededUnitTags);
    stream >> value.m_scoutingBehaviorTree;
    stream >> value.m_raidingBehaviorTree;
    ReadVersioned(stream, value.m_cityAttackBehaviorTree, version, 4, GameCore::INVALID_ID);
    stream >> value.m_scoutedCities;
    ReadVersioned(stream, value.m_raidedCities, version, 5, value.m_raidedCities);
    value.m_raidingScore = 0;
    value.m_turnsInEnemyTerritory = 0;
    ReadVersioned(stream, value.m_raidingScore, version, 2, 0);
    ReadVersioned(stream, value.m_turnsInEnemyTerritory, version, 2, 0);
    ReadVersioned(stream, value.m_kProperties, version, 11, value.m_kProperties);
    ReadVersioned(stream, value.m_clanTechs, version, 9, value.m_clanTechs);
    ReadVersioned(stream, value.m_iTechStealTurnsCooldown, version, 9, -1);
    ReadVersioned(stream, value.m_iConversionPoints, version, 10, 0);
    ReadVersioned(stream, value.m_aPlayerBribeTurnsRemaining, version, 12,
                  value.m_aPlayerBribeTurnsRemaining);
    ReadVersioned(stream, value.m_aClanPlayerStats, version, 13, value.m_aClanPlayerStats);
    ReadVersioned(stream, value.m_aInciteTargets, version, 14, value.m_aInciteTargets);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForce.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.parts/BarbarianTribe_ExtraUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.parts/BarbarianTribe_MapCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.parts/BarbarianTribe_MapConditionSet.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include <climits>
#include <cmath>

namespace GameCore { extern YieldTypes YIELD_FOOD; }

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2825de0
inline void Instance::RecalculateLocalFoodYield() {
    m_iLocalFoodYield = 0;
    Context::Globals::GetMap()->IterateNeighbors(m_campLocation, 1,
        // Linux XP2 RVA 0x2828f20
        [this](const Map::Plot::Instance* plot) {
            if (plot && plot->GetOwner() == PlayerTypes::NO_PLAYER)
                m_iLocalFoodYield += plot->GetYield(YIELD_FOOD);
        });
    m_iLocalFoodYield = m_iLocalFoodYield > 0 ? m_iLocalFoodYield : 1;
}

// Linux XP2 RVA 0x28326e0
int Instance::GetRaidScore() const {
    return int(unsigned(m_raidingScore) + unsigned(m_turnsInEnemyTerritory));
}

// Linux XP2 RVA 0x2827580
void Instance::SetRequiredSpawn(const ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & neededUnitTags) {
    m_neededUnitTags = neededUnitTags;
}

// Linux XP2 RVA 0x2825f10
void Instance::Uninitialize() {
    Reset();
    m_aPlayerBribeTurnsRemaining.clear();
    m_aClanPlayerStats.clear();
    m_aInciteTargets.clear();
}

// Linux XP2 RVA 0x2825950
void Instance::SetWarriorSpawnRate(int rate) {
    if (rate > 0) {
        m_turnsBetweenWarriorSpawn = Rules::Economic::Get().AdjustForGameSpeed(rate);
        return;
    }
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto* tribe = name->GetTribeTypeReference();
    const bool custom = name->GetTurnsToWarriorSpawn().IsValid();
    auto& rules = Rules::Economic::Get();
    m_turnsBetweenWarriorSpawn = rules.AdjustForGameSpeed(
        custom ? name->GetTurnsToWarriorSpawn().Get() : tribe->GetTurnsToWarriorSpawn());
}

// Linux XP2 RVA 0x2826980
bool Instance::CreateMeleeUnit(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    const char* tag = tribe->GetMeleeTag();
    auto units = CreateUnits(tag, location, range, 1, false);
    m_numStandardMilitaryUnits += units.size();
    return units.size() != 0;
}

// Linux XP2 RVA 0x2826a20
bool Instance::CreateRangedUnit(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    const char* tag = tribe->GetRangedTag();
    auto units = CreateUnits(tag, location, range, 1, false);
    m_numStandardMilitaryUnits += units.size();
    return units.size() != 0;
}

// Linux XP2 RVA 0x2826ac0
bool Instance::CreateSiegeUnit(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    const char* tag = tribe->GetSiegeTag();
    auto units = CreateUnits(tag, location, range, 1, false);
    return units.size() > 0;
}

// Linux XP2 RVA 0x2826b60
bool Instance::CreateSupportUnit(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    const char* tag = tribe->GetSupportTag();
    if (!tag) return false;
    auto units = CreateUnits(tag, location, range, 1, false);
    return units.size() > 0;
}

// Linux XP2 RVA 0x2827500
void Instance::OnUnitDied(const Unit::Instance * unit) {
    if (unit->GetOwner() != m_player->GetID()) {
        m_boldness += Context::Globals::GetParameters()->BARBARIAN_BOLDNESS_PER_KILL();
    } else if (unit->GetAIType() == UnitAITypes::UNITAI_EXPLORE) {
        --m_curNumScouts;
        m_turnsSinceScoutDeath = 0;
        m_boldness += Context::Globals::GetParameters()->BARBARIAN_BOLDNESS_PER_SCOUT_LOST();
    } else {
        if (unit->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_SUPPORT) --m_numStandardMilitaryUnits;
        m_boldness += Context::Globals::GetParameters()->BARBARIAN_BOLDNESS_PER_UNIT_LOST();
    }
}

// Linux XP2 RVA 0x282b3b0
Instance::ClanPlayerStats::ClanPlayerStats()
    : m_iRaidCount(0), m_iHireCount(0), m_iBribeCount(0), m_iInciteCount(0), m_iRansomCount(0),
      m_iLastTurnRaided(-1), m_iLastTurnHired(-1), m_iLastTurnBribed(-1),
      m_iLastTurnIncited(-1), m_iLastTurnRansomed(-1) {}

// Linux XP2 RVA 0x28289b0
void Instance::ClanPlayerStats::AddHiredUnit(UnitTypes eUnitType) {
    for (auto type : m_aUnitTypesHired)
        if (type == eUnitType) return;
    m_aUnitTypesHired.push_back(eUnitType);
}

// Linux XP2 RVA 0x2825bc0
bool Instance::CreateScouts(const PlotCoord & location, int range, int num) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    auto units = CreateUnits(tribe->GetScoutTag(), location, range, num, false);
    for (auto* unit : units) unit->SetAIType(UnitAITypes::UNITAI_EXPLORE);
    m_curNumScouts += units.size();
    return units.size() != 0;
}

// Linux XP2 RVA 0x28276a0
const Definition::BarbarianAttackForce * Instance::GetAttackForceForTribe(HandicapTypes targetHandicap, bool raidingForce) const {
    for (const auto& attackForce : Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName))->GetAttackCollection()) {
        if (attackForce && attackForce->IsRaidingForce() == raidingForce) {
            if (int(targetHandicap) == -1 ||
                ((!attackForce->GetMinDifficultyReference() ||
                  int(attackForce->GetMinDifficultyReference()->GetCollectionIndex()) <= int(targetHandicap)) &&
                 (!attackForce->GetMaxDifficultyReference() ||
                  int(attackForce->GetMaxDifficultyReference()->GetCollectionIndex()) >= int(targetHandicap)))) {
                return attackForce;
            }
        }
    }
    for (const auto& attackForce : Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName))->GetTribeTypeReference()->GetAttackCollection()) {
        if (attackForce && attackForce->IsRaidingForce() == raidingForce) {
            if (int(targetHandicap) == -1 ||
                ((!attackForce->GetMinDifficultyReference() ||
                  int(attackForce->GetMinDifficultyReference()->GetCollectionIndex()) <= int(targetHandicap)) &&
                 (!attackForce->GetMaxDifficultyReference() ||
                  int(attackForce->GetMaxDifficultyReference()->GetCollectionIndex()) >= int(targetHandicap)))) {
                return attackForce;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2827590
void Instance::AdjustForceNeeded(uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, HandicapTypes handicap, bool raidingForce) const {
    const auto* force = GetAttackForceForTribe(handicap, raidingForce);
    if (!force) return;
    numMelee = force->GetNumMeleeUnits();
    numRanged = force->GetNumRangeUnits();
    numSiege = force->GetNumSiegeUnits();
    numSupport = force->GetNumSupportUnits();
    if (numMelee && !HasUnit(force->GetMeleeTag())) numMelee = 0;
    if (numRanged && !HasUnit(force->GetRangeTag())) numRanged = 0;
    if (numSiege && !HasUnit(force->GetSiegeTag())) numSiege = 0;
    if (numSupport && !HasUnit(force->GetSupportTag())) numSupport = 0;
}

// Linux XP2 RVA 0x2827830
bool Instance::HasUnit(const char * tag) const {
    const auto* tags = Context::Globals::GetTags();
    if (!tag) return false;
    const auto& definitions = Definitions::GetUnitDefinitions();
    auto unit = definitions.begin();
    const auto end = definitions.end();
    for (; unit != end; ++unit) {
        if (!tags->HasTag((*unit)->GetTypeHash(), tag)) continue;
        if (!m_player->GetUnits().CanEverTrain(UnitTypes((*unit)->GetCollectionIndex()))) continue;
        if ((*unit)->GetPrereqTechReference()) {
            if (!m_player->GetTechs().HasTech(TechTypes((*unit)->GetPrereqTechReference()->GetCollectionIndex()))) continue;
        }
        if ((*unit)->GetPrereqCivicReference() &&
            !m_player->GetCulture().HasCivic(CivicTypes((*unit)->GetPrereqCivicReference()->GetCollectionIndex()))) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28256e0
void Instance::Initialize(Player::Instance * player, int index, BarbarianNameTypes tribeType,
                          const PlotCoord & campLocation) {
    m_player = player;
    m_tribeName = tribeType;
    m_tribeIndex = index;
    m_campLocation = campLocation;
    m_living = true;
    const int invalidIndex = -1;
    m_rampageTarget = PlayerTypes(invalidIndex);
    m_boldness = 0;
    m_curNumScouts = 0;
    m_turnsSinceScoutDeath = 0;
    m_numStandardMilitaryUnits = 0;
    m_turnsSinceLastWarriorSpawn = 0;
    m_percentRangedUnits = 25;
    m_requiredMeleeSpawn = 0;
    m_requiredRangedSpawn = 0;
    m_requiredSiegeSpawn = 0;
    m_requiredSupportSpawn = 0;
    m_neededUnitTags.clear();
    m_iTechStealTurnsCooldown = invalidIndex;
    m_iConversionPoints = 0;
    m_aPlayerBribeTurnsRemaining.clear();
    m_aPlayerBribeTurnsRemaining.resize(64);
    m_aClanPlayerStats.clear();
    m_aClanPlayerStats.resize(64);
    m_aInciteTargets.clear();
    m_scoutingBehaviorTree = IDType(-1);
    m_raidingBehaviorTree = IDType(-1);
    m_cityAttackBehaviorTree = IDType(-1);
    m_raidingScore = 0;
    m_turnsInEnemyTerritory = 0;
    m_maxNumScouts = 1;
    const auto & tribeDef = Definitions::GetBarbarianTribeNameDefinitions().At(uint(tribeType));
    if (tribeDef->GetNumScouts().IsValid()) m_maxNumScouts = tribeDef->GetNumScouts().Get();
    m_maxStandardMilitaryUnits = 5;
    if (tribeDef->GetNumMilitary().IsValid())
        m_maxStandardMilitaryUnits = tribeDef->GetNumMilitary().Get();
    m_turnsBetweenWarriorSpawn = 15;
    if (tribeDef->GetTurnsToWarriorSpawn().IsValid())
        m_turnsBetweenWarriorSpawn = tribeDef->GetTurnsToWarriorSpawn().Get();
    SetWarriorSpawnRate(-1);
    if (tribeDef->GetPercentRangedUnits().IsValid())
        m_percentRangedUnits = tribeDef->GetPercentRangedUnits().Get();
    else
        m_percentRangedUnits = tribeDef->GetTribeTypeReference()->GetPercentRangedUnits();

    if (campLocation.IsValid()) {
        auto * configuration = Context::Globals::GetConfiguration();
        if (configuration && !configuration->IsWorldBuilderEditor()) {
            CreateDefender(campLocation);
            CreateScouts(campLocation, 3, m_maxNumScouts);
            CreateBonusUnits(campLocation, 3);
        }
    }
    RecalculateLocalFoodYield();
}

// Linux XP2 RVA 0x2825a00
bool Instance::CreateDefender(const PlotCoord & location) {
    const auto * tribeName = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const BarbarianTribeTypes tribe =
        BarbarianTribeTypes(tribeName->GetTribeTypeReference()->GetCollectionIndex());
    const auto & tribeDef = Definitions::GetBarbarianTribeDefinitions().At(uint(tribe));
    const char * const & defenderTag = tribeDef->GetDefenderTag();
    auto * log = Context::Globals::GetLogging()->GetLogFile(0xde69960au);
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > units =
        CreateUnits(defenderTag, location, 0, 1, false);
    const int iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (Unit::Instance *& unit : units) {
        unit->SetAIType(UnitAITypes::UNITAI_DEFENDER);
        if (log && log->IsEnabled()) {
            log->Message("%d, %s, %s, %d-%d", iGameTurn,
                         Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName))->GetTribeDisplayName(),
                         unit->GetDefinition()->GetUnitType(), unit->GetLocation().x, unit->GetLocation().y);
        }
    }
    return units.size() != 0;
}

// Linux XP2 RVA 0x2826c10
bool Instance::StartCityAttackBehaviorTree(const AI::GameModifierAnalysis & trigger) {
    if (m_raidingBehaviorTree != IDType(-1) || m_cityAttackBehaviorTree != IDType(-1)) return false;
    const auto * name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const char * operation = name->GetTribeTypeReference()->GetCityAttackOperation();
    auto & military = m_player->GetMilitaryAI();
    const uint operationHash = Utilities::MakeHash(operation);
    auto * started = military.StartMilitaryOperation(operationHash, trigger.City->GetLocation(), true);
    if (started) {
        started->SetTargetAndRallyPoints(trigger.City->GetLocation(), m_campLocation);
        started->SetEnemyPlayer(trigger.City->GetOwner());
        auto & behaviorManager = m_player->GetBehaviorTreeManager();
        auto * behaviorTree = behaviorManager.FindById(started->GetTreeManagerId());
        if (behaviorTree) {
            behaviorTree->AssignTrigger(trigger);
            String::Basic ownerName;
            ownerName.Format("Tribe %d", m_tribeIndex);
            behaviorTree->ChangeOwnerName(ownerName);
            m_cityAttackBehaviorTree = behaviorTree->GetTreeId();
        }
        Context::Globals::GetGame()->GetSignals().OnBarbarianInvasionStarted.Dispatch(m_tribeName, trigger.City);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2826d80
bool Instance::StartRaidingBehaviorTree(const AI::GameModifierAnalysis & trigger) {
    if (m_raidingBehaviorTree != IDType(-1) || m_cityAttackBehaviorTree != IDType(-1)) return false;
    const auto * name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const char * treeName = name->GetRaidingBehaviorTree();
    if (!treeName) {
        const auto * fallbackName = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
        treeName = fallbackName->GetTribeTypeReference()->GetRaidingBehaviorTree();
    }
    auto & military = m_player->GetMilitaryAI();
    const uint treeHash = Utilities::MakeHash(treeName);
    auto * started = military.StartMilitaryOperation(treeHash, trigger.City->GetLocation(), true);
    if (started) {
        started->SetTargetAndRallyPoints(trigger.City->GetLocation(), m_campLocation);
        auto & behaviorManager = m_player->GetBehaviorTreeManager();
        auto * behaviorTree = behaviorManager.FindById(started->GetTreeManagerId());
        if (behaviorTree) {
            behaviorTree->AssignTrigger(trigger);
            String::Basic ownerName;
            ownerName.Format("Tribe %d", m_tribeIndex);
            behaviorTree->ChangeOwnerName(ownerName);
            m_raidingBehaviorTree = behaviorTree->GetTreeId();
        }
        ResetRaidScore();
        Context::Globals::GetGame()->GetSignals().OnBarbarianRaidStarted.Dispatch(m_tribeName, trigger.City);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2826130
void Instance::OnTurnActivate() {
    if (!m_living || !m_campLocation.IsValid()) return;
    auto * game = Context::Globals::GetGame();
    game->GetCurrentGameTurn();
    RecalculateLocalFoodYield();
    const auto & barbarianManager = Manager::Get();
    const auto & clans = barbarianManager.GetClansManager();
    if (clans.IsActive()) {
        if (IsConversionEnabled()) {
            const int chance = game->GetParameters().BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE();
            const int roll = game->GetRandNum(100, "[BarbarianTribe_Instance] Conversion Point Chance");
            if (roll > chance) {
                const int logPoints = int(::logf(float(m_iConversionPoints)));
                const int increment = logPoints < 2 ? 1 : int(::logf(float(m_iConversionPoints)));
                m_iConversionPoints += increment;
            }
        }
        for (int i = 0; i < int(m_aPlayerBribeTurnsRemaining.size()); ++i) {
            if (m_aPlayerBribeTurnsRemaining[i] > 0) {
                --m_aPlayerBribeTurnsRemaining[i];
                if (m_aPlayerBribeTurnsRemaining[i] == 0)
                    game->GetSignals().OnBarbarianTribeBribeExpired.Dispatch(this, PlayerTypes(i));
            }
        }
        if (m_iTechStealTurnsCooldown <= 0 || m_iTechStealTurnsCooldown-- == 1) {
            const TechTypes tech = barbarianManager.GetClansManager().GetBestTechStealForTribe(this);
            if (int(tech) != -1) {
                StealTech(tech);
                int iBaseCooldown = game->GetParameters().BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD();
                iBaseCooldown = Rules::Economic::Get().AdjustForGameSpeed(iBaseCooldown);
                int iVariance = game->GetParameters().BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD();
                iVariance = Rules::Economic::Get().AdjustForGameSpeed(iVariance);
                const int iRandomVariance = game->GetRandNum(uint16(iVariance),
                    "[BarbarianTribe_Instance] Tech Steal Cooldown");
                m_iTechStealTurnsCooldown = iBaseCooldown - iVariance / 2 + iRandomVariance;
            }
        }
    }
    ++m_turnsSinceLastWarriorSpawn;
    if (m_turnsSinceLastWarriorSpawn >= m_turnsBetweenWarriorSpawn) {
        m_turnsSinceLastWarriorSpawn = 0;
        if (m_neededUnitTags.size() != 0) {
            CreateUnits(m_neededUnitTags.begin()->c_str(), m_campLocation, 1, 1, false);
            m_neededUnitTags.erase(m_neededUnitTags.begin());
        } else if (m_requiredMeleeSpawn > 0 && CreateMeleeUnit(m_campLocation, 1)) {
            --m_requiredMeleeSpawn;
        } else if (m_requiredRangedSpawn > 0 && CreateRangedUnit(m_campLocation, 1)) {
            --m_requiredRangedSpawn;
        } else if (m_requiredSiegeSpawn > 0 && CreateSiegeUnit(m_campLocation, 1)) {
            --m_requiredSiegeSpawn;
        } else if (m_requiredSupportSpawn > 0 && CreateSupportUnit(m_campLocation, 1)) {
            --m_requiredSupportSpawn;
        } else if (m_numStandardMilitaryUnits < m_maxStandardMilitaryUnits) {
            const int roll = game->GetRandNum(100, "Barbarian Ranged unit roll");
            if (m_percentRangedUnits > roll) CreateRangedUnit(m_campLocation, 1);
            else CreateMeleeUnit(m_campLocation, 1);
        }
    } else {
        if (m_curNumScouts < m_maxNumScouts && ++m_turnsSinceScoutDeath > 4) {
            CreateScouts(m_campLocation, 2, 1);
            m_turnsSinceScoutDeath = 0;
        }
    }
    const auto & behaviorManager = m_player->GetBehaviorTreeManager();
    if (m_scoutingBehaviorTree != IDType(-1) && !behaviorManager.FindById(m_scoutingBehaviorTree))
        m_scoutingBehaviorTree = IDType(-1);
    if (m_raidingBehaviorTree != IDType(-1) && !behaviorManager.FindById(m_raidingBehaviorTree))
        m_raidingBehaviorTree = IDType(-1);
    if (m_cityAttackBehaviorTree != IDType(-1) && !behaviorManager.FindById(m_cityAttackBehaviorTree))
        m_cityAttackBehaviorTree = IDType(-1);
    m_boldness += Context::Globals::GetParameters()->BARBARIAN_BOLDNESS_PER_TURN();
    if (m_raidedCities.size() != 0 && m_cityAttackBehaviorTree == IDType(-1)) {
        const auto & tribeDef = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
        const int neededBoldness = tribeDef->GetTribeTypeReference()->GetCityAttackBoldness();
        if (m_boldness < neededBoldness) return;
        AI::GameModifierAnalysis trigger;
        trigger.City = City::CManager::GetCity(m_raidedCities.back());
        if (trigger.City) {
            trigger.Count = m_tribeIndex;
            trigger.Plot = trigger.City->GetPlot();
            trigger.Handicap = Player::Manager::GetInstance().GetPlayer(trigger.City->GetOwner()).GetHandicap();
            if (!StartCityAttackBehaviorTree(trigger)) return;
        }
        m_raidedCities.pop_back();
    } else if (m_scoutedCities.size() != 0 && m_raidingBehaviorTree == IDType(-1)) {
        const auto & tribeDef = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
        const int neededBoldness = tribeDef->GetRaidingBoldness().IsValid()
            ? tribeDef->GetRaidingBoldness().Get()
            : tribeDef->GetTribeTypeReference()->GetRaidingBoldness();
        if (m_boldness < neededBoldness) return;
        AI::GameModifierAnalysis trigger;
        trigger.City = City::CManager::GetCity(m_scoutedCities.back());
        if (trigger.City) {
            trigger.Count = m_tribeIndex;
            trigger.Plot = trigger.City->GetPlot();
            trigger.Handicap = Player::Manager::GetInstance().GetPlayer(trigger.City->GetOwner()).GetHandicap();
            if (!StartRaidingBehaviorTree(trigger)) return;
        }
        m_scoutedCities.pop_back();
    }
}

// Linux XP2 RVA 0x2826f00
void Instance::OnBehaviorTreeNotice(IDType treeId) {
    const auto & tribeDef = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    auto & behaviorManager = m_player->GetBehaviorTreeManager();
    auto * const & behaviorTree = behaviorManager.FindById(treeId);
    if (!behaviorTree) return;
    int neededBoldness = -1;
    AI::GameModifierAnalysis trigger(behaviorTree->GetTrigger());
    trigger.UnitList.clear();
    if (!trigger.City) return;
    trigger.Plot = trigger.City->GetPlot();
    trigger.Handicap = Player::Manager::GetInstance().GetPlayer(trigger.City->GetOwner()).GetHandicap();
    std::function<bool(const AI::GameModifierAnalysis &)> startTree;
    ::Types::Vector<Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> > * recordCityList = &m_scoutedCities;
    bool readyForNextPhase = true;
    if (m_scoutingBehaviorTree != IDType(-1) && treeId == m_scoutingBehaviorTree) {
        neededBoldness = tribeDef->GetRaidingBoldness().IsValid() ? tribeDef->GetRaidingBoldness().Get()
            : tribeDef->GetTribeTypeReference()->GetRaidingBoldness();
        startTree = Message::Slot(this, &Instance::StartRaidingBehaviorTree);
        readyForNextPhase = m_raidingBehaviorTree == IDType(-1);
        IdList scoutingUnits;
        m_player->GetAiControlManager().GetMyUnits(treeId, scoutingUnits);
        for (const uint & scoutId : scoutingUnits) {
            Unit::Instance * scoutUnit = m_player->GetUnits().Find(scoutId);
            scoutUnit->SetBarbarianTargetPlayer(PlayerTypes(-1));
        }
    } else if (m_raidingBehaviorTree != IDType(-1) && treeId == m_raidingBehaviorTree) {
        neededBoldness = tribeDef->GetTribeTypeReference()->GetCityAttackBoldness();
        startTree = Message::Slot(this, &Instance::StartCityAttackBehaviorTree);
        recordCityList = &m_raidedCities;
    }
    if (GetPlayerBribeTurnsRemaining(trigger.City->GetOwner()) > 0) readyForNextPhase = false;
    if (m_boldness >= neededBoldness && readyForNextPhase) {
        if (startTree && !startTree(trigger))
            recordCityList->push_back(trigger.City->GetComponentID());
    } else {
        recordCityList->push_back(trigger.City->GetComponentID());
    }
}

// Linux XP2 RVA 0x2827260
void Instance::OnCitySpotted(const Unit::Instance * unit, const City::Instance * city) {
    if (m_scoutingBehaviorTree != IDType(-1) || !city ||
        !Player::Manager::GetInstance().IsMajor(city->GetOwner())) return;
    Player::Instance & opponent = Player::Manager::GetInstance().GetPlayer(city->GetOwner());
    AI::GameModifierAnalysis trigger;
    trigger.Unit = unit;
    trigger.City = city;
    trigger.Count = m_tribeIndex;
    trigger.Handicap = opponent.IsHuman() ? opponent.GetHandicap() : HandicapTypes(3);
    trigger.Plot = Context::Globals::GetMap()->GetPlotUnchecked(m_campLocation);
    trigger.UnitList.push_back(unit->GetID());
    const char * treeName = Definitions::GetBarbarianTribeNameDefinitions().At(
        uint(m_tribeName))->GetScoutingBehaviorTree();
    if (!treeName) {
        treeName = Definitions::GetBarbarianTribeNameDefinitions().At(
            uint(m_tribeName))->GetTribeTypeReference()->GetScoutingBehaviorTree();
    }
    auto * tree = m_player->GetBehaviorTreeManager().CreateOneUseBehaviorTree(treeName, "Barbarian Behavior");
    if (tree) {
        tree->AssignTrigger(trigger);
        tree->AddToAiControl(*m_player, AI::Control::ControlPriority(3));
        m_scoutingBehaviorTree = tree->GetTreeId();
    }
    const_cast<Unit::Instance *>(unit)->SetBarbarianTargetPlayer(city->GetOwner());
    Context::Globals::GetGame()->GetSignals().OnBarbarianSpottedCity.Dispatch(m_tribeName, city);
    [[maybe_unused]] const auto spotted = Utilities::MakeHash("BARBARIAN_SPOTTED_CITY");
    [[maybe_unused]] const auto raid = Utilities::MakeHash("BARBARIAN_RAID_STARTED");
    Reporting::Event::Send(0xb19dd18bu, city->GetComponentID(), unit->GetComponentID());
}

// Linux XP2 RVA 0x2827ba0
void Instance::ExpelForeignUnitsFromCamp() {
    Map::Instance & kMap = Map::EditInstance();
    const Map::UnitContainer & kUnits = kMap.GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < int(kUnits.GetLayerCount()); ++iLayerIndex) {
        Map::ComponentIDFixedVector kPlotUnits(kMap.GetUnits().GetUnitsByIndex(m_campLocation, iLayerIndex));
        for (auto & kUnitID : kPlotUnits) {
            Unit::Instance * pkUnit = Unit::CManager::EditUnit(kUnitID);
            if (pkUnit->IsBarbarian() && pkUnit->GetBarbarianTribeIndex() == m_tribeIndex) continue;
            const Player::Instance & kUnitPlayer = Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
            PlotCoord kNewCoord;
            const auto eResult = Unit::Placement::IsValidLocation(pkUnit, m_campLocation, 0x20, &kNewCoord, 2, {});
            if (int(eResult) == 2) {
                Unit::Placement::Set(pkUnit, kNewCoord, 0, 0);
                pkUnit->FinishMoves();
                if (kUnitPlayer.IsHuman()) {
                    const auto * pkTribeNameInfo = GetTribeNameReference();
                    Localization::String message =
                        Localization::Lookup("LOC_NOTIFICATION_CLAN_RAID_REPRISAL_UNIT_MOVED_MESSAGE");
                    Localization::String summary =
                        Localization::Lookup("LOC_NOTIFICATION_CLAN_RAID_REPRISAL_UNIT_MOVED_SUMMARY");
                    summary << pkUnit->GetName();
                    summary << pkTribeNameInfo->GetTribeDisplayName();
                    Reporting::Notification::Send(pkUnit->GetOwner(),
                        0x1ed7d191u, kNewCoord, message, summary);
                }
            } else {
                if (kUnitPlayer.IsHuman()) {
                    const auto * pkTribeNameInfo = GetTribeNameReference();
                    Localization::String message =
                        Localization::Lookup("LOC_NOTIFICATION_CLAN_RAID_REPRISAL_UNIT_KILLED_MESSAGE");
                    Localization::String summary =
                        Localization::Lookup("LOC_NOTIFICATION_CLAN_RAID_REPRISAL_UNIT_KILLED_SUMMARY");
                    summary << pkUnit->GetName();
                    summary << pkTribeNameInfo->GetTribeDisplayName();
                    Reporting::Notification::Send(pkUnit->GetOwner(),
                        0x3f11d594u, m_campLocation, message, summary);
                }
                Unit::Manager::Edit().Kill(pkUnit, false, PlayerTypes(-1));
            }
        }
    }
}

// Linux XP2 RVA 0x2825470
AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Tribe: %d, name: %s, %s, Location: %d %d, Boldness: %d, Scouts: %d of %d, Next Warrior: %d of %d",
        m_tribeIndex,
        Definitions::GetBarbarianTribeNameDefinitions().At(static_cast<uint>(m_tribeName))->GetTribeNameType(),
        (m_living ? "Living" : "Dead"), m_campLocation.x, m_campLocation.y, m_boldness,
        m_curNumScouts, m_maxNumScouts, m_turnsSinceLastWarriorSpawn, m_turnsBetweenWarriorSpawn);
    text.append_sprintf(", %d military of %d",
        m_numStandardMilitaryUnits, m_maxStandardMilitaryUnits);
    text.append_sprintf(", scout died %d, Raiding: %d and %d, Trees: %d and %d, Cities: ",
        m_turnsSinceScoutDeath, m_raidingScore, m_turnsInEnemyTerritory, m_scoutingBehaviorTree,
        m_raidingBehaviorTree);
    text << m_scoutedCities;
    text << m_raidedCities;
    text.append_sprintf(", [Clans Mode] Last Tech Steal turn: %d, Conversion Points: %i ",
        m_iTechStealTurnsCooldown, m_iConversionPoints);
    text << m_clanTechs;
    return text;
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x2825420
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Barbarian {
Instance::Instance() = default;
}

namespace GameCore::Barbarian {

const Instance::ClanPlayerStats & Instance::GetStats(PlayerTypes ePlayer) const {
    return m_aClanPlayerStats[uint(ePlayer)];
}

Instance::ClanPlayerStats & Instance::EditStats(PlayerTypes ePlayer) {
    return m_aClanPlayerStats[uint(ePlayer)];
}

void Instance::Reset() {
    auto& trees = m_player->GetBehaviorTreeManager();
    trees.RemoveTree(m_scoutingBehaviorTree);
    m_scoutingBehaviorTree = IDType(-1);
    trees.RemoveTree(m_raidingBehaviorTree);
    m_raidingBehaviorTree = IDType(-1);
    trees.RemoveTree(m_cityAttackBehaviorTree);
    m_cityAttackBehaviorTree = IDType(-1);
    m_aPlayerBribeTurnsRemaining.clear();
    m_aPlayerBribeTurnsRemaining.resize(64);
    m_aClanPlayerStats.clear();
    m_aClanPlayerStats.resize(64);
    m_aInciteTargets.clear();
    m_iLocalFoodYield = 0;
}

const Definition::BarbarianTribeName * Instance::GetTribeNameReference() const {
    if (int(m_tribeName) == -1) return nullptr;
    return Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
}

void Instance::ChangeConversionPoints(int iDelta) {
    if (!IsConversionEnabled()) return;
    const int next = int(unsigned(m_iConversionPoints) + unsigned(iDelta));
    SetConversionPoints(next < 0 ? 0 : next);
}

PlayerTypes Instance::SelectInciteTarget(PlayerTypes eByPlayer) const {
    const auto & kTargetsForPlayer = GetAvailableInciteTargetsForPlayer(eByPlayer);
    const auto first = kTargetsForPlayer.begin();
    if (first != kTargetsForPlayer.end()) return first->m_Element;
    return PlayerTypes::NO_PLAYER;
}

Unit::Instance * Instance::FindFirstRansomUnit(PlayerTypes ePlayer) const {
    for (Unit::Instance & unit : m_player->EditUnits()) {
        if (unit.GetBarbarianTribeIndex() != m_tribeIndex) continue;
        if (unit.IsDead() || unit.IsDelayedDeath() || unit.IsCombat()) continue;
        if (unit.GetOriginalOwner() == ePlayer) return &unit;
    }
    return nullptr;
}

::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > Instance::CreateUnits(
    const char * tag, const PlotCoord & location, int range, int numUnits, bool bUnitTypeNotTag) {
    UnitTypes bestUnit = static_cast<UnitTypes>(-1);
    DomainTypes domain;
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > createdUnits;
    if (tag) {
        if (!bUnitTypeNotTag) {
            bestUnit = FindBestAvailableUnit(tag);
        } else {
            const auto * pUnit = Definitions::GetUnitDefinitions().Find(tag);
            if (pUnit) bestUnit = static_cast<UnitTypes>(pUnit->GetCollectionIndex());
        }
        if (int(bestUnit) != -1) {
            const auto * const pkUnitInfo = Definitions::GetUnitDefinitions().At(uint(bestUnit));
            domain = Definition::Utility::NameToDomainType(pkUnitInfo->GetDomainHash());
            int numSpawned = 0;
            int numToSpawn = numUnits;
            // Linux XP2 RVA 0x2828c30
            auto unitPlacer = [&numSpawned, &createdUnits, numToSpawn, domain, bestUnit, this](const Map::Plot::Instance * plot) {
                if (numSpawned >= numToSpawn || plot->IsImpassable() ||
                    int(plot->GetCityAttributes().GetDistrictType()) != -1 || plot->GetUnitCount() != 0 ||
                    plot->IsWater() != (domain == static_cast<DomainTypes>(0))) return;
                auto * unit = Unit::Manager::Edit().InitUnit(m_player, bestUnit, PlotCoord());
                if (!unit) return;
                unit->SetBarbarianTribeIndex(m_tribeIndex);
                PlotCoord kSpawnLoc;
                if (!Unit::Placement::IsValidLocation(unit, plot->GetLocation(), 16, &kSpawnLoc, 2, {})) {
                    Unit::Manager::Edit().Kill(unit, true, PlayerTypes(-1));
                    return;
                }
                Unit::Placement::Set(unit, kSpawnLoc, 1, 0);
                createdUnits.push_back(unit);
                ++numSpawned;
                Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(unit, nullptr);
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                if (auto * log = Context::Globals::GetLogging()->GetLogFile(0x94da6ae3u))
                    log->Message("%i, %i, %s", turn, m_tribeIndex, unit->GetDefinition()->GetName());
            };
            Context::Globals::GetMap()->IterateNeighbors(location, uint(range), unitPlacer);
        }
    }
    return createdUnits;
}

void Instance::ExpelTribeUnitsFromPlayerTerritory(PlayerTypes ePlayer) {
    std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> pFunc = [ePlayer](
        const Map::Plot::Instance * plot, const Unit::Instance *, const Definition::Unit *) {
        return plot->GetOwner() == ePlayer;
    };
    Manager & kBarbarianManager = Manager::Edit();
    const ClansManager & kBarbClanManager = Manager::Get().GetClansManager();
    Player::Instance & kBarbPlayer = Context::Globals::EditPlayer(kBarbarianManager.GetPlayer()->GetID());
    Player::Units & kBarbUnits = kBarbPlayer.EditUnits();
    for (Unit::Instance & kUnitID : kBarbUnits) {
        Unit::Instance * pkUnit = kBarbUnits.Find(kUnitID.GetID());
        if (pkUnit->GetBarbarianTribeIndex() != m_tribeIndex) continue;
        if (kBarbClanManager.IsClanExcludeUnitType(pkUnit->GetType())) continue;
        if (!pkUnit->GetPlot() || pkUnit->GetPlot()->GetOwner() != ePlayer) continue;
        PlotCoord alternateLocation;
        if (int(Unit::Placement::IsValidLocation(pkUnit->GetFormation(), pkUnit->GetLocation(),
                0x20, &alternateLocation, INT_MAX, pFunc)) != 2) continue;
        Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
        Unit::Operations::Manager::Edit().Clear(pkUnit);
        Unit::Operations::Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    }
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x2825220
void GameCore::Barbarian::Instance::InitializeSignals() {
}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2825cd0
bool Instance::CreateBonusUnits(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    unsigned count = 0;
    for (const auto* extra : Definitions::GetBarbarianTribe_ExtraUnitDefinitions()) {
        if (extra->GetTribeTypeHash() == tribe->GetTribeTypeHash())
            count += CreateUnits(extra->GetUnitType(), location, range, extra->GetNumber(), true).size();
    }
    return count != 0;
}

// Linux XP2 RVA 0x2825fb0
UnitTypes Instance::FindBestAvailableUnit(const char * pTag) const {
    const auto* tags = Context::Globals::GetTags();
    const auto& manager = Manager::Get();
    GetTribeType();
    auto best = UnitTypes(-1);
    int strength = 0;
    if (!pTag) return best;
    const auto& definitions = Definitions::GetUnitDefinitions();
    auto unit = definitions.begin();
    const auto end = definitions.end();
    for (; unit != end; ++unit) {
        if (!tags->HasTag((*unit)->GetTypeHash(), pTag)) continue;
        const auto type = UnitTypes((*unit)->GetCollectionIndex());
        bool eligible = manager.CanTribeTrainUnitNow(m_tribeIndex, type);
        if (manager.GetClansManager().IsActive())
            eligible |= manager.GetClansManager().CanTribeTrainUnit(this, type);
        if (eligible && (int(best) == -1 || (*unit)->GetCombat() > strength)) {
            strength = (*unit)->GetCombat();
            best = type;
        }
    }
    return best;
}

// Linux XP2 RVA 0x28267b0
bool Instance::IsConversionEnabled() const {
    return m_iConversionPoints >= 0;
}

// Linux XP2 RVA 0x28267c0
void Instance::StealTech(TechTypes eTech) {
    if (HasClanTech(eTech)) return;
    SetHasClanTech(eTech, true);
    m_iTechStealTurnsCooldown = Context::Globals::GetGame()->GetCurrentGameTurn();
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeStoleTech.Dispatch(this, eTech);
}

// Linux XP2 RVA 0x2827970
const City::Instance * Instance::GetNearestPlayerCity(int iMaxDistance, PlayerTypes eOwner) const {
    const City::Instance * nearest = nullptr;
    int bestDistance = iMaxDistance + 1;
    auto cityId = m_scoutedCities.begin();
    const auto scoutedEnd = m_scoutedCities.end();
    for (; cityId != scoutedEnd; ++cityId) {
        Player::ComponentID id(*cityId);
        if (eOwner != PlayerTypes(-1) && id.GetOwner() != eOwner) continue;
        const auto * city = City::CManager::GetCity(id);
        if (!city) continue;
        const int distance = Context::Globals::GetMap()->GetPlotDistance(city->GetLocation(), m_campLocation);
        if (distance < bestDistance) {
            nearest = City::CManager::GetCity(city->GetComponentID());
            bestDistance = distance;
        }
    }
    auto raidedCityId = m_raidedCities.begin();
    const auto raidedEnd = m_raidedCities.end();
    for (; raidedCityId != raidedEnd; ++raidedCityId) {
        Player::ComponentID id(*raidedCityId);
        if (eOwner != PlayerTypes(-1) && id.GetOwner() != eOwner) continue;
        const auto * city = City::CManager::GetCity(id);
        if (!city) continue;
        const int distance = Context::Globals::GetMap()->GetPlotDistance(city->GetLocation(), m_campLocation);
        if (distance < bestDistance) {
            nearest = City::CManager::GetCity(city->GetComponentID());
            bestDistance = distance;
        }
    }
    if (nearest) return nearest;
    return Rules::Cities::Shared::Instance::GetNearestPlayerCity(eOwner, m_campLocation, iMaxDistance);
}

// Linux XP2 RVA 0x28281c0
void Instance::SetRampageTarget(PlayerTypes ePlayer) {
    if (m_rampageTarget != ePlayer) m_rampageTarget = ePlayer;
}

// Linux XP2 RVA 0x28281d0
void Instance::SetConversionEnabled(bool bEnable) {
    const bool bWasEnabled = IsConversionEnabled();
    if (bEnable) {
        if (bWasEnabled) return;
        m_iConversionPoints = 0;
        Reporting::Event::Send(Reporting::Event::Type(0x085098ebu), m_campLocation, m_tribeIndex);
    } else if (bWasEnabled) {
        m_iConversionPoints = -1;
        Reporting::Event::Send(Reporting::Event::Type(0xb0c7744cu), m_campLocation, m_tribeIndex);
    }
}

// Linux XP2 RVA 0x28282e0
bool Instance::HasClanTech(TechTypes eTech) const {
    for (auto tech : m_clanTechs)
        if (tech == eTech) return true;
    return false;
}

// Linux XP2 RVA 0x2828330
void Instance::SetHasClanTech(TechTypes eTech, bool bAdd) {
    if (bAdd) {
        if (!HasClanTech(eTech)) m_clanTechs.push_back(eTech);
    } else {
        for (auto it = m_clanTechs.rbegin(); it != m_clanTechs.rend(); it++)
            if (*it == eTech) m_clanTechs.erase(it);
    }
}

// Linux XP2 RVA 0x2828420
void Instance::SetConversionPoints(int iValue) {
    if (!IsConversionEnabled()) return;
    const int delta = int(unsigned(iValue) - unsigned(m_iConversionPoints));
    m_iConversionPoints = iValue;
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeConversionPointsChanged.Dispatch(this, delta);
}

// Linux XP2 RVA 0x2828500
void Instance::SetPlayerBribeTurnsRemaining(PlayerTypes ePlayer, int iTurns) {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return;
    m_aPlayerBribeTurnsRemaining[index] = iTurns < 0 ? 0 : iTurns;
    if (m_aPlayerBribeTurnsRemaining[index] <= 0) return;
    auto& trees = m_player->GetBehaviorTreeManager();
    if (GetRaidingTarget() == ePlayer) {
        trees.RemoveTree(m_raidingBehaviorTree);
        m_raidingBehaviorTree = IDType(-1);
    }
    if (GetAttackTarget() == ePlayer) {
        trees.RemoveTree(m_cityAttackBehaviorTree);
        m_cityAttackBehaviorTree = IDType(-1);
    }
}

// Linux XP2 RVA 0x28285b0
PlayerTypes Instance::GetRaidingTarget() const {
    const auto& trees = m_player->GetBehaviorTreeManager();
    if (m_raidingBehaviorTree == IDType(-1)) return PlayerTypes::NO_PLAYER;
    const auto* tree = trees.FindById(m_raidingBehaviorTree);
    if (!tree) return PlayerTypes::NO_PLAYER;
    return tree->GetTrigger().City ? tree->GetTrigger().City->GetOwner() : tree->GetTrigger().CityId.GetOwner();
}

// Linux XP2 RVA 0x2828630
PlayerTypes Instance::GetAttackTarget() const {
    const auto& trees = m_player->GetBehaviorTreeManager();
    if (m_cityAttackBehaviorTree == IDType(-1)) return PlayerTypes::NO_PLAYER;
    const auto* tree = trees.FindById(m_cityAttackBehaviorTree);
    if (!tree) return PlayerTypes::NO_PLAYER;
    return tree->GetTrigger().City ? tree->GetTrigger().City->GetOwner() : tree->GetTrigger().CityId.GetOwner();
}

// Linux XP2 RVA 0x28286b0
void Instance::ChangePlayerBribeTurnsRemaining(PlayerTypes ePlayer, int iDelta) {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return;
    const int next = int(unsigned(m_aPlayerBribeTurnsRemaining[index]) + unsigned(iDelta));
    SetPlayerBribeTurnsRemaining(ePlayer, next < 0 ? 0 : next);
}

// Linux XP2 RVA 0x2828810
void Instance::AddInciteTarget(PlayerTypes ePlayer) {
    auto it = m_aInciteTargets.begin();
    const auto end = m_aInciteTargets.end();
    for (; it != end; ++it) {
        if (it->m_Element == ePlayer) break;
    }
    if (it == end) m_aInciteTargets.push_back(ePlayer, 1);
    else ++it->m_iWeight;
    m_aInciteTargets.StableSortItems();
}

// Linux XP2 RVA 0x2828880
const Utilities::WeightedVector<PlayerTypes, 1> Instance::GetAvailableInciteTargetsForPlayer(PlayerTypes eForPlayer) const {
    Utilities::WeightedVector<PlayerTypes, 1> aResults;
    if (eForPlayer == PlayerTypes::NO_PLAYER) return aResults;
    const auto* player = Player::Manager::GetInstance().GetValidPlayer(eForPlayer);
    if (!player) return aResults;
    const auto& diplomacy = player->GetDiplomacy();
    for (const auto& target : m_aInciteTargets) {
        if (target.m_Element == eForPlayer) continue;
        if (!diplomacy.HasMet(target.m_Element)) continue;
        aResults.push_back(target.m_Element, target.m_iWeight);
    }
    return aResults;
}

} // namespace GameCore::Barbarian

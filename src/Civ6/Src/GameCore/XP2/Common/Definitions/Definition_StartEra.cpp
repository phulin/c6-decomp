#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_EvangelizeBelief.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartEraEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartEraEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23210c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23210d0
    static void AssignProperty(GameCore::Definition::StartEra * startEra, const GameCore::Definition::Era * eraReference);
};

inline const char * StartEraEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartEras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartEra * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

// Linux XP2 RVA 0x231e570
const char * StartEra::GetTypeName() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x2218100
StartEra * StartEraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226edf0
    auto* row = new StartEra();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictProductionRate(query->GetInt(1));
    row->SetEraType(query->GetText(2));
    row->SetFaith(query->GetInt(3));
    row->SetIsFirstTurnCivicChange(query->GetBool(4));
    row->SetGold(query->GetInt(5));
    row->SetGrowthRate(query->GetInt(6));
    row->SetIsIgnoreGoodyHutTurn(query->GetBool(7));
    row->SetIsObsoleteReligion(query->GetBool(8));
    row->SetProductionRate(query->GetInt(9));
    row->SetStartingAmenitiesCapital(query->GetInt(10));
    row->SetStartingAmenitiesOtherCities(query->GetInt(11));
    row->SetStartingHousingCapital(query->GetInt(12));
    row->SetStartingHousingOtherCities(query->GetInt(13));
    row->SetStartingMeleeStrengthMajor(query->GetInt(14));
    row->SetStartingMeleeStrengthMinor(query->GetInt(15));
    row->SetStartingPopulationCapital(query->GetInt(16));
    row->SetStartingPopulationOtherCities(query->GetInt(17));
    row->SetStartingRangedStrengthMajor(query->GetInt(18));
    row->SetStartingRangedStrengthMinor(query->GetInt(19));
    row->SetTiles(query->GetInt(20));
    row->SetYear(query->GetInt(21));
    return row;
}

// Linux XP2 RVA 0x2211b30
void ResolveReferences_StartEraEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartEraCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartEraEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEra.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22180c0
void StartEra::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22183c0
const char * StartEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartEras";
}

// Linux XP2 RVA 0x22183d0
const char * StartEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictProductionRate, EraType, Faith, FirstTurnCivicChange, Gold, GrowthRate, "
           "IgnoreGoodyHutTurn, ObsoleteReligion, ProductionRate, StartingAmenitiesCapital, "
           "StartingAmenitiesOtherCities, StartingHousingCapital, StartingHousingOtherCities, "
           "StartingMeleeStrengthMajor, StartingMeleeStrengthMinor, StartingPopulationCapital, "
           "StartingPopulationOtherCities, StartingRangedStrengthMajor, StartingRangedStrengthMinor, Tiles, Year"
           " FROM StartEras ORDER BY rowid";
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.parts/BoostName.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.parts/GovernmentTier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/Improvement_Tourism.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BoostBoostingCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284230
    static const char * GetPropertySql();
    // XP2 declaration 0x2284270
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * boostingCivicReference);
};

inline const char * BoostBoostingCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Boosts as T2 on T2.BoostingCivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostBoostingCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Civic * value) {
    row->SetBoostingCivicReference(value);
}

class BoostBoostingTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284290
    static const char * GetPropertySql();
    // XP2 declaration 0x22842a0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * boostingTechReference);
};

inline const char * BoostBoostingTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Boosts as T2 on T2.BoostingTechType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostBoostingTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Technology * value) {
    row->SetBoostingTechReference(value);
}

class BoostBoostReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22842c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2284320
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::BoostName * boostReference);
};

inline const char * BoostBoostReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BoostNames as T1 "
           "inner join Boosts as T2 on T2.BoostClass = T1.BoostType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostBoostReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::BoostName * value) {
    row->SetBoostReference(value);
}

class BoostBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284350
    static const char * GetPropertySql();
    // XP2 declaration 0x2284360
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Building * buildingReference);
};

inline const char * BoostBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Boosts as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

class BoostCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284380
    static const char * GetPropertySql();
    // XP2 declaration 0x2284390
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * civicReference);
};

inline const char * BoostCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Boosts as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}

class BoostDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22843b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22843c0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::District * districtReference);
};

inline const char * BoostDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Boosts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

class BoostGovernmentTierReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22843e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2284440
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::GovernmentTier * governmentTierReference);
};

inline const char * BoostGovernmentTierReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernmentTiers as T1 "
           "inner join Boosts as T2 on T2.GovernmentTierType = T1.TierType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostGovernmentTierReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::GovernmentTier * value) {
    row->SetGovernmentTierReference(value);
}

class BoostImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284470
    static const char * GetPropertySql();
    // XP2 declaration 0x2284480
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * BoostImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Boosts as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class BoostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22844a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22844b0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Resource * resourceReference);
};

inline const char * BoostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Boosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

class BoostTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22844d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22844e0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * technologyReference);
};

inline const char * BoostTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Boosts as T2 on T2.TechnologyType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}

class BoostUnit1ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit1ReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284500
    static const char * GetPropertySql();
    // XP2 declaration 0x2284510
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit1Reference);
};

inline const char * BoostUnit1ReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Boosts as T2 on T2.Unit1Type = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostUnit1ReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Unit * value) {
    row->SetUnit1Reference(value);
}

class BoostUnit2ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit2ReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284530
    static const char * GetPropertySql();
    // XP2 declaration 0x2284540
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit2Reference);
};

inline const char * BoostUnit2ReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Boosts as T2 on T2.Unit2Type = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostUnit2ReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Unit * value) {
    row->SetUnit2Reference(value);
}

// Linux XP2 RVA 0x21eb5c0
void Boost::SetBoostingCivicType(const char * boostingCivicType) {
    if (boostingCivicType) m_BoostingCivicType = ::String::Basic(boostingCivicType);
    else m_BoostingCivicType.Clear();
}

// Linux XP2 RVA 0x21eb620
void Boost::SetBoostingTechType(const char * boostingTechType) {
    if (boostingTechType) m_BoostingTechType = ::String::Basic(boostingTechType);
    else m_BoostingTechType.Clear();
}

// Linux XP2 RVA 0x21eb680
void Boost::SetBuildingType(const char * buildingType) {
    if (buildingType) m_BuildingType = ::String::Basic(buildingType);
    else m_BuildingType.Clear();
}

// Linux XP2 RVA 0x21eb6e0
void Boost::SetCivicType(const char * civicType) {
    if (civicType) m_CivicType = ::String::Basic(civicType);
    else m_CivicType.Clear();
}

// Linux XP2 RVA 0x21eb740
void Boost::SetDistrictType(const char * districtType) {
    if (districtType) m_DistrictType = ::String::Basic(districtType);
    else m_DistrictType.Clear();
}

// Linux XP2 RVA 0x21eb7a0
void Boost::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) m_GovernmentSlotType = ::String::Basic(governmentSlotType);
    else m_GovernmentSlotType.Clear();
}

// Linux XP2 RVA 0x21eb810
void Boost::SetGovernmentTierType(const char * governmentTierType) {
    if (governmentTierType) m_GovernmentTierType = ::String::Basic(governmentTierType);
    else m_GovernmentTierType.Clear();
}

// Linux XP2 RVA 0x21eb880
void Boost::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = ::String::Basic(improvementType);
    else m_ImprovementType.Clear();
}

// Linux XP2 RVA 0x21eb8f0
void Boost::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = ::String::Basic(requirementSetId);
    else m_RequirementSetId.Clear();
}

// Linux XP2 RVA 0x21eb960
void Boost::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = ::String::Basic(resourceType);
    else m_ResourceType.Clear();
}

// Linux XP2 RVA 0x21eb9d0
void Boost::SetTechnologyType(const char * technologyType) {
    if (technologyType) m_TechnologyType = ::String::Basic(technologyType);
    else m_TechnologyType.Clear();
}

// Linux XP2 RVA 0x21eba80
void Boost::SetUnit1Type(const char * unit1Type) {
    if (unit1Type) m_Unit1Type = ::String::Basic(unit1Type);
    else m_Unit1Type.Clear();
}

// Linux XP2 RVA 0x21ebaf0
void Boost::SetUnit2Type(const char * unit2Type) {
    if (unit2Type) m_Unit2Type = ::String::Basic(unit2Type);
    else m_Unit2Type.Clear();
}

// Linux XP2 RVA 0x21ebb60
Boost * BoostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2223520
    auto* row = new Boost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBoost(query->GetInt(1));
    row->SetBoostClass(query->GetText(2));
    row->SetBoostID(query->GetInt(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBoostingCivicType(nullptr);
    } else {
        row->SetBoostingCivicType(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBoostingTechType(nullptr);
    } else {
        row->SetBoostingTechType(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBuildingType(nullptr);
    } else {
        row->SetBuildingType(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCivicType(nullptr);
    } else {
        row->SetCivicType(query->GetText(7));
    }
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDistrictType(nullptr);
    } else {
        row->SetDistrictType(query->GetText(8));
    }
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGovernmentSlotType(nullptr);
    } else {
        row->SetGovernmentSlotType(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGovernmentTierType(nullptr);
    } else {
        row->SetGovernmentTierType(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetImprovementType(nullptr);
    } else {
        row->SetImprovementType(query->GetText(11));
    }
    row->SetNumItems(query->GetInt(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequirementSetId(nullptr);
    } else {
        row->SetRequirementSetId(query->GetText(13));
    }
    row->SetIsRequiresResource(query->GetBool(14));
    if (query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(15));
    }
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTechnologyType(nullptr);
    } else {
        row->SetTechnologyType(query->GetText(16));
    }
    row->SetTriggerDescription(query->GetText(17));
    row->SetTriggerId(query->GetInt(18));
    row->SetTriggerLongDescription(query->GetText(19));
    if (query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUnit1Type(nullptr);
    } else {
        row->SetUnit1Type(query->GetText(20));
    }
    if (query->ColumnType(21) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUnit2Type(nullptr);
    } else {
        row->SetUnit2Type(query->GetText(21));
    }
    return row;
}

// Linux XP2 RVA 0x21ebfb0
void ResolveReferences_BoostBoostingCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BoostBoostingCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfc0
void ResolveReferences_BoostBoostingTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BoostBoostingTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfd0
void ResolveReferences_BoostBoostReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::BoostNameCollection & targets) {
    BoostBoostReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebfe0
void ResolveReferences_BoostBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BoostBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ebff0
void ResolveReferences_BoostCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BoostCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec000
void ResolveReferences_BoostDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BoostDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec010
void ResolveReferences_BoostGovernmentTierReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::GovernmentTierCollection & targets) {
    BoostGovernmentTierReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec020
void ResolveReferences_BoostImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    BoostImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec030
void ResolveReferences_BoostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BoostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec040
void ResolveReferences_BoostTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BoostTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec050
void ResolveReferences_BoostUnit1Reference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BoostUnit1ReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec060
void ResolveReferences_BoostUnit2Reference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BoostUnit2ReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eb5a0
void Boost::SetBoostClass(const char * boostClass) {
    if (boostClass) m_BoostClass = boostClass;
    else m_BoostClass.Empty();
}

// Linux XP2 RVA 0x21eba40
void Boost::SetTriggerDescription(const char * triggerDescription) {
    if (triggerDescription) m_TriggerDescription = triggerDescription;
    else m_TriggerDescription.Empty();
}

// Linux XP2 RVA 0x21eba60
void Boost::SetTriggerLongDescription(const char * triggerLongDescription) {
    if (triggerLongDescription) m_TriggerLongDescription = triggerLongDescription;
    else m_TriggerLongDescription.Empty();
}

// Linux XP2 RVA 0x21ebf90
const char * BoostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Boosts";
}

// Linux XP2 RVA 0x21ebfa0
const char * BoostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Boost, BoostClass, BoostID, BoostingCivicType, BoostingTechType, BuildingType, "
           "CivicType, DistrictType, GovernmentSlotType, GovernmentTierType, ImprovementType, NumItems, "
           "RequirementSetId, RequiresResource, ResourceType, TechnologyType, TriggerDescription, TriggerId, "
           "TriggerLongDescription, Unit1Type, Unit2Type FROM Boosts ORDER BY rowid";
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "au/GameCore/Definition/Technology.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "au/GameCore/Definition/TechnologyBoostCollectionReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyBuildingCollectionReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyDistrictCollectionReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyEmbarkUnitReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyEraReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyImprovementCollectionPropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyImprovementTourismCollectionPropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyMandatoryObsoleteTechCollectionPropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyObsoleteTechCollectionPropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyPolicyCollectionPropertyBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereq.inl"
#include "au/GameCore/Definition/TechnologyPrereq.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "au/GameCore/Definition/TechnologyPrereqTechCollectionPropertyBuilder.cpp.h"
#include "au/GameCore/Definition/TechnologyProjectCollectionPropertyBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.parts/TechnologyRandomCost.inl"
#include "au/GameCore/Definition/TechnologyRandomCost.cpp.h"
#include "au/GameCore/Definition/TechnologyUnitCollectionPropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class TechnologyBoostCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyBoostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> > {
public:
    // XP2 declaration 0x2321ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321ee0
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
};

inline const char * TechnologyBoostCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Boosts as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyBoostCollectionReferencePropertyBuilder::AssignProperty(Technology * technology, BoostReferenceCollection && boostCollectionReference) {
    technology->SetBoostCollectionReference(std::move(boostCollectionReference));
}

class TechnologyBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2321f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2321f10
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};

inline const char * TechnologyBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyBuildingCollectionReferencePropertyBuilder::AssignProperty(Technology * technology, BuildingReferenceCollection && buildingCollectionReference) {
    technology->SetBuildingCollectionReference(std::move(buildingCollectionReference));
}

class TechnologyDistrictCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District> > {
public:
    // XP2 declaration 0x2321f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2321f40
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

inline const char * TechnologyDistrictCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyDistrictCollectionReferencePropertyBuilder::AssignProperty(Technology * technology, DistrictReferenceCollection && districtCollectionReference) {
    technology->SetDistrictCollectionReference(std::move(districtCollectionReference));
}

class TechnologyEmbarkUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyEmbarkUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2321f70
    static void AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Unit * embarkUnitReference);
};

inline const char * TechnologyEmbarkUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.EmbarkUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TechnologyEmbarkUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * row, const GameCore::Definition::Unit * value) {
    row->SetEmbarkUnitReference(value);
}

class TechnologyEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2321fa0
    static void AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Era * eraReference);
};

inline const char * TechnologyEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Technologies as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

class TechnologyImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement> > {
public:
    // XP2 declaration 0x2321fc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322000
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ImprovementReferenceCollection && improvementCollection);
};

inline const char * TechnologyImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyImprovementCollectionPropertyBuilder::AssignProperty(Technology * technology, ImprovementReferenceCollection && improvementCollection) {
    technology->SetImprovementCollection(std::move(improvementCollection));
}

class TechnologyImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x23222e0
    static const char * GetPropertySql();
    // XP2 declaration 0x23222f0
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
};

inline const char * TechnologyImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Tourism as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyImprovementTourismCollectionPropertyBuilder::AssignProperty(Technology * technology, Improvement_TourismReferenceCollection && improvementTourismCollection) {
    technology->SetImprovementTourismCollection(std::move(improvementTourismCollection));
}

class TechnologyMandatoryObsoleteTechCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2322310
    static const char * GetPropertySql();
    // XP2 declaration 0x2322320
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection);
};

inline const char * TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.MandatoryObsoleteTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::AssignProperty(Technology * technology, UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    technology->SetMandatoryObsoleteTechCollection(std::move(mandatoryObsoleteTechCollection));
}

class TechnologyObsoleteTechCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2322340
    static const char * GetPropertySql();
    // XP2 declaration 0x2322350
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection);
};

inline const char * TechnologyObsoleteTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.ObsoleteTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyObsoleteTechCollectionPropertyBuilder::AssignProperty(Technology * technology, UnitReferenceCollection && obsoleteTechCollection) {
    technology->SetObsoleteTechCollection(std::move(obsoleteTechCollection));
}

class TechnologyPolicyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> > {
public:
    // XP2 declaration 0x2322370
    static const char * GetPropertySql();
    // XP2 declaration 0x2322380
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

inline const char * TechnologyPolicyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyPolicyCollectionPropertyBuilder::AssignProperty(Technology * technology, PolicyReferenceCollection && policyCollection) {
    technology->SetPolicyCollection(std::move(policyCollection));
}

class TechnologyPrereqTechCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> > {
public:
    // XP2 declaration 0x23223a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322430
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection);
};

inline const char * TechnologyPrereqTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TechnologyPrereqs as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.Technology "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyPrereqTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection) {
    technology->SetPrereqTechCollection(std::move(prereqTechCollection));
}

class TechnologyProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
public:
    // XP2 declaration 0x2322720
    static const char * GetPropertySql();
    // XP2 declaration 0x2322730
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};

inline const char * TechnologyProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyProjectCollectionPropertyBuilder::AssignProperty(Technology * technology, ProjectReferenceCollection && projectCollection) {
    technology->SetProjectCollection(std::move(projectCollection));
}

class TechnologyUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2322750
    static const char * GetPropertySql();
    // XP2 declaration 0x2322760
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && unitCollection);
};

inline const char * TechnologyUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TechnologyUnitCollectionPropertyBuilder::AssignProperty(Technology * technology, UnitReferenceCollection && unitCollection) {
    technology->SetUnitCollection(std::move(unitCollection));
}

// Linux XP2 RVA 0x2280a80
// Linux XP2 RVA 0x2280b60

// Linux XP2 RVA 0x22194c0
void Technology::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = ::String::Basic(advisorType);
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x2219520
void Technology::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x2219580
void Technology::SetEmbarkUnitType(const char * embarkUnitType) {
    if (embarkUnitType) m_EmbarkUnitType = ::String::Basic(embarkUnitType);
    else m_EmbarkUnitType.Clear();
}

// Linux XP2 RVA 0x2219660
Technology * TechnologyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22709c0
    auto* row = new Technology();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(1));
    }
    row->SetIsBarbarianFree(query->GetBool(2));
    row->SetCost(query->GetInt(3));
    row->SetIsCritical(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(5));
    }
    row->SetIsEmbarkAll(query->GetBool(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEmbarkUnitType(nullptr);
    } else {
        row->SetEmbarkUnitType(query->GetText(7));
    }
    row->SetEraType(query->GetText(8));
    row->SetName(query->GetText(9));
    row->SetIsRepeatable(query->GetBool(10));
    row->SetTechnologyType(query->GetText(11));
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUITreeRow(Optional<int>(nullptr));
    } else {
        row->SetUITreeRow(Optional<int>(query->GetInt(12)));
    }
    return row;
}

// Linux XP2 RVA 0x2211c70
void ResolveReferences_TechnologyBoostCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::BoostCollection & targets) {
    TechnologyBoostCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c80
void ResolveReferences_TechnologyBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    TechnologyBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211c90
void ResolveReferences_TechnologyDistrictCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    TechnologyDistrictCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ca0
void ResolveReferences_TechnologyEmbarkUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyEmbarkUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211cb0
void ResolveReferences_TechnologyEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::EraCollection & targets) {
    TechnologyEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211cc0
void ResolveReferences_TechnologyImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    TechnologyImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211cd0
void ResolveReferences_TechnologyImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::Improvement_TourismCollection & targets) {
    TechnologyImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ce0
void ResolveReferences_TechnologyMandatoryObsoleteTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211cf0
void ResolveReferences_TechnologyObsoleteTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyObsoleteTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d00
void ResolveReferences_TechnologyPolicyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    TechnologyPolicyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d10
void ResolveReferences_TechnologyPrereqTechCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::TechnologyPrereqCollection & targets) {
    TechnologyPrereqTechCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d20
void ResolveReferences_TechnologyProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    TechnologyProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d30
void ResolveReferences_TechnologyUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    TechnologyUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

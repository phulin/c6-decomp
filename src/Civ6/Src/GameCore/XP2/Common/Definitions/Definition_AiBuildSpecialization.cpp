#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecialization.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class AiBuildSpecializationPriorityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282e30
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e60
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * priorityReference);
};

inline const char * AiBuildSpecializationPriorityReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join AiBuildSpecializations as T2 on T2.PrioritizationYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void AiBuildSpecializationPriorityReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization * row, const GameCore::Definition::Yield * value) {
    row->SetPriorityReference(value);
}

class AiBuildSpecializationYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e90
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * yieldReference);
};

inline const char * AiBuildSpecializationYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join AiBuildSpecializations as T2 on T2.BuildingYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void AiBuildSpecializationYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21e8510
void AiBuildSpecialization::SetBuildingYield(const char * buildingYield) {
    if (buildingYield) m_BuildingYield = buildingYield;
    else m_BuildingYield.Clear();
}

// Linux XP2 RVA 0x21e85b0
GameCore::Definition::AiBuildSpecialization * AiBuildSpecializationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22211a0
    auto* row = new AiBuildSpecialization();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBuildingYield(nullptr);
    } else {
        row->SetBuildingYield(query->GetText(1));
    }
    row->SetIsIncludeDefense(query->GetBool(2));
    row->SetIsIncludeMilitaryUnits(query->GetBool(3));
    row->SetIsIncludePopulation(query->GetBool(4));
    row->SetIsIncludeTradeUnits(query->GetBool(5));
    row->SetPrioritizationYield(query->GetText(6));
    row->SetPriorityOffset(query->GetInt(7));
    row->SetSpecializationType(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x21e8750
void ResolveReferences_AiBuildSpecializationPriorityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiBuildSpecializationCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    AiBuildSpecializationPriorityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8760
void ResolveReferences_AiBuildSpecializationYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiBuildSpecializationCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    AiBuildSpecializationYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8570
void AiBuildSpecialization::SetPrioritizationYield(const char * prioritizationYield) {
    if (prioritizationYield) {
        m_PrioritizationYield = prioritizationYield;
    } else {
        m_PrioritizationYield.Empty();
    }
}

// Linux XP2 RVA 0x21e8590
void AiBuildSpecialization::SetSpecializationType(const char * specializationType) {
    if (specializationType) {
        m_SpecializationType = specializationType;
    } else {
        m_SpecializationType.Empty();
    }
}

// Linux XP2 RVA 0x21e8730
const char * AiBuildSpecializationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiBuildSpecializations";
}

// Linux XP2 RVA 0x21e8740
const char * AiBuildSpecializationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingYield, IncludeDefense, IncludeMilitaryUnits, IncludePopulation, "
           "IncludeTradeUnits, PrioritizationYield, PriorityOffset, SpecializationType FROM "
           "AiBuildSpecializations ORDER BY rowid";
}

} // namespace GameCore::Definition

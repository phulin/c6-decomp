#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Resource_HarvestPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320520
    static const char * GetPropertySql();
    // XP2 declaration 0x2320530
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * Resource_HarvestPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Resource_Harvests as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Resource_HarvestPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class Resource_HarvestYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320550
    static const char * GetPropertySql();
    // XP2 declaration 0x2320560
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Resource_HarvestYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Resource_Harvests as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Resource_HarvestYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x2215dc0
void Resource_Harvest::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2215e80
GameCore::Definition::Resource_Harvest * Resource_HarvestCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c960
    auto* row = new Resource_Harvest();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAmount(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(2));
    }
    row->SetResourceType(query->GetText(3));
    row->SetYieldType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x22119d0
void ResolveReferences_Resource_HarvestPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Resource_HarvestPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119e0
void ResolveReferences_Resource_HarvestYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_HarvestYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_Harvest.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215e20
void Resource_Harvest::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2215e40
void Resource_Harvest::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2215f80
const char * Resource_HarvestCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Harvests";
}

// Linux XP2 RVA 0x2215f90
const char * Resource_HarvestCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Amount, PrereqTech, ResourceType, YieldType FROM Resource_Harvests ORDER BY rowid";
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Resource_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23205b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23205c0
    static void AssignProperty(GameCore::Definition::Resource_YieldChange * resource_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Resource_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Resource_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Resource_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x2216760
GameCore::Definition::Resource_YieldChange * Resource_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226cf90
    auto* row = new Resource_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2211a00
void ResolveReferences_Resource_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.parts/Resource_YieldChange.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216720
void Resource_YieldChange::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2216740
void Resource_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2216820
const char * Resource_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_YieldChanges";
}

// Linux XP2 RVA 0x2216830
const char * Resource_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, YieldChange, YieldType FROM Resource_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition

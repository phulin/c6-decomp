#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Resource_TradeRouteYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320580
    static const char * GetPropertySql();
    // XP2 declaration 0x2320590
    static void AssignProperty(GameCore::Definition::Resource_TradeRouteYield * resource_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Resource_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Resource_TradeRouteYields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Resource_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_TradeRouteYield * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x2216540
GameCore::Definition::Resource_TradeRouteYield * Resource_TradeRouteYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226cda0
    auto* row = new Resource_TradeRouteYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x22119f0
void ResolveReferences_Resource_TradeRouteYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_TradeRouteYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2216500
void Resource_TradeRouteYield::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2216520
void Resource_TradeRouteYield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2216600
const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_TradeRouteYields";
}

// Linux XP2 RVA 0x2216610
const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, YieldChange, YieldType FROM Resource_TradeRouteYields ORDER BY rowid";
}

} // namespace GameCore::Definition

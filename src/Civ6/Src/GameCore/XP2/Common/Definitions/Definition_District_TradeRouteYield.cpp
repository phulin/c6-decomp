#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class District_TradeRouteYieldDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc30
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc60
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::District * districtReference);
};

inline const char * District_TradeRouteYieldDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join District_TradeRouteYields as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void District_TradeRouteYieldDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_TradeRouteYield * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

class District_TradeRouteYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc80
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc90
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};

inline const char * District_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join District_TradeRouteYields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void District_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_TradeRouteYield * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21f5ab0
GameCore::Definition::District_TradeRouteYield * District_TradeRouteYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230b90
    auto* row = new District_TradeRouteYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetYieldChangeAsDomesticDestination(query->GetFloat(2));
    row->SetYieldChangeAsInternationalDestination(query->GetFloat(3));
    row->SetYieldChangeAsOrigin(query->GetFloat(4));
    row->SetYieldType(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x21f5bc0
void ResolveReferences_District_TradeRouteYieldDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_TradeRouteYieldCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_TradeRouteYieldDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5bd0
void ResolveReferences_District_TradeRouteYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_TradeRouteYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    District_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.parts/District_TradeRouteYield.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5a70
void District_TradeRouteYield::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f5a90
void District_TradeRouteYield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x21f5ba0
const char * District_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_TradeRouteYields";
}

// Linux XP2 RVA 0x21f5bb0
const char * District_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChangeAsDomesticDestination, YieldChangeAsInternationalDestination,"
           " YieldChangeAsOrigin, YieldType FROM District_TradeRouteYields ORDER BY rowid";
}

} // namespace GameCore::Definition

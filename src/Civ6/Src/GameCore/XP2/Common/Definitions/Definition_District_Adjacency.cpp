#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class District_AdjacencyYieldChangeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fa10
    static const char * GetPropertySql();
    // XP2 declaration 0x228fa90
    static void AssignProperty(GameCore::Definition::District_Adjacency * district_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
};

inline const char * District_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacency_YieldChanges as T1 inner join District_Adjacencies as T2 "
           "on T2.YieldChangeId = T1.ID where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void District_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_Adjacency * row, const GameCore::Definition::Adjacency_YieldChange * change) {
    row->SetYieldChangeReference(change);
}

// Linux XP2 RVA 0x21f54a0
GameCore::Definition::District_Adjacency * District_AdjacencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230220
    auto* row = new District_Adjacency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetYieldChangeId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f5560
void ResolveReferences_District_AdjacencyYieldChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_AdjacencyCollection & rows, const GameCore::Definition::Adjacency_YieldChangeCollection & targets) {
    District_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5460
void District_Adjacency::SetDistrictType(const char * type) {
    if (type) {
        m_DistrictType = type;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f5480
void District_Adjacency::SetYieldChangeId(const char * id) {
    if (id) {
        m_YieldChangeId = id;
    } else {
        m_YieldChangeId.Empty();
    }
}

// Linux XP2 RVA 0x21f5540
const char * District_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_Adjacencies";
}

// Linux XP2 RVA 0x21f5550
const char * District_AdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChangeId FROM District_Adjacencies ORDER BY rowid";
}

} // namespace GameCore::Definition

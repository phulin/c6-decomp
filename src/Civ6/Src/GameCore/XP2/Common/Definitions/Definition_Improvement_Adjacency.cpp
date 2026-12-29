#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_AdjacencyYieldChangeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22989e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a10
    static void AssignProperty(GameCore::Definition::Improvement_Adjacency * improvement_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
};

inline const char * Improvement_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacency_YieldChanges as T1 "
           "inner join Improvement_Adjacencies as T2 on T2.YieldChangeId = T1.ID "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Adjacency * row, const GameCore::Definition::Adjacency_YieldChange * value) {
    row->SetYieldChangeReference(value);
}

// Linux XP2 RVA 0x21ffca0
GameCore::Definition::Improvement_Adjacency * Improvement_AdjacencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223b7b0
    auto* row = new Improvement_Adjacency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetYieldChangeId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21ffd60
void ResolveReferences_Improvement_AdjacencyYieldChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_AdjacencyCollection & rows, const GameCore::Definition::Adjacency_YieldChangeCollection & targets) {
    Improvement_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_Adjacency.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffc60
void Improvement_Adjacency::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x21ffc80
void Improvement_Adjacency::SetYieldChangeId(const char * yieldChangeId) {
    if (yieldChangeId) {
        m_YieldChangeId = yieldChangeId;
    } else {
        m_YieldChangeId.Empty();
    }
}

// Linux XP2 RVA 0x21ffd40
const char * Improvement_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_Adjacencies";
}

// Linux XP2 RVA 0x21ffd50
const char * Improvement_AdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, YieldChangeId FROM Improvement_Adjacencies ORDER BY rowid";
}

} // namespace GameCore::Definition

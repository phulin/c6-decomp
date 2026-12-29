#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.parts/ExcludedAdjacency.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ExcludedAdjacencyTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22927f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292830
    static void AssignProperty(GameCore::Definition::ExcludedAdjacency * excludedAdjacency, const GameCore::Definition::Trait * traitReference);
};

inline const char * ExcludedAdjacencyTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedAdjacencies as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ExcludedAdjacencyTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedAdjacency * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

// Linux XP2 RVA 0x21f8330
GameCore::Definition::ExcludedAdjacency * ExcludedAdjacencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2232fb0
    auto* row = new ExcludedAdjacency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTraitType(query->GetText(1));
    row->SetYieldChangeId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f83f0
void ResolveReferences_ExcludedAdjacencyTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedAdjacencyCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedAdjacencyTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f82f0
void ExcludedAdjacency::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x21f8310
void ExcludedAdjacency::SetYieldChangeId(const char * yieldChangeId) {
    if (yieldChangeId) {
        m_YieldChangeId = yieldChangeId;
    } else {
        m_YieldChangeId.Empty();
    }
}

// Linux XP2 RVA 0x21f83d0
const char * ExcludedAdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedAdjacencies";
}

// Linux XP2 RVA 0x21f83e0
const char * ExcludedAdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TraitType, YieldChangeId FROM ExcludedAdjacencies ORDER BY rowid";
}

} // namespace GameCore::Definition

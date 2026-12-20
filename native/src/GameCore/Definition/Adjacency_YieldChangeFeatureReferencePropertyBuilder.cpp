#include "GameCore/Definition/Adjacency_YieldChangeFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2281f70
const char * Adjacency_YieldChangeFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.AdjacentFeature = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2281fd0
void Adjacency_YieldChangeFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}

} // namespace GameCore::Definition

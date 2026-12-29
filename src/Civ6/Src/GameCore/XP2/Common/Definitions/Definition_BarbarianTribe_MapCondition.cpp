#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.parts/BarbarianTribe_MapCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.parts/BarbarianTribe_MapConditionSet.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283c80
    static void AssignProperty(GameCore::Definition::BarbarianTribe_MapCondition * barbarianTribe_MapCondition, const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference);
};

inline const char * BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribe_MapConditionSets as T1 "
           "inner join BarbarianTribe_MapConditions as T2 on T2.MapConditionSetType = T1.MapConditionSetType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe_MapCondition * row, const GameCore::Definition::BarbarianTribe_MapConditionSet * value) {
    row->SetMapConditionSetTypeReference(value);
}

void BarbarianTribe_MapCondition::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
        m_TerrainTypeHash = GameCore::Utilities::MakeHash(terrainType);
    } else {
        m_TerrainType.Clear();
        m_TerrainTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea950
GameCore::Definition::BarbarianTribe_MapCondition * BarbarianTribe_MapConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222990
    auto* row = new BarbarianTribe_MapCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFeatureType(nullptr);
    } else {
        row->SetFeatureType(query->GetText(1));
    }
    row->SetIsInvert(query->GetBool(2));
    row->SetMapConditionSetType(query->GetText(3));
    row->SetRange(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTerrainType(nullptr);
    } else {
        row->SetTerrainType(query->GetText(6));
    }
    return row;
}

// Linux XP2 RVA 0x21eaaf0
void ResolveReferences_BarbarianTribe_MapConditionMapConditionSetTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribe_MapConditionCollection & rows, const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & targets) {
    BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ea790
void BarbarianTribe_MapCondition::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Clear();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea810
void BarbarianTribe_MapCondition::SetMapConditionSetType(const char * mapConditionSetType) {
    if (mapConditionSetType) {
        m_MapConditionSetType = mapConditionSetType;
        m_MapConditionSetTypeHash = GameCore::Utilities::MakeHash(mapConditionSetType);
    } else {
        m_MapConditionSetType.Empty();
        m_MapConditionSetTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea850
void BarbarianTribe_MapCondition::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Clear();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eaad0
const char * BarbarianTribe_MapConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_MapConditions";
}

// Linux XP2 RVA 0x21eaae0
const char * BarbarianTribe_MapConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, Invert, MapConditionSetType, Range, ResourceType, TerrainType FROM "
           "BarbarianTribe_MapConditions ORDER BY rowid";
}

} // namespace GameCore::Definition

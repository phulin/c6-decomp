#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298c40
    static const char * GetPropertySql();
    // XP2 declaration 0x2298c70
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidAdjacentResources as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298c90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ca0
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Resource * resourceReference);
};

inline const char * Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Improvement_ValidAdjacentResources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

// Linux XP2 RVA 0x2200580
GameCore::Definition::Improvement_ValidAdjacentResource * Improvement_ValidAdjacentResourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c470
    auto* row = new Improvement_ValidAdjacentResource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2200640
void ResolveReferences_Improvement_ValidAdjacentResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentResourceCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200650
void ResolveReferences_Improvement_ValidAdjacentResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.parts/Improvement_ValidAdjacentResource.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200540
void Improvement_ValidAdjacentResource::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200560
void Improvement_ValidAdjacentResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2200620
const char * Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidAdjacentResources";
}

// Linux XP2 RVA 0x2200630
const char * Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, ResourceType FROM Improvement_ValidAdjacentResources ORDER BY rowid";
}

} // namespace GameCore::Definition

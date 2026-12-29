#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_ValidResourceImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298e50
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e80
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Improvement_ValidResourceImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidResources as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class Improvement_ValidResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ea0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298eb0
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Resource * resourceReference);
};

inline const char * Improvement_ValidResourceResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Improvement_ValidResources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

// Linux XP2 RVA 0x2200b80
GameCore::Definition::Improvement_ValidResource * Improvement_ValidResourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223ce80
    auto* row = new Improvement_ValidResource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetIsMustRemoveFeature(query->GetBool(2));
    row->SetResourceType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2200c60
void ResolveReferences_Improvement_ValidResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200c70
void ResolveReferences_Improvement_ValidResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Improvement_ValidResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200b40
void Improvement_ValidResource::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200b60
void Improvement_ValidResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2200c40
const char * Improvement_ValidResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidResources";
}

// Linux XP2 RVA 0x2200c50
const char * Improvement_ValidResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, MustRemoveFeature, ResourceType FROM Improvement_ValidResources ORDER"
           " BY rowid";
}

} // namespace GameCore::Definition

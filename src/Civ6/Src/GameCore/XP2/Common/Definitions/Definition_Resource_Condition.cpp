#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Resource_ConditionResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320470
    static const char * GetPropertySql();
    // XP2 declaration 0x2320490
    static void AssignProperty(GameCore::Definition::Resource_Condition * resource_Condition, const GameCore::Definition::Resource * resourceReference);
};

inline const char * Resource_ConditionResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Resource_Conditions as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Resource_ConditionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Condition * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

// Linux XP2 RVA 0x231de00
const char * Resource_Condition::GetTypeName() const {
    return m_ResourceType.c_str();
}

GameCore::Definition::Resource_Condition * Resource_ConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c4b0
    auto* row = new Resource_Condition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceType(query->GetText(1));
    row->SetIsUnlocksFromEffect(query->GetBool(2));
    return row;
}

// Linux XP2 RVA 0x22119a0
void ResolveReferences_Resource_ConditionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConditionCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Resource_ConditionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.parts/Resource_Condition.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215980
void Resource_Condition::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2215a60
const char * Resource_ConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Conditions";
}

// Linux XP2 RVA 0x2215a70
const char * Resource_ConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, UnlocksFromEffect FROM Resource_Conditions ORDER BY rowid";
}

} // namespace GameCore::Definition

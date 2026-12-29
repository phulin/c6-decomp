#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartBiasResourceCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320fd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320fe0
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Civilization * civilizationReference);
};

inline const char * StartBiasResourceCivilizationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join StartBiasResources as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartBiasResourceCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * row, const GameCore::Definition::Civilization * value) {
    row->SetCivilizationReference(value);
}

class StartBiasResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321000
    static const char * GetPropertySql();
    // XP2 declaration 0x2321010
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Resource * resourceReference);
};

inline const char * StartBiasResourceResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join StartBiasResources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartBiasResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

// Linux XP2 RVA 0x2217da0
GameCore::Definition::StartBiasResource * StartBiasResourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e790
    auto* row = new StartBiasResource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    row->SetTier(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x2211ae0
void ResolveReferences_StartBiasResourceCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasResourceCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasResourceCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211af0
void ResolveReferences_StartBiasResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    StartBiasResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2217d40
void StartBiasResource::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217d80
void StartBiasResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2217e60
const char * StartBiasResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasResources";
}

// Linux XP2 RVA 0x2217e70
const char * StartBiasResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, ResourceType, Tier FROM StartBiasResources ORDER BY rowid";
}

} // namespace GameCore::Definition

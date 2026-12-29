#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceCorporation.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e010
const char * ResourceCorporation::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x2215640
GameCore::Definition::ResourceCorporation * ResourceCorporationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c390
    auto* row = new ResourceCorporation();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceEffect(nullptr);
    } else {
        row->SetResourceEffect(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceEffectTExt(nullptr);
    } else {
        row->SetResourceEffectTExt(query->GetText(2));
    }
    row->SetResourceType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215540
void ResourceCorporation::SetResourceEffect(const char * resourceEffect) {
    if (resourceEffect) m_ResourceEffect = resourceEffect;
    else m_ResourceEffect.Clear();
}

// Linux XP2 RVA 0x22155a0
void ResourceCorporation::SetResourceEffectTExt(const char * resourceEffectTExt) {
    if (resourceEffectTExt) m_ResourceEffectTExt = resourceEffectTExt;
    else m_ResourceEffectTExt.Clear();
}

// Linux XP2 RVA 0x2215600
void ResourceCorporation::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2215740
const char * ResourceCorporationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ResourceCorporations";
}

// Linux XP2 RVA 0x2215750
const char * ResourceCorporationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceEffect, ResourceEffectTExt, ResourceType FROM ResourceCorporations ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition

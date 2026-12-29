#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.parts/GreatWork_ImprovementType.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.parts/GreatWork_ImprovementType.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c7d0
const char * GreatWork_ImprovementType::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

void GreatWork_ImprovementType::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Clear();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fde60
GameCore::Definition::GreatWork_ImprovementType * GreatWork_ImprovementTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22392d0
    auto* row = new GreatWork_ImprovementType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetImprovementType(nullptr);
    } else {
        row->SetImprovementType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(3));
    }
    return row;
}

// Linux XP2 RVA 0x21fdd20
void GreatWork_ImprovementType::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fdd60
void GreatWork_ImprovementType::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Clear();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fdf60
const char * GreatWork_ImprovementTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks_ImprovementType";
}

// Linux XP2 RVA 0x21fdf70
const char * GreatWork_ImprovementTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, ImprovementType, ResourceType FROM GreatWorks_ImprovementType ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition

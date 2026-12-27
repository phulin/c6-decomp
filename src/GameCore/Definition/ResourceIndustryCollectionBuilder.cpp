#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "au/GameCore/Definition/ResourceIndustryCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215860
GameCore::Definition::ResourceIndustry * ResourceIndustryCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c420
    auto* row = new ResourceIndustry();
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

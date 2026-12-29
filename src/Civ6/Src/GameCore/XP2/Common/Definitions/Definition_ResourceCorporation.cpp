#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceCorporation.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ResourceCorporation.cpp.h"
#include "au/GameCore/Definition/ResourceCorporationCollectionBuilder.cpp.h"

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

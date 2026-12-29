#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Resource_Harvest.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215dc0
void Resource_Harvest::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Resource_HarvestCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215e80
GameCore::Definition::Resource_Harvest * Resource_HarvestCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c960
    auto* row = new Resource_Harvest();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAmount(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(2));
    }
    row->SetResourceType(query->GetText(3));
    row->SetYieldType(query->GetText(4));
    return row;
}

} // namespace GameCore::Definition

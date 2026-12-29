#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Season.cpp.h"
#include "au/GameCore/Definition/SeasonCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e340
const char * Season::GetTypeName() const {
    return m_SeasonType.c_str();
}

// Linux XP2 RVA 0x29651f0
const char * Season::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2217690
GameCore::Definition::Season * SeasonCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e1e0
    auto* row = new Season();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetSeasonType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition

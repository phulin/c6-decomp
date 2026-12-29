#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TargetType.cpp.h"
#include "au/GameCore/Definition/TargetTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219420
GameCore::Definition::TargetType * TargetTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270970
    auto* row = new TargetType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTargetType(query->GetText(1));
    return row;
}

} // namespace GameCore::Definition

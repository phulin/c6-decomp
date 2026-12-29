#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/PseudoYieldCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207900
GameCore::Definition::PseudoYield * PseudoYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22441b0
    auto* row = new PseudoYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultValue(query->GetFloat(1));
    row->SetPseudoYieldType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition

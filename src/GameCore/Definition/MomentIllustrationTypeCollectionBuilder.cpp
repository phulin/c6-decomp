#include "GameCore/Definition/MomentIllustrationTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "au/GameCore/Definition/MomentIllustrationTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203340
GameCore::Definition::MomentIllustrationType * MomentIllustrationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f430
    auto* row = new MomentIllustrationType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMomentIllustrationType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition

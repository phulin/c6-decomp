#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustration.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/MomentIllustration.cpp.h"
#include "au/GameCore/Definition/MomentIllustrationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203200
GameCore::Definition::MomentIllustration * MomentIllustrationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f390
    auto* row = new MomentIllustration();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGameDataType(query->GetText(1));
    row->SetMomentDataType(query->GetText(2));
    row->SetMomentIllustrationType(query->GetText(3));
    row->SetTexture(query->GetText(4));
    return row;
}

} // namespace GameCore::Definition

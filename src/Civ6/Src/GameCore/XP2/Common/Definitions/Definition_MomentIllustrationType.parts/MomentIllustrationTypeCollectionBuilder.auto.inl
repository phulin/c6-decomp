#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustrationType.h"
namespace GameCore::Definition {
inline const char * MomentIllustrationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentIllustrationTypes";
}
}
namespace GameCore::Definition {
inline const char * MomentIllustrationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentIllustrationType FROM MomentIllustrationTypes ORDER BY rowid";
}
}

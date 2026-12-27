#pragma once
#include "GameCore/Definition/MomentIllustrationTypeCollectionBuilder.hpp"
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

#pragma once
#include "GameCore/Definition/MomentIllustrationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * MomentIllustrationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentIllustrations";
}
}
namespace GameCore::Definition {
inline const char * MomentIllustrationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GameDataType, MomentDataType, MomentIllustrationType, Texture FROM MomentIllustrations"
           " ORDER BY rowid";
}
}

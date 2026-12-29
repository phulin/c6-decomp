#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustration.h"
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

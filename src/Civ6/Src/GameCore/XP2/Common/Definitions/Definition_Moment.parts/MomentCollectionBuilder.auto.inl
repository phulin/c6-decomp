#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
namespace GameCore::Definition {
inline const char * MomentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Moments";
}
}
namespace GameCore::Definition {
inline const char * MomentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BackgroundTexture, CommemorationType, Description, EraScore, IconTexture, "
           "InstanceDescription, InterestLevel, MaximumGameEra, MinimumGameEra, MomentIllustrationType, "
           "MomentType, Name, ObsoleteEra, RepeatTurnCooldown FROM Moments ORDER BY rowid";
}
}

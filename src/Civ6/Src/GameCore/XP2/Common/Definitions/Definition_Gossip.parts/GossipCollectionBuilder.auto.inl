#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
namespace GameCore::Definition {
inline const char * GossipCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Gossips";
}
}
namespace GameCore::Definition {
inline const char * GossipCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ErasUntilObsolete, Filter, GossipType, GroupType, LevelRequired, Message,"
           " VisibilityLevel FROM Gossips ORDER BY rowid";
}
}

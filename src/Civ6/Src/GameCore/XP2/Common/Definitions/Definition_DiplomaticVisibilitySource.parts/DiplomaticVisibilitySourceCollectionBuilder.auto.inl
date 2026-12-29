#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticVisibilitySources";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionDescription, Ally, Delegate, Description, FromCitizen, GossipString, "
           "GreatPersonIndividualType, LevelRequired, PrereqTech, Spy, Trader, TraitType, VisibilitySourceType "
           "FROM DiplomaticVisibilitySources ORDER BY rowid";
}
}

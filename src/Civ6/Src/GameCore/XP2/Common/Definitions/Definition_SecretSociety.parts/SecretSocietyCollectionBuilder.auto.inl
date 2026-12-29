#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
namespace GameCore::Definition {
inline const char * SecretSocietyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SecretSocieties";
}
}
namespace GameCore::Definition {
inline const char * SecretSocietyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DiscoverAtBarbarianCampBaseChance, DiscoverAtCityStateBaseChance, "
           "DiscoverAtGoodyHutBaseChance, DiscoverAtNaturalWonderBaseChance, DiscoveryText, GovernorType, "
           "IconString, MembershipText, Name, SecretSocietyType, SmallIcon FROM SecretSocieties ORDER BY rowid";
}
}

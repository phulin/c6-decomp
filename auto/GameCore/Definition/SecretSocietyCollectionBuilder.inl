#pragma once
#include "GameCore/Definition/SecretSocietyCollectionBuilder.hpp"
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

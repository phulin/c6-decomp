#pragma once
#include "GameCore/Definition/ResourceCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * ResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resources";
}
}
namespace GameCore::Definition {
inline const char * ResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentToLand, Clumped, Frequency, Happiness, LakeEligible, Name, NoRiver, PeakEra, "
           "PrereqCivic, PrereqTech, RequiresRiver, ResourceClassType, ResourceType, RevealedEra, SeaFrequency "
           "FROM Resources ORDER BY rowid";
}
}

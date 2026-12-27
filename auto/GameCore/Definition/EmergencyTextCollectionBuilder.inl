#pragma once
#include "GameCore/Definition/EmergencyTextCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * EmergencyTextCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyTexts";
}
}
namespace GameCore::Definition {
inline const char * EmergencyTextCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DescriptionShorter, ExtraEffects, ExtraFailureRewards, ExtraRewards, "
           "Flavor, Type FROM EmergencyTexts ORDER BY rowid";
}
}

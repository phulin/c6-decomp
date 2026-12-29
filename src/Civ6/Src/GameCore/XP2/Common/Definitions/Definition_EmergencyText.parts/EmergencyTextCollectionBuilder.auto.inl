#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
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

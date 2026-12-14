#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EmergencyAlliance_XP2ScoreSourcesPropertyBuilder : public CollectionPropertyBuilder<EmergencyAlliance_XP2ScoreSourcesPropertyBuilder, EmergencyScoreSourceReferenceCollection> {
public:
    // XP2 declaration 0x2290870
    static const char * GetPropertySql();
    // XP2 declaration 0x2290900
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
};

} // namespace GameCore::Definition

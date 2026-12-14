#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EmergencyAlliance_XP2ScoreSourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>">> {
public:
    // XP2 declaration 0x2290870
    static const char * GetPropertySql();
    // XP2 declaration 0x2290900
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
};

} // namespace xp2::GameCore::Definition

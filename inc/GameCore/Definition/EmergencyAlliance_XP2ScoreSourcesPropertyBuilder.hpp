#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyAlliance_XP2; }
namespace GameCore::Definition { class EmergencyScoreSource; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/EmergencyScoreSourceReferenceCollection.hpp"

namespace GameCore::Definition {

class EmergencyAlliance_XP2ScoreSourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2ScoreSourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> > {
public:
    // XP2 declaration 0x2290870
    static const char * GetPropertySql();
    // XP2 declaration 0x2290900
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources);
};

} // namespace GameCore::Definition

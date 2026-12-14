#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResolutionAiChangeCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>">> {
public:
    // XP2 declaration 0x231f4c0
    static const char * GetPropertySql();
    // XP2 declaration 0x231f4d0
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};

} // namespace GameCore::Definition

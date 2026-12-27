#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CongressAiChange; }
namespace GameCore::Definition { class Resolution; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChangeReferenceCollection.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class ResolutionAiChangeCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> > {
public:
    // XP2 declaration 0x231f4c0
    static const char * GetPropertySql();
    // XP2 declaration 0x231f4d0
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};

} // namespace GameCore::Definition

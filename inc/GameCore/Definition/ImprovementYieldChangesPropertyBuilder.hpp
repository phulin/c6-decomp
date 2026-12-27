#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_YieldChange; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_YieldChangeReferenceCollection.hpp"

namespace GameCore::Definition {

class ImprovementYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> > {
public:
    // XP2 declaration 0x2298630
    static const char * GetPropertySql();
    // XP2 declaration 0x22986c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition

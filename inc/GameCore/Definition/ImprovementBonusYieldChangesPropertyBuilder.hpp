#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_BonusYieldChange; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeReferenceCollection.hpp"

namespace GameCore::Definition {

class ImprovementBonusYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
public:
    // XP2 declaration 0x2297010
    static const char * GetPropertySql();
    // XP2 declaration 0x22970a0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
};

} // namespace GameCore::Definition

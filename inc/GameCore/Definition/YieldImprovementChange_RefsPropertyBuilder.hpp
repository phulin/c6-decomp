#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_BonusYieldChange; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeReferenceCollection.hpp"

namespace GameCore::Definition {

class YieldImprovementChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
public:
    // XP2 declaration 0x2325840
    static const char * GetPropertySql();
    // XP2 declaration 0x2325850
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
};

} // namespace GameCore::Definition

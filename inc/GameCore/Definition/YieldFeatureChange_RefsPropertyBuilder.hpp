#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature_YieldChange; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Feature_YieldChangeReferenceCollection.hpp"

namespace GameCore::Definition {

class YieldFeatureChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> > {
public:
    // XP2 declaration 0x2325810
    static const char * GetPropertySql();
    // XP2 declaration 0x2325820
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs);
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomEventYieldCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::RandomEventYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>">> {
public:
    // XP2 declaration 0x229d620
    static const char * GetPropertySql();
    // XP2 declaration 0x229d6b0
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection);
};

} // namespace xp2::GameCore::Definition

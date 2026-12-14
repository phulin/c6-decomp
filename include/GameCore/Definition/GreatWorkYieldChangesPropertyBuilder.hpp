#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkYieldChangesPropertyBuilder : public CollectionPropertyBuilder<GreatWorkYieldChangesPropertyBuilder, GreatWork_YieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition

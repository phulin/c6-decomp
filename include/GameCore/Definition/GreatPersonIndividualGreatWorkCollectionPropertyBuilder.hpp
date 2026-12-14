#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualGreatWorkCollectionPropertyBuilder : public CollectionPropertyBuilder<GreatPersonIndividualGreatWorkCollectionPropertyBuilder, GreatWorkReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection);
};

} // namespace GameCore::Definition

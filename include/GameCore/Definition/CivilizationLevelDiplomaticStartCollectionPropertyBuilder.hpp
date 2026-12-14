#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationLevelDiplomaticStartCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationLevelDiplomaticStartCollectionPropertyBuilder, DiplomaticStartStateReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::CivilizationLevel * civilizationLevel, GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection);
};

} // namespace GameCore::Definition

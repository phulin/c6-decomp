#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationCitizenNameCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationCitizenNameCollectionPropertyBuilder, CivilizationCitizenNameReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection);
};

} // namespace GameCore::Definition

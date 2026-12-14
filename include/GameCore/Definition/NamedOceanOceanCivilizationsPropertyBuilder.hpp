#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedOceanOceanCivilizationsPropertyBuilder : public CollectionPropertyBuilder<NamedOceanOceanCivilizationsPropertyBuilder, CivilizationReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedOcean * namedOcean, GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
};

} // namespace GameCore::Definition

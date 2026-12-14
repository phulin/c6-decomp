#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedLakeLakeCivilizationsPropertyBuilder : public CollectionPropertyBuilder<NamedLakeLakeCivilizationsPropertyBuilder, CivilizationReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedLake * namedLake, GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
};

} // namespace GameCore::Definition

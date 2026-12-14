#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CivilizationTraitCollectionBuilder {
public:
    // XP2 declaration 0x21f01b0
    static GameCore::Definition::CivilizationTrait * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

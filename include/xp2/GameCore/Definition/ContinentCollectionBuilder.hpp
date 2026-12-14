#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ContinentCollectionBuilder {
public:
    // XP2 declaration 0x21f0f90
    static GameCore::Definition::Continent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1060
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

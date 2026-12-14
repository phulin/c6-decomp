#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GreatWork_ImprovementTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fde60
    static GameCore::Definition::GreatWork_ImprovementType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdf60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdf70
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

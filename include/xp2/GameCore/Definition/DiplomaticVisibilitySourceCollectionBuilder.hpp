#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticVisibilitySourceCollectionBuilder {
public:
    // XP2 declaration 0x21f4180
    static GameCore::Definition::DiplomaticVisibilitySource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f43d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f43e0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

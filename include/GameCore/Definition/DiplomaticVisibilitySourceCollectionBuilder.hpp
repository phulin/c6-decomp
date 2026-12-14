#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySourceCollectionBuilder {
public:
    // XP2 declaration 0x21f4180
    static GameCore::Definition::DiplomaticVisibilitySource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

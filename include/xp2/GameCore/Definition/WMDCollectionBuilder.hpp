#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class WMDCollectionBuilder {
public:
    // XP2 declaration 0x221f3d0
    static GameCore::Definition::WMD * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f590
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f5a0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

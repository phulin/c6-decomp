#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RealismSettingCollectionBuilder {
public:
    // XP2 declaration 0x2209f50
    static GameCore::Definition::RealismSetting * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x220a050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x220a060
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

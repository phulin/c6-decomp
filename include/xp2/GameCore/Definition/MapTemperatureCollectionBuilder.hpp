#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MapTemperatureCollectionBuilder {
public:
    // XP2 declaration 0x2202270
    static GameCore::Definition::MapTemperature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202400
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202410
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

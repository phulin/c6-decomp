#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MapTemperatureCollectionBuilder {
public:
    // XP2 declaration 0x2202270
    static GameCore::Definition::MapTemperature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

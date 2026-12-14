#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartBiasRiverCollectionBuilder {
public:
    // XP2 declaration 0x2217ec0
    static GameCore::Definition::StartBiasRiver * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

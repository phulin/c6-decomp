#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StartBiasRiverCollectionBuilder {
public:
    // XP2 declaration 0x2217ec0
    static GameCore::Definition::StartBiasRiver * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217f60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217f70
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition

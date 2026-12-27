#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartBiasRiver; }

namespace GameCore::Definition {

class StartBiasRiverCollectionBuilder {
public:
    // XP2 declaration 0x2217ec0
    static GameCore::Definition::StartBiasRiver * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217f60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217f70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

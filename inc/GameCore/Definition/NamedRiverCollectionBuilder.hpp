#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedRiver; }

namespace GameCore::Definition {

class NamedRiverCollectionBuilder {
public:
    // XP2 declaration 0x22040e0
    static GameCore::Definition::NamedRiver * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204190
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22041a0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

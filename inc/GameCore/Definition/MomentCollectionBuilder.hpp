#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Moment; }

namespace GameCore::Definition {

class MomentCollectionBuilder {
public:
    // XP2 declaration 0x2202c10
    static GameCore::Definition::Moment * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202fd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202fe0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

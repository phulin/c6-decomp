#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BoostHandler; }

namespace GameCore::Definition {

class BoostHandlerCollectionBuilder {
public:
    // XP2 declaration 0x21ec330
    static GameCore::Definition::BoostHandler * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ec540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ec550
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

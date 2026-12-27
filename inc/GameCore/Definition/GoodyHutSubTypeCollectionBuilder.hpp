#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GoodyHutSubType; }

namespace GameCore::Definition {

class GoodyHutSubTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fa340
    static GameCore::Definition::GoodyHutSubType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa550
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

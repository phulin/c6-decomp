#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_ExtraUnit; }

namespace GameCore::Definition {

class BarbarianTribe_ExtraUnitCollectionBuilder {
public:
    // XP2 declaration 0x21ea6b0
    static GameCore::Definition::BarbarianTribe_ExtraUnit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea780
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

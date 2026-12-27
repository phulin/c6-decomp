#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }

namespace GameCore::Definition {

class CivilizationCollectionBuilder {
public:
    // XP2 declaration 0x21efa90
    static GameCore::Definition::Civilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efbf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21efc00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

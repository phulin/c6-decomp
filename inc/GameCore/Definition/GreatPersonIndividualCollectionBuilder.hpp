#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonIndividual; }

namespace GameCore::Definition {

class GreatPersonIndividualCollectionBuilder {
public:
    // XP2 declaration 0x21fcc90
    static GameCore::Definition::GreatPersonIndividual * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fd3b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fd3c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

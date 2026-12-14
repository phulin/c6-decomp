#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CivilizationCitizenNameCollectionBuilder {
public:
    // XP2 declaration 0x21efcd0
    static GameCore::Definition::CivilizationCitizenName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

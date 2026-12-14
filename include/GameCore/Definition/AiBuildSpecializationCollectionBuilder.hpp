#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AiBuildSpecializationCollectionBuilder {
public:
    // XP2 declaration 0x21e85b0
    static GameCore::Definition::AiBuildSpecialization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

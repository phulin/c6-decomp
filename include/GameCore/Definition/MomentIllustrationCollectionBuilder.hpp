#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class MomentIllustrationCollectionBuilder {
public:
    static GameCore::Definition::MomentIllustration * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

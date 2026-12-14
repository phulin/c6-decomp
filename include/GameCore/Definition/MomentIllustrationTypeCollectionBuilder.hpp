#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MomentIllustrationTypeCollectionBuilder {
public:
    static GameCore::Definition::MomentIllustrationType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

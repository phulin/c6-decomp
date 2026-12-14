#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class CivilizationCitizenNameCollectionBuilder {
public:
    static GameCore::Definition::CivilizationCitizenName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaSecondExclusionsPropertyBuilder : public CollectionPropertyBuilder<AgendaSecondExclusionsPropertyBuilder, AgendaReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && secondExclusions);
};

} // namespace GameCore::Definition

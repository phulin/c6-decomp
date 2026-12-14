#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaForCivicAgendaTagCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomAgendaForCivicAgendaTagCollectionPropertyBuilder, AgendaTagReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};

} // namespace GameCore::Definition

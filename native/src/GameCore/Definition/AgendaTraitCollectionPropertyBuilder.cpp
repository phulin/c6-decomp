#include <utility>
#include "GameCore/Definition/AgendaTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Trait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282960
const char * AgendaTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join AgendaTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22829f0
void AgendaTraitCollectionPropertyBuilder::AssignProperty(Agenda * agenda, TraitReferenceCollection && traitCollection) {
    agenda->SetTraitCollection(std::move(traitCollection));
}

} // namespace GameCore::Definition

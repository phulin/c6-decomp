#include <utility>
#include "GameCore/Definition/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "GameCore/Definition/CommemorationType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228b360
const char * CommemorationTypeCommemorationCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationModifiers as T1 "
           "inner join CommemorationTypes as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228b410
void CommemorationTypeCommemorationCollectionPropertyBuilder::AssignProperty(CommemorationType * commemorationType, CommemorationModifiersReferenceCollection && commemorationCollection) {
    commemorationType->SetCommemorationCollection(std::move(commemorationCollection));
}

} // namespace GameCore::Definition

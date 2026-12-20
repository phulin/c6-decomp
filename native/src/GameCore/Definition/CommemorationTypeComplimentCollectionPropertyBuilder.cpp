#include <utility>
#include "GameCore/Definition/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228b700
const char * CommemorationTypeComplimentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ComplimentModifiers as T1 "
           "inner join CommemorationTypes as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228b790
void CommemorationTypeComplimentCollectionPropertyBuilder::AssignProperty(CommemorationType * commemorationType, ComplimentModifiersReferenceCollection && complimentCollection) {
    commemorationType->SetComplimentCollection(std::move(complimentCollection));
}

} // namespace GameCore::Definition

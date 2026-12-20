#include "GameCore/Definition/MomentCommemorationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Moment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299d00
const char * MomentCommemorationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationTypes as T1 "
           "inner join Moments as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299d40
void MomentCommemorationReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * row, const GameCore::Definition::CommemorationType * value) {
    row->SetCommemorationReference(value);
}

} // namespace GameCore::Definition

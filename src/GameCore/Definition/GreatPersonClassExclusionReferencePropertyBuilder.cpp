#include <utility>
#include "GameCore/Definition/GreatPersonClassExclusionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2295b90
const char * GreatPersonClassExclusionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ExcludedGreatPersonClasses as T1 "
           "inner join GreatPersonClasses as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2295c20
void GreatPersonClassExclusionReferencePropertyBuilder::AssignProperty(GreatPersonClass * greatPersonClass, ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    greatPersonClass->SetExclusionReference(std::move(exclusionReference));
}

} // namespace GameCore::Definition

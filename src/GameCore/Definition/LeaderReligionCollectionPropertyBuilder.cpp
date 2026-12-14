#include "GameCore/Definition/LeaderReligionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299770
const char* LeaderReligionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Religions as T1 "
           "inner join FavoredReligions as T2 on T2.ReligionType = T1.ReligionType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2299780
void LeaderReligionCollectionPropertyBuilder::AssignProperty(
    Leader* row, ReligionReferenceCollection&& value) {
    row->SetReligionCollection(std::move(value));
}

} // namespace GameCore::Definition

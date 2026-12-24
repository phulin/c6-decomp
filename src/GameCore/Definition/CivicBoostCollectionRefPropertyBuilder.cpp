#include <utility>
#include "GameCore/Definition/CivicBoostCollectionRefPropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287d30
const char * CivicBoostCollectionRefPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Boosts as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2287de0
void CivicBoostCollectionRefPropertyBuilder::AssignProperty(Civic * civic, BoostReferenceCollection && boostCollectionRef) {
    civic->SetBoostCollectionRef(std::move(boostCollectionRef));
}

} // namespace GameCore::Definition

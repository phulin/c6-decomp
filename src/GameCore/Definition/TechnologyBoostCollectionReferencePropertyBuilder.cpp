#include <utility>
#include "GameCore/Definition/TechnologyBoostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321ed0
const char * TechnologyBoostCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Boosts as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2321ee0
void TechnologyBoostCollectionReferencePropertyBuilder::AssignProperty(Technology * technology, BoostReferenceCollection && boostCollectionReference) {
    technology->SetBoostCollectionReference(std::move(boostCollectionReference));
}

} // namespace GameCore::Definition

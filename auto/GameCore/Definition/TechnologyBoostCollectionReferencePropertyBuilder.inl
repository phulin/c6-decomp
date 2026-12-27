#pragma once
#include "GameCore/Definition/TechnologyBoostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * TechnologyBoostCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Boosts as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyBoostCollectionReferencePropertyBuilder::AssignProperty(Technology * technology, BoostReferenceCollection && boostCollectionReference) {
    technology->SetBoostCollectionReference(std::move(boostCollectionReference));
}
}

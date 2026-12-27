#pragma once
#include "GameCore/Definition/FeatureFeatureRemoveCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
namespace GameCore::Definition {
inline const char * FeatureFeatureRemoveCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_Removes as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void FeatureFeatureRemoveCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection) {
    feature->SetFeatureRemoveCollection(std::move(featureRemoveCollection));
}
}

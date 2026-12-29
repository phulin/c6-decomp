#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
namespace GameCore::Definition {
inline const char * FeatureStartBiasFeatureCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasFeatures as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void FeatureStartBiasFeatureCollectionPropertyBuilder::AssignProperty(Feature * feature, StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    feature->SetStartBiasFeatureCollection(std::move(startBiasFeatureCollection));
}
}

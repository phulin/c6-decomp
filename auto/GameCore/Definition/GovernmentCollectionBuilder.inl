#pragma once
#include "GameCore/Definition/GovernmentCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GovernmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governments";
}
}
namespace GameCore::Definition {
inline const char * GovernmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AccumulatedBonusDesc, AccumulatedBonusShortDesc, BonusType, GovernmentType, "
           "InfluencePointsPerTurn, InfluencePointsThreshold, InfluenceTokensPerThreshold, InherentBonusDesc, "
           "Name, OtherGovernmentIntolerance, PolicyToUnlock, PrereqCivic, Tier FROM Governments ORDER BY rowid";
}
}

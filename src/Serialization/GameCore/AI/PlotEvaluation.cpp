#include "FixedPointT.inl"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/SiteEvaluationJob.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexSerializer/Functions.inl"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/AI/PlotEvaluation.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2191a70
OStream& operator<<(OStream& saveTo, const GameCore::AI::SiteEvaluationJob& readFrom) {
    const int version = 1;
    saveTo << version;
    EnumToStream(saveTo, readFrom.m_playerId);
    saveTo << readFrom.m_scanSize;
    saveTo << readFrom.m_regionId;
    saveTo << readFrom.m_settleSpot;
    saveTo << readFrom.m_results;
    saveTo << readFrom.m_hasGoodSpot;
    saveTo << readFrom.m_completed;
    return saveTo;
}

// Linux XP2 RVA 0x2191af0
IStream& operator>>(IStream& loadFrom, GameCore::AI::SiteEvaluationJob& writeTo) {
    int version;
    loadFrom >> version;
    EnumFromStream(loadFrom, writeTo.m_playerId);
    loadFrom >> writeTo.m_scanSize;
    loadFrom >> writeTo.m_regionId;
    loadFrom >> writeTo.m_settleSpot;
    loadFrom >> writeTo.m_results;
    loadFrom >> writeTo.m_hasGoodSpot;
    loadFrom >> writeTo.m_completed;
    writeTo.m_planner = &GameCore::Player::Manager::GetInstance().GetPlayer(writeTo.m_playerId)
                             .GetGrandStrategicAI().GetCityPlanner();
    return loadFrom;
}

// Linux XP2 RVA 0x2191b90
OStream& operator<<(OStream& stream, const GameCore::AI::PlotEvaluation& value) {
    const int version = 5;
    stream << version;
    stream << value.Location;
    stream << value.MyNearestCity;
    stream << value.NearestEnemyCity;
    stream << value.Danger;
    stream << value.CulturalPressure;
    stream << value.IsCoastal;
    stream << value.HasFreshWater;
    stream << value.IsValid;
    stream << value.NewResourcesInInnerRing;
    stream << value.PlotScore;
    stream << value.InnerRingYield;
    stream << value.FullCityYield;
    stream << value.NumTerrains;
    WriteIndexHashArray(stream, value.NumResourcesInnerRing.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.NumResources.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.NumFeatures.data(),
                        GameCore::Definitions::GetFeatureDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2191cd0
IStream& operator>>(IStream& stream, GameCore::AI::PlotEvaluation& value) {
    int version;
    stream >> version;
    stream >> value.Location;
    stream >> value.MyNearestCity;
    stream >> value.NearestEnemyCity;
    ReadVersioned(stream, value.Danger, version, 3, 0);
    ReadVersioned(stream, value.CulturalPressure, version, 5, 0);
    stream >> value.IsCoastal;
    stream >> value.HasFreshWater;
    stream >> value.IsValid;
    stream >> value.NewResourcesInInnerRing;
    stream >> value.PlotScore;
    GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.InnerRingYield, true);
    GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.FullCityYield, true);
    ReadVersioned(stream, value.NumTerrains, version, 4, decltype(value.NumTerrains)(0));
    if (version <= 3) {
        const int OLD_NUM_TERRAIN_TYPES = 18;
        int temp[OLD_NUM_TERRAIN_TYPES];
        ReadArray(stream, temp, OLD_NUM_TERRAIN_TYPES);
    }
    const unsigned int numResources = GameCore::Definitions::GetResourceDefinitions().GetCount();
    const unsigned int numFeatures = GameCore::Definitions::GetFeatureDefinitions().GetCount();
    value.NumResourcesInnerRing.assign(numResources, 0);
    value.NumResources.assign(numResources, 0);
    value.NumFeatures.assign(numFeatures, 0);
    ReadIndexHashArray(stream, value.NumResourcesInnerRing.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    ReadIndexHashArray(stream, value.NumResources.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    ReadIndexHashArrayVersioned(stream, value.NumFeatures.data(),
                                GameCore::Definitions::GetFeatureDefinitions(), version, 2, 0);
    return stream;
}

} // namespace Serialization

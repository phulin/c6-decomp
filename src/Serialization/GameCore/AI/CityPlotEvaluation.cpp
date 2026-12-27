#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/CityPlotEvaluation.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1fd2e60
IStream& operator>>(IStream& stream, GameCore::AI::CityPlotEvaluation& value) {
    int version;
    stream >> version;
    stream >> value.m_index;
    stream >> value.m_plot;
    stream >> value.m_evaluateWonders;
    stream >> value.m_cityId;
    auto& evaluation = value.m_evaluation;
    evaluation.Resource = static_cast<GameCore::ResourceTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetResourceDefinitions()));
    evaluation.Feature = static_cast<GameCore::FeatureTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetFeatureDefinitions()));
    stream >> evaluation.Location;
    ReadArray(stream, evaluation.Neighbors, 6);
    stream >> evaluation.HasImprovement;
    stream >> evaluation.HasDistrict;
    stream >> evaluation.HasPillagedImprovement;
    stream >> evaluation.FeatureRemovable;
    stream >> evaluation.CanBuildImprovement;
    stream >> evaluation.CanBuildDistrict;
    stream >> evaluation.CanPlaceBuilding;
    stream >> evaluation.CanPurchase;
    stream >> evaluation.NeighborCanHaveDistrict;
    stream >> evaluation.Revealed;
    stream >> evaluation.Owned;
    stream >> evaluation.Worked;
    return stream;
}

// Linux XP2 RVA 0x1fd2d20
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlotEvaluation& value) {
    const int version = 1;
    stream << version;
    stream << value.m_index;
    stream << value.m_plot;
    stream << value.m_evaluateWonders;
    stream << value.m_cityId;
    const auto& evaluation = value.m_evaluation;
    WriteIndexToHash(stream, static_cast<unsigned int>(evaluation.Resource),
                     GameCore::Definitions::GetResourceDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(evaluation.Feature),
                     GameCore::Definitions::GetFeatureDefinitions());
    stream << evaluation.Location;
    WriteArray(stream, evaluation.Neighbors, 6);
    stream << evaluation.HasImprovement;
    stream << evaluation.HasDistrict;
    stream << evaluation.HasPillagedImprovement;
    stream << evaluation.FeatureRemovable;
    stream << evaluation.CanBuildImprovement;
    stream << evaluation.CanBuildDistrict;
    stream << evaluation.CanPlaceBuilding;
    stream << evaluation.CanPurchase;
    stream << evaluation.NeighborCanHaveDistrict;
    stream << evaluation.Revealed;
    stream << evaluation.Owned;
    stream << evaluation.Worked;
    return stream;
}

} // namespace Serialization

#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/AI/CitySiteEvaluation.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x211e6c0
OStream& operator<<(OStream& stream, const GameCore::AI::CitySiteEvaluation& value) {
    const unsigned int version = 4;
    stream << version;
    EnumToStream(stream, value.Condition);
    stream << value.ThresholdValue;
    stream << value.Value;
    WriteIndexHashArray(stream, value.YieldValues.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.ResourceValues.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.FeatureValues.data(),
                        GameCore::Definitions::GetFeatureDefinitions());
    stream << value.ResourceClassValues;
    stream << value.TooltipString;
    return stream;
}

// Linux XP2 RVA 0x211e790
IStream& operator>>(IStream& stream, GameCore::AI::CitySiteEvaluation& value) {
    unsigned int version;
    stream >> version;
    EnumFromStream(stream, value.Condition);
    if (version <= 2) {
        bool dummy;
        stream >> dummy;
    }
    ReadVersioned(stream, value.ThresholdValue, version, 3, 0);
    stream >> value.Value;
    ReadIndexHashArray(stream, value.YieldValues.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArray(stream, value.ResourceValues.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    ReadIndexHashArrayVersioned(stream, value.FeatureValues.data(),
                                GameCore::Definitions::GetFeatureDefinitions(), version, 2, 0);
    ReadVersioned(stream, value.ResourceClassValues, version, 2, value.ResourceClassValues);
    ReadVersioned(stream, value.TooltipString, version, 4, String::Basic());
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Feature/FeatureYields.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2dd1b80
IStream& operator>>(IStream& stream, GameCore::Map::Feature::FeatureYields& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotIndex;
    stream >> value.m_aExtraYields;
    return stream;
}

} // namespace Serialization

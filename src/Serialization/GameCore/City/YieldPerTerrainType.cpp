#include "GameCore/City/YieldPerTerrainType.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/City/YieldPerTerrainType.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_YieldPerTerrainType = 51;

// Linux XP2 RVA 0x2890bf0
OStream& operator<<(OStream& stream, const GameCore::City::YieldPerTerrainType& value) {
    stream << CurrentVersion_City_YieldPerTerrainType;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eTerrainType), GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldType), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_xAmount;
    return stream;
}

// Linux XP2 RVA 0x2890c50
IStream& operator>>(IStream& stream, GameCore::City::YieldPerTerrainType& value) {
    int version;
    stream >> version;
    value.m_eTerrainType = static_cast<GameCore::TerrainTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTerrainDefinitions(), version, 50, -1));
    value.m_eYieldType = static_cast<GameCore::YieldTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetYieldDefinitions(), version, 50, -1));
    ReadVersioned(stream, value.m_xAmount, version, 50, 0);
    return stream;
}

} // namespace Serialization

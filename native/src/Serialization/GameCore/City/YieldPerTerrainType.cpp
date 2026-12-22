#include "GameCore/City/YieldPerTerrainType.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 51;

// Linux XP2 RVA 0x2890bf0
OStream& operator<<(OStream& stream, const GameCore::City::YieldPerTerrainType& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eTerrainType), GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldType), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_xAmount;
    return stream;
}

} // namespace Serialization

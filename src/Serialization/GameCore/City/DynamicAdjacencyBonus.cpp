#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/City/DynamicAdjacencyBonus.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_DynamicAdjacencyBonus = 51;

// Linux XP2 RVA 0x2890910
OStream& operator<<(OStream& stream, const GameCore::City::DynamicAdjacencyBonus& value) {
    stream << CurrentVersion_City_DynamicAdjacencyBonus;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eDistrict), GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eFeatureType), GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eTerrainType), GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eImprovementType), GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_bRiver;
    stream << value.m_bAdjacentDistrict;
    stream << value.m_iAppeal;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYield), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iTilesRequired;
    stream << value.m_iAmount;
    stream << value.m_szDescription;
    return stream;
}

// Linux XP2 RVA 0x28909f0
IStream& operator>>(IStream& stream, GameCore::City::DynamicAdjacencyBonus& value) {
    int version;
    stream >> version;
    if (version < 15) {
        stream >> value.m_eDistrict;
        stream >> value.m_eFeatureType;
        stream >> value.m_eTerrainType;
    } else {
        value.m_eDistrict = static_cast<GameCore::DistrictTypes>(ReadHashToIndexVersioned(
            stream, GameCore::Definitions::GetDistrictDefinitions(), version, 15, -1));
        value.m_eFeatureType = static_cast<GameCore::FeatureTypes>(ReadHashToIndexVersioned(
            stream, GameCore::Definitions::GetFeatureDefinitions(), version, 15, -1));
        value.m_eTerrainType = static_cast<GameCore::TerrainTypes>(ReadHashToIndexVersioned(
            stream, GameCore::Definitions::GetTerrainDefinitions(), version, 15, -1));
    }
    value.m_eImprovementType = static_cast<GameCore::ImprovementTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetImprovementDefinitions(), version, 51, -1));
    ReadVersioned(stream, value.m_bRiver, version, 27, false);
    stream >> value.m_bAdjacentDistrict;
    ReadVersioned(stream, value.m_iAppeal, version, 15, -1);
    if (version < 15) {
        stream >> value.m_eYield;
    } else {
        value.m_eYield = static_cast<GameCore::YieldTypes>(ReadHashToIndexVersioned(
            stream, GameCore::Definitions::GetYieldDefinitions(), version, 15, -1));
    }
    ReadVersioned(stream, value.m_iTilesRequired, version, 22, 1);
    stream >> value.m_iAmount;
    stream >> value.m_szDescription;
    return stream;
}

} // namespace Serialization

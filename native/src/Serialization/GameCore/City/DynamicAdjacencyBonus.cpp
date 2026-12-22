#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 51;

// Linux XP2 RVA 0x2890910
OStream& operator<<(OStream& stream, const GameCore::City::DynamicAdjacencyBonus& value) {
    stream << CurrentVersion;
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

} // namespace Serialization

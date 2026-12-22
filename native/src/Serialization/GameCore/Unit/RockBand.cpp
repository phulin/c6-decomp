#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"

namespace GameCore::IndexSerializer {
template<class T>
void YieldTypes_ReadArray(
    ::Serialization::IStream&,
    ::GameCore::IndexList<
        T,
        ::GameCore::Definition::DefinitionCollectionWithTypeIndex<
            ::GameCore::Definition::Yield>,
        &::GameCore::Definitions::GetYieldDefinitions,
        void>&,
    bool);
} // namespace GameCore::IndexSerializer

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x2c44af0
OStream& operator<<(OStream& stream, const GameCore::Unit::RockBand& value) {
    stream << CurrentVersion;
    stream << value.m_bMaxLevel;
    stream << value.m_bMaxPromotions;
    stream << value.m_iLevel;
    stream << value.m_iAlbumSales;
    stream << value.m_iPostTourismBombForeignLoyalty;
    stream << value.m_iModifiedRockbandLevelNationalPark;
    stream << value.m_iModifiedTourismBombValueNationalPark;
    stream << value.m_iModifiedRockbandLevelNaturalWonder;
    stream << value.m_iModifiedTourismBombValueNaturalWonder;
    stream << value.m_iModifiedTourismBombPlayerRange;
    stream << value.m_iModifiedTourismBombValueAtRange;
    stream << value.m_iModifiedTourismBombConvertCity;
    stream << value.m_iModifiedTourismBombValueTargetPeace;
    stream << value.m_aModifiedYieldPerTourismBomb;
    stream << value.m_aiConcertPlots;
    WriteIndexHashArray(stream, &value.m_aiModifiedRockbandLevelDistrict.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aiModifiedRockbandLevelImprovement.front(),
                        GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexHashArray(stream, &value.m_aiModifiedTourismBombValueDistrict.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aiModifiedTourismBombValueImprovement.front(),
                        GameCore::Definitions::GetImprovementDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2c44c50
IStream& operator>>(IStream& stream, GameCore::Unit::RockBand& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_bMaxLevel, version, 8, false);
    ReadVersioned(stream, value.m_bMaxPromotions, version, 8, false);
    stream >> value.m_iLevel;
    stream >> value.m_iAlbumSales;
    ReadVersioned(stream, value.m_iPostTourismBombForeignLoyalty, version, 3, 0);
    ReadVersioned(stream, value.m_iModifiedRockbandLevelNationalPark, version, 4, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombValueNationalPark, version, 4, 0);
    ReadVersioned(stream, value.m_iModifiedRockbandLevelNaturalWonder, version, 10, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombValueNaturalWonder, version, 10, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombPlayerRange, version, 5, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombValueAtRange, version, 5, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombConvertCity, version, 5, 0);
    ReadVersioned(stream, value.m_iModifiedTourismBombValueTargetPeace, version, 9, 0);
    auto& modifiedYieldPerTourismBomb = value.m_aModifiedYieldPerTourismBomb;
    if (version >= 6) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, modifiedYieldPerTourismBomb, false);
    } else {
        const int zero = 0;
        modifiedYieldPerTourismBomb.Reset(zero);
    }
    ReadVersioned(stream, value.m_aiConcertPlots, version, 7, value.m_aiConcertPlots);

    const auto& districtDefinitions = GameCore::Definitions::GetDistrictDefinitions();
    const auto& improvementDefinitions = GameCore::Definitions::GetImprovementDefinitions();
    value.m_aiModifiedRockbandLevelDistrict.resize(districtDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiModifiedRockbandLevelDistrict.front(), districtDefinitions,
        version, 2, false);
    value.m_aiModifiedRockbandLevelImprovement.resize(improvementDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiModifiedRockbandLevelImprovement.front(), improvementDefinitions,
        version, 4, false);
    value.m_aiModifiedTourismBombValueDistrict.resize(districtDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiModifiedTourismBombValueDistrict.front(), districtDefinitions,
        version, 4, false);
    value.m_aiModifiedTourismBombValueImprovement.resize(improvementDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiModifiedTourismBombValueImprovement.front(), improvementDefinitions,
        version, 4, false);
    return stream;
}

} // namespace Serialization

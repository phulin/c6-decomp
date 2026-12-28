#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Gold.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/City/Gold.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Gold = 11;

// Linux XP2 RVA 0x2887340
OStream& operator<<(OStream& stream, const GameCore::City::Gold& value) {
    stream << CurrentVersion_City_Gold;
    stream << value.m_iPlotCostModifier;
    WriteIndexHashArray(stream, value.m_aiUnitCostModifier.data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_aiBuildingCostModifier.data(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, value.m_aiDistrictCostModifier.data(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, value.m_aiPlotCostTerrainModifier.data(),
                        GameCore::Definitions::GetTerrainDefinitions());
    stream << value.m_iSiphonedGold;
    WriteIndexHashArray(stream, value.m_aiBuildingFaithPurchaseEnabled.data(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, value.m_aiUnitFaithPurchaseEnabled.data(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_bCanPurchaseDistricts;
    stream << value.m_iGoldFromCitizens;
    return stream;
}

// Linux XP2 RVA 0x2887460
IStream& operator>>(IStream& stream, GameCore::City::Gold& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotCostModifier;

    if (version <= 5) {
        ReadVersioned(stream, value.m_aiUnitCostModifier, version, 3, value.m_aiUnitCostModifier);
        ReadVersioned(stream, value.m_aiBuildingCostModifier, version, 5, value.m_aiBuildingCostModifier);
    }

    value.m_aiUnitCostModifier.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiUnitCostModifier.data(),
                                GameCore::Definitions::GetUnitDefinitions(), version, 6, 0);
    value.m_aiBuildingCostModifier.resize(GameCore::Definitions::GetBuildingDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiBuildingCostModifier.data(),
                                GameCore::Definitions::GetBuildingDefinitions(), version, 6, 0);
    value.m_aiDistrictCostModifier.resize(GameCore::Definitions::GetDistrictDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiDistrictCostModifier.data(),
                                GameCore::Definitions::GetDistrictDefinitions(), version, 9, 0);
    value.m_aiPlotCostTerrainModifier.resize(GameCore::Definitions::GetTerrainDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiPlotCostTerrainModifier.data(),
                                GameCore::Definitions::GetTerrainDefinitions(), version, 10, 0);

    ReadVersioned(stream, value.m_iSiphonedGold, version, 2, 0);

    if (version <= 10) {
        ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> buildingFaith;
        ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> unitFaith;
        if (version <= 5) {
            ReadVersioned(stream, buildingFaith, version, 4, buildingFaith);
            ReadVersioned(stream, unitFaith, version, 4, unitFaith);
        }
        buildingFaith.resize(GameCore::Definitions::GetBuildingDefinitions().GetCount(), false);
        ReadIndexHashArrayVersioned(stream, buildingFaith.data(),
                                    GameCore::Definitions::GetBuildingDefinitions(), version, 6, false);
        unitFaith.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), false);
        ReadIndexHashArrayVersioned(stream, unitFaith.data(),
                                    GameCore::Definitions::GetUnitDefinitions(), version, 6, false);
    } else {
        value.m_aiBuildingFaithPurchaseEnabled.resize(
            GameCore::Definitions::GetBuildingDefinitions().GetCount(), 0);
        ReadIndexHashArrayVersioned(stream, value.m_aiBuildingFaithPurchaseEnabled.data(),
                                    GameCore::Definitions::GetBuildingDefinitions(), version, 11, 0);
        value.m_aiUnitFaithPurchaseEnabled.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), 0);
        ReadIndexHashArrayVersioned(stream, value.m_aiUnitFaithPurchaseEnabled.data(),
                                    GameCore::Definitions::GetUnitDefinitions(), version, 11, 0);
    }

    ReadVersioned(stream, value.m_bCanPurchaseDistricts, version, 7, false);
    ReadVersioned(stream, value.m_iGoldFromCitizens, version, 8, false);
    return stream;
}

} // namespace Serialization

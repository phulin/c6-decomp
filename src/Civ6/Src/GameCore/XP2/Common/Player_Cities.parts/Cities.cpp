#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Player/Cities.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Cities = 15;

// Linux XP2 RVA 0x2a579d0
OStream& operator<<(OStream& stream, const GameCore::Player::Cities& value) {
    stream << CurrentVersion_Player_Cities;
    stream << value.m_kCities;
    stream << value.m_bCitiesFreshWaterHousingBonus;
    stream << value.m_iCityUrbanDefenses;
    stream << value.m_eHomeContinent;
    stream << value.m_aeSettledContinents;
    stream << value.m_uiPeakCities;
    stream << value.m_iExtraStartingPopulationOffHomeContinent;
    stream << value.m_iPopulationAfterConquest;
    stream << value.m_bannedBuildings;
    stream << value.m_bannedDistricts;
    stream << value.m_bannedDistrictBuildings;
    stream << value.m_bannedProjects;
    stream << value.m_buildingBuildOverrides;
    return stream;
}

// Linux XP2 RVA 0x2a57ac0
IStream& operator>>(IStream& stream, GameCore::Player::Cities& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_kCities;
    ReadVersioned(stream, value.m_bCitiesFreshWaterHousingBonus, iVersion, 3, 0);
    ReadVersioned(stream, value.m_iCityUrbanDefenses, iVersion, 6, 0);
    ReadVersioned(stream, value.m_eHomeContinent, iVersion, 4,
                  static_cast<GameCore::ContinentTypes>(-1));
    ReadVersioned(stream, value.m_aeSettledContinents, iVersion, 4,
                  value.m_aeSettledContinents);

    if (iVersion >= 9) {
        stream >> value.m_uiPeakCities;
    } else {
        bool hasEverHadACity = false;
        if (iVersion >= 5) stream >> hasEverHadACity;
        value.m_uiPeakCities = value.m_kCities.Size() ? value.m_kCities.Size() : hasEverHadACity;
    }

    if (iVersion <= 9) {
        bool tempBool;
        ReadVersioned(stream, tempBool, iVersion, 7, false);
    }
    ReadVersioned(stream, value.m_iExtraStartingPopulationOffHomeContinent, iVersion, 8, 0);
    ReadVersioned(stream, value.m_iPopulationAfterConquest, iVersion, 13, 0);
    ReadVersioned(stream, value.m_bannedBuildings, iVersion, 11,
                  value.m_bannedBuildings.edit());
    ReadVersioned(stream, value.m_bannedDistricts, iVersion, 11,
                  value.m_bannedDistricts.edit());
    ReadVersioned(stream, value.m_bannedDistrictBuildings, iVersion, 12,
                  value.m_bannedDistrictBuildings.edit());
    ReadVersioned(stream, value.m_bannedProjects, iVersion, 11,
                  value.m_bannedProjects.edit());

    if (iVersion == 14) {
        ::Types::Vector<GameCore::BuildingTypes,
                        ::Types::LinearAlloc::Default<1, 0>> aBuildingFreePasses;
        stream >> aBuildingFreePasses;
        for (GameCore::BuildingTypes eBuilding : aBuildingFreePasses) {
            const auto* const pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(
                static_cast<unsigned int>(eBuilding));
            if (pkBuilding) {
                for (const auto* const pkBuildingToReplace : pkBuilding->GetReplacesCollection()) {
                    if (pkBuildingToReplace) {
                        GameCore::BuildingTypes eBuildingToReplace =
                            static_cast<GameCore::BuildingTypes>(pkBuildingToReplace->GetCollectionIndex());
                        eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes> kPair =
                            eastl::make_pair(eBuildingToReplace, eBuilding);
                        value.m_buildingBuildOverrides.edit().push_back(kPair);
                        break;
                    }
                }
            }
        }
    } else if (iVersion >= 15) {
        stream >> value.m_buildingBuildOverrides;
    }

    value.SetCanEverConstruct();
    return stream;
}

} // namespace Serialization

#pragma once
#include "GameCore/City/Advisor.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DistrictValue.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Optional.inl"
#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AllianceTypes.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "Localization/Functions.hpp"
namespace GameCore::City {
inline std::string Advisor::GetHelpfulBuildings(const GameCore::City::Instance* pkCity, bool bHousing, bool bAmenities) {
    std::string helpful("");
    int iCount = 0;
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(); it != buildings.end(); ++it) {
        if (!pkCity->GetBuildings().HasBuilding(static_cast<BuildingTypes>((*it)->GetCollectionIndex())) &&
            pkCity->GetBuildQueue().CanConstruct(static_cast<BuildingTypes>((*it)->GetCollectionIndex()), true, PlotCoord(),
                                                  nullptr, false, false, false, false, false)) {
            if ((bHousing && (*it)->GetHousing() > 0) || (bAmenities && (*it)->GetEntertainment() > 0)) {
            if (iCount > 0) {
                helpful.append(", ");
            }
            Localization::String name = Localization::Lookup((*it)->GetName());
            helpful.append(name.toUTF8());
            ++iCount;
            }
        }
    }
    return helpful;
}
}
namespace GameCore::City {
inline std::string Advisor::GetHelpfulDistricts(const GameCore::City::Instance* pkCity, bool bHousing, bool bAmenities) {
    std::string helpful("");
    int iCount = 0;
    const auto& districts = Definitions::GetDistrictDefinitions();
    for (auto it = districts.begin(); it != districts.end(); ++it) {
        if (!pkCity->GetDistricts().HasDistrict(static_cast<DistrictTypes>((*it)->GetCollectionIndex()), true, false) &&
            pkCity->GetBuildQueue().CanZone(static_cast<DistrictTypes>((*it)->GetCollectionIndex()), true, PlotCoord(), nullptr)) {
            if ((bHousing && (*it)->GetHousing() > 0) || (bAmenities && (*it)->GetEntertainment() > 0)) {
            if (iCount > 0) {
                helpful.append(", ");
            }
            Localization::String name = Localization::Lookup((*it)->GetName());
            helpful.append(name.toUTF8());
            ++iCount;
            }
        }
    }
    return helpful;
}
}
namespace GameCore::City {
inline std::string Advisor::GetHelpfulTechs(const GameCore::City::Instance*, bool, bool) {
    return "";
}
}
namespace GameCore::City {
inline std::string Advisor::GetHelpfulCivics(const GameCore::City::Instance*, bool, bool) {
    return "";
}
}

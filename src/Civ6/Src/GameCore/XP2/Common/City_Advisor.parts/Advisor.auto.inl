#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Advisor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Reconstruction/src/Localization/Functions.hpp"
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

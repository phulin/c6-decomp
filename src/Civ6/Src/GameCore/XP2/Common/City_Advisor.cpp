#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Advisor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x284a770
std::string Advisor::GetAmenityAdvice(const GameCore::City::Instance* pkCity) {
    std::string advice(Localization::Lookup("LOC_ADVISOR_CITYPANEL_AMENITY_INTRO").toUTF8());
    std::string helpful;
    Localization::String text;
    helpful = GetHelpfulBuildings(pkCity, false, true);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_CONSTRUCT");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulDistricts(pkCity, false, true);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_ZONE");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_IMPROVE_LUXURIES");
    advice.append(text.toUTF8());
    helpful = GetHelpfulTechs(pkCity, false, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_RESEARCH");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulCivics(pkCity, false, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_CULTUREVATE");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    return advice;
}

// Linux XP2 RVA 0x284b190
std::string Advisor::GetHousingAdvice(const GameCore::City::Instance* pkCity) {
    std::string advice(Localization::Lookup("LOC_ADVISOR_CITYPANEL_HOUSING_INTRO").toUTF8());
    std::string helpful;
    Localization::String text;
    helpful = GetHelpfulBuildings(pkCity, true, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_CONSTRUCT");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulDistricts(pkCity, true, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_ZONE");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulImprovements(pkCity);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_BUILD");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulTechs(pkCity, false, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_RESEARCH");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    helpful = GetHelpfulCivics(pkCity, false, false);
    if (!helpful.empty()) {
        text = Localization::Lookup("LOC_ADVISOR_CITYPANEL_CULTUREVATE");
        text << helpful.c_str();
        advice.append(text.toUTF8());
    }
    return advice;
}

// Linux XP2 RVA 0x284b810
std::string Advisor::GetHelpfulImprovements(const GameCore::City::Instance* pkCity) {
    std::string helpful("");
    int iCount = 0;
    const auto& improvements = Definitions::GetImprovementDefinitions();
    for (auto it = improvements.begin(); it != improvements.end(); ++it) {
        if (Map::Improvement::Builder::CanBuildImprovement(
                static_cast<ImprovementTypes>((*it)->GetCollectionIndex()), pkCity->GetOwner(), static_cast<UnitTypes>(-1),
                false) &&
            (*it)->GetHousing() > 0) {
            if (iCount > 0) {
                helpful.append(", ");
            }
            Localization::String name = Localization::Lookup((*it)->GetName());
            helpful.append(name.toUTF8());
            ++iCount;
        }
    }
    return helpful;
}

// Linux XP2 RVA 0x284b960
std::string Advisor::GetLoyaltyAdvice(const GameCore::City::Instance* pkCity) {
    std::string advice(Localization::Lookup("LOC_ADVISOR_CITYPANEL_LOYALTY_INTRO").toUTF8());
    const auto* pGame = Context::Globals::GetGame();
    if (!pkCity || !pGame || pkCity->GetOwner() == static_cast<PlayerTypes>(-1)) {
        return advice;
    }
    const auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
    if (pkCity->GetCulturalIdentity().GetIdentityPerTurnFromOccupation() != 0 &&
        pkCity->GetCulturalIdentity().GetIdentityPerTurnFromMartialLaw() == 0) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_MARTIAL_LAW").toUTF8());
    }
    if (!Player::Governors::Get(player).GetAssignedGovernor(pkCity)) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_GOVERNOR").toUTF8());
    }
    if (Game::Eras::Get().HasDarkAge(pkCity->GetOwner())) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_DARK_AGE").toUTF8());
    } else if (!Game::Eras::Get().HasGoldenAge(pkCity->GetOwner())) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_GOLDEN_AGE").toUTF8());
    }
    const HappinessTypes eHappiness = pkCity->GetGrowth().GetHappiness();
    const auto* pHappiness = Definitions::GetHappinessDefinitions().Find(static_cast<uint>(eHappiness));
    if (pHappiness && pHappiness->GetMaximumAmenityScore().IsValid()) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_CITY_HAPPINESS").toUTF8());
    }
    if (pkCity->GetCulturalIdentity().GetIdentityPerTurnFromStarvation() != 0) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_CITY_STARVATION").toUTF8());
    }
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_CITY_PLACEMENT").toUTF8());
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_BREAD_AND_CIRCUSES").toUTF8());
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_RELIGIOUS_FOLLOWERS").toUTF8());
    const AllianceTypes eCultural = GameCore::Types::GetIndex(static_cast<AllianceTypes>(0x40c39831u));
    const auto& diplomacy = player.GetDiplomacy();
    if (diplomacy.GetPlayerWithAllianceType(eCultural) == static_cast<PlayerTypes>(-1)) {
        advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_CULTURAL_ALLIANCE").toUTF8());
    }
    return advice;
}

// Linux XP2 RVA 0x284bdb0
std::string Advisor::GetPowerAdvice(const GameCore::City::Instance* pkCity) {
    std::string advice(Localization::Lookup("LOC_ADVISOR_CITYPANEL_POWER_INTRO").toUTF8());
    const auto* pGame = Context::Globals::GetGame();
    if (!pkCity || !pGame || pkCity->GetOwner() == static_cast<PlayerTypes>(-1)) {
        return advice;
    }
    const auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
    (void)player;
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_POWER_PLANTS").toUTF8());
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_HYDROELECTRIC_DAM").toUTF8());
    advice.append(Localization::Lookup("LOC_ADVISOR_CITYPANEL_RENEWABLE_ENERGY").toUTF8());
    return advice;
}

// Linux XP2 RVA 0x284ad20
std::string Advisor::GetHelpfulBuildings(const GameCore::City::Instance* pkCity, bool bHousing, bool bAmenities) {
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

// Linux XP2 RVA 0x284af30
std::string Advisor::GetHelpfulDistricts(const GameCore::City::Instance* pkCity, bool bHousing, bool bAmenities) {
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

// Linux XP2 RVA 0x284b110
std::string Advisor::GetHelpfulTechs(const GameCore::City::Instance*, bool, bool) {
    return "";
}

// Linux XP2 RVA 0x284b150
std::string Advisor::GetHelpfulCivics(const GameCore::City::Instance*, bool, bool) {
    return "";
}

} // namespace GameCore::City

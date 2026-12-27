#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DistrictValue.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Optional.inl"
#include "FixedPointT.inl"
#include "GameCore/City/Advisor.hpp"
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
#include "au/GameCore/City/Advisor.cpp.h"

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

} // namespace GameCore::City

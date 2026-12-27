#include "GameCore/Game/History/BuildingConstructedMomentDispatcher.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/LocalizationString.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/Game/History/BuildingConstructedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3ce0
bool BuildingConstructedMomentDispatcher::Initialize() {
    const auto & buildings = Definitions::GetBuildingDefinitions();
    const int airport = buildings.FindIndex("BUILDING_AIRPORT");
    const int militaryAcademy = buildings.FindIndex("BUILDING_MILITARY_ACADEMY");
    const int stadium = buildings.FindIndex("BUILDING_STADIUM");
    const int aquaticCenter = buildings.FindIndex("BUILDING_AQUATICS_CENTER");

    const auto & districts = Definitions::GetDistrictDefinitions();
    const int aerodrome = districts.FindIndex("DISTRICT_AERODROME");
    const int encampment = districts.FindIndex("DISTRICT_ENCAMPMENT");
    const int entertainmentComplex = districts.FindIndex("DISTRICT_ENTERTAINMENT_COMPLEX");
    const int waterEntertainmentComplex = districts.FindIndex("DISTRICT_WATER_ENTERTAINMENT_COMPLEX");

    if (auto * game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnBuildingConstructed,
               // Linux XP2 RVA 0x29e87d0
               [this, aerodrome, airport, encampment, militaryAcademy, entertainmentComplex, stadium,
                waterEntertainmentComplex, aquaticCenter](const City::Instance * city, BuildingTypes building,
                                                           int plot, bool constructed) {
                   if (!Context::Globals::EditGame()) return;
                   const auto * map = Context::Globals::GetMap();
                   if (!city || !map) return;

                   const auto * def = Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
                   if (!def || !constructed) return;

                   const PlayerTypes owner = city->GetOwner();
                   if (def->IsIsWonder()) {
                       const auto era = Rules::Era::Get().GetEraOfPrereqs(building);
                       MomentTypes type = static_cast<MomentTypes>(0xd455d571);
                       if (era != static_cast<EraTypes>(-1)) {
                           const auto currentEra = Eras::Get().GetCurrentEra();
                           if (Rules::Era::Get().GetMaxEra(currentEra, era) == era)
                               type = static_cast<MomentTypes>(0xd26a4edd);
                       }
                       const PlayerTypes wonderOwner = city->GetOwner();
                       Moment moment(type, wonderOwner, city->GetLocation());
                       moment.SetExtraData(static_cast<MomentDataTypes>(0x66241e7b), static_cast<int>(building));
                       HandleMoment(moment);
                   }

                   if (def->GetTraitReference()) {
                       auto & player = Context::Globals::GetPlayer(owner);
                       const auto civilizationType = player.GetConfiguration().GetCivilizationTypeID();
                       const auto * civilization = Definitions::GetCivilizationDefinitions().Find(
                           static_cast<uint>(civilizationType));
                       const auto leaderType = player.GetConfiguration().GetLeaderTypeID();
                       const auto * leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(leaderType));
                       if (civilization && leader &&
                           (civilization->GetTraitCollection().Contains(def->GetTraitReference()) ||
                            leader->GetTraitCollection().Contains(def->GetTraitReference())) &&
                           !HasMomentWithData(static_cast<MomentTypes>(0x79fff832),
                                              static_cast<MomentDataTypes>(0x66241e7b),
                                              static_cast<int>(building), owner)) {
                           const auto * tile = map->GetPlot(plot);
                           PlotCoord actionLocation;
                           if (tile) actionLocation = tile->GetLocation();
                           Moment moment(static_cast<MomentTypes>(0x79fff832), owner, actionLocation);
                           moment.SetExtraData(static_cast<MomentDataTypes>(0x66241e7b), static_cast<int>(building));
                           HandleMoment(moment);
                       }
                   }

                   MomentTypes type;
                   if (city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(aerodrome), true, true) &&
                       Rules::Buildings::Get().AreSameOrReplacement(
                           building, static_cast<BuildingTypes>(airport))) {
                       type = static_cast<MomentTypes>(0x9376f9e6);
                   } else if (city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(encampment), true, true) &&
                              Rules::Buildings::Get().AreSameOrReplacement(
                                  building, static_cast<BuildingTypes>(militaryAcademy))) {
                       type = static_cast<MomentTypes>(0x64f5cebf);
                   } else if (city->GetDistricts().HasDistrict(
                                  static_cast<DistrictTypes>(entertainmentComplex), true, true) &&
                              Rules::Buildings::Get().AreSameOrReplacement(
                                  building, static_cast<BuildingTypes>(stadium))) {
                       type = static_cast<MomentTypes>(0xe749e024);
                   } else if (city->GetDistricts().HasDistrict(
                                  static_cast<DistrictTypes>(waterEntertainmentComplex), true, true) &&
                              Rules::Buildings::Get().AreSameOrReplacement(
                                  building, static_cast<BuildingTypes>(aquaticCenter))) {
                       type = static_cast<MomentTypes>(0xb7bfa65c);
                   } else {
                       return;
                   }

                   if (HasMoment(type, owner)) return;
                   const auto * tile = map->GetPlot(plot);
                   PlotCoord actionLocation;
                   if (tile) actionLocation = tile->GetLocation();
                   Moment moment(type, owner, actionLocation);
                   moment.SetExtraData(static_cast<MomentDataTypes>(0x66241e7b), static_cast<int>(building));
                   moment.SetCityName(LocalizationString(city->GetName()));
                   HandleMoment(moment);
               });
    }
    return true;
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::BuildingConstructedMomentDispatcher> autoregBuildingConstructedMomentDispatcher;
}

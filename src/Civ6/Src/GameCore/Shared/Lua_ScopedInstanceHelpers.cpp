#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d482b0
bool CheckScopedInstanceType(lua_State* L, int index, const char* type) {
    PushScopedInstanceTypeName(L, index);
    const bool match = lua_isstring(L, -1) ? Platform::strcmp(lua_tostring(L, -1), type) == 0 : false;
    lua_pop(L, 1);
    return match;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
// Windows calls these Lua bindings from other translation units.
// Keep the type names visible when instantiating the registry lookups.
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IBarbarians.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IEmergencyManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameCulture.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameEras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGossipManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGreatPeople.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameNationalParks.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameReligion.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameTechs.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IInfluenceMap.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapCityPlots.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapPlotUnitList.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCities.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCulture.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDistricts.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IPlayerGovernors.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerGreatPeoplePoints.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerImprovements.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerInfluence.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerReligion.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerResources.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTechs.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTreasury.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerUnits.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibility.parts/IPlayerVisibility.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerWMDs.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IQuestsManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ITradeManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IUnitRockBand.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IWorldCongress.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IFreeCities.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPortal.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlotUnitList.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerritory.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_INotificationInstance.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IPlayerGovernors.inl"

namespace GameCore {
template void Lua::ScopedInstance<Cache::Lua::IEmergencyManager, Cache::Emergency::Manager>::Push(lua_State*, Cache::Emergency::Manager*);
template void Lua::ScopedInstance<Cache::Lua::IGameCulture, Cache::Game::Culture>::Push(lua_State*, Cache::Game::Culture*);
template void Lua::ScopedInstance<Cache::Lua::IGameEras, Cache::Game::Eras>::Push(lua_State*, Cache::Game::Eras*);
template void Lua::ScopedInstance<Cache::Lua::IGameTechs, Cache::Game::Techs>::Push(lua_State*, Cache::Game::Techs*);
template void Lua::ScopedInstance<Cache::Lua::IUnitRockBand, Cache::Unit::RockBand>::Push(lua_State*, Cache::Unit::RockBand*);
template void Lua::ScopedInstance<Cache::Lua::IWorldCongress, Cache::Congress::Manager>::Push(lua_State*, Cache::Congress::Manager*);
template void Lua::ScopedInstance<Lua::IDeal, Diplomacy::Deal::Instance>::Push(lua_State*, Diplomacy::Deal::Instance*);
template void Lua::ScopedInstance<Lua::IFreeCities, FreeCities::Instance>::Push(lua_State*, FreeCities::Instance*);
template void Lua::ScopedInstance<Lua::IMapAreaPortal, Map::Route::Portal::AreaInstance>::Push(lua_State*, Map::Route::Portal::AreaInstance*);
template void Lua::ScopedInstance<Lua::IMapPlotUnitList, Map::ComponentIDFixedVector>::Push(lua_State*, Map::ComponentIDFixedVector*);
template void Lua::ScopedInstance<Lua::IMapTerritory, Map::Territory::Instance>::Push(lua_State*, Map::Territory::Instance*);
template void Lua::ScopedInstance<Lua::INotificationInstance, Reporting::Notification::Instance>::Push(lua_State*, Reporting::Notification::Instance*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IBarbarians, Cache::Barbarian::Manager>::Push(lua_State*, Cache::Barbarian::Manager*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IGameDiplomacy, Cache::Game::DiplomaticRelations>::Push(lua_State*, Cache::Game::DiplomaticRelations*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IGameFalloutManager, Cache::Game::Fallout::Manager>::Push(lua_State*, Cache::Game::Fallout::Manager*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IGameGossipManager, Cache::Game::Gossip::Manager>::Push(lua_State*, Cache::Game::Gossip::Manager*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IGameGreatPeople, Cache::Game::GreatPeople>::Push(lua_State*, Cache::Game::GreatPeople*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IGameHistoryManager, Cache::Game::History::Manager>::Push(lua_State*, Cache::Game::History::Manager*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IGameNationalParks, Cache::Game::NationalParks>::Push(lua_State*, Cache::Game::NationalParks*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IGameReligion, Cache::Game::Religion>::Push(lua_State*, Cache::Game::Religion*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IInfluenceMap, Cache::AI::InfluenceMap>::Push(lua_State*, Cache::AI::InfluenceMap*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IMapCityPlots, Cache::Map::CityPlots>::Push(lua_State*, Cache::Map::CityPlots*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IMapPlotUnitList, Map::ComponentIDFixedVector>::Push(lua_State*, Map::ComponentIDFixedVector*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerCities, Cache::Player::Cities>::Push(lua_State*, Cache::Player::Cities*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerCulture, Cache::Player::Culture>::Push(lua_State*, Cache::Player::Culture*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerDiplomacy, Cache::Player::Diplomacy>::Push(lua_State*, Cache::Player::Diplomacy*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerDistricts, Cache::Player::Districts>::Push(lua_State*, Cache::Player::Districts*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerGovernors, Cache::Player::Governors>::Push(lua_State*, Cache::Player::Governors*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerGreatPeoplePoints, Cache::Player::GreatPeoplePoints>::Push(lua_State*, Cache::Player::GreatPeoplePoints*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerImprovements, Cache::Player::Improvements>::Push(lua_State*, Cache::Player::Improvements*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerInfluence, Cache::Player::Influence>::Push(lua_State*, Cache::Player::Influence*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerReligion, Cache::Player::Religion>::Push(lua_State*, Cache::Player::Religion*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerResources, Cache::Player::Resources>::Push(lua_State*, Cache::Player::Resources*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerStats, Cache::Player::Stats>::Push(lua_State*, Cache::Player::Stats*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerTechs, Cache::Player::Techs>::Push(lua_State*, Cache::Player::Techs*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerTrade, Cache::Player::Trade>::Push(lua_State*, Cache::Player::Trade*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerTreasury, Cache::Player::Treasury>::Push(lua_State*, Cache::Player::Treasury*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerUnits, Cache::Player::Units>::Push(lua_State*, Cache::Player::Units*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IPlayerWMDs, Cache::Player::WMDs>::Push(lua_State*, Cache::Player::WMDs*);
template void Lua::ScopedVirtualInstance<Cache::Lua::IQuestsManager, Cache::Quests::Manager>::Push(lua_State*, Cache::Quests::Manager*);
template void Lua::ScopedVirtualInstance<Cache::Lua::ITradeManager, Cache::Trade::Manager>::Push(lua_State*, Cache::Trade::Manager*);
template void Lua::ScopedVirtualInstance<Lua::IPlayerGovernors, Player::Governors>::Push(lua_State*, Player::Governors*);

template Cache::Game::Gossip::Manager* Lua::ScopedVirtualInstance<Cache::Lua::IGameGossipManager, Cache::Game::Gossip::Manager>::GetInstance(lua_State*, int, bool);
template Lua::PlayerReference* Lua::ScopedVirtualInstance<Cache::Lua::IPlayerVisibility, Lua::PlayerReference>::GetInstance(lua_State*, int, bool);

} // namespace GameCore
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Cache/Cache_Lua_IGameEconomicManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameHeroesManager.inl"

namespace GameCore::Lua {

template void ScopedVirtualInstance<Cache::Lua::IGameEconomicManager, Cache::Game::Economic::Manager>::Push(lua_State*, Cache::Game::Economic::Manager*);
template void ScopedVirtualInstance<Cache::Lua::IGameHeroesManager, Cache::Game::HeroesManager>::Push(lua_State*, Cache::Game::HeroesManager*);

} // namespace GameCore::Lua
#endif

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d48270
void PushScopedInstanceTypeName(lua_State* L, int index) {
    if (lua_type(L, index) == detail::table)
        lua_getfield(L, index, "TypeName");
    else
        lua_pushnil(L);
}

} // namespace GameCore::Lua

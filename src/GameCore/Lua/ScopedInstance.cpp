#include "GameCore/Lua/API.hpp"
#include "au/GameCore/Lua/ScopedInstance.cpp.h"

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
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "auto/GameCore/Cache/Lua/IBarbarians.inl"
#include "auto/GameCore/Cache/Lua/IEmergencyManager.inl"
#include "auto/GameCore/Cache/Lua/IGameCulture.inl"
#include "auto/GameCore/Cache/Lua/IGameDiplomacy.inl"
#include "auto/GameCore/Cache/Lua/IGameEras.inl"
#include "auto/GameCore/Cache/Lua/IGameFalloutManager.inl"
#include "auto/GameCore/Cache/Lua/IGameGossipManager.inl"
#include "auto/GameCore/Cache/Lua/IGameGreatPeople.inl"
#include "auto/GameCore/Cache/Lua/IGameHistoryManager.inl"
#include "auto/GameCore/Cache/Lua/IGameNationalParks.inl"
#include "auto/GameCore/Cache/Lua/IGameReligion.inl"
#include "auto/GameCore/Cache/Lua/IGameTechs.inl"
#include "auto/GameCore/Cache/Lua/IInfluenceMap.inl"
#include "auto/GameCore/Cache/Lua/IMapCityPlots.inl"
#include "auto/GameCore/Cache/Lua/IMapPlotUnitList.inl"
#include "auto/GameCore/Cache/Lua/IPlayerCities.inl"
#include "auto/GameCore/Cache/Lua/IPlayerCulture.inl"
#include "auto/GameCore/Cache/Lua/IPlayerDiplomacy.inl"
#include "auto/GameCore/Cache/Lua/IPlayerDistricts.inl"
#include "auto/GameCore/Cache/Lua/IPlayerGovernors.inl"
#include "auto/GameCore/Cache/Lua/IPlayerGreatPeoplePoints.inl"
#include "auto/GameCore/Cache/Lua/IPlayerImprovements.inl"
#include "auto/GameCore/Cache/Lua/IPlayerInfluence.inl"
#include "auto/GameCore/Cache/Lua/IPlayerReligion.inl"
#include "auto/GameCore/Cache/Lua/IPlayerResources.inl"
#include "auto/GameCore/Cache/Lua/IPlayerStats.inl"
#include "auto/GameCore/Cache/Lua/IPlayerTechs.inl"
#include "auto/GameCore/Cache/Lua/IPlayerTrade.inl"
#include "auto/GameCore/Cache/Lua/IPlayerTreasury.inl"
#include "auto/GameCore/Cache/Lua/IPlayerUnits.inl"
#include "auto/GameCore/Cache/Lua/IPlayerVisibility.inl"
#include "auto/GameCore/Cache/Lua/IPlayerWMDs.inl"
#include "auto/GameCore/Cache/Lua/IQuestsManager.inl"
#include "auto/GameCore/Cache/Lua/ITradeManager.inl"
#include "auto/GameCore/Cache/Lua/IUnitRockBand.inl"
#include "auto/GameCore/Cache/Lua/IWorldCongress.inl"
#include "auto/GameCore/Lua/IDeal.inl"
#include "auto/GameCore/Lua/IFreeCities.inl"
#include "auto/GameCore/Lua/IMapAreaPortal.inl"
#include "auto/GameCore/Lua/IMapPlotUnitList.inl"
#include "auto/GameCore/Lua/IMapTerritory.inl"
#include "auto/GameCore/Lua/INotificationInstance.inl"
#include "auto/GameCore/Lua/IPlayerGovernors.inl"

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
#include "auto/GameCore/Cache/Lua/IGameEconomicManager.inl"
#include "auto/GameCore/Cache/Lua/IGameHeroesManager.inl"

namespace GameCore::Lua {

template void ScopedVirtualInstance<Cache::Lua::IGameEconomicManager, Cache::Game::Economic::Manager>::Push(lua_State*, Cache::Game::Economic::Manager*);
template void ScopedVirtualInstance<Cache::Lua::IGameHeroesManager, Cache::Game::HeroesManager>::Push(lua_State*, Cache::Game::HeroesManager*);

} // namespace GameCore::Lua
#endif

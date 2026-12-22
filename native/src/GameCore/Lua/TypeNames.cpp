#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/ICityBuildQueue.hpp"
#include "GameCore/Lua/ICityCitizens.hpp"
#include "GameCore/Lua/ICityManager.hpp"
#include "GameCore/Lua/IDeal.hpp"
#include "GameCore/Lua/IDealItem.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/Lua/IFreeCities.hpp"
#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Lua/IGameDiplomacy.hpp"
#include "GameCore/Lua/IGameEffects.hpp"
#include "GameCore/Lua/IGameEras.hpp"
#include "GameCore/Lua/IGameFalloutManager.hpp"
#include "GameCore/Lua/IGameGreatPeople.hpp"
#include "GameCore/Lua/IGameReligion.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerCities.hpp"
#include "GameCore/Lua/IPlayerConfiguration.hpp"
#include "GameCore/Lua/IPlayerCulture.hpp"
#include "GameCore/Lua/IPlayerDiplomacy.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"
#include "GameCore/Lua/IPlayerReligion.hpp"
#include "GameCore/Lua/IPlayerStats.hpp"
#include "GameCore/Lua/IPlayerTechs.hpp"
#include "GameCore/Lua/IPlayerTrade.hpp"
#include "GameCore/Lua/IPlayerTreasury.hpp"
#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/ITradeManager.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Lua/IUnitRockBand.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0a90
const char * IBarbarianTribes::GetTypeName() { return "IBarbarianTribes"; }

// Linux XP2 RVA 0x2ca12e0
const char * ICity::GetTypeName() { return "City"; }

// Linux XP2 RVA 0x2ca30a0
const char * ICityBuildQueue::GetTypeName() { return "CityBuildQueue"; }

// Linux XP2 RVA 0x2ca3090
const char * ICityCitizens::GetTypeName() { return "CityCitizens"; }

// Linux XP2 RVA 0x2ca5f50
const char * ICityManager::GetInstanceName() { return "CityManager"; }

// Linux XP2 RVA 0x2ca9bc0
const char * IDeal::GetTypeName() { return "DiplomacyDeal"; }

// Linux XP2 RVA 0x2ca9940
const char * IDealItem::GetTypeName() { return "DiplomacyDealItem"; }

// Linux XP2 RVA 0x2ca3d00
const char * IDistrict::GetTypeName() { return "District"; }

// Linux XP2 RVA 0x2cb2710
const char * IFreeCities::GetTypeName() { return "FreeCities"; }

// Linux XP2 RVA 0x2cb5590
const char * IGame::GetInstanceName() { return "Game"; }

// Linux XP2 RVA 0x2cb55b0
const char * IGameDiplomacy::GetTypeName() { return "GameDiplomacy"; }

// Linux XP2 RVA 0x2cbcfb0
const char * IGameEffects::GetInstanceName() { return "GameEffects"; }

// Linux XP2 RVA 0x2cbd340
const char * IGameEras::GetTypeName() { return "GameEras"; }

// Linux XP2 RVA 0x2cb1cc0
const char * IGameFalloutManager::GetTypeName() { return "GameFalloutManager"; }

// Linux XP2 RVA 0x2cb55c0
const char * IGameGreatPeople::GetTypeName() { return "GameGreatPeople"; }

// Linux XP2 RVA 0x2cb55f0
const char * IGameReligion::GetTypeName() { return "GameReligion"; }

// Linux XP2 RVA 0x2cc5530
const char * IMapArea::GetTypeName() { return "Area"; }

// Linux XP2 RVA 0x2cc5fc0
const char * IMapFeature::GetTypeName() { return "MapFeature"; }

// Linux XP2 RVA 0x2cc90a0
const char * IMapPlot::GetTypeName() { return "Plot"; }

// Linux XP2 RVA 0x2cd33b0
const char * IPlayer::GetTypeName() { return "Player"; }

// Linux XP2 RVA 0x2cd61f0
const char * IPlayerCities::GetTypeName() { return "PlayerCities"; }

// Linux XP2 RVA 0x2cd75c0
const char * IPlayerConfiguration::GetTypeName() { return "PlayerConfiguration"; }

// Linux XP2 RVA 0x2cd6260
const char * IPlayerCulture::GetTypeName() { return "PlayerCulture"; }

// Linux XP2 RVA 0x2cd6270
const char * IPlayerDiplomacy::GetTypeName() { return "PlayerDiplomacy"; }

// Linux XP2 RVA 0x2cdbc90
const char * IPlayerManager::GetInstanceName() { return "PlayerManager"; }

// Linux XP2 RVA 0x2cd6280
const char * IPlayerReligion::GetTypeName() { return "PlayerReligion"; }

// Linux XP2 RVA 0x2cd6240
const char * IPlayerStats::GetTypeName() { return "PlayerStats"; }

// Linux XP2 RVA 0x2cd6220
const char * IPlayerTechs::GetTypeName() { return "PlayerTechs"; }

// Linux XP2 RVA 0x2cd6230
const char * IPlayerTrade::GetTypeName() { return "PlayerTrade"; }

// Linux XP2 RVA 0x2cd6250
const char * IPlayerTreasury::GetTypeName() { return "PlayerTreasury"; }

// Linux XP2 RVA 0x2cd6210
const char * IPlayerUnits::GetTypeName() { return "PlayerUnits"; }

// Linux XP2 RVA 0x2cdf260
const char * IPlayerVisibility::GetTypeName() { return "PlayerVisibility"; }

// Linux XP2 RVA 0x2cb55a0
const char * ITradeManager::GetTypeName() { return "TradeManager"; }

// Linux XP2 RVA 0x2cb5600
const char * IUnit::GetTypeName() { return "Unit"; }

// Linux XP2 RVA 0x2ce3a00
const char * IUnitAbility::GetTypeName() { return "UnitAbility"; }

// Linux XP2 RVA 0x2ce39d0
const char * IUnitExperience::GetTypeName() { return "Unit::Experience"; }

// Linux XP2 RVA 0x2ce39e0
const char * IUnitGreatPerson::GetTypeName() { return "Unit::GreatPerson"; }

// Linux XP2 RVA 0x2ce39f0
const char * IUnitReligion::GetTypeName() { return "Unit::Religion"; }

// Linux XP2 RVA 0x2ce67f0
const char * IUnitRockBand::GetTypeName() { return "Unit::RockBand"; }

} // namespace GameCore::Lua

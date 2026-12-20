#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x26567b0
void HeroesManager::OnGameStarted() {
    RebuildValidHeroClasses();
}

// Linux XP2 RVA 0x2658c00
bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes) const {
    return false;
}

// Linux XP2 RVA 0x265a630
HeroesManager::PlayerHeroesTrackingData::PlayerHeroesTrackingData()
    : ePlayer(PlayerTypes(-1)), iNumDiscovered(0), iNumClaimed(0), iNumRecalled(0) {}

// Linux XP2 RVA 0x265a680
HeroesManager::HeroTrackingData::HeroTrackingData()
    : eClass(HeroClassTypes(-1)), iNumDiscoveries(0), iNumAppearances(0), eClaimPlayer(PlayerTypes(-1)) {}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x265a670
HeroesManager::PlayerHeroesTrackingData::~PlayerHeroesTrackingData() = default;

// Linux XP2 RVA 0x265a700
HeroesManager::HeroTrackingData::~HeroTrackingData() = default;

} // namespace GameCore::Game

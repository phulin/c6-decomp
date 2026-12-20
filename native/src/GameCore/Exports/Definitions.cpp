#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7eb20
void Definitions::Destroy() {
    delete this;
}

// Linux XP2 RVA 0x2c7f220
uint Definitions::GetTypeCount_Yields() {
    if (!GameCore::Context::Globals::GetDefinitions()) return 0;
    return GameCore::Definitions::GetYieldDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c80bf0
GameCore::Interfaces::IFeatureDefinition1 * Definitions::GetDefinition(GameCore::FeatureTypes) {
    return nullptr;
}

} // namespace GameCore::Exports

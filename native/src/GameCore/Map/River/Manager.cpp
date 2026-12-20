#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Flood.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2de6430
void GameCore::Map::River::Manager::Uninitialize() {
}

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2d66fc0
uint Manager::GetNumRivers() const { return GetRiverModel().GetNumRivers(); }

// Linux XP2 RVA 0x2d66fd0
const GameCore::Map::River::Instance * Manager::GetRiverByIndex(uint i) const {
    return GetRiverModel().GetRiverByIndex(i);
}

// Linux XP2 RVA 0x2de6300
GameCore::Map::River::Manager * Manager::CreateComponent(GameCore::Map::IInstance * owner) {
    return new Manager(owner);
}

} // namespace GameCore::Map::River

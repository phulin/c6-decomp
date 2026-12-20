#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Territory/Container.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

// Linux XP2 RVA 0x2d1a900
void GameCore::Map::Territory::Builder::Reset() {
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a3b0
GameCore::Map::Territory::Builder * Builder::CreateComponent(GameCore::Map::IInstance * owner) {
    return new Builder(owner);
}

// Linux XP2 RVA 0x2d1a430
Builder::Builder(GameCore::Map::IInstance * owner)
    : IInstance(owner) {}

// Linux XP2 RVA 0x2d1a910
void Builder::Recalculate() {
    Container::Edit(EditParent()).Reset();
    Calculate();
}

} // namespace GameCore::Map::Territory

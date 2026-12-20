#include "GameCore/Map/Territory/Container.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1e300
GameCore::Map::Territory::Container * Container::CreateComponent(GameCore::Map::IInstance * owner) {
    return new Container(owner);
}

// Linux XP2 RVA 0x2d1e380
Container::Container(GameCore::Map::IInstance * owner)
    : IInstance(owner) {}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1e3e0
// Linux XP2 RVA 0x2d1e410
Container::~Container() = default;

} // namespace GameCore::Map::Territory

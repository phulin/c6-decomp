#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Map::Continent {

// Linux XP2 RVA 0x2d01810
Instance::Instance() = default;

// Linux XP2 RVA 0x2d01830
Instance::~Instance() = default;

} // namespace GameCore::Map::Continent

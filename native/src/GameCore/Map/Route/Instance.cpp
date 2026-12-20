#include "GameCore/Map/Route/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Connections.hpp"

namespace GameCore::Map::Route {

// Linux XP2 RVA 0x2bcae80
Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}

} // namespace GameCore::Map::Route

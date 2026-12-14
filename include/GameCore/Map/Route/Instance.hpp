#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Map/Route/Connections.hpp"

namespace GameCore::Map::Route {

class Instance {
public:
    // XP2 declaration 0x2bcae80
    Instance(GameCore::Map::Plot::Instance * pkOwner);
    // XP2 declaration 0x2bcf310
    GameCore::Map::Route::Connections GetExplicitConnections() const;
    // XP2 declaration 0x2bcf360
    // DWARF: const GameCore::Map::Route::Instance::PropertyMap & GetProperties() const;
    const ::Data::TypedVariantKeyedContainer & GetProperties() const;
    // XP2 declaration 0x2bcf380
    // DWARF: GameCore::Map::Route::Instance::PropertyMap & EditProperties();
    ::Data::TypedVariantKeyedContainer & EditProperties();
private:
    GameCore::Map::Plot::Instance * m_pkOwner;  // 0x0
};

} // namespace GameCore::Map::Route

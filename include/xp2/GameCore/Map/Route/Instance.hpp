#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Route {

class Instance {
public:
    // XP2 declaration 0x2bcae80
    Instance(GameCore::Map::Plot::Instance * pkOwner);
    // XP2 declaration 0x2bcf310
    GameCore::Map::Route::Connections GetExplicitConnections() const;
    // XP2 declaration 0x2bcf360
    // DWARF: const GameCore::Map::Route::Instance::PropertyMap & GetProperties() const;
    const xp2::Type<"GameCore::Map::Route::Instance::PropertyMap"> & GetProperties() const;
    // XP2 declaration 0x2bcf380
    // DWARF: GameCore::Map::Route::Instance::PropertyMap & EditProperties();
    xp2::Type<"GameCore::Map::Route::Instance::PropertyMap"> & EditProperties();
private:
    GameCore::Map::Plot::Instance * m_pkOwner;  // 0x0
};

} // namespace xp2::GameCore::Map::Route

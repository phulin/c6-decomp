#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Route { class Connections; }

namespace GameCore::Map::Route {

class Instance {
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
protected:
    GameCore::Map::Plot::Instance * m_pkOwner;
public:
    Instance();
    // XP2 declaration 0x2bcae80
    Instance(GameCore::Map::Plot::Instance * pkOwner);
    bool IsValid() const;
    // XP2 declaration 0x2bcf310
    GameCore::Map::Route::Connections GetExplicitConnections() const;
    // XP2 declaration 0x2bcf360
    const GameCore::Map::Route::Instance::PropertyMap & GetProperties() const;
    // XP2 declaration 0x2bcf380
    GameCore::Map::Route::Instance::PropertyMap & EditProperties();
};

} // namespace GameCore::Map::Route

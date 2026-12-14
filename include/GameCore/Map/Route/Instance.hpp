#pragma once

#include "GameCore/Map/Route/Connections.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Map::Plot { struct Instance; }

namespace GameCore::Map::Route {

namespace Properties {
enum class Types : int { Type = -753727512, ExplicitConnections = 0x4aacad17 };
}

// Borrows the plot, including when the owner is itself a copied plot.
class Instance {
    using PropertyMap = Data::TypedVariantKeyedContainer;
    Plot::Instance* m_pkOwner;

public:
    Instance(Plot::Instance* pkOwner);
    [[nodiscard]] Connections GetExplicitConnections() const;
    [[nodiscard]] const PropertyMap& GetProperties() const;
    [[nodiscard]] PropertyMap& EditProperties();
};

static_assert(sizeof(Instance) == 8);

} // namespace GameCore::Map::Route

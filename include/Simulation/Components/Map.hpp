#pragma once

#include "CoreComponentContainer.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "Simulation/Components/MapFactory.hpp"
#include "Simulation/Component.hpp"

#include <functional>
#include <iosfwd>
#include <vector>

namespace Simulation::Components {

struct Map : GameCore::Map::IInstance {
    using GameCore::Map::IInstance::ComponentEntry;

    explicit Map(Game&);
    [[nodiscard]] const GameCore::Map::IInstance& Geometry() const;
    ~Map() override;
    bool IsKindOf(unsigned int) const override;
    bool IsFinalKindOf(unsigned int) const override;
    const GameCore::Map::CityContainer& GetCities() const override;
    GameCore::Map::CityContainer& EditCities() override;
    Game& parent;
    GameCore::Map::Instance* initializedWorld = nullptr;
    Hash route_index = UINT32_MAX;
    Hash feature_index = UINT32_MAX;
    Hash river_index = UINT32_MAX;
    Hash terrain_index = UINT32_MAX;
    Hash territories_index = UINT32_MAX;
    Hash territory_builder_index = UINT32_MAX;
    [[nodiscard]] GameCore::Map::Instance* World() const;
    void RegisterComponents() override;
};

} // namespace Simulation::Components

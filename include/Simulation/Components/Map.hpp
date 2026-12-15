#pragma once

#include "CoreComponentContainer.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "Simulation/Components/MapFactory.hpp"
#include "Simulation/Component.hpp"

#include <functional>
#include <iosfwd>
#include <vector>

namespace Simulation::Components {

struct Map : GameCore::Map::IInstance, CoreComponentContainer<GameCore::Map::Component::IInstance> {
    using GameCore::Map::IInstance::ComponentEntry;

    explicit Map(Game&);
    [[nodiscard]] const GameCore::Map::IInstance& Geometry() const;
    ~Map() override;
    void RegisterBaseComponents();
    using Reader = std::function<void(Map&, std::istream&)>;
    using Writer = std::function<void(const Map&, std::ostream&)>;
    void ReadComponents(std::istream&, const Reader&);
    void WriteComponents(std::ostream&, const Writer&) const;
    Game& parent;
    GameCore::Map::Instance* initializedWorld = nullptr;
    Hash route_index = UINT32_MAX;
    std::vector<ComponentEntry> entries;
    Id RegisterComponent(const char*, MapFactory);
    Hash feature_index = UINT32_MAX;
    Hash river_index = UINT32_MAX;
    Hash terrain_index = UINT32_MAX;
    Hash territories_index = UINT32_MAX;
    Hash territory_builder_index = UINT32_MAX;
    [[nodiscard]] GameCore::Map::Instance* World() const;
    virtual void RegisterComponents();
    void CreateComponents();
};

} // namespace Simulation::Components

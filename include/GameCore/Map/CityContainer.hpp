#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Map::Improvement { struct Yields; }

namespace GameCore::Map {

class CityContainer {
public:
    explicit CityContainer(IInstance* parent);
    ~CityContainer();
    void Initialize(unsigned int width, unsigned int height);
    void Uninitialize();
    void AddCity(const GameCore::Player::ComponentID&, const Simulation::PlotCoord&);
    void RemoveCity(const GameCore::Player::ComponentID&, const Simulation::PlotCoord&);
    void Clear();
    [[nodiscard]] GameCore::Player::ComponentID GetCity(unsigned int uiPlotIndex) const;
    [[nodiscard]] GameCore::Player::ComponentID GetCity(const Simulation::PlotCoord&) const;
    [[nodiscard]] GameCore::Player::ComponentID GetCity(int x, int y) const;
protected:
    unsigned int m_uiWidth;
    unsigned int m_uiHeight;
    IInstance* m_pkParent;
};

} // namespace GameCore::Map

namespace Simulation::Map {

// Live rules and geometry are stored separately in the simulator. Borrow
// both for the duration of a CityContainer query without copying the grid.
struct LiveCityMap final : GameCore::Map::IInstance {
    explicit LiveCityMap(const GameCore::Map::Improvement::Yields& rules);
    const GameCore::Map::Improvement::Yields& yields;
};

} // namespace Simulation::Map

#pragma once

#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Map::Improvement { struct Yields; }

namespace GameCore::Map {

struct IInstance;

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

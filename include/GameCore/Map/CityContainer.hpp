#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include <variant>

namespace GameCore::Map::Improvement { struct Yields; }

namespace GameCore::Map {

class CityContainer {
protected:
    explicit CityContainer(GameCore::Cache::Map::Instance* parent)
        : m_uiWidth(0), m_uiHeight(0), m_pkParent(parent) {}
public:
    explicit CityContainer(const GameCore::Map::Improvement::Yields* parent);
    ~CityContainer();
    void Initialize(unsigned int width, unsigned int height);
    void Uninitialize();
    void AddCity(const GameCore::Player::ComponentID&, const Simulation::PlotCoord&);
    void RemoveCity(const GameCore::Player::ComponentID&, const Simulation::PlotCoord&);
    void Clear();
    [[nodiscard]] GameCore::Player::ComponentID GetCity(const Simulation::PlotCoord&) const;
    [[nodiscard]] GameCore::Player::ComponentID GetCity(int x, int y) const;
private:
    unsigned int m_uiWidth;
    unsigned int m_uiHeight;
    std::variant<const GameCore::Map::Improvement::Yields*, GameCore::Cache::Map::Instance*> m_pkParent;
};

} // namespace GameCore::Map

#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include <variant>

namespace c6::plot_yield { struct Rules; }

namespace GameCore::Map {

class CityContainer {
protected:
    explicit CityContainer(GameCore::Cache::Map::Instance* parent)
        : m_uiWidth(0), m_uiHeight(0), m_pkParent(parent) {}
public:
    explicit CityContainer(const c6::plot_yield::Rules* parent);
    ~CityContainer();
    void Initialize(unsigned int width, unsigned int height);
    void Uninitialize();
    void AddCity(const GameCore::Player::ComponentID&, const c6::PlotCoord&);
    void RemoveCity(const GameCore::Player::ComponentID&, const c6::PlotCoord&);
    void Clear();
    [[nodiscard]] GameCore::Player::ComponentID GetCity(const c6::PlotCoord&) const;
    [[nodiscard]] GameCore::Player::ComponentID GetCity(int x, int y) const;
private:
    unsigned int m_uiWidth;
    unsigned int m_uiHeight;
    std::variant<const c6::plot_yield::Rules*, GameCore::Cache::Map::Instance*> m_pkParent;
};

} // namespace GameCore::Map

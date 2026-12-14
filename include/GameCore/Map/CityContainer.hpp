#pragma once

#include "c6/geometry.hpp"
#include "c6/blocking.hpp"

namespace c6::plot_yield { struct Rules; }

namespace GameCore::Map {

class CityContainer {
protected:
    CityContainer() = default;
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
    const c6::plot_yield::Rules* m_pkParent;
};

} // namespace GameCore::Map

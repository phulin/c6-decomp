#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Map/CityContainer.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Cache/Map/UnitContainer.hpp"
#include "GameCore/Map/Reflection/Counts1.hpp"
#include "GameCore/Map/Reflection/Resources1.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::Cache::Map {

const Instance& GetInstance();

class Instance : public GameCore::Map::IInstance {
public:
    const GameCore::Cache::Map::Plot::Instance * GetPlotByIndex(int iIndex) const;
    const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const;
    const GameCore::Cache::Map::Player::Visibility::Manager & GetPlayerVisibility() const;
    GameCore::Cache::Map::Player::Visibility::Instance & EditPlayerVisibility(GameCore::PlayerTypes ePlayer);
    GameCore::Cache::Map::Player::Visibility::Manager & EditPlayerVisibility();
    const GameCore::Cache::Map::Plot::Instance * GetAdjacentPlot(const Simulation::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;
    const GameCore::Cache::Map::Plot::Instance * GetPlotFromDelta(Simulation::PlotCoord kLoc, int iDX, int iDY) const;
    const GameCore::Cache::Map::Plot::Instance * GetPlotFromDeltaWithRangeCheck(Simulation::PlotCoord kLoc, int iDX, int iDY, int iRange) const;
    const GameCore::Cache::Map::Plot::Instance * GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const;
    const GameCore::Cache::Map::CityPlots & GetCityPlots() const;
    CityPlots& EditCityPlots();
    virtual bool IsKindOf(unsigned int uiType) const;
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    explicit Instance(GameCore::Cache::Game::Instance * pkParent);
    virtual ~Instance();
    void Initialize(const GameCore::Map::Instance * pkMap, bool bInitailizeChildObjects);
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Constants1 * pkData);
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged);
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged);
    void Uninitialize();
    void Update(const GameCore::Map::Instance * pkMap, bool bUpdateChildObjects, bool bSyncCheck);
    void Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, const GameCore::Cache::Map::Plot::Instance & kPlot);
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry);
    void Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry);
    void Get(GameCore::Map::Reflection::Constants1 * pkData) const;
    void Get(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const;
    void Get(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const;
    void InitPlots();
    virtual int GetResourceCount(GameCore::ResourceTypes eIndex) const;
    virtual int GetLandResourceCount(GameCore::ResourceTypes eIndex) const;
    virtual int GetFeatureCount(GameCore::FeatureTypes eFeature) const;
    virtual const GameCore::Map::Area::Container & GetAreas() const;
    virtual GameCore::Map::Area::Container & EditAreas();
    virtual const eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator> & GetContinents() const;
    virtual eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator> & EditContinents();
    virtual const GameCore::Map::Landmass::Container & GetLandmasses() const;
    virtual GameCore::Map::Landmass::Container & EditLandmasses();
    virtual const GameCore::Map::Region::Container & GetRegions() const;
    virtual GameCore::Map::Region::Container & EditRegions();
    const GameCore::Cache::Game::Instance & GetParent() const;
    GameCore::Cache::Game::Instance & EditParent();
    virtual void RegisterComponents();
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(int iX, int iY);
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(int iX, int iY) const;
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(const Simulation::PlotCoord & kLocation);
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(const Simulation::PlotCoord & kLocation) const;
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotCheckInvalid(int iX, int iY);
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotCheckInvalid(int iX, int iY) const;
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotCheckInvalid(const Simulation::PlotCoord & kLocation);
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotCheckInvalid(const Simulation::PlotCoord & kLocation) const;
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(int iX, int iY);
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(int iX, int iY) const;
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(const Simulation::PlotCoord & kLocation);
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(const Simulation::PlotCoord & kLocation) const;
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(int iIndex);
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(int iIndex) const;
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(int iIndex);
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(int iIndex) const;
    virtual const GameCore::Cache::Map::UnitContainer & GetUnits() const;
    virtual GameCore::Cache::Map::UnitContainer & EditUnits();
    virtual const GameCore::Cache::Map::CityContainer & GetCities() const;
    virtual GameCore::Cache::Map::CityContainer & EditCities();
    virtual int GetLandPlotCount() const;
    virtual int GetOwnedPlotCount() const;
    virtual int GetNaturalWonderCount() const;
protected:
    // Host storage for the cache's component container, separate from live map components.
    std::vector<std::unique_ptr<Component::IInstance>> components;
private:
    GameCore::Cache::Game::Instance* m_pkParent;
    // Host binding for the global live map queries.
    Simulation::Initialization::Initializer* game_ = nullptr;
    GameCore::Map::Reflection::Counts1 m_kCounts{};  // 0x60
    GameCore::Map::Reflection::Resources1 m_kResources;  // 0x70
    GameCore::Cache::Map::UnitContainer m_kUnits;  // 0xb0
    GameCore::Cache::Map::CityContainer m_kCities{this};  // 0x158
    unsigned int m_uiAllocatedGidSize = 0;  // 0x168
    std::unique_ptr<GameCore::Cache::Map::Plot::Instance[]> m_aPlots;  // 0x170
    GameCore::Cache::Map::Player::Visibility::Manager m_kPlayerVisibility;  // 0x178
    GameCore::Cache::Map::CityPlots m_kCityPlots{this};  // 0x1c8
};

} // namespace GameCore::Cache::Map

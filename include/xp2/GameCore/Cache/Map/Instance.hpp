#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/IInstance.hpp"

namespace xp2::GameCore::Cache::Map {

class Instance : public GameCore::Map::IInstance {
public:
    // XP2 declaration 0x271c900
    const GameCore::Cache::Map::Plot::Instance * GetPlotByIndex(int iIndex) const;
    // XP2 declaration 0x27226f0
    const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722700
    const GameCore::Cache::Map::Player::Visibility::Manager & GetPlayerVisibility() const;
    // XP2 declaration 0x2722760
    GameCore::Cache::Map::Player::Visibility::Instance & EditPlayerVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722770
    GameCore::Cache::Map::Player::Visibility::Manager & EditPlayerVisibility();
    // XP2 declaration 0x2796030
    const GameCore::Cache::Map::Plot::Instance * GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2799020
    const GameCore::Cache::Map::Plot::Instance * GetPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const;
    // XP2 declaration 0x2799080
    const GameCore::Cache::Map::Plot::Instance * GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const;
    // XP2 declaration 0x27990d0
    const GameCore::Cache::Map::Plot::Instance * GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2799360
    const GameCore::Cache::Map::CityPlots & GetCityPlots() const;
    // XP2 declaration 0x27c2ee0
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x27c2ef0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x27c2f00
    Instance(GameCore::Cache::Game::Instance * pkParent);
    // XP2 declaration 0x27c3030
    // XP2 declaration 0x27c3100
    virtual ~Instance();
    // XP2 declaration 0x27c3120
    void Initialize(const GameCore::Map::Instance * pkMap, bool bInitailizeChildObjects);
    // XP2 declaration 0x27c3470
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27c3480
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27c34a0
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27c34d0
    void Uninitialize();
    // XP2 declaration 0x27c3580
    void Update(const GameCore::Map::Instance * pkMap, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27c3760
    void Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, const GameCore::Cache::Map::Plot::Instance & kPlot);
    // XP2 declaration 0x27c3880
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry);
    // XP2 declaration 0x27c38d0
    void Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry);
    // XP2 declaration 0x27c3930
    void Get(GameCore::Map::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x27c3940
    void Get(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27c3950
    void Get(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27c3980
    void InitPlots();
    // XP2 declaration 0x27c3ab0
    virtual int GetResourceCount(GameCore::ResourceTypes eIndex) const;
    // XP2 declaration 0x27c3ac0
    virtual int GetLandResourceCount(GameCore::ResourceTypes eIndex) const;
    // XP2 declaration 0x27c3ae0
    virtual int GetFeatureCount(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x27c3b20
    virtual const GameCore::Map::Area::Container & GetAreas() const;
    // XP2 declaration 0x27c3b40
    virtual GameCore::Map::Area::Container & EditAreas();
    // XP2 declaration 0x27c3b60
    virtual const GameCore::Map::Continent::ContVector & GetContinents() const;
    // XP2 declaration 0x27c3b80
    virtual GameCore::Map::Continent::ContVector & EditContinents();
    // XP2 declaration 0x27c3ba0
    virtual const GameCore::Map::Landmass::Container & GetLandmasses() const;
    // XP2 declaration 0x27c3bc0
    virtual GameCore::Map::Landmass::Container & EditLandmasses();
    // XP2 declaration 0x27c3be0
    virtual const GameCore::Map::Region::Container & GetRegions() const;
    // XP2 declaration 0x27c3c00
    virtual GameCore::Map::Region::Container & EditRegions();
    // XP2 declaration 0x27c3c20
    const GameCore::Cache::Game::Instance & GetParent() const;
    // XP2 declaration 0x27c3c30
    GameCore::Cache::Game::Instance & EditParent();
    // XP2 declaration 0x27c3c40
    virtual void RegisterComponents();
    // XP2 declaration 0x27c3c70
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(int iX, int iY);
    // XP2 declaration 0x27c3d20
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(int iX, int iY) const;
    // XP2 declaration 0x27c3dd0
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x27c3e80
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27c3f30
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotCheckInvalid(int iX, int iY);
    // XP2 declaration 0x27c3f60
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotCheckInvalid(int iX, int iY) const;
    // XP2 declaration 0x27c3f90
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x27c3fd0
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27c4010
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(int iX, int iY);
    // XP2 declaration 0x27c4030
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(int iX, int iY) const;
    // XP2 declaration 0x27c4050
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x27c4080
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27c41f0
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(int iIndex);
    // XP2 declaration 0x27c4240
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(int iIndex) const;
    // XP2 declaration 0x27c4290
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(int iIndex);
    // XP2 declaration 0x27c42b0
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(int iIndex) const;
    // XP2 declaration 0x27c42d0
    virtual const GameCore::Cache::Map::UnitContainer & GetUnits() const;
    // XP2 declaration 0x27c42e0
    virtual GameCore::Cache::Map::UnitContainer & EditUnits();
    // XP2 declaration 0x27c42f0
    virtual const GameCore::Cache::Map::CityContainer & GetCities() const;
    // XP2 declaration 0x27c4300
    virtual GameCore::Cache::Map::CityContainer & EditCities();
    // XP2 declaration 0x27c4310
    virtual int GetLandPlotCount() const;
    // XP2 declaration 0x27c4320
    virtual int GetOwnedPlotCount() const;
    // XP2 declaration 0x27c4330
    virtual int GetNaturalWonderCount() const;
private:
    GameCore::Map::Reflection::Counts1 m_kCounts;  // 0x60
    xp2::Type<"GameCore::Map::Reflection::Resources1"> m_kResources;  // 0x70
    xp2::Type<"GameCore::Cache::Map::UnitContainer"> m_kUnits;  // 0xb0
    xp2::Type<"GameCore::Cache::Map::CityContainer"> m_kCities;  // 0x158
    unsigned int m_uiAllocatedGidSize;  // 0x168
    GameCore::Cache::Map::Plot::Instance * m_aPlots;  // 0x170
    xp2::Type<"GameCore::Cache::Map::Player::Visibility::Manager"> m_kPlayerVisibility;  // 0x178
    xp2::Type<"GameCore::Cache::Map::CityPlots"> m_kCityPlots;  // 0x1c8
};

} // namespace xp2::GameCore::Cache::Map

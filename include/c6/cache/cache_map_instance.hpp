#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Instance
namespace GameCore::Cache::Map {
class Instance : public GameCore::Map::IInstance {
public:
    // XP2 declaration 0x27c2f00
    Instance(GameCore::Cache::Game::Instance * pkParent);
    // XP2 declaration 0x27c3030
    // XP2 declaration 0x27c3100
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x27c2ee0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x27c2ef0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x27c4240
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(int iIndex) const;  // virtual slot 9
    // XP2 declaration 0x27c42b0
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(int iIndex) const;  // virtual slot 11
    // XP2 declaration 0x27c3d20
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(int iX, int iY) const;  // virtual slot 13
    // XP2 declaration 0x27c3e80
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlot(const GameCore::PlotCoord & kLocation) const;  // virtual slot 15
    // XP2 declaration 0x27c3f60
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotCheckInvalid(int iX, int iY) const;  // virtual slot 17
    // XP2 declaration 0x27c3fd0
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const;  // virtual slot 19
    // XP2 declaration 0x27c4030
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(int iX, int iY) const;  // virtual slot 21
    // XP2 declaration 0x27c4080
    virtual const GameCore::Cache::Map::Plot::Instance * GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const;  // virtual slot 23
    // XP2 declaration 0x27c4310
    virtual int GetLandPlotCount() const;  // virtual slot 36
    // XP2 declaration 0x27c4320
    virtual int GetOwnedPlotCount() const;  // virtual slot 37
    // XP2 declaration 0x27c3ab0
    virtual int GetResourceCount(GameCore::ResourceTypes eIndex) const;  // virtual slot 38
    // XP2 declaration 0x27c3ac0
    virtual int GetLandResourceCount(GameCore::ResourceTypes eIndex) const;  // virtual slot 39
    // XP2 declaration 0x27c4330
    virtual int GetNaturalWonderCount() const;  // virtual slot 41
    // XP2 declaration 0x27c3ae0
    virtual int GetFeatureCount(GameCore::FeatureTypes eFeature) const;  // virtual slot 40
    // XP2 declaration 0x27c42d0
    virtual const GameCore::Cache::Map::UnitContainer & GetUnits() const;  // virtual slot 24
    // XP2 declaration 0x27c42e0
    virtual GameCore::Cache::Map::UnitContainer & EditUnits();  // virtual slot 25
    // XP2 declaration 0x27c42f0
    virtual const GameCore::Cache::Map::CityContainer & GetCities() const;  // virtual slot 26
    // XP2 declaration 0x27c4300
    virtual GameCore::Cache::Map::CityContainer & EditCities();  // virtual slot 27
    // XP2 declaration 0x27c3b20
    virtual const GameCore::Map::Area::Container & GetAreas() const;  // virtual slot 28
    // XP2 declaration 0x27c3b40
    virtual GameCore::Map::Area::Container & EditAreas();  // virtual slot 29
    // XP2 declaration 0x27c3b60
    virtual const GameCore::Map::Continent::ContVector & GetContinents() const;  // virtual slot 30
    // XP2 declaration 0x27c3b80
    virtual GameCore::Map::Continent::ContVector & EditContinents();  // virtual slot 31
    // XP2 declaration 0x27c3ba0
    virtual const GameCore::Map::Landmass::Container & GetLandmasses() const;  // virtual slot 32
    // XP2 declaration 0x27c3bc0
    virtual GameCore::Map::Landmass::Container & EditLandmasses();  // virtual slot 33
    // XP2 declaration 0x27c3be0
    virtual const GameCore::Map::Region::Container & GetRegions() const;  // virtual slot 34
    // XP2 declaration 0x27c3c00
    virtual GameCore::Map::Region::Container & EditRegions();  // virtual slot 35
    // XP2 declaration 0x27c41f0
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(int iIndex);  // virtual slot 8
    // XP2 declaration 0x27c4290
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(int iIndex);  // virtual slot 10
    // XP2 declaration 0x27c3c70
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(int iX, int iY);  // virtual slot 12
    // XP2 declaration 0x27c3dd0
    virtual GameCore::Cache::Map::Plot::Instance * EditPlot(const GameCore::PlotCoord & kLocation);  // virtual slot 14
    // XP2 declaration 0x27c3f30
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotCheckInvalid(int iX, int iY);  // virtual slot 16
    // XP2 declaration 0x27c3f90
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation);  // virtual slot 18
    // XP2 declaration 0x27c4010
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(int iX, int iY);  // virtual slot 20
    // XP2 declaration 0x27c4050
    virtual GameCore::Cache::Map::Plot::Instance * EditPlotUnchecked(const GameCore::PlotCoord & kLocation);  // virtual slot 22
    // No separate body
    GameCore::Cache::Map::Plot::Instance * EditPlotFromDelta(GameCore::PlotCoord, int, int);
    // XP2 declaration 0x2799020
    const GameCore::Cache::Map::Plot::Instance * GetPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const;
    // No separate body
    GameCore::Cache::Map::Plot::Instance * EditPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int);
    // XP2 declaration 0x2799080
    const GameCore::Cache::Map::Plot::Instance * GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const;
    // No separate body
    GameCore::Cache::Map::Plot::Instance * EditAdjacentPlot(int, int, GameCore::DirectionTypes);
    // XP2 declaration 0x27990d0
    const GameCore::Cache::Map::Plot::Instance * GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const;
    // No separate body
    GameCore::Cache::Map::Plot::Instance * EditAdjacentPlot(const GameCore::PlotCoord &, GameCore::DirectionTypes);
    // XP2 declaration 0x2796030
    const GameCore::Cache::Map::Plot::Instance * GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const;
    // No separate body
    GameCore::Cache::Map::Plot::Instance * EditPlotAtHex(int, int);
    // No separate body
    const GameCore::Cache::Map::Plot::Instance * GetPlotAtHex(int, int) const;
    // XP2 declaration 0x27c3c20
    const GameCore::Cache::Game::Instance & GetParent() const;
    // XP2 declaration 0x27c3c30
    GameCore::Cache::Game::Instance & EditParent();
    // No separate body
    bool IsAllocated() const;
    // XP2 declaration 0x27c3120
    void Initialize(const GameCore::Map::Instance * pkMap, bool bInitailizeChildObjects);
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
    // XP2 declaration 0x27c3980
    void InitPlots();
    // XP2 declaration 0x271c900
    const GameCore::Cache::Map::Plot::Instance * GetPlotByIndex(int iIndex) const;
    // No separate body
    const GameCore::Cache::Map::Plot::Instance * GetPlotByIndexUnchecked(int) const;
    // No separate body
    GameCore::Cache::Map::Plot::Instance * EditPlotByIndex(int);
    // XP2 declaration 0x2722700
    const GameCore::Cache::Map::Player::Visibility::Manager & GetPlayerVisibility() const;
    // XP2 declaration 0x27226f0
    const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722770
    GameCore::Cache::Map::Player::Visibility::Manager & EditPlayerVisibility();
    // XP2 declaration 0x2722760
    GameCore::Cache::Map::Player::Visibility::Instance & EditPlayerVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2799360
    const GameCore::Cache::Map::CityPlots & GetCityPlots() const;
    // XP2 declaration 0x27c3930
    void Get(GameCore::Map::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x27c3940
    void Get(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27c3950
    void Get(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27c3470
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27c3480
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27c34a0
    static void Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27c3c40
    virtual void RegisterComponents();  // virtual slot 4
protected:
    GameCore::Map::Reflection::Counts1 m_kCounts;  // offset 0x60
    GameCore::Map::Reflection::Resources1 m_kResources;  // offset 0x70
    GameCore::Cache::Map::UnitContainer m_kUnits;  // offset 0xb0
    GameCore::Cache::Map::CityContainer m_kCities;  // offset 0x158
    uint m_uiAllocatedGidSize;  // offset 0x168
    GameCore::Cache::Map::Plot::Instance * m_aPlots;  // offset 0x170
    GameCore::Cache::Map::Player::Visibility::Manager m_kPlayerVisibility;  // offset 0x178
    GameCore::Cache::Map::CityPlots m_kCityPlots;  // offset 0x1c8
};
}
#endif // XP2 scaffold

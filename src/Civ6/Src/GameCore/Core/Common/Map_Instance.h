#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::Map {

using PlotVector = eastl::vector<GameCore::Map::Plot::Instance, eastl::allocator>;

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

class InitializationParameters {
public:
    int m_iGridWidth;
    int m_iGridHeight;
    int m_iTopLatitude;
    int m_iBottomLatitude;
    bool m_bWrapX;
    bool m_bWrapY;
    GameCore::MapSizeTypes m_eMapSize;
    // XP2 declaration 0x29fb890
    InitializationParameters(int iGridWidth, int iGridHeight, int iTopLatitude, int iBottomLatitude, bool bWrapX, bool bWrapY, GameCore::MapSizeTypes eMapSize);
};

} // namespace GameCore::Map

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Map::Area { class Builder; }
namespace GameCore::Map::Area { class Container; }
namespace GameCore::Map { class CityContainer; }
namespace GameCore::Map { class CityPlots; }
namespace GameCore::Map::Continent { class Instance; }
namespace GameCore::Map { class FeaturePlots; }
namespace GameCore::Map::Improvement { class Builder; }
namespace GameCore::Map::Improvement { class Yields; }
namespace GameCore::Map { class InitializationParameters; }
namespace GameCore::Map { class InstanceValues; }
namespace GameCore::Map::Landmass { class Builder; }
namespace GameCore::Map::Landmass { class Container; }
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Player::Visibility { class Manager; }
namespace GameCore::Map::Region { class Builder; }
namespace GameCore::Map::Region { class Container; }
namespace GameCore::Map::Resource { class Builder; }
namespace GameCore::Map::Route { class Builder; }
namespace GameCore::Map { class StartPositioner; }
namespace GameCore::Map::Terrain { class Builder; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Map {

class Instance : public GameCore::Map::IInstance {
    friend class GameCore::Map::Terrain::Builder;
    friend class GameCore::Cache::Map::Instance;
    friend class GameCore::Map::Resource::Builder;
protected:
    FAutoArchiveClassContainer<GameCore::Map::Instance> m_syncArchive;
    FAutoVariable<int, void> m_iLandPlots;
    FAutoVariable<int, void> m_iOwnedPlots;
    FAutoVariable<int, void> m_iNaturalWonderCount;
    FAutoVariable<eastl::vector<int, eastl::allocator>, void> m_aiResourceCount;
    FAutoVariable<eastl::vector<int, eastl::allocator>, void> m_aiLandResourceCount;
    FAutoVariable<eastl::vector<GameCore::Map::Plot::Instance, eastl::allocator>, void> m_aPlots;
    FAutoVariable<GameCore::Map::UnitContainer, void> m_kUnits;
    GameCore::Map::InstanceValues * m_pkValues;
public:
    // XP2 declaration 0x2a47590
    Instance(GameCore::Game::Instance * pkParent);
    // XP2 declaration 0x2a47950
    // XP2 declaration 0x2a47b20
    virtual ~Instance();
    // XP2 declaration 0x2a496d0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2a496e0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2a496f0
    virtual GameCore::Map::Plot::Instance * EditPlot(int iIndex);
    // XP2 declaration 0x2a49730
    virtual const GameCore::Map::Plot::Instance * GetPlot(int iIndex) const;
    // XP2 declaration 0x2a49760
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(int iIndex);
    // XP2 declaration 0x2a49780
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(int iIndex) const;
    // XP2 declaration 0x2a48980
    virtual GameCore::Map::Plot::Instance * EditPlot(int iX, int iY);
    // XP2 declaration 0x2a48a30
    virtual const GameCore::Map::Plot::Instance * GetPlot(int iX, int iY) const;
    // XP2 declaration 0x2a48ae0
    virtual GameCore::Map::Plot::Instance * EditPlot(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2a48ba0
    virtual const GameCore::Map::Plot::Instance * GetPlot(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2a48c50
    virtual GameCore::Map::Plot::Instance * EditPlotCheckInvalid(int iX, int iY);
    // XP2 declaration 0x2a48ca0
    virtual const GameCore::Map::Plot::Instance * GetPlotCheckInvalid(int iX, int iY) const;
    // XP2 declaration 0x2a48cd0
    virtual GameCore::Map::Plot::Instance * EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2a48d20
    virtual const GameCore::Map::Plot::Instance * GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2a48d60
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(int iX, int iY);
    // XP2 declaration 0x2a48db0
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(int iX, int iY) const;
    // XP2 declaration 0x2a48dd0
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2a48e10
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2a48730
    const GameCore::Map::Player::Visibility::Manager & GetPlayerVisibility() const;
    // XP2 declaration 0x2a485f0
    GameCore::Map::Player::Visibility::Manager & GetPlayerVisibility();
    // XP2 declaration 0x2a48090
    GameCore::Map::Player::Visibility::Manager & EditPlayerVisibility();
    // XP2 declaration 0x2a48740
    const GameCore::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a48750
    virtual const GameCore::Map::UnitContainer & GetUnits() const;
    // XP2 declaration 0x2a488d0
    virtual GameCore::Map::UnitContainer & EditUnits();
    // XP2 declaration 0x2a48760
    virtual const GameCore::Map::CityContainer & GetCities() const;
    // XP2 declaration 0x2a48770
    virtual GameCore::Map::CityContainer & EditCities();
    // XP2 declaration 0x2a48780
    virtual const GameCore::Map::Area::Container & GetAreas() const;
    // XP2 declaration 0x2a48790
    virtual GameCore::Map::Area::Container & EditAreas();
    // XP2 declaration 0x2a487a0
    virtual const GameCore::Map::Continent::ContVector & GetContinents() const;
    // XP2 declaration 0x2a487b0
    virtual GameCore::Map::Continent::ContVector & EditContinents();
    // XP2 declaration 0x2a487c0
    virtual const GameCore::Map::Landmass::Container & GetLandmasses() const;
    // XP2 declaration 0x2a487d0
    virtual GameCore::Map::Landmass::Container & EditLandmasses();
    // XP2 declaration 0x2a487e0
    virtual const GameCore::Map::Region::Container & GetRegions() const;
    // XP2 declaration 0x2a487f0
    virtual GameCore::Map::Region::Container & EditRegions();
    // XP2 declaration 0x2a49790
    virtual int GetLandPlotCount() const;
    // XP2 declaration 0x2a497a0
    virtual int GetOwnedPlotCount() const;
    // XP2 declaration 0x2a48130
    virtual int GetResourceCount(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2a481c0
    virtual int GetLandResourceCount(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2a497b0
    virtual int GetNaturalWonderCount() const;
    // XP2 declaration 0x2a482b0
    virtual int GetFeatureCount(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2a47b40
    void Initialize();
    // XP2 declaration 0x2a47c00
    void Initialize(const GameCore::Map::InitializationParameters & kParams);
    // XP2 declaration 0x2a47a70
    void Uninitialize();
    // XP2 declaration 0x2a48960
    GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x2a480e0
    virtual void DoTurn();
    // XP2 declaration 0x2a48800
    GameCore::Map::Terrain::Builder & GetTerrainBuilder();
    // XP2 declaration 0x2a48810
    const GameCore::Map::Terrain::Builder & GetTerrainBuilder() const;
    // XP2 declaration 0x2a48500
    GameCore::Map::Improvement::Builder & GetImprovementBuilder();
    // XP2 declaration 0x2a48820
    const GameCore::Map::Improvement::Builder & GetImprovementBuilder() const;
    // XP2 declaration 0x2a484f0
    GameCore::Map::Resource::Builder & GetResourceBuilder();
    // XP2 declaration 0x2a48830
    const GameCore::Map::Resource::Builder & GetResourceBuilder() const;
    // XP2 declaration 0x2a48510
    GameCore::Map::Route::Builder & GetRouteBuilder();
    // XP2 declaration 0x2a48840
    const GameCore::Map::Route::Builder & GetRouteBuilder() const;
    // XP2 declaration 0x2a480a0
    GameCore::Map::Area::Builder & GetAreaBuilder();
    // XP2 declaration 0x2a48850
    const GameCore::Map::Area::Builder & GetAreaBuilder() const;
    // XP2 declaration 0x2a480b0
    GameCore::Map::Landmass::Builder & GetLandmassBuilder();
    // XP2 declaration 0x2a48860
    const GameCore::Map::Landmass::Builder & GetLandmassBuilder() const;
    // XP2 declaration 0x2a480c0
    GameCore::Map::Region::Builder & GetRegionBuilder();
    // XP2 declaration 0x2a48870
    const GameCore::Map::Region::Builder & GetRegionBuilder() const;
    // XP2 declaration 0x2a480d0
    GameCore::Map::StartPositioner & GetStartPositioner();
    // XP2 declaration 0x2a48880
    const GameCore::Map::StartPositioner & GetStartPositioner() const;
    // XP2 declaration 0x2a48070
    GameCore::Map::CityPlots & GetCityPlots();
    // XP2 declaration 0x2a48890
    const GameCore::Map::CityPlots & GetCityPlots() const;
    // XP2 declaration 0x2a488a0
    GameCore::Map::Improvement::Yields & GetImprovementYields();
    // XP2 declaration 0x2a488b0
    const GameCore::Map::Improvement::Yields & GetImprovementYields() const;
    // XP2 declaration 0x2a48080
    GameCore::Map::FeaturePlots & EditFeaturePlots();
    // XP2 declaration 0x2a488c0
    const GameCore::Map::FeaturePlots & GetFeaturePlots() const;
    // XP2 declaration 0x2a48370
    GameCore::Map::Continent::Instance * GetContinentInUse(GameCore::ContinentTypes eContinent);
    // XP2 declaration 0x2a483e0
    GameCore::Map::Continent::Instance * AddContinentInUse(GameCore::ContinentTypes eContinent);
    // XP2 declaration 0x2a48490
    bool RestoreVisualState();
    // XP2 declaration 0x2a48520
    bool RestoreVisibility(GameCore::Map::Player::Visibility::VisibilityMask ePlotUpdateMask);
    // XP2 declaration 0x2a48600
    bool SwapVisibility(GameCore::PlayerTypes ePrevPlayer);
    // XP2 declaration 0x2a47010
    bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2a46df0
    bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2a488e0
    virtual void RegisterComponents();
    // XP2 declaration 0x2a48970
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2a48950
    GameCore::Game::Instance & EditParent();
protected:
    // XP2 declaration 0x2a47ca0
    void Reset(const GameCore::Map::InitializationParameters & kParams);
    // XP2 declaration 0x2a47f40
    void InitPlots();
    // XP2 declaration 0x2a47f30
    void Setup();
    // XP2 declaration 0x2a48180
    void ChangeResourceCount(GameCore::ResourceTypes eIndex, int iChange);
    // XP2 declaration 0x2a48210
    void ChangeLandResourceCount(GameCore::ResourceTypes eIndex, int iChange);
    // XP2 declaration 0x2a48250
    void ChangeLandPlotCount(int iChange);
    // XP2 declaration 0x2a48270
    void ChangeOwnedPlots(int iChange);
    // XP2 declaration 0x2a48290
    void ChangeNaturalWonderCount(int iChange);
};

// Linux XP2 RVA 0x29fb890
inline InitializationParameters::InitializationParameters(int iGridWidth, int iGridHeight, int iTopLatitude, int iBottomLatitude, bool bWrapX, bool bWrapY, GameCore::MapSizeTypes eMapSize)
    : m_iGridWidth(iGridWidth), m_iGridHeight(iGridHeight), m_iTopLatitude(iTopLatitude), m_iBottomLatitude(iBottomLatitude),
      m_bWrapX(bWrapX), m_bWrapY(bWrapY), m_eMapSize(eMapSize) {}

inline const GameCore::Map::Plot::Instance * Instance::GetPlotUnchecked(int iIndex) const {
    return &m_aPlots.get()[iIndex];
}

inline int Instance::GetLandPlotCount() const {
    return m_iLandPlots.get();
}

inline int Instance::GetOwnedPlotCount() const {
    return m_iOwnedPlots.get();
}

inline GameCore::Map::Plot::Instance * Instance::EditPlot(int iIndex) {
    if (static_cast<uint>(iIndex) >= m_aPlots.get().size()) return nullptr;
    return &m_aPlots.edit()[iIndex];
}

inline const GameCore::Map::Plot::Instance * Instance::GetPlot(int iIndex) const {
    if (static_cast<uint>(iIndex) >= m_aPlots.get().size()) return nullptr;
    return &m_aPlots.get()[iIndex];
}

inline GameCore::Map::Plot::Instance * Instance::EditPlotUnchecked(int iIndex) {
    return &m_aPlots.edit()[iIndex];
}

// Linux XP2 RVA 0x2a496d0
inline bool Instance::IsKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2a496e0
inline bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2a497b0
inline int Instance::GetNaturalWonderCount() const {
    return m_iNaturalWonderCount.get();
}

} // namespace GameCore::Map

namespace GameCore::Interfaces { class ICore; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore { struct PlotCoord; }
struct HEXVec;

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

namespace GameCore::Map {

// XP2 declaration 0x2a47580
GameCore::Map::Instance & Edit();
// XP2 declaration 0x2a47570
GameCore::Map::Instance & EditInstance();
// XP2 declaration 0x2a47510
const GameCore::Map::IInstance & Get(const GameCore::Interfaces::ICore * pkParent);
// XP2 declaration 0x2a47550
const GameCore::Map::IInstance & Get(const GameCore::Interfaces::ICore & kParent);
// XP2 declaration 0x2a474e0
const GameCore::Map::Instance & Get();
// XP2 declaration 0x2a474f0
const GameCore::Map::IInstance & GetInstance(const GameCore::Interfaces::ICore * pkParent);
// XP2 declaration 0x2a47530
const GameCore::Map::IInstance & GetInstance(const GameCore::Interfaces::ICore & kParent);
// XP2 declaration 0x2a474d0
const GameCore::Map::Instance & GetInstance();

} // namespace GameCore::Map

#pragma once

#include <cstdint>
#include <memory>
#include <tuple>
#include <vector>

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { class Instance; }
namespace GameEffects { class PlotYieldData; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameEffects {

class PlotYields {
    using Handle = uint32_t;
    GameEffects::Instance & m_GameEffects;
    uint m_Counter;
    GameEffects::SignalWithObject m_CollectionItemAddedEvent;
    std::vector<unsigned int, GameEffects::Memory::Allocator<unsigned int> > m_ObjectHandles;
    GameEffects::ModifierObjectReferenceList m_Objects;
public:
    // XP2 declaration 0x23f1790
    PlotYields(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x23f1810
    ~PlotYields();
    PlotYields(const GameEffects::PlotYields &);
    PlotYields(GameEffects::PlotYields &&);
    GameEffects::PlotYields & operator=(const GameEffects::PlotYields &);
    GameEffects::PlotYields & operator=(GameEffects::PlotYields &&);
    // XP2 declaration 0x23f1840
    GameEffects::PlotYields::Handle AddPlotYields(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride);
    // XP2 declaration 0x23f1970
    void RemovePlotYields(GameEffects::PlotYields::Handle handle);
    // XP2 declaration 0x2328850
    void RemoveAllPlotYields();
    // XP2 declaration 0x23f1b40
    GameEffects::ModifierReferenceList GetModifiers(GameEffects::PlotYields::Handle handle);
    // XP2 declaration 0x23f1c20
    const GameEffects::PlotYieldData * GetPlotYields(GameEffects::PlotYields::Handle handle) const;
    // XP2 declaration 0x233ec90
    const GameEffects::ModifierObjectReferenceList & GetCollection() const;
    // XP2 declaration 0x233ed30
    GameEffects::SignalWithObject & GetCollectionItemAddedEvent();
};

} // namespace GameEffects

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects {

class PlotYieldData {
    using YieldData = std::tuple<GameCore::YieldTypes, int>;
    const GameCore::City::Instance * m_pCity;
    const GameCore::Map::Plot::Instance * m_pPlot;
    const GameCore::ImprovementTypes m_eImprovementOverride;
    std::vector<std::tuple<GameCore::YieldTypes, int>, std::allocator<std::tuple<GameCore::YieldTypes, int> > > m_PlotYields;
public:
    // XP2 declaration 0x23f1c80
    PlotYieldData(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride);
    // XP2 declaration 0x243d770
    ~PlotYieldData() = default;
    PlotYieldData(const GameEffects::PlotYieldData &);
    PlotYieldData(GameEffects::PlotYieldData &&);
    GameEffects::PlotYieldData & operator=(const GameEffects::PlotYieldData &);
    GameEffects::PlotYieldData & operator=(GameEffects::PlotYieldData &&);
    // XP2 declaration 0x23f1ca0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23ee2e0
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2342580
    GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ee420
    GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x238e3a0
    GameCore::ImprovementTypes GetImprovementOverride() const;
    // XP2 declaration 0x23531c0
    void ChangePlotYield(GameCore::YieldTypes eYield, int amount);
    // XP2 declaration 0x23f1cb0
    int GetPlotYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x23f1ce0
    std::vector<std::tuple<GameCore::YieldTypes, int>, std::allocator<std::tuple<GameCore::YieldTypes, int> > > GetPlotYields() const;
};

}

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

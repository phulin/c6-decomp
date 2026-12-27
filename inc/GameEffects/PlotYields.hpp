#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { class Instance; }
namespace GameEffects { class PlotYieldData; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/ModifierReferenceList.hpp"
#include "GameEffects/SignalWithObject.hpp"
#include "uint.hpp"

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
    ~PlotYields() = default;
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

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

namespace GameCore::Map::Territory {

using IDType = GameCore::IDType;

using TerritoryPlotArray = eastl::vector<unsigned int, eastl::allocator>;

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Map::Territory {

using TerritoryArray = RecycledIDContainer<GameCore::Map::Territory::Instance, 8, 16>;

} // namespace GameCore::Map::Territory

namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Territory { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Territory {

class Container : public GameCore::Map::Component::IInstance {
protected:
    static uint ms_uiComponentIndex;
    GameCore::Map::Territory::TerritoryArray m_kTerritories;
    GameCore::Map::Territory::TerritoryPlotArray m_kPlotTerritories;
public:
    // XP2 declaration 0x2d1e1d0
    static const GameCore::Map::Territory::Container & Get();
    // XP2 declaration 0x2d1e1f0
    static const GameCore::Map::Territory::Container & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e210
    static const GameCore::Map::Territory::Container & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2d1e230
    static GameCore::Map::Territory::Container & Edit();
    // XP2 declaration 0x2d1e250
    static GameCore::Map::Territory::Container & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e270
    static GameCore::Map::Territory::Container & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2d1e290
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1e300
    static GameCore::Map::Territory::Container * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1fee0
    const GameCore::Map::Instance & GetParent() const;
    GameCore::Map::Instance & EditParent();
    // XP2 declaration 0x2d1e380
    Container(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e3e0
    // XP2 declaration 0x2d1e410
    virtual ~Container();
    // XP2 declaration 0x2d1e8f0
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e940
    virtual void Uninitialize();
    // XP2 declaration 0x2d1e970
    virtual void Reset();
    // XP2 declaration 0x2d1e9d0
    virtual bool Read(::Serialization::IStream & loadFrom, uint uiBlockSize);
    // XP2 declaration 0x2d1ea10
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2ccef60
    int GetCount() const;
    // XP2 declaration 0x2d1e430
    int GetLandCount() const;
    // XP2 declaration 0x2d1e4e0
    int GetCountOfSize(int iPlotCount, bool bMustBeLand) const;
    // XP2 declaration 0x2d1e5c0
    const GameCore::Map::Territory::Instance * Get(GameCore::Map::Territory::IDType iID) const;
    // XP2 declaration 0x2d1e5d0
    GameCore::Map::Territory::Instance * Get(GameCore::Map::Territory::IDType iID);
    // XP2 declaration 0x2d1e5e0
    GameCore::Map::Territory::Instance * Add();
    // XP2 declaration 0x2d1e610
    void Remove(GameCore::Map::Territory::IDType iID);
    // XP2 declaration 0x2d1ea50
    const GameCore::Map::Territory::Instance * GetAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2d1eaa0
    const GameCore::Map::Territory::Instance * GetAtPlot(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2d1ead0
    GameCore::Map::Territory::Instance * EditAtPlot(int iPlotIndex);
    // XP2 declaration 0x2d1eb20
    GameCore::Map::Territory::Instance * EditAtPlot(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d1eb50
    void SetAtPlot(int iPlotIndex, GameCore::Map::Territory::Instance * pkInstance);
    // XP2 declaration 0x2d1eb90
    void SetAtPlot(const GameCore::PlotCoord & kLocation, GameCore::Map::Territory::Instance * pkInstance);
    // XP2 declaration 0x2d1e620
    const GameCore::Map::Territory::Instance * First(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2d1e640
    GameCore::Map::Territory::Instance * First(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2d1e660
    const GameCore::Map::Territory::Instance * Next(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2d1e680
    GameCore::Map::Territory::Instance * Next(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2d1e6a0
    const GameCore::Map::Territory::Instance * FindLargest(bool bCheckWater) const;
    // XP2 declaration 0x2d1e770
    int GetSizeNthSmallest(int n, bool bMustBeLand);
    const GameCore::Map::Territory::TerritoryArray & GetTerritorys() const;
};

} // namespace GameCore::Map::Territory

namespace GameCore::Map {
inline int Territory::Container::GetCount() const {
    return m_kTerritories.Size();
}
}
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

namespace GameCore::Map {
inline const GameCore::Map::Instance & Territory::Container::GetParent() const {
    return *static_cast<Map::Instance*>(m_pkParent);
}
}
namespace GameCore::Map::Territory {
inline Container::~Container() = default;
}

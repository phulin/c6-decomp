#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Area { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Map::Area {

using AreaArray = RecycledIDContainer<GameCore::Map::Area::Instance, 8, 16>;

} // namespace GameCore::Map::Area

namespace GameCore::Map::Area { class Instance; }
namespace GameCore::Map { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Area { class Container; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Area::Container &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Area::Container &);
}

namespace GameCore::Map::Area {

class Container {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Area::Container &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Area::Container &);
protected:
    GameCore::Map::Instance * m_pkParent;
    GameCore::Map::Area::AreaArray m_kAreas;
public:
    // XP2 declaration 0x2cec590
    Container(GameCore::Map::Instance * pkParent);
    // XP2 declaration 0x2cec5b0
    ~Container();
    // XP2 declaration 0x2cc5b20
    int GetCount() const;
    // XP2 declaration 0x2cec5c0
    int GetLandCount() const;
    // XP2 declaration 0x2cec660
    int GetImprovementCount(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2cec700
    int GetCountOfSize(int iPlotCount, bool bMustBeLand) const;
    // XP2 declaration 0x2cec7d0
    const GameCore::Map::Area::Instance * Get(int iID) const;
    // XP2 declaration 0x2cec7e0
    GameCore::Map::Area::Instance * Get(int iID);
    // XP2 declaration 0x2cec7f0
    GameCore::Map::Area::Instance * Add();
    // XP2 declaration 0x2cec820
    void Remove(int iID);
    // XP2 declaration 0x2cec830
    const GameCore::Map::Area::Instance * First(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2cec850
    GameCore::Map::Area::Instance * First(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2cec870
    const GameCore::Map::Area::Instance * Next(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2cec890
    GameCore::Map::Area::Instance * Next(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2cec8b0
    const GameCore::Map::Area::Instance * FindBiggestArea(bool bWater) const;
    // XP2 declaration 0x2cec970
    int GetSizeNthSmallest(int n, bool bMustBeLand);
    // XP2 declaration 0x2d064d0
    const GameCore::Map::Area::AreaArray & GetAreas() const;
    // XP2 declaration 0x2cecaf0
    void Clear();
protected:
    // XP2 declaration 0x2cec5a0
    void Initialize();
};

// Linux XP2 RVA 0x2d064d0
inline const AreaArray & Container::GetAreas() const {
    return m_kAreas;
}

} // namespace GameCore::Map::Area

namespace GameCore::Map {
inline int Area::Container::GetCount() const {
    return m_kAreas.Size();
}
}
namespace GameCore::Map {
inline GameCore::Map::Area::Instance * Area::Container::Get(int iID) {
    return m_kAreas.Find(iID);
}
}

namespace GameCore::Map {
inline GameCore::Map::Area::Instance * Area::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kAreas.EndIndex(pIterIdx) : m_kAreas.BeginIndex(pIterIdx);
}
}
namespace GameCore::Map {
inline GameCore::Map::Area::Instance * Area::Container::Next(int * pIterIdx, bool bRev) {
    return bRev ? m_kAreas.PrevIndex(pIterIdx) : m_kAreas.NextIndex(pIterIdx);
}
}

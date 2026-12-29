#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Landmass { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Map::Landmass {

using LandmassArray = RecycledIDContainer<GameCore::Map::Landmass::Instance, 8, 16>;

} // namespace GameCore::Map::Landmass

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Landmass { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Map::Landmass { class Container; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Landmass::Container &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Landmass::Container &);
}

namespace GameCore::Map::Landmass {

class Container {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Landmass::Container &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Landmass::Container &);
protected:
    GameCore::Map::Instance * m_pkParent;
    GameCore::Map::Landmass::LandmassArray m_kLandmasses;
public:
    // XP2 declaration 0x2ceeb90
    Container(GameCore::Map::Instance * pkParent);
    int GetCount() const;
    // XP2 declaration 0x2ceebd0
    int GetCountOfSize(int iPlotCount, bool bMustBeLand) const;
    // XP2 declaration 0x2ceecb0
    int GetSizeNthSmallest(int n, bool bMustBeLand) const;
    // XP2 declaration 0x2ceee10
    const GameCore::Map::Landmass::Instance * Get(int iID) const;
    // XP2 declaration 0x2ceee20
    GameCore::Map::Landmass::Instance * Get(int iID);
    // XP2 declaration 0x2ceee30
    GameCore::Map::Landmass::Instance * Add();
    // XP2 declaration 0x2ceee60
    void Remove(int iID);
    // XP2 declaration 0x2ceee70
    const GameCore::Map::Landmass::Instance * First(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2ceee90
    GameCore::Map::Landmass::Instance * First(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2ceeeb0
    const GameCore::Map::Landmass::Instance * Next(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2ceeed0
    GameCore::Map::Landmass::Instance * Next(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2ceeef0
    void Clear();
    // XP2 declaration 0x2d13520
    const GameCore::Map::Landmass::LandmassArray & GetLandmasses() const;
};

} // namespace GameCore::Map::Landmass

namespace GameCore::Map {

// Linux XP2 RVA 0x2d13520
inline const Landmass::LandmassArray & Landmass::Container::GetLandmasses() const {
    return m_kLandmasses;
}

} // namespace GameCore::Map

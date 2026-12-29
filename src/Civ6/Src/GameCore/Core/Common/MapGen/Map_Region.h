#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Region { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Region::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Region::Instance &);
}

namespace GameCore::Map::Region {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Region::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Region::Instance &);
    using iterator = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
protected:
    GameCore::IDType m_id;
    int m_plotCount;
    bool m_chokepoint;
    GameCore::IDType m_area;
    GameCore::IdList m_joinedRegions;
    GameCore::ContinentTypes m_eContinentType;
public:
    // XP2 declaration 0x2d02980
    Instance();
    // XP2 declaration 0x2d029e0
    ~Instance();
    // XP2 declaration 0x2d029f0
    void Initialize(GameCore::IDType id);
    // XP2 declaration 0x2d02a00
    void Uninitialize();
    // XP2 declaration 0x2d02890
    void Reset();
    void SetID(GameCore::IDType);
    // XP2 declaration 0x2002a60
    GameCore::IDType GetID() const;
    // XP2 declaration 0x2127a80
    int GetPlotCount() const;
    // XP2 declaration 0x2d02a10
    void ChangePlotCount(int delta);
    // XP2 declaration 0x2127a70
    GameCore::IDType GetArea() const;
    // XP2 declaration 0x2d02a20
    void SetArea(GameCore::IDType area);
    // XP2 declaration 0x2d02a30
    bool IsChokepoint(const GameCore::PlotCoord & plot) const;
    // XP2 declaration 0x2d02aa0
    void JoinTo(GameCore::IDType region);
    // XP2 declaration 0x2d02b00
    void BreakLinkTo(GameCore::IDType region);
    uint NumLinks() const;
    // XP2 declaration 0x2d02b60
    GameCore::IDType GetLink(uint link) const;
    void SetContinentType(GameCore::ContinentTypes);
    GameCore::ContinentTypes GetContinentType();
    GameCore::Map::Region::Instance::iterator begin();
    // XP2 declaration 0x2127e90
    GameCore::Map::Region::Instance::const_iterator begin() const;
    GameCore::Map::Region::Instance::iterator end();
    // XP2 declaration 0x2127ea0
    GameCore::Map::Region::Instance::const_iterator end() const;
};

} // namespace GameCore::Map::Region

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Map::Region { class Chokepoint; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Region::Chokepoint &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Region::Chokepoint &);
}

namespace GameCore::Map::Region {

class Chokepoint {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Region::Chokepoint &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Region::Chokepoint &);
protected:
    bool m_initialized;
    GameCore::IDType m_id;
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2, 1, 0> > m_endPoints;
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > m_chokepoints;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 2, 1, 0> > m_joinedAreas;
public:
    // XP2 declaration 0x2d02b70
    Chokepoint();
    // XP2 declaration 0x2d02bd0
    ~Chokepoint();
    // XP2 declaration 0x2d02c00
    void Initialize(GameCore::IDType iID, const GameCore::PlotCoord & endPointA, const GameCore::PlotCoord & endPointB);
    // XP2 declaration 0x2d02e90
    void Uninitialize();
    // XP2 declaration 0x2d02970
    void Reset();
    // XP2 declaration 0x2d02ec0
    void SetID(GameCore::IDType iID);
    // XP2 declaration 0x2d063d0
    GameCore::IDType GetID() const;
    // XP2 declaration 0x2d06460
    uint NumRegions() const;
    // XP2 declaration 0x2d02ed0
    bool JoinRegion(GameCore::IDType region);
    // XP2 declaration 0x2d03030
    bool Contains(const GameCore::PlotCoord & test) const;
    // XP2 declaration 0x2d071d0
    const GameCore::PlotCoord & GetStart() const;
    // XP2 declaration 0x2d071e0
    const GameCore::PlotCoord & GetEnd() const;
    uint GetSize() const;
    // XP2 declaration 0x2127eb0
    GameCore::IDType GetFront() const;
    // XP2 declaration 0x2127ec0
    GameCore::IDType GetBack() const;
};

} // namespace GameCore::Map::Region

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
namespace GameCore::Map {
inline GameCore::IDType Region::Instance::GetArea() const {
    return m_area;
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Instance::const_iterator Region::Instance::begin() const {
    return m_joinedRegions.begin();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Instance::const_iterator Region::Instance::end() const {
    return m_joinedRegions.end();
}
}

namespace GameCore::Map::Region {

// Inlined in Container::Add at 0x2d09b30.
inline __attribute__((always_inline)) void Instance::SetID(IDType id) { m_id = id; }

// Linux XP2 RVA 0x2127a80
inline int Instance::GetPlotCount() const {
    return m_plotCount;
}

// Linux XP2 RVA 0x2002a60
inline GameCore::IDType Instance::GetID() const {
    return m_id;
}

inline bool Chokepoint::Contains(const GameCore::PlotCoord & test) const {
    for (const GameCore::PlotCoord & it : m_chokepoints) {
        if (it == test) return true;
    }
    return false;
}
}

namespace GameCore::Map {
inline GameCore::IDType Region::Chokepoint::GetID() const {
    return m_id;
}
}
namespace GameCore::Map {
inline uint Region::Chokepoint::NumRegions() const {
    return m_joinedAreas.size();
}
}
namespace GameCore::Map::Region {
inline GameCore::IDType Chokepoint::GetFront() const {
    return m_joinedAreas[0];
}
}
namespace GameCore::Map::Region {
inline GameCore::IDType Chokepoint::GetBack() const {
    return m_joinedAreas[1];
}
}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d071d0
inline const GameCore::PlotCoord & Chokepoint::GetStart() const {
    return m_endPoints[0];
}

// Linux XP2 RVA 0x2d071e0
inline const GameCore::PlotCoord & Chokepoint::GetEnd() const {
    return m_endPoints[1];
}

} // namespace GameCore::Map::Region

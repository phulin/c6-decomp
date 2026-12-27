#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/IDType.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
    ~Chokepoint() = default;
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

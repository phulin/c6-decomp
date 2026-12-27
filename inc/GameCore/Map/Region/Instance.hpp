#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IdList.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
    ~Instance() = default;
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

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Region { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Map::Region {

using RegionArray = RecycledIDContainer<GameCore::Map::Region::Instance, 8, 16>;

} // namespace GameCore::Map::Region

namespace GameCore::Map::Region { class Chokepoint; }

namespace GameCore::Map::Region {

using ChokepointArray = RecycledIDContainer<GameCore::Map::Region::Chokepoint, 8, 16>;

} // namespace GameCore::Map::Region

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Region { class Chokepoint; }
namespace GameCore::Map::Region { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Map::Region { class Container; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Region::Container &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Region::Container &);
}

namespace GameCore::Map::Region {

class Container {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Region::Container &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Region::Container &);
    using iterator = RecycledIDContainer<GameCore::Map::Region::Instance, 8, 16>::iterator;
    using const_iterator = RecycledIDContainer<GameCore::Map::Region::Instance, 8, 16>::const_iterator;
protected:
    GameCore::Map::Instance * m_map;
    GameCore::Map::Region::RegionArray m_regions;
    GameCore::Map::Region::ChokepointArray m_chokepoints;
public:
    // XP2 declaration 0x2d098b0
    Container(GameCore::Map::Instance * map);
    // XP2 declaration 0x2d09920
    ~Container();
    // XP2 declaration 0x2d09940
    void Uninitialize();
    // XP2 declaration 0x2127a20
    int GetCount() const;
    // XP2 declaration 0x2d09a50
    int GetCountOfSize(int iPlotCount, bool bSkipCheckpoints) const;
    // XP2 declaration 0x2d09b10
    const GameCore::Map::Region::Instance * Get(int id) const;
    // XP2 declaration 0x2d09b20
    GameCore::Map::Region::Instance * Get(int id);
    // XP2 declaration 0x2d09b30
    GameCore::Map::Region::Instance * Add();
    // XP2 declaration 0x2d09b60
    void Remove(int id);
    // XP2 declaration 0x2d09b70
    const GameCore::Map::Region::Chokepoint * GetChokepoint(int id) const;
    // XP2 declaration 0x2d09b80
    GameCore::Map::Region::Chokepoint * GetChokepoint(int id);
    // XP2 declaration 0x2d09b90
    GameCore::Map::Region::Chokepoint * AddChokepoint();
    // XP2 declaration 0x2d09bc0
    void RemoveChokepoint(int id);
    // XP2 declaration 0x2d06470
    GameCore::Map::Region::Container::iterator begin();
    // XP2 declaration 0x2127a30
    GameCore::Map::Region::Container::const_iterator begin() const;
    // XP2 declaration 0x2d06480
    GameCore::Map::Region::Container::iterator end();
    // XP2 declaration 0x2127a40
    GameCore::Map::Region::Container::const_iterator end() const;
    const GameCore::Map::Region::RegionArray & GetRegions() const;
    GameCore::Map::Region::RegionArray & EditRegions();
    // XP2 declaration 0x2d06410
    const GameCore::Map::Region::ChokepointArray & GetChokepoints() const;
    // XP2 declaration 0x2d07180
    GameCore::Map::Region::ChokepointArray & EditChokepoints();
    // XP2 declaration 0x2d09a30
    void Clear();
protected:
    // XP2 declaration 0x2d09910
    void Initialize();
};

} // namespace GameCore::Map::Region

namespace GameCore::Map {
inline int Region::Container::GetCount() const {
    return m_regions.Size();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Container::iterator Region::Container::begin() {
    return m_regions.Begin();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Container::const_iterator Region::Container::begin() const {
    return m_regions.Begin();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Container::iterator Region::Container::end() {
    return m_regions.End();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Container::const_iterator Region::Container::end() const {
    return m_regions.End();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Region::ChokepointArray & Region::Container::GetChokepoints() const {
    return m_chokepoints;
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::ChokepointArray & Region::Container::EditChokepoints() {
    return m_chokepoints;
}
}
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
namespace GameCore::Map {
inline GameCore::Map::Region::Instance * Region::Container::Get(int id) {
    return m_regions.Find(id);
}
}

namespace GameCore::Map {
inline GameCore::Map::Region::Chokepoint * Region::Container::GetChokepoint(int id) {
    return m_chokepoints.Find(id);
}
}

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Landmass { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Landmass::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Landmass::Instance &);
}

namespace GameCore::Map::Landmass {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Landmass::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Landmass::Instance &);
protected:
    int m_iID;
    int m_iNumPlots;
    bool m_bWater;
    GameCore::PlotCoord m_kCentroidDelta;
    GameCore::PlotCoord m_kCentroid;
public:
    // XP2 declaration 0x2d02680
    Instance();
    // XP2 declaration 0x2d026c0
    ~Instance();
    // XP2 declaration 0x2d026d0
    void Initialize(int iID, bool bWater);
    // XP2 declaration 0x2907710
    int GetID() const;
    // XP2 declaration 0x2cefcd0
    void SetID(int iID);
    // XP2 declaration 0x2907700
    int GetPlotCount() const;
    // XP2 declaration 0x2d026f0
    void ChangePlotCount(int iChange);
    // XP2 declaration 0x2d027a0
    bool IsWater() const;
    // XP2 declaration 0x2d02740
    bool IsLake() const;
    // XP2 declaration 0x2d02770
    void ChangeCentroid(const GameCore::PlotCoord & kDelta);
    // XP2 declaration 0x2d19d20
    const GameCore::PlotCoord & GetCentroid() const;
};

} // namespace GameCore::Map::Landmass

namespace GameCore::Map {
inline void Landmass::Instance::SetID(int iID) {
    m_iID = iID;
}
}
namespace GameCore::Map {
inline const GameCore::PlotCoord & Landmass::Instance::GetCentroid() const {
    return m_kCentroid;
}
}

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2907700
inline int Instance::GetPlotCount() const {
    return m_iNumPlots;
}

// Linux XP2 RVA 0x2907710
inline int Instance::GetID() const {
    return m_iID;
}

} // namespace GameCore::Map::Landmass

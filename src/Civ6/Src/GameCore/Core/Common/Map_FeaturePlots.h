#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map {

using FeaturePlotArray = eastl::vector<unsigned short, eastl::allocator>;

} // namespace GameCore::Map

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"

namespace GameCore::Map { class FeatureLayout; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::FeatureLayout &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::FeatureLayout &);
}

namespace GameCore::Map {

class FeatureLayout {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::FeatureLayout &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::FeatureLayout &);
    uint16 m_uiLowestPlot;
    GameCore::Map::FeaturePlotArray m_kPlots;
public:
    // XP2 declaration 0x2a49520
    uint GetLowestPlotIndex() const;
    // XP2 declaration 0x2a43040
    const GameCore::Map::FeaturePlotArray & GetPlots() const;
    // XP2 declaration 0x2a42840
    void Add(uint uiPlotIndex);
    // XP2 declaration 0x2a428b0
    void Clear();
};

} // namespace GameCore::Map

namespace GameCore::Map { class FeatureLayout; }
namespace GameCore::Map { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Map { class FeaturePlots; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::FeaturePlots &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::FeaturePlots &);
}

namespace GameCore::Map {

class FeaturePlots {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::FeaturePlots &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::FeaturePlots &);
    enum Values { EMPTY_FEATURE_LAYOUT = 0, };
protected:
    bool m_bInitialized;
    GameCore::Map::Instance * m_pkParent;
public:
    // XP2 declaration 0x2a428c0
    FeaturePlots(GameCore::Map::Instance * pkParent);
    // XP2 declaration 0x2a428e0
    ~FeaturePlots();
    // XP2 declaration 0x2a428f0
    bool Initialize();
    bool IsInitialized() const;
    // XP2 declaration 0x2a42930
    void Uninitialize();
    // XP2 declaration 0x2a42970
    const GameCore::Map::FeatureLayout * GetLayout(int iX, int iY) const;
    const GameCore::Map::FeatureLayout * GetLayout(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2a42950
    const GameCore::Map::FeatureLayout * GetLayoutIndex(uint uiIndex) const;
    // XP2 declaration 0x2a429b0
    void Clear(int iX, int iY);
    void Clear(GameCore::PlotCoord);
    // XP2 declaration 0x2a42aa0
    static const GameCore::Map::FeatureLayout * GetLayout(uint uiIndex);
    // XP2 declaration 0x2a42ab0
    static GameCore::Map::FeatureLayout * EditLayout(uint uiIndex);
    // XP2 declaration 0x2a42ac0
    static uint AllocateLayout();
    // XP2 declaration 0x2a42a60
    static void DeallocateLayout(uint uiIndex);
protected:
    // XP2 declaration 0x2a427c0
    void Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2a42810
    void Read(::Serialization::IStream & loadFrom);
};

inline uint FeatureLayout::GetLowestPlotIndex() const { return m_uiLowestPlot; }
}
namespace GameCore::Map {
inline const GameCore::Map::FeaturePlotArray & FeatureLayout::GetPlots() const {
    return m_kPlots;
}
}

#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Map/FeaturePlotArray.hpp"
#include "uint.hpp"
#include "uint16.hpp"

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

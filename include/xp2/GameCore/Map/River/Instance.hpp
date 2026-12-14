#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::River {

class Instance {
public:
    // XP2 declaration 0x21d5a00
    const GameCore::Map::River::PlotIndexVector & GetRiverFloodplains() const;
    // XP2 declaration 0x2d61460
    int GetEdgeCount() const;
    // XP2 declaration 0x2d72510
    GameCore::Map::River::PlotIndexVector & EditPlots();
    // XP2 declaration 0x2de3ee0
    void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x2de3fa0
    void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2de9b90
    ~Instance();
    // XP2 declaration 0x2dea3e0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::NamedRiverTypes m_eRiver;  // 0x0
    int m_iRiverID;  // 0x4
    GameCore::Map::River::PlotIndexVector m_aPlotIndices;  // 0x8
    GameCore::Map::River::PlotIndexVector m_aFloodplainIndices;  // 0x28
    unsigned int m_uiDiscoveringCivHash;  // 0x48
    String::Basic m_szCustomName;  // 0x50
    GameCore::Map::River::PlotIndexPairVector m_aRiverEdgeList;  // 0x58
    GameCore::Map::River::FloodList m_aFloods;  // 0x78
    GameCore::Map::River::FloodPeriodVector m_floodPeriodsBySeverity;  // 0x98
    GameCore::Map::River::FloodChanceVector m_floodChanceBySeverity;  // 0xb8
};

} // namespace xp2::GameCore::Map::River

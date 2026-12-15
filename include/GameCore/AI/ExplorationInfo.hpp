#pragma once

#include "XP2/Types.hpp"
#include "Serialization/TargetsStream.hpp"

namespace GameCore::AI {

class ExplorationInfo {
public:
    ExplorationInfo(unsigned int cells);
private:
    friend class Targets;
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const ExplorationInfo&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, ExplorationInfo&);
    friend struct TargetsTest;
    unsigned int NumCells;  // 0x0
    unsigned int CellsRevealed;  // 0x4
    unsigned int CellsVisible;  // 0x8
};

} // namespace GameCore::AI

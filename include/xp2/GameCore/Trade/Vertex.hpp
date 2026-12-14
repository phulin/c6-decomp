#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Trade {

class Vertex {
public:
    // XP2 declaration 0x2bf7f10
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf7f90
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf8580
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::Trade::Vertex::VertexTypes"> m_eType;  // 0x0
    int m_iData1;  // 0x4
    int m_iData2;  // 0x8
};

} // namespace xp2::GameCore::Trade

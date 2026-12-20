#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::District {

class AppealYieldChange {
public:
    // XP2 declaration 0x291d450
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    GameCore::YieldTypes m_eYield;  // 0x0
    int m_iRequiredAppeal;  // 0x4
    int m_iYieldChange;  // 0x8
};

} // namespace GameCore::District

namespace Serialization {
class OStream;
OStream& operator<<(OStream&, const GameCore::District::AppealYieldChange&);
} // namespace Serialization

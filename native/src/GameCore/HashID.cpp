#include "GameCore/HashID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x264cca0
HashID::HashID(uint id) : ID(id) {}

// Linux XP2 RVA 0x27807f0
HashID::HashID(int id) : ID(static_cast<uint>(id)) {}

// Linux XP2 RVA 0x270bba0
HashID::operator uint() const { return ID; }

} // namespace GameCore

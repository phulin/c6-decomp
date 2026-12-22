#include "GameCore/HashID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x270bbb0
bool HashID::IsIndex() const { return ID <= MAX_INDEX; }

// Linux XP2 RVA 0x264cca0
HashID::HashID(uint id) : ID(id) {}

// Linux XP2 RVA 0x27807f0
HashID::HashID(int id) : ID(static_cast<uint>(id)) {}

// Linux XP2 RVA 0x270bba0
HashID::operator uint() const { return ID; }

} // namespace GameCore

namespace GameCore {

// Linux XP2 RVA 0x270bb90
bool HashID::IsHash() const { return ID > MAX_INDEX; }

// Linux XP2 RVA 0x2817890
void HashID::SetInvalid() { ID = UINT32_MAX; }

// Linux XP2 RVA 0x2d98960
bool HashID::IsValid() const { return ID != UINT32_MAX; }

} // namespace GameCore

#include "GameCore/GameCoreTypes.hpp"

namespace GameCore {

// Linux XP2 RVA 0x264cca0
HashID::HashID(std::uint32_t id) : ID(id) {}

// Linux XP2 RVA 0x27807f0
HashID::HashID(std::int32_t id) : ID(static_cast<std::uint32_t>(id)) {}

// Linux XP2 RVA 0x2d98960
bool HashID::IsValid() const { return ID != UINT32_MAX; }

// Linux XP2 RVA 0x2817890
void HashID::SetInvalid() { ID = UINT32_MAX; }

// Linux XP2 RVA 0x270bba0
HashID::operator std::uint32_t() const { return ID; }

} // namespace GameCore

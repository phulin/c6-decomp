#include "GameCore/Messages/Functions.hpp"

#include <array>
#include <cstdint>

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21fb0
const char* GetCivicsCommandName(CivicsCommand::CivicsCommandType eCommand) {
    static constexpr std::array<const char*, 4> names{
        "ENACT_POLICY", "CHANGE_GOVERNMENT", "CLEAR_POLICY_SLOT", "MULTI_POLICY_CHANGE"
    };
    const auto index = static_cast<std::uint32_t>(eCommand);
    return index < names.size() ? names[index] : "?";
}

} // namespace GameCore::Messages

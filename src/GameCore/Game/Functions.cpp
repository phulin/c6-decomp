#include "GameCore/Game/Functions.hpp"
#include "GameCore/Context/Globals.hpp"

#include <array>
#include <cstdint>
#include <stdexcept>

namespace GameCore::Game {

// Linux XP2 RVA 0x2660650
Instance& GetInstance() {
    auto* game = Context::Globals::GetGame();
    if (!game) throw std::logic_error("no active game");
    return *game;
}

// Linux XP2 RVA 0x29f8e50
const char* GetSlotTypeName(GameCore::SlotStatus eStatus) {
    static constexpr std::array<const char*, 5> names{
        "Open", "AI", "Closed", "Human", "Observer"
    };
    const auto index = static_cast<std::uint32_t>(eStatus);
    return index < names.size() ? names[index] : "Unknown";
}

} // namespace GameCore::Game

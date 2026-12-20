#include "GameCore/Game/Functions.hpp"

#include <stdexcept>
#include <string_view>

void TestGetSlotTypeName() {
    using namespace GameCore::Game;
    using Type = GameCore::SlotStatus;
    constexpr std::string_view expected[]{"Open", "AI", "Closed", "Human", "Observer"};
    for (int i = 0; i < 5; ++i)
        if (GetSlotTypeName(Type(i)) != expected[i]) throw std::runtime_error("incorrect Game name");
    for (int i : {-1, 5})
        if (std::string_view(GetSlotTypeName(Type(i))) != "Unknown") throw std::runtime_error("incorrect Game fallback");
}

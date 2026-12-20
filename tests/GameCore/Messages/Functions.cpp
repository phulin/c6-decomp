#include "GameCore/Messages/Functions.hpp"

#include <stdexcept>
#include <string_view>

void TestGetCivicsCommandName() {
    using namespace GameCore::Messages;
    using Type = CivicsCommand::CivicsCommandType;
    constexpr std::string_view expected[]{"ENACT_POLICY", "CHANGE_GOVERNMENT", "CLEAR_POLICY_SLOT", "MULTI_POLICY_CHANGE"};
    for (int i = 0; i < 4; ++i)
        if (GetCivicsCommandName(Type(i)) != expected[i]) throw std::runtime_error("incorrect Messages name");
    for (int i : {-1, 4})
        if (std::string_view(GetCivicsCommandName(Type(i))) != "?") throw std::runtime_error("incorrect Messages fallback");
}

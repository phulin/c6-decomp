#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/Operations/ExecuteScript.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b561e0
void ExecuteScript::Start() {
    TryScriptCallback("OnStart");
}

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b562d0
ExecuteScript::~ExecuteScript() = default;

} // namespace GameCore::Player::Operations

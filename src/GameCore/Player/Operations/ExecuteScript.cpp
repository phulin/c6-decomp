#include "GameCore/Player/Operations/ExecuteScript.hpp"

#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace Simulation::PlayerOperations {

void Factories::BindScript(GameCore::Lua::Host& host) {
    script = [&host] { return GameCore::Player::Operations::ExecuteScript::Create(host); };
}

} // namespace Simulation::PlayerOperations

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b560a0
ExecuteScript::ExecuteScript(Lua::Host& host)
    : GameCore::Player::Operations::BaseHandler(Simulation::PlayerOperations::Operation::execute_script), host(host) {}

// Linux XP2 RVA 0x2b560c0
bool ExecuteScript::TryScriptCallback(const char* key) {
    const auto name = Lua::FunctionName(parameters, GameCore::Utilities::MakeHash(key));
    if (name.empty()) return false;
    auto& scripts = host.GetScriptSystem();
    auto* args = scripts.CreateArgs();
    args->Push(player);
    args->Push(parameters);
    bool result = false;
    if (Lua::Utility::CallHook(host, scripts, name.c_str(), args, result)) result = true;
    scripts.DestroyArgs(args);
    return result;
}

// Linux XP2 RVA 0x2b561d0
bool ExecuteScript::CanStart(bool, Simulation::PlayerOperations::Parameters*) const { return true; }

// Linux XP2 RVA 0x2b561e0
void ExecuteScript::Start() {
    TryScriptCallback("OnStart");
}

// Linux XP2 RVA 0x2b561f0
bool ExecuteScript::MakeRequest(int id, const Simulation::PlayerOperations::Parameters& input, Request* out) const {
    if (!out || !GameCore::Player::Operations::BaseHandler::MakeRequest(id, input, out)) return false;
    out->EditParameters() = input;
    return true;
}

// Linux XP2 RVA 0x2b56240
bool ExecuteScript::Write(std::ostream&) const { return true; }

// Linux XP2 RVA 0x2b56250
bool ExecuteScript::Read(std::istream&) { return true; }

// Linux XP2 RVA 0x2b56260
Simulation::PlayerOperations::Handler ExecuteScript::Create(Lua::Host& host) {
    return std::make_unique<ExecuteScript>(host);
}

// Linux XP2 RVA 0x2b562d0
ExecuteScript::~ExecuteScript() = default;

} // namespace GameCore::Player::Operations

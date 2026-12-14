#include "GameCore/Player/Operations/ExecuteScript.hpp"

#include "GameCore/Lua/Utility/functions.hpp"
#include "c6/initialization/starting_grants.hpp"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b560a0
ExecuteScript::ExecuteScript(Lua::Host& host)
    : BaseHandler(c6::player_operations::Operation::execute_script), host(host) {}

// Linux XP2 RVA 0x2b560c0
bool ExecuteScript::TryScriptCallback(const char* key) {
    const auto name = Lua::FunctionName(parameters, c6::initialization::MakeHash(key));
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
bool ExecuteScript::CanStart(bool, c6::player_operations::Parameters*) const { return true; }

// Linux XP2 RVA 0x2b561e0
void ExecuteScript::Start() {
    TryScriptCallback("OnStart");
}

// Linux XP2 RVA 0x2b561f0
bool ExecuteScript::MakeRequest(int id, const c6::player_operations::Parameters& input, Request* out) const {
    if (!out || !BaseHandler::MakeRequest(id, input, out)) return false;
    out->EditParameters() = input;
    return true;
}

// XP2 pending 0x2b56240
bool ExecuteScript::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2b56240: mov    al,0x1
    0x2b56242: ret
    */
    xp2::unimplemented(0x2b56240);
}

// XP2 pending 0x2b56250
bool ExecuteScript::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2b56250: mov    al,0x1
    0x2b56252: ret
    */
    xp2::unimplemented(0x2b56250);
}

// XP2 pending 0x2b56260
GameCore::Player::Operations::BaseHandler * ExecuteScript::Create() {
    /* XP2 assembly
    0x2b56260: push   rbp
    0x2b56261: push   r14
    0x2b56263: push   rbx
    0x2b56264: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2b56269: mov    ebp,eax
    0x2b5626b: lea    rdx,[rip+0x40fd12]        # 2f65f84 <typeinfo name for GameCore::Player::Operations::BaseHandler+0x34>
    0x2b56272: mov    edi,0x58
    0x2b56277: mov    ecx,0x64
    0x2b5627c: mov    r8d,0x33
    0x2b56282: xor    r9d,r9d
    0x2b56285: mov    esi,ebp
    0x2b56287: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2b5628c: mov    rbx,rax
    0x2b5628f: mov    rdi,rbx
    0x2b56292: call   1f96740 <GameCore::Player::Operations::ExecuteScript::ExecuteScript()@plt>
    0x2b56297: mov    rax,rbx
    0x2b5629a: pop    rbx
    0x2b5629b: pop    r14
    0x2b5629d: pop    rbp
    0x2b5629e: ret
    0x2b5629f: mov    r14,rax
    0x2b562a2: lea    rdx,[rip+0x40fcdb]        # 2f65f84 <typeinfo name for GameCore::Player::Operations::BaseHandler+0x34>
    0x2b562a9: mov    ecx,0x64
    0x2b562ae: mov    r8d,0x33
    0x2b562b4: xor    r9d,r9d
    0x2b562b7: mov    rdi,rbx
    0x2b562ba: mov    esi,ebp
    0x2b562bc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2b562c1: mov    rdi,r14
    0x2b562c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b56260);
}

// Linux XP2 RVA 0x2b562d0
ExecuteScript::~ExecuteScript() = default;

} // namespace GameCore::Player::Operations

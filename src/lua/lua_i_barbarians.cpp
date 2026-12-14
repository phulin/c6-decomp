
#if 0 // XP2 scaffold
// GameCore::Lua::IBarbarianTribes
// XP2 pending 0x2ca07f0
void GameCore::Lua::IBarbarianTribes::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca07f0: push   rbp
    0x2ca07f1: push   rbx
    0x2ca07f2: push   rax
    0x2ca07f3: mov    ebp,esi
    0x2ca07f5: mov    rbx,rdi
    0x2ca07f8: mov    rsi,QWORD PTR [rip+0xe6eba9]        # 3b0f3a8 <GameCore::Lua::IBarbarianTribes::lCreateTribeOfType(lua_State*)+0xe6eae8>
    0x2ca07ff: lea    rcx,[rip+0x2da845]        # 2f7b04b <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x27b>
    0x2ca0806: xor    edx,edx
    0x2ca0808: xor    r8d,r8d
    0x2ca080b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca0810: lea    rdx,[rip+0x2da835]        # 2f7b04c <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x27c>
    0x2ca0817: mov    rdi,rbx
    0x2ca081a: mov    esi,ebp
    0x2ca081c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca0821: mov    rsi,QWORD PTR [rip+0xe66228]        # 3b06a50 <GameCore::Lua::IBarbarianTribes::lCreateSpecificTribe(lua_State*)+0xe66180>
    0x2ca0828: lea    rcx,[rip+0x2da82f]        # 2f7b05e <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x28e>
    0x2ca082f: xor    edx,edx
    0x2ca0831: xor    r8d,r8d
    0x2ca0834: mov    rdi,rbx
    0x2ca0837: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca083c: lea    rdx,[rip+0x2da81c]        # 2f7b05f <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x28f>
    0x2ca0843: mov    rdi,rbx
    0x2ca0846: mov    esi,ebp
    0x2ca0848: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca084d: mov    rsi,QWORD PTR [rip+0xe6b45c]        # 3b0bcb0 <GameCore::Lua::IBarbarianTribes::lCreateTribeUnits(lua_State*)+0xe6b3d0>
    0x2ca0854: lea    rcx,[rip+0x2da818]        # 2f7b073 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2a3>
    0x2ca085b: xor    edx,edx
    0x2ca085d: xor    r8d,r8d
    0x2ca0860: mov    rdi,rbx
    0x2ca0863: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca0868: lea    rdx,[rip+0x2da805]        # 2f7b074 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2a4>
    0x2ca086f: mov    rdi,rbx
    0x2ca0872: mov    esi,ebp
    0x2ca0874: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca0879: mov    rsi,QWORD PTR [rip+0xe6e690]        # 3b0ef10 <GameCore::Lua::IBarbarianTribes::lStartOperationWithCityTarget(lua_State*)+0xe6e620>
    0x2ca0880: lea    rcx,[rip+0x2da7fe]        # 2f7b085 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2b5>
    0x2ca0887: xor    edx,edx
    0x2ca0889: xor    r8d,r8d
    0x2ca088c: mov    rdi,rbx
    0x2ca088f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca0894: lea    rdx,[rip+0x2da7eb]        # 2f7b086 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2b6>
    0x2ca089b: mov    rdi,rbx
    0x2ca089e: mov    esi,ebp
    0x2ca08a0: add    rsp,0x8
    0x2ca08a4: pop    rbx
    0x2ca08a5: pop    rbp
    0x2ca08a6: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca07f0";
}
// XP2 pending 0x2ca08b0
void GameCore::Lua::IBarbarianTribes::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca08b0: jmp    1e7eda0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca08b0";
}
// XP2 pending 0x2ca0a90
const char * GameCore::Lua::IBarbarianTribes::GetTypeName() {
    /* XP2 assembly
    0x2ca0a90: lea    rax,[rip+0x2da60c]        # 2f7b0a3 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2d3>
    0x2ca0a97: ret
    */
    throw "TODO: reconstruct 0x2ca0a90";
}
// XP2 pending 0x2ca08c0
int32 GameCore::Lua::IBarbarianTribes::lCreateTribeOfType(lua_State * L) {
    /* XP2 assembly
    0x2ca08c0: mov    rsi,QWORD PTR [rip+0xe71a79]        # 3b12340 <GameCore::Barbarian::Manager::CreateTribeOfType(GameCore::BarbarianTribeTypes, int)+0x12e1e90>
    0x2ca08c7: xor    edx,edx
    0x2ca08c9: jmp    1e0c500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<int, GameCore::BarbarianTribeTypes, int>(lua_State*, int (GameCore::Barbarian::Manager::*)(GameCore::BarbarianTribeTypes, int))@plt>
    */
    throw "TODO: reconstruct 0x2ca08c0";
}
// XP2 pending 0x2ca08d0
int32 GameCore::Lua::IBarbarianTribes::lCreateSpecificTribe(lua_State * L) {
    /* XP2 assembly
    0x2ca08d0: mov    rsi,QWORD PTR [rip+0xe7e561]        # 3b1ee38 <GameCore::Barbarian::Manager::CreateSpecificTribe(GameCore::BarbarianNameTypes, int)+0x12ee4a8>
    0x2ca08d7: xor    edx,edx
    0x2ca08d9: jmp    1f76df0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<int, GameCore::BarbarianNameTypes, int>(lua_State*, int (GameCore::Barbarian::Manager::*)(GameCore::BarbarianNameTypes, int))@plt>
    */
    throw "TODO: reconstruct 0x2ca08d0";
}
// XP2 pending 0x2ca08e0
int32 GameCore::Lua::IBarbarianTribes::lCreateTribeUnits(lua_State * L) {
    /* XP2 assembly
    0x2ca08e0: mov    rsi,QWORD PTR [rip+0xe77491]        # 3b17d78 <GameCore::Barbarian::Manager::CreateTribeUnits(int, char const*, int, int, int)+0x12e7278>
    0x2ca08e7: xor    edx,edx
    0x2ca08e9: jmp    1e4dc50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<bool, int, char const*, int, int, int>(lua_State*, bool (GameCore::Barbarian::Manager::*)(int, char const*, int, int, int))@plt>
    */
    throw "TODO: reconstruct 0x2ca08e0";
}
// XP2 pending 0x2ca08f0
int32 GameCore::Lua::IBarbarianTribes::lStartOperationWithCityTarget(lua_State * L) {
    /* XP2 assembly
    0x2ca08f0: mov    rsi,QWORD PTR [rip+0xe6bda1]        # 3b0c698 <GameCore::Barbarian::Manager::StartOperationWithCityTarget(int, char const*, GameCore::PlayerTypes, unsigned int)+0x12dba68>
    0x2ca08f7: xor    edx,edx
    0x2ca08f9: jmp    1eadb10 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<bool, int, char const*, GameCore::PlayerTypes, unsigned int>(lua_State*, bool (GameCore::Barbarian::Manager::*)(int, char const*, GameCore::PlayerTypes, unsigned int))@plt>
    */
    throw "TODO: reconstruct 0x2ca08f0";
}
#endif // XP2 scaffold

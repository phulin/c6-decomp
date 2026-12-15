#include "GameCore/Lua/IWorldBuilderManager.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2d40a80
GameCore::WorldBuilder::Manager * IWorldBuilderManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2d40a80: push   rax
    0x2d40a81: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d40a86: pop    rcx
    0x2d40a87: ret
    */
    xp2::unimplemented(0x2d40a80);
}

// Linux XP2 RVA 0x2d40a90
void IWorldBuilderManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lIsActive, "IsActive");
    RegisterMethod(L, lIsMod, "IsMod");
    RegisterMethod(L, lSetMod, "SetMod");
    RegisterMethod(L, lGetID, "GetID");
    RegisterMethod(L, lSetID, "SetID");
    RegisterMethod(L, lGenerateID, "GenerateID");
    RegisterMethod(L, lPlayerManager, "PlayerManager");
    RegisterMethod(L, lUnitManager, "UnitManager");
    RegisterMethod(L, lCityManager, "CityManager");
    RegisterMethod(L, lMapManager, "MapManager");
    RegisterMethod(L, lModManager, "ModManager");
    RegisterMethod(L, lConfigurationManager, "ConfigurationManager");
    RegisterMethod(L, lUndo, "Undo");
    RegisterMethod(L, lCanUndo, "CanUndo");
    RegisterMethod(L, lRedo, "Redo");
    RegisterMethod(L, lCanRedo, "CanRedo");
    RegisterMethod(L, lStartUndoBlock, "StartUndoBlock");
    RegisterMethod(L, lEndUndoBlock, "EndUndoBlock");
    RegisterMethod(L, lSetVisibilityPreviewPlayer, "SetVisibilityPreviewPlayer");
    RegisterMethod(L, lClearVisibilityPreviewPlayer, "ClearVisibilityPreviewPlayer");
    RegisterMethod(L, lGetWBAdvancedMode, "GetWBAdvancedMode");
    RegisterMethod(L, lSetWBAdvancedMode, "SetWBAdvancedMode");
}

// XP2 pending 0x2d40c80
int32_t IWorldBuilderManager::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2d40c80: push   r15
    0x2d40c82: push   r14
    0x2d40c84: push   rbx
    0x2d40c85: sub    rsp,0xa0
    0x2d40c8c: mov    r14,rdi
    0x2d40c8f: lea    rbx,[rsp+0x10]
    0x2d40c94: mov    rdi,rbx
    0x2d40c97: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2d40c9c: lea    rdi,[rsp+0x8]
    0x2d40ca1: mov    rsi,rbx
    0x2d40ca4: call   1f62550 <String::Buffer<128u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d40ca9: lea    rdi,[rsp+0x8]
    0x2d40cae: call   1e6eff0 <String::Buffer<128u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d40cb3: mov    r15,rax
    0x2d40cb6: lea    rdi,[rsp+0x10]
    0x2d40cbb: call   1f070c0 <String::Buffer<128u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d40cc0: mov    rbx,rax
    0x2d40cc3: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40cc8: mov    rdi,rax
    0x2d40ccb: call   1e4b280 <GameCore::WorldBuilder::Manager::GetID() const@plt>
    0x2d40cd0: mov    ecx,0x1
    0x2d40cd5: mov    rdi,r15
    0x2d40cd8: mov    esi,ebx
    0x2d40cda: mov    rdx,rax
    0x2d40cdd: call   1f0b080 <Platform::GUIDToString(char*, unsigned int, Types::guid_t const&, bool)@plt>
    0x2d40ce2: lea    rdi,[rsp+0x8]
    0x2d40ce7: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d40cec: lea    rdi,[rsp+0x10]
    0x2d40cf1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d40cf6: mov    rdi,r14
    0x2d40cf9: mov    rsi,rax
    0x2d40cfc: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d40d01: lea    rdi,[rsp+0x10]
    0x2d40d06: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d40d0b: mov    eax,0x1
    0x2d40d10: add    rsp,0xa0
    0x2d40d17: pop    rbx
    0x2d40d18: pop    r14
    0x2d40d1a: pop    r15
    0x2d40d1c: ret
    0x2d40d1d: mov    rbx,rax
    0x2d40d20: jmp    2d40d2f
    0x2d40d22: mov    rbx,rax
    0x2d40d25: lea    rdi,[rsp+0x8]
    0x2d40d2a: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d40d2f: lea    rdi,[rsp+0x10]
    0x2d40d34: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d40d39: mov    rdi,rbx
    0x2d40d3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d40c80);
}

// XP2 pending 0x2d40d50
int32_t IWorldBuilderManager::lSetID(lua_State * L) {
    /* XP2 assembly
    0x2d40d50: push   r14
    0x2d40d52: push   rbx
    0x2d40d53: sub    rsp,0x18
    0x2d40d57: mov    r14,rdi
    0x2d40d5a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d40d5f: mov    esi,0x1
    0x2d40d64: cmp    eax,0x1
    0x2d40d67: je     2d40d7b
    0x2d40d69: mov    rdi,r14
    0x2d40d6c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d40d71: mov    esi,0x2
    0x2d40d76: cmp    eax,0x2
    0x2d40d79: jne    2d40ddb
    0x2d40d7b: xor    ebx,ebx
    0x2d40d7d: xor    edx,edx
    0x2d40d7f: mov    rdi,r14
    0x2d40d82: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2d40d87: test   rax,rax
    0x2d40d8a: je     2d40df1
    0x2d40d8c: lea    rdi,[rsp+0x8]
    0x2d40d91: mov    rsi,rax
    0x2d40d94: call   1ed1e80 <Platform::StringToGUID(Types::guid_t*, char const*)@plt>
    0x2d40d99: xor    ebx,ebx
    0x2d40d9b: test   al,al
    0x2d40d9d: je     2d40df1
    0x2d40d9f: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40da4: lea    rbx,[rsp+0x8]
    0x2d40da9: mov    rdi,rax
    0x2d40dac: mov    rsi,rbx
    0x2d40daf: call   1f7e1a0 <GameCore::WorldBuilder::Manager::SetID(Types::guid_t&)@plt>
    0x2d40db4: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40db9: mov    rdi,rax
    0x2d40dbc: call   1f545e0 <GameCore::WorldBuilder::Manager::GetModManager()@plt>
    0x2d40dc1: mov    rdi,rax
    0x2d40dc4: call   1f5bfb0 <GameCore::WorldBuilder::Mod::Manager::EditMetaData()@plt>
    0x2d40dc9: mov    rdi,rax
    0x2d40dcc: mov    rsi,rbx
    0x2d40dcf: call   1e189e0 <GameCore::WorldBuilder::Mod::MetaData::SetID(Types::guid_t const&)@plt>
    0x2d40dd4: mov    ebx,0x1
    0x2d40dd9: jmp    2d40df1
    0x2d40ddb: lea    rdx,[rip+0x246de1]        # 2f87bc3 <GameSummaryRepository_CurrentVersion+0x553>
    0x2d40de2: mov    esi,0x1
    0x2d40de7: mov    rdi,r14
    0x2d40dea: call   1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2d40def: xor    ebx,ebx
    0x2d40df1: mov    rdi,r14
    0x2d40df4: mov    esi,ebx
    0x2d40df6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d40dfb: mov    eax,0x1
    0x2d40e00: add    rsp,0x18
    0x2d40e04: pop    rbx
    0x2d40e05: pop    r14
    0x2d40e07: ret
    */
    xp2::unimplemented(0x2d40d50);
}

// XP2 pending 0x2d40e10
int32_t IWorldBuilderManager::lGenerateID(lua_State * L) {
    /* XP2 assembly
    0x2d40e10: push   r14
    0x2d40e12: push   rbx
    0x2d40e13: sub    rsp,0xa8
    0x2d40e1a: mov    r14,rdi
    0x2d40e1d: lea    rdi,[rsp+0x8]
    0x2d40e22: call   1e07600 <Platform::CreateGUID(Types::guid_t&)@plt>
    0x2d40e27: lea    rbx,[rsp+0x18]
    0x2d40e2c: mov    rdi,rbx
    0x2d40e2f: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2d40e34: mov    rdi,rsp
    0x2d40e37: mov    rsi,rbx
    0x2d40e3a: call   1f62550 <String::Buffer<128u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d40e3f: mov    rdi,rsp
    0x2d40e42: call   1e6eff0 <String::Buffer<128u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d40e47: mov    rbx,rax
    0x2d40e4a: lea    rdi,[rsp+0x18]
    0x2d40e4f: call   1f070c0 <String::Buffer<128u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d40e54: lea    rdx,[rsp+0x8]
    0x2d40e59: mov    ecx,0x1
    0x2d40e5e: mov    rdi,rbx
    0x2d40e61: mov    esi,eax
    0x2d40e63: call   1f0b080 <Platform::GUIDToString(char*, unsigned int, Types::guid_t const&, bool)@plt>
    0x2d40e68: mov    rdi,rsp
    0x2d40e6b: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d40e70: lea    rdi,[rsp+0x18]
    0x2d40e75: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d40e7a: mov    rdi,r14
    0x2d40e7d: mov    rsi,rax
    0x2d40e80: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d40e85: lea    rdi,[rsp+0x18]
    0x2d40e8a: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d40e8f: mov    eax,0x1
    0x2d40e94: add    rsp,0xa8
    0x2d40e9b: pop    rbx
    0x2d40e9c: pop    r14
    0x2d40e9e: ret
    0x2d40e9f: mov    rbx,rax
    0x2d40ea2: mov    rdi,rsp
    0x2d40ea5: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d40eaa: jmp    2d40eaf
    0x2d40eac: mov    rbx,rax
    0x2d40eaf: lea    rdi,[rsp+0x18]
    0x2d40eb4: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d40eb9: mov    rdi,rbx
    0x2d40ebc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d40e10);
}

// XP2 pending 0x2d40ed0
int32_t IWorldBuilderManager::lPlayerManager(lua_State * L) {
    /* XP2 assembly
    0x2d40ed0: push   rbx
    0x2d40ed1: mov    rbx,rdi
    0x2d40ed4: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40ed9: mov    rdi,rax
    0x2d40edc: call   1e16610 <GameCore::WorldBuilder::Manager::GetPlayerManager()@plt>
    0x2d40ee1: mov    rdi,rbx
    0x2d40ee4: mov    rsi,rax
    0x2d40ee7: call   1ec8700 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::Push(lua_State*, GameCore::WorldBuilder::Player::Manager*)@plt>
    0x2d40eec: mov    eax,0x1
    0x2d40ef1: pop    rbx
    0x2d40ef2: ret
    */
    xp2::unimplemented(0x2d40ed0);
}

// XP2 pending 0x2d40f00
int32_t IWorldBuilderManager::lUnitManager(lua_State * L) {
    /* XP2 assembly
    0x2d40f00: push   rbx
    0x2d40f01: mov    rbx,rdi
    0x2d40f04: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40f09: mov    rdi,rax
    0x2d40f0c: call   1efdc20 <GameCore::WorldBuilder::Manager::GetUnitManager()@plt>
    0x2d40f11: mov    rdi,rbx
    0x2d40f14: mov    rsi,rax
    0x2d40f17: call   1ec5120 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>::Push(lua_State*, GameCore::WorldBuilder::Unit::Manager*)@plt>
    0x2d40f1c: mov    eax,0x1
    0x2d40f21: pop    rbx
    0x2d40f22: ret
    */
    xp2::unimplemented(0x2d40f00);
}

// XP2 pending 0x2d40f30
int32_t IWorldBuilderManager::lCityManager(lua_State * L) {
    /* XP2 assembly
    0x2d40f30: push   rbx
    0x2d40f31: mov    rbx,rdi
    0x2d40f34: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40f39: mov    rdi,rax
    0x2d40f3c: call   1f94490 <GameCore::WorldBuilder::Manager::GetCityManager()@plt>
    0x2d40f41: mov    rdi,rbx
    0x2d40f44: mov    rsi,rax
    0x2d40f47: call   1f4d420 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>::Push(lua_State*, GameCore::WorldBuilder::City::Manager*)@plt>
    0x2d40f4c: mov    eax,0x1
    0x2d40f51: pop    rbx
    0x2d40f52: ret
    */
    xp2::unimplemented(0x2d40f30);
}

// XP2 pending 0x2d40f60
int32_t IWorldBuilderManager::lMapManager(lua_State * L) {
    /* XP2 assembly
    0x2d40f60: push   rbx
    0x2d40f61: mov    rbx,rdi
    0x2d40f64: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40f69: mov    rdi,rax
    0x2d40f6c: call   1f1a810 <GameCore::WorldBuilder::Manager::GetMapManager()@plt>
    0x2d40f71: mov    rdi,rbx
    0x2d40f74: mov    rsi,rax
    0x2d40f77: call   1e76940 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::Push(lua_State*, GameCore::WorldBuilder::Map::Manager*)@plt>
    0x2d40f7c: mov    eax,0x1
    0x2d40f81: pop    rbx
    0x2d40f82: ret
    */
    xp2::unimplemented(0x2d40f60);
}

// XP2 pending 0x2d40f90
int32_t IWorldBuilderManager::lModManager(lua_State * L) {
    /* XP2 assembly
    0x2d40f90: push   rbx
    0x2d40f91: mov    rbx,rdi
    0x2d40f94: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40f99: mov    rdi,rax
    0x2d40f9c: call   1f545e0 <GameCore::WorldBuilder::Manager::GetModManager()@plt>
    0x2d40fa1: mov    rdi,rbx
    0x2d40fa4: mov    rsi,rax
    0x2d40fa7: call   1f36fa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>::Push(lua_State*, GameCore::WorldBuilder::Mod::Manager*)@plt>
    0x2d40fac: mov    eax,0x1
    0x2d40fb1: pop    rbx
    0x2d40fb2: ret
    */
    xp2::unimplemented(0x2d40f90);
}

// XP2 pending 0x2d40fc0
int32_t IWorldBuilderManager::lConfigurationManager(lua_State * L) {
    /* XP2 assembly
    0x2d40fc0: push   rbx
    0x2d40fc1: mov    rbx,rdi
    0x2d40fc4: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40fc9: mov    rdi,rax
    0x2d40fcc: call   1e53470 <GameCore::WorldBuilder::Manager::GetConfigurationManager()@plt>
    0x2d40fd1: mov    rdi,rbx
    0x2d40fd4: mov    rsi,rax
    0x2d40fd7: call   1eb68a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>::Push(lua_State*, GameCore::WorldBuilder::Configuration::Manager*)@plt>
    0x2d40fdc: mov    eax,0x1
    0x2d40fe1: pop    rbx
    0x2d40fe2: ret
    */
    xp2::unimplemented(0x2d40fc0);
}

// XP2 pending 0x2d40ff0
int32_t IWorldBuilderManager::lUndo(lua_State * L) {
    /* XP2 assembly
    0x2d40ff0: push   rbx
    0x2d40ff1: mov    rbx,rdi
    0x2d40ff4: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d40ff9: mov    rdi,rax
    0x2d40ffc: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d41001: mov    rdi,rax
    0x2d41004: call   1ec7250 <GameCore::WorldBuilder::Command::Manager::Undo()@plt>
    0x2d41009: movzx  esi,al
    0x2d4100c: mov    rdi,rbx
    0x2d4100f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d41014: mov    eax,0x1
    0x2d41019: pop    rbx
    0x2d4101a: ret
    */
    xp2::unimplemented(0x2d40ff0);
}

// XP2 pending 0x2d41020
int32_t IWorldBuilderManager::lCanUndo(lua_State * L) {
    /* XP2 assembly
    0x2d41020: push   rbx
    0x2d41021: mov    rbx,rdi
    0x2d41024: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d41029: mov    rdi,rax
    0x2d4102c: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d41031: mov    rdi,rax
    0x2d41034: call   1e8d610 <GameCore::WorldBuilder::Command::Manager::CanUndo()@plt>
    0x2d41039: movzx  esi,al
    0x2d4103c: mov    rdi,rbx
    0x2d4103f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d41044: mov    eax,0x1
    0x2d41049: pop    rbx
    0x2d4104a: ret
    */
    xp2::unimplemented(0x2d41020);
}

// XP2 pending 0x2d41050
int32_t IWorldBuilderManager::lRedo(lua_State * L) {
    /* XP2 assembly
    0x2d41050: push   rbx
    0x2d41051: mov    rbx,rdi
    0x2d41054: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d41059: mov    rdi,rax
    0x2d4105c: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d41061: mov    rdi,rax
    0x2d41064: call   1e1e500 <GameCore::WorldBuilder::Command::Manager::Redo()@plt>
    0x2d41069: movzx  esi,al
    0x2d4106c: mov    rdi,rbx
    0x2d4106f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d41074: mov    eax,0x1
    0x2d41079: pop    rbx
    0x2d4107a: ret
    */
    xp2::unimplemented(0x2d41050);
}

// XP2 pending 0x2d41080
int32_t IWorldBuilderManager::lCanRedo(lua_State * L) {
    /* XP2 assembly
    0x2d41080: push   rbx
    0x2d41081: mov    rbx,rdi
    0x2d41084: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d41089: mov    rdi,rax
    0x2d4108c: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d41091: mov    rdi,rax
    0x2d41094: call   1e9ea90 <GameCore::WorldBuilder::Command::Manager::CanRedo()@plt>
    0x2d41099: movzx  esi,al
    0x2d4109c: mov    rdi,rbx
    0x2d4109f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d410a4: mov    eax,0x1
    0x2d410a9: pop    rbx
    0x2d410aa: ret
    */
    xp2::unimplemented(0x2d41080);
}

// XP2 pending 0x2d410b0
int32_t IWorldBuilderManager::lStartUndoBlock(lua_State * L) {
    /* XP2 assembly
    0x2d410b0: push   rax
    0x2d410b1: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d410b6: mov    rdi,rax
    0x2d410b9: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d410be: mov    rdi,rax
    0x2d410c1: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d410c6: xor    eax,eax
    0x2d410c8: pop    rcx
    0x2d410c9: ret
    */
    xp2::unimplemented(0x2d410b0);
}

// XP2 pending 0x2d410d0
int32_t IWorldBuilderManager::lEndUndoBlock(lua_State * L) {
    /* XP2 assembly
    0x2d410d0: push   rax
    0x2d410d1: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d410d6: mov    rdi,rax
    0x2d410d9: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d410de: mov    rdi,rax
    0x2d410e1: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d410e6: xor    eax,eax
    0x2d410e8: pop    rcx
    0x2d410e9: ret
    */
    xp2::unimplemented(0x2d410d0);
}

// XP2 pending 0x2d410f0
int32_t IWorldBuilderManager::lSetVisibilityPreviewPlayer(lua_State * L) {
    /* XP2 assembly
    0x2d410f0: push   rbx
    0x2d410f1: mov    rbx,rdi
    0x2d410f4: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d410f9: cmp    eax,0x1
    0x2d410fc: jne    2d4111c
    0x2d410fe: mov    esi,0x1
    0x2d41103: mov    rdi,rbx
    0x2d41106: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d4110b: mov    ebx,eax
    0x2d4110d: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d41112: mov    rdi,rax
    0x2d41115: mov    esi,ebx
    0x2d41117: call   1f54130 <GameCore::WorldBuilder::Manager::SetVisibilityPreviewPlayer(GameCore::PlayerTypes)@plt>
    0x2d4111c: xor    eax,eax
    0x2d4111e: pop    rbx
    0x2d4111f: ret
    */
    xp2::unimplemented(0x2d410f0);
}

// XP2 pending 0x2d41120
int32_t IWorldBuilderManager::lClearVisibilityPreviewPlayer(lua_State * L) {
    /* XP2 assembly
    0x2d41120: push   rax
    0x2d41121: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d41126: mov    rdi,rax
    0x2d41129: call   1f270b0 <GameCore::WorldBuilder::Manager::ClearVisibilityPreviewPlayer()@plt>
    0x2d4112e: xor    eax,eax
    0x2d41130: pop    rcx
    0x2d41131: ret
    */
    xp2::unimplemented(0x2d41120);
}

// XP2 pending 0x2d41140
int32_t IWorldBuilderManager::lGetWBAdvancedMode(lua_State * L) {
    /* XP2 assembly
    0x2d41140: push   rbx
    0x2d41141: mov    rbx,rdi
    0x2d41144: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d41149: mov    rdi,rax
    0x2d4114c: call   1e9e370 <GameCore::WorldBuilder::Manager::IsAdvancedMode() const@plt>
    0x2d41151: movzx  esi,al
    0x2d41154: mov    rdi,rbx
    0x2d41157: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d4115c: mov    eax,0x1
    0x2d41161: pop    rbx
    0x2d41162: ret
    */
    xp2::unimplemented(0x2d41140);
}

// XP2 pending 0x2d41170
int32_t IWorldBuilderManager::lSetWBAdvancedMode(lua_State * L) {
    /* XP2 assembly
    0x2d41170: push   rbx
    0x2d41171: mov    rbx,rdi
    0x2d41174: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d41179: cmp    eax,0x1
    0x2d4117c: jne    2d4119d
    0x2d4117e: mov    esi,0x1
    0x2d41183: mov    rdi,rbx
    0x2d41186: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d4118b: mov    ebx,eax
    0x2d4118d: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d41192: movzx  esi,bl
    0x2d41195: mov    rdi,rax
    0x2d41198: call   1fad470 <GameCore::WorldBuilder::Manager::SetAdvancedMode(bool)@plt>
    0x2d4119d: xor    eax,eax
    0x2d4119f: pop    rbx
    0x2d411a0: ret
    */
    xp2::unimplemented(0x2d41170);
}

// XP2 pending 0x2d41230
int32_t IWorldBuilderManager::lIsActive(lua_State * L) {
    /* XP2 assembly
    0x2d41230: mov    rsi,QWORD PTR [rip+0xdd8961]        # 3b19b98 <GameCore::WorldBuilder::Manager::IsActive() const+0xdbb948>
    0x2d41237: xor    edx,edx
    0x2d41239: jmp    1fb53d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::WorldBuilder::Manager::*)() const)@plt>
    */
    xp2::unimplemented(0x2d41230);
}

// XP2 pending 0x2d41240
int32_t IWorldBuilderManager::lIsMod(lua_State * L) {
    /* XP2 assembly
    0x2d41240: mov    rsi,QWORD PTR [rip+0xdd8a21]        # 3b19c68 <GameCore::WorldBuilder::Manager::IsMod() const+0xdbba68>
    0x2d41247: xor    edx,edx
    0x2d41249: jmp    1fb53d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::WorldBuilder::Manager::*)() const)@plt>
    */
    xp2::unimplemented(0x2d41240);
}

// XP2 pending 0x2d41250
int32_t IWorldBuilderManager::lSetMod(lua_State * L) {
    /* XP2 assembly
    0x2d41250: mov    rsi,QWORD PTR [rip+0xdde189]        # 3b1f3e0 <GameCore::WorldBuilder::Manager::SetMod(bool)+0xdc11d0>
    0x2d41257: xor    edx,edx
    0x2d41259: jmp    1e9faa0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::BasicLuaMethod<bool>(lua_State*, void (GameCore::WorldBuilder::Manager::*)(bool))@plt>
    */
    xp2::unimplemented(0x2d41250);
}

// Linux XP2 RVA 0x2ce9a50
const char* IWorldBuilderManager::GetInstanceName() { return "WorldBuilder"; }

} // namespace GameCore::Lua

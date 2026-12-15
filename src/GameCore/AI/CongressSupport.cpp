#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/AI/CongressSupport.hpp"

namespace GameCore::AI {

// XP2 pending 0x209c9e0
CongressSupport::CongressSupport() {
    /* XP2 assembly
    0x209c9e0: push   r14
    0x209c9e2: push   rbx
    0x209c9e3: push   rax
    0x209c9e4: mov    rbx,rdi
    0x209c9e7: lea    rsi,[rip+0xd5e296]        # 2dfac84 <_fini+0xcb0>
    0x209c9ee: mov    r14,rsp
    0x209c9f1: mov    rdi,r14
    0x209c9f4: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x209c9f9: mov    rdi,rbx
    0x209c9fc: mov    rsi,r14
    0x209c9ff: call   1f08820 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x209ca04: add    rsp,0x8
    0x209ca08: pop    rbx
    0x209ca09: pop    r14
    0x209ca0b: ret
    */
    xp2::unimplemented(0x209c9e0);
}

// XP2 pending 0x209ca10
void CongressSupport::Initialize() {
    /* XP2 assembly
    0x209ca10: push   r14
    0x209ca12: push   rbx
    0x209ca13: sub    rsp,0x48
    0x209ca17: mov    r14,rdi
    0x209ca1a: mov    rdx,QWORD PTR [rip+0x1a69ae7]        # 3b06508 <GameCore::AI::CongressSupport::BorderControlTarget(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a694c8>
    0x209ca21: lea    rdi,[rsp+0x10]
    0x209ca26: xor    ecx,ecx
    0x209ca28: mov    rsi,r14
    0x209ca2b: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209ca30: lea    rdi,[rip+0xd6bc85]        # 2e086bc <typeinfo name for GameCore::AI::StateVector+0x80c>
    0x209ca37: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ca3c: mov    DWORD PTR [rsp+0xc],eax
    0x209ca40: lea    rsi,[rsp+0xc]
    0x209ca45: mov    rdi,r14
    0x209ca48: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ca4d: lea    rbx,[rsp+0x10]
    0x209ca52: mov    rdi,rax
    0x209ca55: mov    rsi,rbx
    0x209ca58: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209ca5d: mov    rdi,rbx
    0x209ca60: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209ca65: mov    rdx,QWORD PTR [rip+0x1a6d6ac]        # 3b0a118 <GameCore::AI::CongressSupport::District(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a6cfb8>
    0x209ca6c: lea    rdi,[rsp+0x10]
    0x209ca71: xor    ecx,ecx
    0x209ca73: mov    rsi,r14
    0x209ca76: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209ca7b: lea    rdi,[rip+0xd5de98]        # 2dfa91a <_fini+0x946>
    0x209ca82: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ca87: mov    DWORD PTR [rsp+0xc],eax
    0x209ca8b: lea    rsi,[rsp+0xc]
    0x209ca90: mov    rdi,r14
    0x209ca93: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ca98: lea    rbx,[rsp+0x10]
    0x209ca9d: mov    rdi,rax
    0x209caa0: mov    rsi,rbx
    0x209caa3: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209caa8: mov    rdi,rbx
    0x209caab: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cab0: mov    rdx,QWORD PTR [rip+0x1a6f5f9]        # 3b0c0b0 <GameCore::AI::CongressSupport::FeatureType(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a6ebf0>
    0x209cab7: lea    rdi,[rsp+0x10]
    0x209cabc: xor    ecx,ecx
    0x209cabe: mov    rsi,r14
    0x209cac1: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cac6: lea    rdi,[rip+0xee4274]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x209cacd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cad2: mov    DWORD PTR [rsp+0xc],eax
    0x209cad6: lea    rsi,[rsp+0xc]
    0x209cadb: mov    rdi,r14
    0x209cade: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cae3: lea    rbx,[rsp+0x10]
    0x209cae8: mov    rdi,rax
    0x209caeb: mov    rsi,rbx
    0x209caee: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209caf3: mov    rdi,rbx
    0x209caf6: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cafb: mov    rdx,QWORD PTR [rip+0x1a7ebee]        # 3b1b6f0 <GameCore::AI::CongressSupport::Government(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a7dff0>
    0x209cb02: lea    rdi,[rsp+0x10]
    0x209cb07: xor    ecx,ecx
    0x209cb09: mov    rsi,r14
    0x209cb0c: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cb11: lea    rdi,[rip+0xe73ce4]        # 2f107fc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x2ac>
    0x209cb18: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cb1d: mov    DWORD PTR [rsp+0xc],eax
    0x209cb21: lea    rsi,[rsp+0xc]
    0x209cb26: mov    rdi,r14
    0x209cb29: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cb2e: lea    rbx,[rsp+0x10]
    0x209cb33: mov    rdi,rax
    0x209cb36: mov    rsi,rbx
    0x209cb39: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cb3e: mov    rdi,rbx
    0x209cb41: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cb46: mov    rdx,QWORD PTR [rip+0x1a6fe03]        # 3b0c950 <GameCore::AI::CongressSupport::GreatPersonClass(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a6f030>
    0x209cb4d: lea    rdi,[rsp+0x10]
    0x209cb52: xor    ecx,ecx
    0x209cb54: mov    rsi,r14
    0x209cb57: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cb5c: lea    rdi,[rip+0xec4d4d]        # 2f618b0 <Serialization::CurrentVersion+0xec>
    0x209cb63: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cb68: mov    DWORD PTR [rsp+0xc],eax
    0x209cb6c: lea    rsi,[rsp+0xc]
    0x209cb71: mov    rdi,r14
    0x209cb74: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cb79: lea    rbx,[rsp+0x10]
    0x209cb7e: mov    rdi,rax
    0x209cb81: mov    rsi,rbx
    0x209cb84: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cb89: mov    rdi,rbx
    0x209cb8c: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cb91: mov    rdx,QWORD PTR [rip+0x1a7f190]        # 3b1bd28 <GameCore::AI::CongressSupport::GreatPersonPatronage(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a7e338>
    0x209cb98: lea    rdi,[rsp+0x10]
    0x209cb9d: xor    ecx,ecx
    0x209cb9f: mov    rsi,r14
    0x209cba2: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cba7: lea    rdi,[rip+0xd6bb22]        # 2e086d0 <typeinfo name for GameCore::AI::StateVector+0x820>
    0x209cbae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cbb3: mov    DWORD PTR [rsp+0xc],eax
    0x209cbb7: lea    rsi,[rsp+0xc]
    0x209cbbc: mov    rdi,r14
    0x209cbbf: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cbc4: lea    rbx,[rsp+0x10]
    0x209cbc9: mov    rdi,rax
    0x209cbcc: mov    rsi,rbx
    0x209cbcf: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cbd4: mov    rdi,rbx
    0x209cbd7: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cbdc: mov    rdx,QWORD PTR [rip+0x1a73d05]        # 3b108e8 <GameCore::AI::CongressSupport::GreatWorkObjectType(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a72928>
    0x209cbe3: lea    rdi,[rsp+0x10]
    0x209cbe8: xor    ecx,ecx
    0x209cbea: mov    rsi,r14
    0x209cbed: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cbf2: lea    rdi,[rip+0xd6baec]        # 2e086e5 <typeinfo name for GameCore::AI::StateVector+0x835>
    0x209cbf9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cbfe: mov    DWORD PTR [rsp+0xc],eax
    0x209cc02: lea    rsi,[rsp+0xc]
    0x209cc07: mov    rdi,r14
    0x209cc0a: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cc0f: lea    rbx,[rsp+0x10]
    0x209cc14: mov    rdi,rax
    0x209cc17: mov    rsi,rbx
    0x209cc1a: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cc1f: mov    rdi,rbx
    0x209cc22: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cc27: mov    rdx,QWORD PTR [rip+0x1a7830a]        # 3b14f38 <GameCore::AI::CongressSupport::GrievancesType(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a76d18>
    0x209cc2e: lea    rdi,[rsp+0x10]
    0x209cc33: xor    ecx,ecx
    0x209cc35: mov    rsi,r14
    0x209cc38: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cc3d: lea    rdi,[rip+0xd6bab2]        # 2e086f6 <typeinfo name for GameCore::AI::StateVector+0x846>
    0x209cc44: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cc49: mov    DWORD PTR [rsp+0xc],eax
    0x209cc4d: lea    rsi,[rsp+0xc]
    0x209cc52: mov    rdi,r14
    0x209cc55: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cc5a: lea    rbx,[rsp+0x10]
    0x209cc5f: mov    rdi,rax
    0x209cc62: mov    rsi,rbx
    0x209cc65: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cc6a: mov    rdi,rbx
    0x209cc6d: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cc72: mov    rdx,QWORD PTR [rip+0x1a7fe1f]        # 3b1ca98 <GameCore::AI::CongressSupport::MigrationTarget(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a7e788>
    0x209cc79: lea    rdi,[rsp+0x10]
    0x209cc7e: xor    ecx,ecx
    0x209cc80: mov    rsi,r14
    0x209cc83: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cc88: lea    rdi,[rip+0xd6ba76]        # 2e08705 <typeinfo name for GameCore::AI::StateVector+0x855>
    0x209cc8f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cc94: mov    DWORD PTR [rsp+0xc],eax
    0x209cc98: lea    rsi,[rsp+0xc]
    0x209cc9d: mov    rdi,r14
    0x209cca0: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cca5: lea    rbx,[rsp+0x10]
    0x209ccaa: mov    rdi,rax
    0x209ccad: mov    rsi,rbx
    0x209ccb0: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209ccb5: mov    rdi,rbx
    0x209ccb8: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209ccbd: mov    rdx,QWORD PTR [rip+0x1a750e4]        # 3b11da8 <GameCore::AI::CongressSupport::MinorCivBonus(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a738b8>
    0x209ccc4: lea    rdi,[rsp+0x10]
    0x209ccc9: xor    ecx,ecx
    0x209cccb: mov    rsi,r14
    0x209ccce: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209ccd3: lea    rdi,[rip+0xd6ba3b]        # 2e08715 <typeinfo name for GameCore::AI::StateVector+0x865>
    0x209ccda: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ccdf: mov    DWORD PTR [rsp+0xc],eax
    0x209cce3: lea    rsi,[rsp+0xc]
    0x209cce8: mov    rdi,r14
    0x209cceb: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ccf0: lea    rbx,[rsp+0x10]
    0x209ccf5: mov    rdi,rax
    0x209ccf8: mov    rsi,rbx
    0x209ccfb: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cd00: mov    rdi,rbx
    0x209cd03: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cd08: mov    rdx,QWORD PTR [rip+0x1a78f31]        # 3b15c40 <GameCore::AI::CongressSupport::MostCommonLuxury(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a773b0>
    0x209cd0f: lea    rdi,[rsp+0x10]
    0x209cd14: xor    ecx,ecx
    0x209cd16: mov    rsi,r14
    0x209cd19: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cd1e: lea    rdi,[rip+0xd6b9fe]        # 2e08723 <typeinfo name for GameCore::AI::StateVector+0x873>
    0x209cd25: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cd2a: mov    DWORD PTR [rsp+0xc],eax
    0x209cd2e: lea    rsi,[rsp+0xc]
    0x209cd33: mov    rdi,r14
    0x209cd36: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cd3b: lea    rbx,[rsp+0x10]
    0x209cd40: mov    rdi,rax
    0x209cd43: mov    rsi,rbx
    0x209cd46: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cd4b: mov    rdi,rbx
    0x209cd4e: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cd53: mov    rdx,QWORD PTR [rip+0x1a81ace]        # 3b1e828 <GameCore::AI::CongressSupport::PlayerOrDiploLeader(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a7fd48>
    0x209cd5a: lea    rdi,[rsp+0x10]
    0x209cd5f: xor    ecx,ecx
    0x209cd61: mov    rsi,r14
    0x209cd64: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cd69: lea    rdi,[rip+0xd6b9c4]        # 2e08734 <typeinfo name for GameCore::AI::StateVector+0x884>
    0x209cd70: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cd75: mov    DWORD PTR [rsp+0xc],eax
    0x209cd79: lea    rsi,[rsp+0xc]
    0x209cd7e: mov    rdi,r14
    0x209cd81: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cd86: lea    rbx,[rsp+0x10]
    0x209cd8b: mov    rdi,rax
    0x209cd8e: mov    rsi,rbx
    0x209cd91: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cd96: mov    rdi,rbx
    0x209cd99: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cd9e: mov    rdx,QWORD PTR [rip+0x1a7290b]        # 3b0f6b0 <GameCore::AI::CongressSupport::Policy(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a70a80>
    0x209cda5: lea    rdi,[rsp+0x10]
    0x209cdaa: xor    ecx,ecx
    0x209cdac: mov    rsi,r14
    0x209cdaf: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cdb4: lea    rdi,[rip+0xee4e45]        # 2f81c00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x2a0>
    0x209cdbb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cdc0: mov    DWORD PTR [rsp+0xc],eax
    0x209cdc4: lea    rsi,[rsp+0xc]
    0x209cdc9: mov    rdi,r14
    0x209cdcc: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cdd1: lea    rbx,[rsp+0x10]
    0x209cdd6: mov    rdi,rax
    0x209cdd9: mov    rsi,rbx
    0x209cddc: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cde1: mov    rdi,rbx
    0x209cde4: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cde9: mov    rdx,QWORD PTR [rip+0x1a792f8]        # 3b160e8 <GameCore::AI::CongressSupport::PowerBuilding(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a773e8>
    0x209cdf0: lea    rdi,[rsp+0x10]
    0x209cdf5: xor    ecx,ecx
    0x209cdf7: mov    rsi,r14
    0x209cdfa: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cdff: lea    rdi,[rip+0xd6b942]        # 2e08748 <typeinfo name for GameCore::AI::StateVector+0x898>
    0x209ce06: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ce0b: mov    DWORD PTR [rsp+0xc],eax
    0x209ce0f: lea    rsi,[rsp+0xc]
    0x209ce14: mov    rdi,r14
    0x209ce17: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ce1c: lea    rbx,[rsp+0x10]
    0x209ce21: mov    rdi,rax
    0x209ce24: mov    rsi,rbx
    0x209ce27: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209ce2c: mov    rdi,rbx
    0x209ce2f: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209ce34: mov    rdx,QWORD PTR [rip+0x1a805b5]        # 3b1d3f0 <GameCore::AI::CongressSupport::Project(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a7e3f0>
    0x209ce3b: lea    rdi,[rsp+0x10]
    0x209ce40: xor    ecx,ecx
    0x209ce42: mov    rsi,r14
    0x209ce45: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209ce4a: lea    rdi,[rip+0xd97259]        # 2e340aa <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2ca>
    0x209ce51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ce56: mov    DWORD PTR [rsp+0xc],eax
    0x209ce5a: lea    rsi,[rsp+0xc]
    0x209ce5f: mov    rdi,r14
    0x209ce62: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ce67: lea    rbx,[rsp+0x10]
    0x209ce6c: mov    rdi,rax
    0x209ce6f: mov    rsi,rbx
    0x209ce72: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209ce77: mov    rdi,rbx
    0x209ce7a: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209ce7f: mov    rdx,QWORD PTR [rip+0x1a7c85a]        # 3b196e0 <GameCore::AI::CongressSupport::ReligiousTarget(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a7a010>
    0x209ce86: lea    rdi,[rsp+0x10]
    0x209ce8b: xor    ecx,ecx
    0x209ce8d: mov    rsi,r14
    0x209ce90: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209ce95: lea    rdi,[rip+0xd6b8ba]        # 2e08756 <typeinfo name for GameCore::AI::StateVector+0x8a6>
    0x209ce9c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cea1: mov    DWORD PTR [rsp+0xc],eax
    0x209cea5: lea    rsi,[rsp+0xc]
    0x209ceaa: mov    rdi,r14
    0x209cead: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209ceb2: lea    rbx,[rsp+0x10]
    0x209ceb7: mov    rdi,rax
    0x209ceba: mov    rsi,rbx
    0x209cebd: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cec2: mov    rdi,rbx
    0x209cec5: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209ceca: mov    rdx,QWORD PTR [rip+0x1a77ca7]        # 3b14b78 <GameCore::AI::CongressSupport::SpyOperation(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a753a8>
    0x209ced1: lea    rdi,[rsp+0x10]
    0x209ced6: xor    ecx,ecx
    0x209ced8: mov    rsi,r14
    0x209cedb: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cee0: lea    rdi,[rip+0xd6b87f]        # 2e08766 <typeinfo name for GameCore::AI::StateVector+0x8b6>
    0x209cee7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ceec: mov    DWORD PTR [rsp+0xc],eax
    0x209cef0: lea    rsi,[rsp+0xc]
    0x209cef5: mov    rdi,r14
    0x209cef8: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cefd: lea    rbx,[rsp+0x10]
    0x209cf02: mov    rdi,rax
    0x209cf05: mov    rsi,rbx
    0x209cf08: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cf0d: mov    rdi,rbx
    0x209cf10: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cf15: mov    rdx,QWORD PTR [rip+0x1a6969c]        # 3b065b8 <GameCore::AI::CongressSupport::TradingPartners(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a66dc8>
    0x209cf1c: lea    rdi,[rsp+0x10]
    0x209cf21: xor    ecx,ecx
    0x209cf23: mov    rsi,r14
    0x209cf26: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cf2b: lea    rdi,[rip+0xd6b845]        # 2e08777 <typeinfo name for GameCore::AI::StateVector+0x8c7>
    0x209cf32: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cf37: mov    DWORD PTR [rsp+0xc],eax
    0x209cf3b: lea    rsi,[rsp+0xc]
    0x209cf40: mov    rdi,r14
    0x209cf43: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cf48: lea    rbx,[rsp+0x10]
    0x209cf4d: mov    rdi,rax
    0x209cf50: mov    rsi,rbx
    0x209cf53: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cf58: mov    rdi,rbx
    0x209cf5b: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cf60: mov    rdx,QWORD PTR [rip+0x1a76371]        # 3b132d8 <GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a73988>
    0x209cf67: lea    rdi,[rsp+0x10]
    0x209cf6c: xor    ecx,ecx
    0x209cf6e: mov    rsi,r14
    0x209cf71: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cf76: lea    rdi,[rip+0xd6b80a]        # 2e08787 <typeinfo name for GameCore::AI::StateVector+0x8d7>
    0x209cf7d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cf82: mov    DWORD PTR [rsp+0xc],eax
    0x209cf86: lea    rsi,[rsp+0xc]
    0x209cf8b: mov    rdi,r14
    0x209cf8e: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cf93: lea    rbx,[rsp+0x10]
    0x209cf98: mov    rdi,rax
    0x209cf9b: mov    rsi,rbx
    0x209cf9e: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cfa3: mov    rdi,rbx
    0x209cfa6: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cfab: mov    rdx,QWORD PTR [rip+0x1a771de]        # 3b14190 <GameCore::AI::CongressSupport::UnitPromotionClass(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)+0x1a74640>
    0x209cfb2: lea    rdi,[rsp+0x10]
    0x209cfb7: xor    ecx,ecx
    0x209cfb9: mov    rsi,r14
    0x209cfbc: call   1f96a90 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))@plt>
    0x209cfc1: lea    rdi,[rip+0xd6b7ce]        # 2e08796 <typeinfo name for GameCore::AI::StateVector+0x8e6>
    0x209cfc8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209cfcd: mov    DWORD PTR [rsp+0xc],eax
    0x209cfd1: lea    rsi,[rsp+0xc]
    0x209cfd6: mov    rdi,r14
    0x209cfd9: call   1e570e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x209cfde: lea    rbx,[rsp+0x10]
    0x209cfe3: mov    rdi,rax
    0x209cfe6: mov    rsi,rbx
    0x209cfe9: call   1f04280 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>&&)@plt>
    0x209cfee: mov    rdi,rbx
    0x209cff1: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209cff6: add    rsp,0x48
    0x209cffa: pop    rbx
    0x209cffb: pop    r14
    0x209cffd: ret
    0x209cffe: jmp    209d024
    0x209d000: jmp    209d024
    0x209d002: jmp    209d024
    0x209d004: jmp    209d024
    0x209d006: jmp    209d024
    0x209d008: jmp    209d024
    0x209d00a: jmp    209d024
    0x209d00c: jmp    209d024
    0x209d00e: jmp    209d024
    0x209d010: jmp    209d024
    0x209d012: jmp    209d024
    0x209d014: jmp    209d024
    0x209d016: jmp    209d024
    0x209d018: jmp    209d024
    0x209d01a: jmp    209d024
    0x209d01c: jmp    209d024
    0x209d01e: jmp    209d024
    0x209d020: jmp    209d024
    0x209d022: jmp    209d024
    0x209d024: mov    rbx,rax
    0x209d027: lea    rdi,[rsp+0x10]
    0x209d02c: call   1e0e3e0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::~function()@plt>
    0x209d031: mov    rdi,rbx
    0x209d034: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209ca10);
}

// XP2 pending 0x209d040
bool CongressSupport::BorderControlTarget(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209d040: push   rbp
    0x209d041: push   r15
    0x209d043: push   r14
    0x209d045: push   r13
    0x209d047: push   r12
    0x209d049: push   rbx
    0x209d04a: push   rax
    0x209d04b: mov    r14,rcx
    0x209d04e: mov    r13,rsi
    0x209d051: cmp    edx,0x2
    0x209d054: je     209d073
    0x209d056: cmp    edx,0x1
    0x209d059: jne    209d13f
    0x209d05f: mov    rdi,r13
    0x209d062: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209d067: mov    DWORD PTR [r14+0x40],eax
    0x209d06b: mov    r15b,0x1
    0x209d06e: jmp    209d142
    0x209d073: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209d078: mov    rdi,rax
    0x209d07b: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x209d080: mov    r15,rax
    0x209d083: mov    rdi,r15
    0x209d086: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209d08b: mov    rbp,rax
    0x209d08e: mov    rdi,r15
    0x209d091: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209d096: mov    r12,rax
    0x209d099: mov    r15b,0x1
    0x209d09c: cmp    rbp,r12
    0x209d09f: je     209d142
    0x209d0a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209d0b0: cmp    QWORD PTR [rbp+0x0],r13
    0x209d0b4: je     209d130
    0x209d0b6: mov    rdi,r13
    0x209d0b9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209d0be: mov    rbx,rax
    0x209d0c1: mov    rdi,QWORD PTR [rbp+0x0]
    0x209d0c5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209d0ca: mov    rdi,rbx
    0x209d0cd: mov    esi,eax
    0x209d0cf: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x209d0d4: test   al,al
    0x209d0d6: je     209d130
    0x209d0d8: mov    rdi,r13
    0x209d0db: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209d0e0: mov    rbx,rax
    0x209d0e3: mov    rdi,QWORD PTR [rbp+0x0]
    0x209d0e7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209d0ec: mov    rdi,rbx
    0x209d0ef: mov    esi,eax
    0x209d0f1: call   1f03e60 <GameCore::Player::Diplomacy::AreAdjacentEmpires(GameCore::PlayerTypes) const@plt>
    0x209d0f6: test   al,al
    0x209d0f8: jne    209d130
    0x209d0fa: mov    rdi,QWORD PTR [rbp+0x0]
    0x209d0fe: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x209d103: mov    rdi,rax
    0x209d106: call   1f5d650 <GameCore::Player::Stats::GetPopulation() const@plt>
    0x209d10b: cmp    eax,0x7fffffff
    0x209d110: je     209d130
    0x209d112: mov    rdi,QWORD PTR [rbp+0x0]
    0x209d116: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209d11b: mov    DWORD PTR [r14+0x40],eax
    0x209d11f: mov    rdi,QWORD PTR [rbp+0x0]
    0x209d123: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x209d128: mov    rdi,rax
    0x209d12b: call   1f5d650 <GameCore::Player::Stats::GetPopulation() const@plt>
    0x209d130: add    rbp,0x8
    0x209d134: cmp    r12,rbp
    0x209d137: jne    209d0b0
    0x209d13d: jmp    209d142
    0x209d13f: xor    r15d,r15d
    0x209d142: mov    eax,r15d
    0x209d145: add    rsp,0x8
    0x209d149: pop    rbx
    0x209d14a: pop    r12
    0x209d14c: pop    r13
    0x209d14e: pop    r14
    0x209d150: pop    r15
    0x209d152: pop    rbp
    0x209d153: ret
    */
    xp2::unimplemented(0x209d040);
}

// XP2 pending 0x209d160
bool CongressSupport::District(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209d160: push   rbp
    0x209d161: push   r15
    0x209d163: push   r14
    0x209d165: push   r13
    0x209d167: push   r12
    0x209d169: push   rbx
    0x209d16a: sub    rsp,0x78
    0x209d16e: mov    DWORD PTR [rsp+0x14],edx
    0x209d172: mov    QWORD PTR [rsp+0x30],rsi
    0x209d177: mov    QWORD PTR [rsp+0x18],rcx
    0x209d17c: mov    DWORD PTR [rcx+0x1c],0xffffffff
    0x209d183: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x209d188: mov    rdi,rax
    0x209d18b: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x209d190: mov    DWORD PTR [rsp+0x4],eax
    0x209d194: mov    DWORD PTR [rsp+0x8],0x0
    0x209d19c: lea    rdi,[rsp+0x50]
    0x209d1a1: lea    rsi,[rsp+0x8]
    0x209d1a6: call   1e18da0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::IndexList(int const&)@plt>
    0x209d1ab: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x209d1b0: mov    rbp,rax
    0x209d1b3: mov    rdi,rbp
    0x209d1b6: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x209d1bb: mov    rbx,rax
    0x209d1be: mov    rdi,rbp
    0x209d1c1: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x209d1c6: mov    QWORD PTR [rsp+0x48],rax
    0x209d1cb: cmp    rbx,rax
    0x209d1ce: je     209d37b
    0x209d1d4: lea    r15,[rsp+0x8]
    0x209d1d9: jmp    209d350
    0x209d1de: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x209d1e3: mov    rbp,rax
    0x209d1e6: mov    rdi,rbp
    0x209d1e9: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x209d1ee: mov    rdi,rbp
    0x209d1f1: mov    rbp,rax
    0x209d1f4: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x209d1f9: mov    QWORD PTR [rsp+0x40],rax
    0x209d1fe: cmp    rbp,rax
    0x209d201: mov    QWORD PTR [rsp+0x38],rbx
    0x209d206: je     209d370
    0x209d20c: nop    DWORD PTR [rax+0x0]
    0x209d210: mov    rbx,QWORD PTR [rbp+0x0]
    0x209d214: mov    rdi,rbx
    0x209d217: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x209d21c: test   rax,rax
    0x209d21f: je     209d33a
    0x209d225: mov    rdi,rbx
    0x209d228: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x209d22d: mov    rdi,rax
    0x209d230: call   1e8bac0 <GameCore::Definition::District::GetTypeHash() const@plt>
    0x209d235: mov    QWORD PTR [rsp+0x20],rbp
    0x209d23a: mov    ebp,eax
    0x209d23c: mov    rdi,r13
    0x209d23f: call   1e8bac0 <GameCore::Definition::District::GetTypeHash() const@plt>
    0x209d244: cmp    ebp,eax
    0x209d246: mov    rbp,QWORD PTR [rsp+0x20]
    0x209d24b: jne    209d33a
    0x209d251: mov    rdi,QWORD PTR [rsp+0x30]
    0x209d256: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209d25b: mov    rbp,rax
    0x209d25e: mov    rdi,rbp
    0x209d261: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209d266: mov    QWORD PTR [rsp+0x8],rax
    0x209d26b: mov    rdi,rbp
    0x209d26e: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209d273: mov    QWORD PTR [rsp+0x28],rax
    0x209d278: mov    rdi,r15
    0x209d27b: lea    rsi,[rsp+0x28]
    0x209d280: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209d285: test   al,al
    0x209d287: je     209d335
    0x209d28d: nop    DWORD PTR [rax]
    0x209d290: mov    rdi,r15
    0x209d293: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209d298: mov    rdi,rax
    0x209d29b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x209d2a0: mov    rbp,rax
    0x209d2a3: mov    r12,rbx
    0x209d2a6: mov    rdi,rbx
    0x209d2a9: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x209d2ae: mov    r14d,eax
    0x209d2b1: lea    rbx,[rsp+0x70]
    0x209d2b6: mov    rdi,rbx
    0x209d2b9: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x209d2be: xor    edx,edx
    0x209d2c0: xor    r8d,r8d
    0x209d2c3: xor    r9d,r9d
    0x209d2c6: mov    rdi,rbp
    0x209d2c9: mov    esi,r14d
    0x209d2cc: mov    rcx,rbx
    0x209d2cf: push   0x0
    0x209d2d1: push   0x0
    0x209d2d3: push   0x0
    0x209d2d5: push   0x0
    0x209d2d7: call   1e6fea0 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*, bool, bool, bool, bool, bool) const@plt>
    0x209d2dc: add    rsp,0x20
    0x209d2e0: test   al,al
    0x209d2e2: je     209d315
    0x209d2e4: mov    rdi,r13
    0x209d2e7: call   1fa87a0 <GameCore::Definition::District::IsCityCenter() const@plt>
    0x209d2ec: mov    ebx,eax
    0x209d2ee: mov    rdi,r13
    0x209d2f1: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x209d2f6: lea    rdi,[rsp+0x50]
    0x209d2fb: mov    esi,eax
    0x209d2fd: call   1ea15d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x209d302: mov    ecx,DWORD PTR [rax]
    0x209d304: xor    bl,0x1
    0x209d307: movzx  edx,bl
    0x209d30a: lea    edx,[rdx+rdx*4]
    0x209d30d: lea    ecx,[rcx+rdx*1]
    0x209d310: add    ecx,0x1
    0x209d313: mov    DWORD PTR [rax],ecx
    0x209d315: mov    rdi,r15
    0x209d318: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209d31d: mov    rdi,r15
    0x209d320: lea    rsi,[rsp+0x28]
    0x209d325: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209d32a: test   al,al
    0x209d32c: mov    rbx,r12
    0x209d32f: jne    209d290
    0x209d335: mov    rbp,QWORD PTR [rsp+0x20]
    0x209d33a: add    rbp,0x8
    0x209d33e: cmp    rbp,QWORD PTR [rsp+0x40]
    0x209d343: mov    rbx,QWORD PTR [rsp+0x38]
    0x209d348: jne    209d210
    0x209d34e: jmp    209d370
    0x209d350: mov    r13,QWORD PTR [rbx]
    0x209d353: mov    rdi,r13
    0x209d356: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x209d35b: test   al,al
    0x209d35d: jne    209d370
    0x209d35f: mov    rdi,r13
    0x209d362: call   1f40d60 <GameCore::Definition::District::GetTraitReference() const@plt>
    0x209d367: test   rax,rax
    0x209d36a: je     209d1de
    0x209d370: add    rbx,0x8
    0x209d374: cmp    rbx,QWORD PTR [rsp+0x48]
    0x209d379: jne    209d350
    0x209d37b: mov    eax,DWORD PTR [rsp+0x14]
    0x209d37f: cmp    eax,0x1
    0x209d382: je     209d42a
    0x209d388: cmp    eax,0x2
    0x209d38b: mov    r12,QWORD PTR [rsp+0x18]
    0x209d390: mov    r13d,DWORD PTR [rsp+0x4]
    0x209d395: jne    209d477
    0x209d39b: test   r13d,r13d
    0x209d39e: jle    209d477
    0x209d3a4: mov    r15d,0x7fffffff
    0x209d3aa: xor    ebx,ebx
    0x209d3ac: lea    r14,[rsp+0x50]
    0x209d3b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209d3c0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x209d3c5: mov    rdi,rax
    0x209d3c8: mov    esi,ebx
    0x209d3ca: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x209d3cf: mov    rbp,rax
    0x209d3d2: test   rbp,rbp
    0x209d3d5: je     209d420
    0x209d3d7: mov    rdi,rbp
    0x209d3da: call   1f158b0 <GameCore::Definition::District::IsInternalOnly() const@plt>
    0x209d3df: test   al,al
    0x209d3e1: jne    209d420
    0x209d3e3: mov    rdi,rbp
    0x209d3e6: call   1f40d60 <GameCore::Definition::District::GetTraitReference() const@plt>
    0x209d3eb: test   rax,rax
    0x209d3ee: jne    209d420
    0x209d3f0: mov    rdi,r14
    0x209d3f3: mov    esi,ebx
    0x209d3f5: call   1ea15d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x209d3fa: cmp    DWORD PTR [rax],r15d
    0x209d3fd: jge    209d420
    0x209d3ff: mov    DWORD PTR [r12+0x1c],ebx
    0x209d404: mov    rdi,r14
    0x209d407: mov    esi,ebx
    0x209d409: call   1ea15d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x209d40e: mov    r15d,DWORD PTR [rax]
    0x209d411: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209d420: add    ebx,0x1
    0x209d423: cmp    ebx,r13d
    0x209d426: jl     209d3c0
    0x209d428: jmp    209d477
    0x209d42a: mov    r15d,DWORD PTR [rsp+0x4]
    0x209d42f: test   r15d,r15d
    0x209d432: mov    r12,QWORD PTR [rsp+0x18]
    0x209d437: jle    209d477
    0x209d439: xor    ebx,ebx
    0x209d43b: lea    r14,[rsp+0x50]
    0x209d440: xor    ebp,ebp
    0x209d442: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209d450: mov    rdi,r14
    0x209d453: mov    esi,ebx
    0x209d455: call   1ea15d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x209d45a: cmp    DWORD PTR [rax],ebp
    0x209d45c: jle    209d46f
    0x209d45e: mov    DWORD PTR [r12+0x1c],ebx
    0x209d463: mov    rdi,r14
    0x209d466: mov    esi,ebx
    0x209d468: call   1ea15d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::operator[](int)@plt>
    0x209d46d: mov    ebp,DWORD PTR [rax]
    0x209d46f: add    ebx,0x1
    0x209d472: cmp    r15d,ebx
    0x209d475: jne    209d450
    0x209d477: cmp    DWORD PTR [r12+0x1c],0xffffffff
    0x209d47d: setne  bl
    0x209d480: lea    rdi,[rsp+0x50]
    0x209d485: call   1e7a680 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::~IndexList()@plt>
    0x209d48a: mov    eax,ebx
    0x209d48c: add    rsp,0x78
    0x209d490: pop    rbx
    0x209d491: pop    r12
    0x209d493: pop    r13
    0x209d495: pop    r14
    0x209d497: pop    r15
    0x209d499: pop    rbp
    0x209d49a: ret
    0x209d49b: jmp    209d4a7
    0x209d49d: jmp    209d4a7
    0x209d49f: jmp    209d4a7
    0x209d4a1: jmp    209d4a7
    0x209d4a3: jmp    209d4a7
    0x209d4a5: jmp    209d4a7
    0x209d4a7: mov    rbx,rax
    0x209d4aa: lea    rdi,[rsp+0x50]
    0x209d4af: call   1e7a680 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::~IndexList()@plt>
    0x209d4b4: mov    rdi,rbx
    0x209d4b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209d160);
}

// XP2 pending 0x209d4c0
bool CongressSupport::FeatureType(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209d4c0: push   rbp
    0x209d4c1: push   r15
    0x209d4c3: push   r14
    0x209d4c5: push   r13
    0x209d4c7: push   r12
    0x209d4c9: push   rbx
    0x209d4ca: sub    rsp,0x48
    0x209d4ce: mov    QWORD PTR [rsp+0x20],rcx
    0x209d4d3: mov    rbx,rsi
    0x209d4d6: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x209d4db: mov    QWORD PTR [rsp+0x30],rax
    0x209d4e0: mov    rdi,rbx
    0x209d4e3: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209d4e8: mov    rbx,rax
    0x209d4eb: mov    rdi,rbx
    0x209d4ee: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209d4f3: mov    QWORD PTR [rsp+0x18],rax
    0x209d4f8: mov    rdi,rbx
    0x209d4fb: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209d500: mov    QWORD PTR [rsp+0x28],rax
    0x209d505: lea    rdi,[rsp+0x18]
    0x209d50a: lea    rsi,[rsp+0x28]
    0x209d50f: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209d514: xor    ecx,ecx
    0x209d516: mov    QWORD PTR [rsp+0x10],rcx
    0x209d51b: mov    DWORD PTR [rsp+0x8],0x0
    0x209d523: mov    DWORD PTR [rsp+0xc],0x0
    0x209d52b: test   al,al
    0x209d52d: je     209d69f
    0x209d533: mov    DWORD PTR [rsp+0xc],0x0
    0x209d53b: lea    rbx,[rsp+0x18]
    0x209d540: mov    DWORD PTR [rsp+0x8],0x0
    0x209d548: xor    eax,eax
    0x209d54a: mov    QWORD PTR [rsp+0x10],rax
    0x209d54f: nop
    0x209d550: mov    rdi,rbx
    0x209d553: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209d558: mov    r14,rax
    0x209d55b: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x209d560: mov    ebp,eax
    0x209d562: test   ebp,ebp
    0x209d564: jle    209d67d
    0x209d56a: xor    r15d,r15d
    0x209d56d: nop    DWORD PTR [rax]
    0x209d570: mov    rdi,r14
    0x209d573: mov    esi,r15d
    0x209d576: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x209d57b: mov    r12,rax
    0x209d57e: test   r12,r12
    0x209d581: je     209d670
    0x209d587: mov    rax,QWORD PTR [r12]
    0x209d58b: mov    rdi,r12
    0x209d58e: call   QWORD PTR [rax+0x38]
    0x209d591: lea    rbx,[rsp+0x40]
    0x209d596: mov    rdi,rbx
    0x209d599: mov    rsi,rax
    0x209d59c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x209d5a1: mov    rdi,rbx
    0x209d5a4: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x209d5a9: mov    r13d,eax
    0x209d5ac: mov    rdi,r14
    0x209d5af: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x209d5b4: cmp    r13d,eax
    0x209d5b7: jne    209d670
    0x209d5bd: mov    rax,QWORD PTR [r12]
    0x209d5c1: mov    rdi,r12
    0x209d5c4: call   QWORD PTR [rax+0x38]
    0x209d5c7: lea    rbx,[rsp+0x38]
    0x209d5cc: mov    rdi,rbx
    0x209d5cf: mov    rsi,rax
    0x209d5d2: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x209d5d7: mov    rdi,rbx
    0x209d5da: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x209d5df: mov    ebx,eax
    0x209d5e1: mov    rdi,r14
    0x209d5e4: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x209d5e9: cmp    ebx,eax
    0x209d5eb: jne    209d670
    0x209d5f1: mov    rdi,r12
    0x209d5f4: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x209d5f9: cmp    eax,0xffffffff
    0x209d5fc: je     209d670
    0x209d5fe: mov    rdi,QWORD PTR [rsp+0x30]
    0x209d603: mov    esi,eax
    0x209d605: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x209d60a: mov    rdi,rax
    0x209d60d: call   1f8c8e0 <GameCore::Definition::Feature::GetFeatureTypeHash() const@plt>
    0x209d612: cmp    eax,0xe9115439
    0x209d617: je     209d664
    0x209d619: cmp    eax,0x235559c3
    0x209d61e: je     209d62e
    0x209d620: cmp    eax,0xa220944
    0x209d625: jne    209d670
    0x209d627: add    DWORD PTR [rsp+0xc],0x1
    0x209d62c: jmp    209d670
    0x209d62e: mov    rdi,r14
    0x209d631: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x209d636: mov    rdi,rax
    0x209d639: call   1fb9310 <GameCore::City::Growth::GetHousing() const@plt>
    0x209d63e: mov    ebx,eax
    0x209d640: mov    rdi,r14
    0x209d643: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x209d648: add    eax,0x1
    0x209d64b: xor    ecx,ecx
    0x209d64d: cmp    ebx,eax
    0x209d64f: setg   cl
    0x209d652: mov    rax,QWORD PTR [rsp+0x10]
    0x209d657: lea    eax,[rax+rcx*2]
    0x209d65a: add    eax,0x1
    0x209d65d: mov    QWORD PTR [rsp+0x10],rax
    0x209d662: jmp    209d670
    0x209d664: add    DWORD PTR [rsp+0x8],0x1
    0x209d669: nop    DWORD PTR [rax+0x0]
    0x209d670: add    r15d,0x1
    0x209d674: cmp    ebp,r15d
    0x209d677: jne    209d570
    0x209d67d: lea    rbx,[rsp+0x18]
    0x209d682: mov    rdi,rbx
    0x209d685: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209d68a: mov    rdi,rbx
    0x209d68d: lea    rsi,[rsp+0x28]
    0x209d692: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209d697: test   al,al
    0x209d699: jne    209d550
    0x209d69f: mov    ecx,DWORD PTR [rsp+0xc]
    0x209d6a3: mov    edx,DWORD PTR [rsp+0x8]
    0x209d6a7: cmp    ecx,edx
    0x209d6a9: mov    rax,QWORD PTR [rsp+0x10]
    0x209d6ae: jle    209d6c2
    0x209d6b0: cmp    ecx,eax
    0x209d6b2: jle    209d6c2
    0x209d6b4: mov    rax,QWORD PTR [rsp+0x20]
    0x209d6b9: mov    DWORD PTR [rax+0x20],0xa220944
    0x209d6c0: jmp    209d6db
    0x209d6c2: cmp    edx,eax
    0x209d6c4: mov    rax,QWORD PTR [rsp+0x20]
    0x209d6c9: jle    209d6d4
    0x209d6cb: mov    DWORD PTR [rax+0x20],0xe9115439
    0x209d6d2: jmp    209d6db
    0x209d6d4: mov    DWORD PTR [rax+0x20],0x235559c3
    0x209d6db: cmp    DWORD PTR [rax+0x20],0xffffffff
    0x209d6df: setne  al
    0x209d6e2: add    rsp,0x48
    0x209d6e6: pop    rbx
    0x209d6e7: pop    r12
    0x209d6e9: pop    r13
    0x209d6eb: pop    r14
    0x209d6ed: pop    r15
    0x209d6ef: pop    rbp
    0x209d6f0: ret
    */
    xp2::unimplemented(0x209d4c0);
}

// XP2 pending 0x209d700
bool CongressSupport::Government(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209d700: push   rbp
    0x209d701: push   r15
    0x209d703: push   r14
    0x209d705: push   r13
    0x209d707: push   r12
    0x209d709: push   rbx
    0x209d70a: sub    rsp,0x38
    0x209d70e: mov    r15,rcx
    0x209d711: mov    r14,rsi
    0x209d714: cmp    edx,0x2
    0x209d717: je     209d73b
    0x209d719: cmp    edx,0x1
    0x209d71c: jne    209d8e5
    0x209d722: mov    rdi,r14
    0x209d725: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x209d72a: mov    rdi,rax
    0x209d72d: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x209d732: mov    DWORD PTR [r15+0x28],eax
    0x209d736: jmp    209d8e5
    0x209d73b: mov    rdi,r14
    0x209d73e: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x209d743: mov    rdi,rax
    0x209d746: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x209d74b: mov    DWORD PTR [rsp+0x8],eax
    0x209d74f: lea    rbx,[rsp+0x18]
    0x209d754: mov    rdi,rbx
    0x209d757: call   1fb2200 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::IndexList()@plt>
    0x209d75c: mov    DWORD PTR [rsp+0xc],0x0
    0x209d764: lea    rsi,[rsp+0xc]
    0x209d769: mov    rdi,rbx
    0x209d76c: call   1e363d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::Reset(int const&)@plt>
    0x209d771: mov    QWORD PTR [rsp+0x10],r15
    0x209d776: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209d77b: mov    rdi,rax
    0x209d77e: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x209d783: mov    rbx,rax
    0x209d786: mov    rdi,rbx
    0x209d789: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209d78e: mov    rbp,rax
    0x209d791: mov    rdi,rbx
    0x209d794: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209d799: mov    r12,rax
    0x209d79c: cmp    rbp,r12
    0x209d79f: je     209d85d
    0x209d7a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209d7b0: mov    r13,QWORD PTR [rbp+0x0]
    0x209d7b4: cmp    r13,r14
    0x209d7b7: je     209d850
    0x209d7bd: mov    rdi,r14
    0x209d7c0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209d7c5: mov    rbx,rax
    0x209d7c8: mov    rdi,r13
    0x209d7cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209d7d0: mov    rdi,rbx
    0x209d7d3: mov    esi,eax
    0x209d7d5: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x209d7da: test   al,al
    0x209d7dc: jne    209d850
    0x209d7de: mov    rdi,r13
    0x209d7e1: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x209d7e6: mov    rdi,rax
    0x209d7e9: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x209d7ee: cmp    eax,DWORD PTR [rsp+0x8]
    0x209d7f2: je     209d850
    0x209d7f4: mov    rdi,r14
    0x209d7f7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209d7fc: mov    rbx,rax
    0x209d7ff: mov    rdi,r13
    0x209d802: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209d807: mov    rdi,rbx
    0x209d80a: mov    esi,eax
    0x209d80c: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x209d811: mov    r15d,eax
    0x209d814: mov    rdi,r13
    0x209d817: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x209d81c: mov    rdi,rax
    0x209d81f: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x209d824: cmp    eax,0xffffffff
    0x209d827: je     209d850
    0x209d829: mov    rdi,r13
    0x209d82c: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x209d831: mov    rdi,rax
    0x209d834: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x209d839: movzx  ebx,r15b
    0x209d83d: add    ebx,0x1
    0x209d840: lea    rdi,[rsp+0x18]
    0x209d845: mov    esi,eax
    0x209d847: call   1f2e7f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::operator[](int)@plt>
    0x209d84c: add    DWORD PTR [rax],ebx
    0x209d84e: xchg   ax,ax
    0x209d850: add    rbp,0x8
    0x209d854: cmp    r12,rbp
    0x209d857: jne    209d7b0
    0x209d85d: lea    rbp,[rsp+0x18]
    0x209d862: mov    rdi,rbp
    0x209d865: call   1e9a740 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::begin()@plt>
    0x209d86a: mov    rbx,rax
    0x209d86d: mov    rdi,rbp
    0x209d870: call   1fa13f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::end()@plt>
    0x209d875: mov    rcx,rax
    0x209d878: cmp    rbx,rcx
    0x209d87b: je     209d8aa
    0x209d87d: mov    rsi,rbx
    0x209d880: add    rsi,0x4
    0x209d884: cmp    rsi,rcx
    0x209d887: mov    r15,QWORD PTR [rsp+0x10]
    0x209d88c: je     209d8b4
    0x209d88e: xchg   ax,ax
    0x209d890: mov    eax,DWORD PTR [rbx]
    0x209d892: mov    rbp,rsi
    0x209d895: cmp    eax,DWORD PTR [rsi]
    0x209d897: jl     209d89c
    0x209d899: mov    rbp,rbx
    0x209d89c: add    rsi,0x4
    0x209d8a0: mov    rbx,rbp
    0x209d8a3: cmp    rcx,rsi
    0x209d8a6: jne    209d890
    0x209d8a8: jmp    209d8b7
    0x209d8aa: mov    rbp,rbx
    0x209d8ad: mov    r15,QWORD PTR [rsp+0x10]
    0x209d8b2: jmp    209d8b7
    0x209d8b4: mov    rbp,rbx
    0x209d8b7: lea    rdi,[rsp+0x18]
    0x209d8bc: call   1fa13f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::end()@plt>
    0x209d8c1: cmp    rbp,rax
    0x209d8c4: je     209d8db
    0x209d8c6: lea    rdi,[rsp+0x18]
    0x209d8cb: call   1e9a740 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::begin()@plt>
    0x209d8d0: sub    rbp,rax
    0x209d8d3: shr    rbp,0x2
    0x209d8d7: mov    DWORD PTR [r15+0x28],ebp
    0x209d8db: lea    rdi,[rsp+0x18]
    0x209d8e0: call   1ead190 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::~IndexList()@plt>
    0x209d8e5: cmp    DWORD PTR [r15+0x28],0xffffffff
    0x209d8ea: setne  al
    0x209d8ed: add    rsp,0x38
    0x209d8f1: pop    rbx
    0x209d8f2: pop    r12
    0x209d8f4: pop    r13
    0x209d8f6: pop    r14
    0x209d8f8: pop    r15
    0x209d8fa: pop    rbp
    0x209d8fb: ret
    0x209d8fc: jmp    209d902
    0x209d8fe: jmp    209d902
    0x209d900: jmp    209d902
    0x209d902: mov    rbx,rax
    0x209d905: lea    rdi,[rsp+0x18]
    0x209d90a: call   1ead190 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>::~IndexList()@plt>
    0x209d90f: mov    rdi,rbx
    0x209d912: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209d700);
}

// XP2 pending 0x209d920
bool CongressSupport::GreatPersonClass(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209d920: push   rbp
    0x209d921: push   r15
    0x209d923: push   r14
    0x209d925: push   r13
    0x209d927: push   r12
    0x209d929: push   rbx
    0x209d92a: sub    rsp,0x18
    0x209d92e: mov    r15,rsi
    0x209d931: mov    QWORD PTR [rsp+0x8],rcx
    0x209d936: mov    DWORD PTR [rcx+0x6c],0xffffffff
    0x209d93d: mov    rdi,rsp
    0x209d940: xor    esi,esi
    0x209d942: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209d947: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x209d94c: mov    rbp,rax
    0x209d94f: mov    rdi,rbp
    0x209d952: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x209d957: mov    rbx,rax
    0x209d95a: mov    rdi,rbp
    0x209d95d: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x209d962: mov    r12,rax
    0x209d965: cmp    rbx,r12
    0x209d968: je     209d9cd
    0x209d96a: lea    r13,[rsp+0x10]
    0x209d96f: mov    rbp,rsp
    0x209d972: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209d980: mov    rdi,QWORD PTR [rbx]
    0x209d983: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x209d988: mov    r14d,eax
    0x209d98b: mov    rdi,r15
    0x209d98e: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x209d993: mov    rdi,r13
    0x209d996: mov    rsi,rax
    0x209d999: mov    edx,r14d
    0x209d99c: call   1edc540 <GameCore::Player::GreatPeoplePoints::GetCachedPointsPerTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x209d9a1: mov    rdi,r13
    0x209d9a4: mov    rsi,rbp
    0x209d9a7: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209d9ac: test   al,al
    0x209d9ae: je     209d9c4
    0x209d9b0: mov    rdi,rbp
    0x209d9b3: mov    rsi,r13
    0x209d9b6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209d9bb: mov    rax,QWORD PTR [rsp+0x8]
    0x209d9c0: mov    DWORD PTR [rax+0x6c],r14d
    0x209d9c4: add    rbx,0x8
    0x209d9c8: cmp    r12,rbx
    0x209d9cb: jne    209d980
    0x209d9cd: mov    rax,QWORD PTR [rsp+0x8]
    0x209d9d2: cmp    DWORD PTR [rax+0x6c],0xffffffff
    0x209d9d6: setne  al
    0x209d9d9: add    rsp,0x18
    0x209d9dd: pop    rbx
    0x209d9de: pop    r12
    0x209d9e0: pop    r13
    0x209d9e2: pop    r14
    0x209d9e4: pop    r15
    0x209d9e6: pop    rbp
    0x209d9e7: ret
    */
    xp2::unimplemented(0x209d920);
}

// XP2 pending 0x209d9f0
bool CongressSupport::GreatPersonPatronage(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209d9f0: push   rbp
    0x209d9f1: push   r15
    0x209d9f3: push   r14
    0x209d9f5: push   r13
    0x209d9f7: push   r12
    0x209d9f9: push   rbx
    0x209d9fa: sub    rsp,0x88
    0x209da01: mov    ebx,edx
    0x209da03: mov    r15,rsi
    0x209da06: mov    QWORD PTR [rsp+0x68],rcx
    0x209da0b: mov    DWORD PTR [rcx+0x6c],0xffffffff
    0x209da12: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x209da17: mov    r12,rax
    0x209da1a: cmp    ebx,0x2
    0x209da1d: mov    QWORD PTR [rsp+0x58],r15
    0x209da22: mov    QWORD PTR [rsp+0x60],r12
    0x209da27: je     209dc04
    0x209da2d: cmp    ebx,0x1
    0x209da30: mov    ecx,0xffffffff
    0x209da35: jne    209df96
    0x209da3b: lea    rdi,[rsp+0x20]
    0x209da40: xor    esi,esi
    0x209da42: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209da47: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x209da4c: mov    rbx,rax
    0x209da4f: mov    rdi,rbx
    0x209da52: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x209da57: mov    rbp,rax
    0x209da5a: mov    rdi,rbx
    0x209da5d: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x209da62: mov    QWORD PTR [rsp+0x48],rax
    0x209da67: cmp    rbp,rax
    0x209da6a: je     209df81
    0x209da70: mov    rbx,r12
    0x209da73: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x209da7b: mov    DWORD PTR [rsp+0x14],0x0
    0x209da83: lea    r13,[rsp+0x38]
    0x209da88: lea    r14,[rsp+0x40]
    0x209da8d: nop    DWORD PTR [rax]
    0x209da90: mov    rdi,QWORD PTR [rbp+0x0]
    0x209da94: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x209da99: mov    r12d,eax
    0x209da9c: mov    rdi,rbx
    0x209da9f: mov    esi,r12d
    0x209daa2: call   1fb9128 <GameCore::Game::GreatPeople::IsClassAvailable(GameCore::GreatPersonClassTypes) const@plt>
    0x209daa7: test   al,al
    0x209daa9: je     209dbf0
    0x209daaf: mov    QWORD PTR [rsp+0x50],rbp
    0x209dab4: mov    rdi,r15
    0x209dab7: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x209dabc: lea    rdi,[rsp+0x28]
    0x209dac1: mov    rsi,rax
    0x209dac4: mov    DWORD PTR [rsp+0x10],r12d
    0x209dac9: mov    edx,r12d
    0x209dacc: call   1edc540 <GameCore::Player::GreatPeoplePoints::GetCachedPointsPerTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x209dad1: xor    esi,esi
    0x209dad3: lea    rdi,[rsp+0x18]
    0x209dad8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209dadd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209dae2: mov    rdi,rax
    0x209dae5: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x209daea: mov    rbp,rax
    0x209daed: mov    rdi,rbp
    0x209daf0: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209daf5: mov    rbx,rax
    0x209daf8: mov    rdi,rbp
    0x209dafb: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209db00: mov    r12,rax
    0x209db03: mov    r15b,0x1
    0x209db06: cmp    rbx,r12
    0x209db09: je     209db9e
    0x209db0f: nop
    0x209db10: mov    rdi,QWORD PTR [rbx]
    0x209db13: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209db18: mov    ebp,eax
    0x209db1a: mov    rdi,QWORD PTR [rsp+0x58]
    0x209db1f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209db24: cmp    ebp,eax
    0x209db26: je     209db91
    0x209db28: mov    rdi,QWORD PTR [rbx]
    0x209db2b: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x209db30: mov    rdi,r13
    0x209db33: mov    rsi,rax
    0x209db36: mov    edx,DWORD PTR [rsp+0x10]
    0x209db3a: call   1edc540 <GameCore::Player::GreatPeoplePoints::GetCachedPointsPerTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x209db3f: mov    rdi,r14
    0x209db42: lea    rsi,[rsp+0x28]
    0x209db47: mov    rdx,r13
    0x209db4a: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x209db4f: lea    rbp,[rsp+0x18]
    0x209db54: mov    rdi,rbp
    0x209db57: mov    rsi,r14
    0x209db5a: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209db5f: test   al,al
    0x209db61: mov    rsi,rbp
    0x209db64: cmovne rsi,r14
    0x209db68: mov    rdi,rbp
    0x209db6b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209db70: xor    ebp,ebp
    0x209db72: xor    esi,esi
    0x209db74: mov    rdi,r13
    0x209db77: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209db7c: mov    rdi,r14
    0x209db7f: mov    rsi,r13
    0x209db82: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209db87: test   al,al
    0x209db89: jne    209db8e
    0x209db8b: mov    ebp,r15d
    0x209db8e: mov    r15d,ebp
    0x209db91: add    rbx,0x8
    0x209db95: cmp    r12,rbx
    0x209db98: jne    209db10
    0x209db9e: lea    rdi,[rsp+0x18]
    0x209dba3: lea    rsi,[rsp+0x20]
    0x209dba8: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209dbad: test   al,al
    0x209dbaf: mov    rbx,QWORD PTR [rsp+0x60]
    0x209dbb4: mov    rbp,QWORD PTR [rsp+0x50]
    0x209dbb9: jne    209dbc9
    0x209dbbb: test   BYTE PTR [rsp+0x14],0x1
    0x209dbc0: jne    209dbeb
    0x209dbc2: mov    eax,r15d
    0x209dbc5: and    al,0x1
    0x209dbc7: je     209dbeb
    0x209dbc9: lea    rdi,[rsp+0x20]
    0x209dbce: lea    rsi,[rsp+0x18]
    0x209dbd3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209dbd8: and    r15b,0x1
    0x209dbdc: mov    eax,r15d
    0x209dbdf: mov    DWORD PTR [rsp+0x14],eax
    0x209dbe3: mov    eax,DWORD PTR [rsp+0x10]
    0x209dbe7: mov    DWORD PTR [rsp+0xc],eax
    0x209dbeb: mov    r15,QWORD PTR [rsp+0x58]
    0x209dbf0: add    rbp,0x8
    0x209dbf4: cmp    rbp,QWORD PTR [rsp+0x48]
    0x209dbf9: jne    209da90
    0x209dbff: jmp    209df89
    0x209dc04: lea    rdi,[rsp+0x20]
    0x209dc09: xor    esi,esi
    0x209dc0b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209dc10: lea    rdi,[rsp+0x28]
    0x209dc15: xor    esi,esi
    0x209dc17: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209dc1c: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x209dc21: mov    QWORD PTR [rsp+0x48],rax
    0x209dc26: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x209dc2b: mov    r14,rax
    0x209dc2e: mov    rdi,r14
    0x209dc31: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x209dc36: mov    rbx,rax
    0x209dc39: mov    rdi,r14
    0x209dc3c: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x209dc41: mov    r14,rax
    0x209dc44: cmp    rbx,r14
    0x209dc47: je     209df8f
    0x209dc4d: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x209dc55: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x209dc5d: mov    QWORD PTR [rsp+0x70],r14
    0x209dc62: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209dc70: mov    rdi,QWORD PTR [rbx]
    0x209dc73: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x209dc78: mov    ebp,eax
    0x209dc7a: mov    rdi,r12
    0x209dc7d: mov    esi,ebp
    0x209dc7f: call   1fb9128 <GameCore::Game::GreatPeople::IsClassAvailable(GameCore::GreatPersonClassTypes) const@plt>
    0x209dc84: test   al,al
    0x209dc86: je     209df65
    0x209dc8c: mov    rdi,QWORD PTR [rsp+0x48]
    0x209dc91: mov    esi,ebp
    0x209dc93: call   1ed34d0 <GameCore::Game::GreatPeople::GetAvailablePersonByClass(GameCore::GreatPersonClassTypes) const@plt>
    0x209dc98: mov    DWORD PTR [rsp+0x50],eax
    0x209dc9c: cmp    eax,0xffffffff
    0x209dc9f: je     209df65
    0x209dca5: mov    rdi,r15
    0x209dca8: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x209dcad: lea    rdi,[rsp+0x18]
    0x209dcb2: mov    rsi,rax
    0x209dcb5: mov    edx,ebp
    0x209dcb7: call   1fb9618 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x209dcbc: mov    rdi,r15
    0x209dcbf: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x209dcc4: lea    rdi,[rsp+0x40]
    0x209dcc9: mov    rsi,rax
    0x209dccc: mov    DWORD PTR [rsp+0x10],ebp
    0x209dcd0: mov    edx,ebp
    0x209dcd2: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x209dcd7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209dcdc: mov    rdi,rax
    0x209dcdf: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x209dce4: mov    r14,rax
    0x209dce7: mov    rdi,r14
    0x209dcea: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209dcef: mov    rbp,rax
    0x209dcf2: mov    rdi,r14
    0x209dcf5: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209dcfa: mov    r14,rax
    0x209dcfd: cmp    rbp,r14
    0x209dd00: mov    QWORD PTR [rsp+0x78],rbx
    0x209dd05: je     209dde0
    0x209dd0b: xor    r12d,r12d
    0x209dd0e: xor    r13d,r13d
    0x209dd11: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209dd20: mov    rdi,QWORD PTR [rbp+0x0]
    0x209dd24: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209dd29: mov    ebx,eax
    0x209dd2b: mov    rdi,r15
    0x209dd2e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209dd33: cmp    ebx,eax
    0x209dd35: je     209dd59
    0x209dd37: mov    rdi,r15
    0x209dd3a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209dd3f: mov    rbx,rax
    0x209dd42: mov    rdi,QWORD PTR [rbp+0x0]
    0x209dd46: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209dd4b: mov    rdi,rbx
    0x209dd4e: mov    esi,eax
    0x209dd50: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x209dd55: test   al,al
    0x209dd57: je     209dd60
    0x209dd59: mov    ebx,r13d
    0x209dd5c: jmp    209ddce
    0x209dd5e: xchg   ax,ax
    0x209dd60: mov    rdi,QWORD PTR [rbp+0x0]
    0x209dd64: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x209dd69: lea    r15,[rsp+0x38]
    0x209dd6e: mov    rdi,r15
    0x209dd71: mov    rsi,rax
    0x209dd74: mov    ebx,DWORD PTR [rsp+0x10]
    0x209dd78: mov    edx,ebx
    0x209dd7a: call   1fb9618 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x209dd7f: mov    rdi,QWORD PTR [rbp+0x0]
    0x209dd83: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x209dd88: lea    rdi,[rsp+0x30]
    0x209dd8d: mov    rsi,rax
    0x209dd90: mov    edx,ebx
    0x209dd92: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x209dd97: mov    rdi,r15
    0x209dd9a: lea    rsi,[rsp+0x18]
    0x209dd9f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209dda4: mov    r15b,0x1
    0x209dda7: mov    bl,0x1
    0x209dda9: test   al,al
    0x209ddab: jne    209ddb0
    0x209ddad: mov    ebx,r13d
    0x209ddb0: lea    rdi,[rsp+0x30]
    0x209ddb5: lea    rsi,[rsp+0x40]
    0x209ddba: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209ddbf: test   al,al
    0x209ddc1: jne    209ddc6
    0x209ddc3: mov    r15d,r12d
    0x209ddc6: mov    r12d,r15d
    0x209ddc9: mov    r15,QWORD PTR [rsp+0x58]
    0x209ddce: add    rbp,0x8
    0x209ddd2: mov    r13d,ebx
    0x209ddd5: cmp    r14,rbp
    0x209ddd8: jne    209dd20
    0x209ddde: jmp    209dde5
    0x209dde0: xor    ebx,ebx
    0x209dde2: xor    r12d,r12d
    0x209dde5: and    bl,r12b
    0x209dde8: test   bl,0x1
    0x209ddeb: je     209df56
    0x209ddf1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209ddf6: mov    rdi,rax
    0x209ddf9: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x209ddfe: mov    rbx,rax
    0x209de01: mov    rdi,rbx
    0x209de04: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209de09: mov    r12,rax
    0x209de0c: mov    rdi,rbx
    0x209de0f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209de14: mov    r14,rax
    0x209de17: cmp    r12,r14
    0x209de1a: jne    209df10
    0x209de20: jmp    209df56
    0x209de25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209de30: mov    rdi,QWORD PTR [r12]
    0x209de34: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209de39: mov    rdi,QWORD PTR [rsp+0x48]
    0x209de3e: mov    esi,eax
    0x209de40: mov    edx,DWORD PTR [rsp+0x50]
    0x209de44: call   1fb9108 <GameCore::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    0x209de49: lea    rbx,[rsp+0x80]
    0x209de51: mov    rdi,rbx
    0x209de54: mov    esi,eax
    0x209de56: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209de5b: mov    rdi,QWORD PTR [r12]
    0x209de5f: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x209de64: lea    r13,[rsp+0x30]
    0x209de69: mov    rdi,r13
    0x209de6c: mov    rsi,rax
    0x209de6f: mov    edx,DWORD PTR [rsp+0x10]
    0x209de73: call   1fb9618 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x209de78: lea    rbp,[rsp+0x38]
    0x209de7d: mov    rdi,rbp
    0x209de80: mov    rsi,rbx
    0x209de83: mov    rdx,r13
    0x209de86: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x209de8b: mov    rdi,r15
    0x209de8e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209de93: mov    rbx,rax
    0x209de96: mov    rdi,QWORD PTR [r12]
    0x209de9a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209de9f: mov    rdi,rbx
    0x209dea2: mov    esi,eax
    0x209dea4: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x209dea9: mov    rdi,rbp
    0x209deac: test   al,al
    0x209deae: je     209dee0
    0x209deb0: lea    rsi,[rsp+0x28]
    0x209deb5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209deba: cmp    DWORD PTR [rsp+0xc],0xffffffff
    0x209debf: je     209dec9
    0x209dec1: test   al,al
    0x209dec3: je     209df4d
    0x209dec9: lea    rdi,[rsp+0x28]
    0x209dece: mov    rsi,rbp
    0x209ded1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209ded6: mov    eax,DWORD PTR [rsp+0x10]
    0x209deda: mov    DWORD PTR [rsp+0xc],eax
    0x209dede: jmp    209df4d
    0x209dee0: lea    rsi,[rsp+0x20]
    0x209dee5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209deea: cmp    DWORD PTR [rsp+0x14],0xffffffff
    0x209deef: je     209def5
    0x209def1: test   al,al
    0x209def3: je     209df4d
    0x209def5: lea    rdi,[rsp+0x20]
    0x209defa: mov    rsi,rbp
    0x209defd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209df02: mov    eax,DWORD PTR [rsp+0x10]
    0x209df06: mov    DWORD PTR [rsp+0x14],eax
    0x209df0a: jmp    209df4d
    0x209df0c: nop    DWORD PTR [rax+0x0]
    0x209df10: mov    rdi,QWORD PTR [r12]
    0x209df14: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209df19: mov    ebx,eax
    0x209df1b: mov    rdi,r15
    0x209df1e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209df23: cmp    ebx,eax
    0x209df25: je     209df4d
    0x209df27: mov    rdi,r15
    0x209df2a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209df2f: mov    rbx,rax
    0x209df32: mov    rdi,QWORD PTR [r12]
    0x209df36: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209df3b: mov    rdi,rbx
    0x209df3e: mov    esi,eax
    0x209df40: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x209df45: test   al,al
    0x209df47: je     209de30
    0x209df4d: add    r12,0x8
    0x209df51: cmp    r14,r12
    0x209df54: jne    209df10
    0x209df56: mov    r12,QWORD PTR [rsp+0x60]
    0x209df5b: mov    rbx,QWORD PTR [rsp+0x78]
    0x209df60: mov    r14,QWORD PTR [rsp+0x70]
    0x209df65: add    rbx,0x8
    0x209df69: cmp    rbx,r14
    0x209df6c: jne    209dc70
    0x209df72: mov    ecx,DWORD PTR [rsp+0xc]
    0x209df76: cmp    ecx,0xffffffff
    0x209df79: mov    eax,DWORD PTR [rsp+0x14]
    0x209df7d: jne    209df96
    0x209df7f: jmp    209df94
    0x209df81: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x209df89: mov    ecx,DWORD PTR [rsp+0xc]
    0x209df8d: jmp    209df96
    0x209df8f: mov    eax,0xffffffff
    0x209df94: mov    ecx,eax
    0x209df96: mov    rax,QWORD PTR [rsp+0x68]
    0x209df9b: mov    DWORD PTR [rax+0x6c],ecx
    0x209df9e: cmp    ecx,0xffffffff
    0x209dfa1: setne  al
    0x209dfa4: add    rsp,0x88
    0x209dfab: pop    rbx
    0x209dfac: pop    r12
    0x209dfae: pop    r13
    0x209dfb0: pop    r14
    0x209dfb2: pop    r15
    0x209dfb4: pop    rbp
    0x209dfb5: ret
    */
    xp2::unimplemented(0x209d9f0);
}

// XP2 pending 0x209dfc0
bool CongressSupport::GreatWorkObjectType(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209dfc0: push   rbp
    0x209dfc1: push   r15
    0x209dfc3: push   r14
    0x209dfc5: push   r13
    0x209dfc7: push   r12
    0x209dfc9: push   rbx
    0x209dfca: sub    rsp,0x48
    0x209dfce: mov    r12,rcx
    0x209dfd1: mov    r14d,edx
    0x209dfd4: mov    rbp,rsi
    0x209dfd7: mov    DWORD PTR [r12+0x30],0xffffffff
    0x209dfe0: lea    rdi,[rsp+0x30]
    0x209dfe5: lea    rsi,[rsp+0x10]
    0x209dfea: call   1ec8510 <std::__1::__tree<std::__1::__value_type<GameCore::GreatWorkObjectTypes, int>, std::__1::__map_value_compare<GameCore::GreatWorkObjectTypes, std::__1::__value_type<GameCore::GreatWorkObjectTypes, int>, std::__1::less<GameCore::GreatWorkObjectTypes>, true>, std::__1::allocator<std::__1::__value_type<GameCore::GreatWorkObjectTypes, int> > >::__tree(std::__1::__map_value_compare<GameCore::GreatWorkObjectTypes, std::__1::__value_type<GameCore::GreatWorkObjectTypes, int>, std::__1::less<GameCore::GreatWorkObjectTypes>, true> const&)@plt>
    0x209dfef: mov    rdi,rbp
    0x209dff2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209dff7: mov    rbp,rax
    0x209dffa: mov    rdi,rbp
    0x209dffd: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209e002: mov    QWORD PTR [rsp+0x10],rax
    0x209e007: mov    rdi,rbp
    0x209e00a: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209e00f: mov    QWORD PTR [rsp+0x20],rax
    0x209e014: lea    rdi,[rsp+0x10]
    0x209e019: lea    rsi,[rsp+0x20]
    0x209e01e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209e023: test   al,al
    0x209e025: je     209e0e3
    0x209e02b: lea    rbx,[rsp+0x10]
    0x209e030: lea    rbp,[rsp+0x30]
    0x209e035: mov    QWORD PTR [rsp+0x28],r12
    0x209e03a: mov    DWORD PTR [rsp+0x1c],r14d
    0x209e03f: mov    r13,rbp
    0x209e042: mov    rdi,rbx
    0x209e045: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209e04a: mov    r15,rax
    0x209e04d: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x209e052: mov    rbp,rax
    0x209e055: mov    rdi,rbp
    0x209e058: call   1e93760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::begin() const@plt>
    0x209e05d: mov    r14,rax
    0x209e060: mov    rdi,rbp
    0x209e063: call   1e7ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::end() const@plt>
    0x209e068: mov    r12,rax
    0x209e06b: cmp    r14,r12
    0x209e06e: mov    rbp,r13
    0x209e071: je     209e0bc
    0x209e073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209e080: mov    rdi,QWORD PTR [r14]
    0x209e083: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x209e088: mov    DWORD PTR [rsp+0xc],eax
    0x209e08c: mov    rdi,r15
    0x209e08f: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x209e094: mov    esi,DWORD PTR [rsp+0xc]
    0x209e098: mov    rdi,rax
    0x209e09b: call   1ea78c0 <GameCore::City::Buildings::GetNumGreatWorks(GameCore::GreatWorkObjectTypes) const@plt>
    0x209e0a0: mov    r13d,eax
    0x209e0a3: mov    rdi,rbp
    0x209e0a6: lea    rsi,[rsp+0xc]
    0x209e0ab: call   1ea5bd0 <std::__1::map<GameCore::GreatWorkObjectTypes, int, std::__1::less<GameCore::GreatWorkObjectTypes>, std::__1::allocator<std::__1::pair<GameCore::GreatWorkObjectTypes const, int> > >::operator[](GameCore::GreatWorkObjectTypes const&)@plt>
    0x209e0b0: add    DWORD PTR [rax],r13d
    0x209e0b3: add    r14,0x8
    0x209e0b7: cmp    r12,r14
    0x209e0ba: jne    209e080
    0x209e0bc: mov    rdi,rbx
    0x209e0bf: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209e0c4: mov    rdi,rbx
    0x209e0c7: lea    rsi,[rsp+0x20]
    0x209e0cc: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209e0d1: test   al,al
    0x209e0d3: mov    r14d,DWORD PTR [rsp+0x1c]
    0x209e0d8: mov    r12,QWORD PTR [rsp+0x28]
    0x209e0dd: jne    209e03f
    0x209e0e3: mov    rcx,QWORD PTR [rsp+0x30]
    0x209e0e8: lea    rax,[rsp+0x38]
    0x209e0ed: cmp    r14d,0x1
    0x209e0f1: jne    209e16a
    0x209e0f3: cmp    rcx,rax
    0x209e0f6: je     209e1d8
    0x209e0fc: mov    edx,0xffffffff
    0x209e101: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209e110: cmp    DWORD PTR [rcx+0x20],edx
    0x209e113: jle    209e120
    0x209e115: mov    edx,DWORD PTR [rcx+0x1c]
    0x209e118: mov    DWORD PTR [r12+0x30],edx
    0x209e11d: mov    edx,DWORD PTR [rcx+0x20]
    0x209e120: mov    rdi,QWORD PTR [rcx+0x8]
    0x209e124: test   rdi,rdi
    0x209e127: je     209e140
    0x209e129: nop    DWORD PTR [rax+0x0]
    0x209e130: mov    rsi,rdi
    0x209e133: mov    rdi,QWORD PTR [rsi]
    0x209e136: test   rdi,rdi
    0x209e139: jne    209e130
    0x209e13b: jmp    209e160
    0x209e13d: nop    DWORD PTR [rax]
    0x209e140: mov    rsi,QWORD PTR [rcx+0x10]
    0x209e144: cmp    QWORD PTR [rsi],rcx
    0x209e147: je     209e160
    0x209e149: add    rcx,0x10
    0x209e14d: nop    DWORD PTR [rax]
    0x209e150: mov    rcx,QWORD PTR [rcx]
    0x209e153: mov    rsi,QWORD PTR [rcx+0x10]
    0x209e157: cmp    QWORD PTR [rsi],rcx
    0x209e15a: lea    rcx,[rcx+0x10]
    0x209e15e: jne    209e150
    0x209e160: mov    rcx,rsi
    0x209e163: cmp    rsi,rax
    0x209e166: jne    209e110
    0x209e168: jmp    209e1d8
    0x209e16a: cmp    rcx,rax
    0x209e16d: je     209e1d8
    0x209e16f: mov    edx,0x7fffffff
    0x209e174: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209e180: cmp    DWORD PTR [rcx+0x20],edx
    0x209e183: jge    209e190
    0x209e185: mov    edx,DWORD PTR [rcx+0x1c]
    0x209e188: mov    DWORD PTR [r12+0x30],edx
    0x209e18d: mov    edx,DWORD PTR [rcx+0x20]
    0x209e190: mov    rdi,QWORD PTR [rcx+0x8]
    0x209e194: test   rdi,rdi
    0x209e197: je     209e1b0
    0x209e199: nop    DWORD PTR [rax+0x0]
    0x209e1a0: mov    rsi,rdi
    0x209e1a3: mov    rdi,QWORD PTR [rsi]
    0x209e1a6: test   rdi,rdi
    0x209e1a9: jne    209e1a0
    0x209e1ab: jmp    209e1d0
    0x209e1ad: nop    DWORD PTR [rax]
    0x209e1b0: mov    rsi,QWORD PTR [rcx+0x10]
    0x209e1b4: cmp    QWORD PTR [rsi],rcx
    0x209e1b7: je     209e1d0
    0x209e1b9: add    rcx,0x10
    0x209e1bd: nop    DWORD PTR [rax]
    0x209e1c0: mov    rcx,QWORD PTR [rcx]
    0x209e1c3: mov    rsi,QWORD PTR [rcx+0x10]
    0x209e1c7: cmp    QWORD PTR [rsi],rcx
    0x209e1ca: lea    rcx,[rcx+0x10]
    0x209e1ce: jne    209e1c0
    0x209e1d0: mov    rcx,rsi
    0x209e1d3: cmp    rsi,rax
    0x209e1d6: jne    209e180
    0x209e1d8: cmp    DWORD PTR [r12+0x30],0xffffffff
    0x209e1de: setne  bl
    0x209e1e1: lea    rdi,[rsp+0x30]
    0x209e1e6: call   1e817e0 <std::__1::map<GameCore::GreatWorkObjectTypes, int, std::__1::less<GameCore::GreatWorkObjectTypes>, std::__1::allocator<std::__1::pair<GameCore::GreatWorkObjectTypes const, int> > >::~map()@plt>
    0x209e1eb: mov    eax,ebx
    0x209e1ed: add    rsp,0x48
    0x209e1f1: pop    rbx
    0x209e1f2: pop    r12
    0x209e1f4: pop    r13
    0x209e1f6: pop    r14
    0x209e1f8: pop    r15
    0x209e1fa: pop    rbp
    0x209e1fb: ret
    0x209e1fc: jmp    209e202
    0x209e1fe: jmp    209e202
    0x209e200: jmp    209e202
    0x209e202: mov    rbx,rax
    0x209e205: lea    rdi,[rsp+0x30]
    0x209e20a: call   1e817e0 <std::__1::map<GameCore::GreatWorkObjectTypes, int, std::__1::less<GameCore::GreatWorkObjectTypes>, std::__1::allocator<std::__1::pair<GameCore::GreatWorkObjectTypes const, int> > >::~map()@plt>
    0x209e20f: mov    rdi,rbx
    0x209e212: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209dfc0);
}

// XP2 pending 0x209e220
bool CongressSupport::GrievancesType(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209e220: push   rbp
    0x209e221: push   r15
    0x209e223: push   r14
    0x209e225: push   r13
    0x209e227: push   r12
    0x209e229: push   rbx
    0x209e22a: push   rax
    0x209e22b: mov    QWORD PTR [rsp],rcx
    0x209e22f: mov    r15,rsi
    0x209e232: cmp    edx,0x2
    0x209e235: je     209e2db
    0x209e23b: cmp    edx,0x1
    0x209e23e: jne    209e2ea
    0x209e244: mov    rdi,r15
    0x209e247: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209e24c: mov    r12,rax
    0x209e24f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209e254: mov    rdi,rax
    0x209e257: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x209e25c: mov    rbp,rax
    0x209e25f: mov    rdi,rbp
    0x209e262: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209e267: mov    rbx,rax
    0x209e26a: mov    rdi,rbp
    0x209e26d: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209e272: mov    r13,rax
    0x209e275: cmp    rbx,r13
    0x209e278: je     209e2ea
    0x209e27a: xor    r14d,r14d
    0x209e27d: nop    DWORD PTR [rax]
    0x209e280: mov    ebp,DWORD PTR [rbx]
    0x209e282: mov    rdi,r15
    0x209e285: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209e28a: cmp    ebp,eax
    0x209e28c: je     209e2d0
    0x209e28e: mov    rdi,r12
    0x209e291: mov    esi,ebp
    0x209e293: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x209e298: test   al,al
    0x209e29a: jne    209e2aa
    0x209e29c: mov    rdi,r12
    0x209e29f: mov    esi,ebp
    0x209e2a1: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x209e2a6: test   al,al
    0x209e2a8: je     209e2d0
    0x209e2aa: mov    rdi,r12
    0x209e2ad: mov    esi,ebp
    0x209e2af: call   1f5a4f0 <GameCore::Player::Diplomacy::GetGrievancesFromPlayer(GameCore::PlayerTypes) const@plt>
    0x209e2b4: cmp    eax,r14d
    0x209e2b7: jle    209e2d0
    0x209e2b9: mov    rcx,QWORD PTR [rsp]
    0x209e2bd: mov    DWORD PTR [rcx+0x40],ebp
    0x209e2c0: mov    r14d,eax
    0x209e2c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209e2d0: add    rbx,0x4
    0x209e2d4: cmp    r13,rbx
    0x209e2d7: jne    209e280
    0x209e2d9: jmp    209e2ea
    0x209e2db: mov    rdi,r15
    0x209e2de: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209e2e3: mov    rcx,QWORD PTR [rsp]
    0x209e2e7: mov    DWORD PTR [rcx+0x40],eax
    0x209e2ea: mov    rax,QWORD PTR [rsp]
    0x209e2ee: cmp    DWORD PTR [rax+0x40],0xffffffff
    0x209e2f2: setne  al
    0x209e2f5: add    rsp,0x8
    0x209e2f9: pop    rbx
    0x209e2fa: pop    r12
    0x209e2fc: pop    r13
    0x209e2fe: pop    r14
    0x209e300: pop    r15
    0x209e302: pop    rbp
    0x209e303: ret
    */
    xp2::unimplemented(0x209e220);
}

// XP2 pending 0x209e310
bool CongressSupport::MigrationTarget(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209e310: push   rbp
    0x209e311: push   r15
    0x209e313: push   r14
    0x209e315: push   r13
    0x209e317: push   r12
    0x209e319: push   rbx
    0x209e31a: sub    rsp,0x18
    0x209e31e: mov    QWORD PTR [rsp+0x8],rcx
    0x209e323: mov    r12,rsi
    0x209e326: cmp    edx,0x2
    0x209e329: je     209e422
    0x209e32f: cmp    edx,0x1
    0x209e332: jne    209e443
    0x209e338: mov    rsi,r12
    0x209e33b: call   1ec6070 <GameCore::AI::CongressSupport::GetNumCitiesWithLoyaltyIssues(GameCore::Player::Instance const&) const@plt>
    0x209e340: test   eax,eax
    0x209e342: jg     209e368
    0x209e344: mov    rsi,r12
    0x209e347: call   1f90a10 <GameCore::AI::CongressSupport::GetNumCitiesWithHousingRoom(GameCore::Player::Instance const&) const@plt>
    0x209e34c: mov    ebx,eax
    0x209e34e: add    ebx,ebx
    0x209e350: mov    rdi,r12
    0x209e353: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209e358: mov    rdi,rax
    0x209e35b: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x209e360: cmp    ebx,eax
    0x209e362: jg     209e42e
    0x209e368: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x209e36d: mov    rdi,rax
    0x209e370: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x209e375: mov    rbx,rax
    0x209e378: mov    rdi,rbx
    0x209e37b: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209e380: mov    rbp,rax
    0x209e383: mov    rdi,rbx
    0x209e386: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209e38b: mov    rcx,rax
    0x209e38e: mov    al,0x1
    0x209e390: mov    QWORD PTR [rsp+0x10],rcx
    0x209e395: cmp    rbp,rcx
    0x209e398: je     209e4db
    0x209e39e: mov    r13,r12
    0x209e3a1: mov    r12d,0xffffd8f0
    0x209e3a7: nop    WORD PTR [rax+rax*1+0x0]
    0x209e3b0: mov    ebx,DWORD PTR [rbp+0x0]
    0x209e3b3: mov    edi,ebx
    0x209e3b5: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x209e3ba: mov    r15,rax
    0x209e3bd: mov    rdi,r13
    0x209e3c0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209e3c5: mov    rdi,rax
    0x209e3c8: mov    esi,ebx
    0x209e3ca: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x209e3cf: test   al,al
    0x209e3d1: jne    209e3e9
    0x209e3d3: mov    rdi,r13
    0x209e3d6: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209e3db: mov    rdi,rax
    0x209e3de: mov    esi,ebx
    0x209e3e0: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x209e3e5: test   al,al
    0x209e3e7: je     209e412
    0x209e3e9: mov    rsi,r15
    0x209e3ec: call   1f90a10 <GameCore::AI::CongressSupport::GetNumCitiesWithHousingRoom(GameCore::Player::Instance const&) const@plt>
    0x209e3f1: mov    r14d,eax
    0x209e3f4: mov    rsi,r15
    0x209e3f7: call   1ec6070 <GameCore::AI::CongressSupport::GetNumCitiesWithLoyaltyIssues(GameCore::Player::Instance const&) const@plt>
    0x209e3fc: lea    eax,[rax+rax*2]
    0x209e3ff: sub    r14d,eax
    0x209e402: cmp    r14d,r12d
    0x209e405: jle    209e412
    0x209e407: mov    rax,QWORD PTR [rsp+0x8]
    0x209e40c: mov    DWORD PTR [rax+0x40],ebx
    0x209e40f: mov    r12d,r14d
    0x209e412: add    rbp,0x4
    0x209e416: cmp    QWORD PTR [rsp+0x10],rbp
    0x209e41b: jne    209e3b0
    0x209e41d: jmp    209e4d9
    0x209e422: mov    rsi,r12
    0x209e425: call   1ec6070 <GameCore::AI::CongressSupport::GetNumCitiesWithLoyaltyIssues(GameCore::Player::Instance const&) const@plt>
    0x209e42a: test   eax,eax
    0x209e42c: jle    209e44a
    0x209e42e: mov    rdi,r12
    0x209e431: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209e436: mov    rcx,QWORD PTR [rsp+0x8]
    0x209e43b: mov    DWORD PTR [rcx+0x40],eax
    0x209e43e: jmp    209e4d9
    0x209e443: xor    eax,eax
    0x209e445: jmp    209e4db
    0x209e44a: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x209e44f: mov    rdi,rax
    0x209e452: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x209e457: mov    rbp,rax
    0x209e45a: mov    rdi,rbp
    0x209e45d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209e462: mov    rbx,rax
    0x209e465: mov    rdi,rbp
    0x209e468: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209e46d: mov    r13,rax
    0x209e470: mov    al,0x1
    0x209e472: cmp    rbx,r13
    0x209e475: je     209e4db
    0x209e477: mov    r14d,0xffffd8f0
    0x209e47d: nop    DWORD PTR [rax]
    0x209e480: mov    ebp,DWORD PTR [rbx]
    0x209e482: mov    edi,ebp
    0x209e484: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x209e489: mov    r15,rax
    0x209e48c: mov    rdi,r12
    0x209e48f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209e494: mov    rdi,rax
    0x209e497: mov    esi,ebp
    0x209e499: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x209e49e: test   al,al
    0x209e4a0: jne    209e4b8
    0x209e4a2: mov    rdi,r12
    0x209e4a5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209e4aa: mov    rdi,rax
    0x209e4ad: mov    esi,ebp
    0x209e4af: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x209e4b4: test   al,al
    0x209e4b6: je     209e4d0
    0x209e4b8: mov    rsi,r15
    0x209e4bb: call   1ec6070 <GameCore::AI::CongressSupport::GetNumCitiesWithLoyaltyIssues(GameCore::Player::Instance const&) const@plt>
    0x209e4c0: cmp    eax,r14d
    0x209e4c3: jle    209e4d0
    0x209e4c5: mov    rcx,QWORD PTR [rsp+0x8]
    0x209e4ca: mov    DWORD PTR [rcx+0x40],ebp
    0x209e4cd: mov    r14d,eax
    0x209e4d0: add    rbx,0x4
    0x209e4d4: cmp    r13,rbx
    0x209e4d7: jne    209e480
    0x209e4d9: mov    al,0x1
    0x209e4db: add    rsp,0x18
    0x209e4df: pop    rbx
    0x209e4e0: pop    r12
    0x209e4e2: pop    r13
    0x209e4e4: pop    r14
    0x209e4e6: pop    r15
    0x209e4e8: pop    rbp
    0x209e4e9: ret
    */
    xp2::unimplemented(0x209e310);
}

// XP2 pending 0x209e4f0
bool CongressSupport::MinorCivBonus(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209e4f0: push   rbp
    0x209e4f1: push   r15
    0x209e4f3: push   r14
    0x209e4f5: push   r13
    0x209e4f7: push   r12
    0x209e4f9: push   rbx
    0x209e4fa: sub    rsp,0x58
    0x209e4fe: mov    rbx,rcx
    0x209e501: mov    r15,rsi
    0x209e504: cmp    edx,0x1
    0x209e507: mov    QWORD PTR [rsp+0x50],rbx
    0x209e50c: jne    209e641
    0x209e512: mov    DWORD PTR [rsp+0x10],0x0
    0x209e51a: lea    rdi,[rsp+0x30]
    0x209e51f: lea    rsi,[rsp+0x10]
    0x209e524: call   1ee0130 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::IndexList(int const&)@plt>
    0x209e529: mov    DWORD PTR [rsp+0xc],0x0
    0x209e531: lea    rdi,[rsp+0x10]
    0x209e536: lea    rsi,[rsp+0xc]
    0x209e53b: call   1ee0130 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::IndexList(int const&)@plt>
    0x209e540: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209e545: mov    rdi,rax
    0x209e548: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x209e54d: mov    rbp,rax
    0x209e550: mov    rdi,rbp
    0x209e553: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209e558: mov    rbx,rax
    0x209e55b: mov    rdi,rbp
    0x209e55e: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209e563: mov    r12,rax
    0x209e566: cmp    rbx,r12
    0x209e569: je     209e5d2
    0x209e56b: lea    r13,[rsp+0x30]
    0x209e570: mov    rbp,QWORD PTR [rbx]
    0x209e573: mov    rdi,rbp
    0x209e576: call   1eccb20 <GameCore::Player::Instance::GetMinorCivBonus() const@plt>
    0x209e57b: mov    r14d,eax
    0x209e57e: mov    rdi,r13
    0x209e581: mov    esi,r14d
    0x209e584: call   1ecde30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::IsValidIndex(unsigned int) const@plt>
    0x209e589: test   al,al
    0x209e58b: je     209e5c9
    0x209e58d: mov    rdi,r13
    0x209e590: mov    esi,r14d
    0x209e593: call   1fb6580 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::operator[](int)@plt>
    0x209e598: add    DWORD PTR [rax],0x1
    0x209e59b: mov    rdi,rbp
    0x209e59e: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x209e5a3: mov    rdi,rax
    0x209e5a6: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x209e5ab: mov    ebp,eax
    0x209e5ad: mov    rdi,r15
    0x209e5b0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209e5b5: cmp    ebp,eax
    0x209e5b7: jne    209e5c9
    0x209e5b9: lea    rdi,[rsp+0x10]
    0x209e5be: mov    esi,r14d
    0x209e5c1: call   1fb6580 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::operator[](int)@plt>
    0x209e5c6: add    DWORD PTR [rax],0x1
    0x209e5c9: add    rbx,0x8
    0x209e5cd: cmp    r12,rbx
    0x209e5d0: jne    209e570
    0x209e5d2: lea    rdi,[rsp+0x10]
    0x209e5d7: call   1e058d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::begin()@plt>
    0x209e5dc: mov    rbx,rax
    0x209e5df: lea    rdi,[rsp+0x10]
    0x209e5e4: call   1f3baa0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::end()@plt>
    0x209e5e9: cmp    rbx,rax
    0x209e5ec: je     209e75d
    0x209e5f2: mov    rcx,rbx
    0x209e5f5: add    rcx,0x4
    0x209e5f9: cmp    rcx,rax
    0x209e5fc: je     209e75d
    0x209e602: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209e610: mov    edx,DWORD PTR [rbx]
    0x209e612: mov    rbp,rcx
    0x209e615: cmp    edx,DWORD PTR [rcx]
    0x209e617: jl     209e61c
    0x209e619: mov    rbp,rbx
    0x209e61c: add    rcx,0x4
    0x209e620: mov    rbx,rbp
    0x209e623: cmp    rax,rcx
    0x209e626: jne    209e610
    0x209e628: cmp    DWORD PTR [rbp+0x0],0x0
    0x209e62c: jle    209e76a
    0x209e632: lea    rdi,[rsp+0x10]
    0x209e637: call   1e058d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::begin()@plt>
    0x209e63c: jmp    209e826
    0x209e641: mov    DWORD PTR [rsp+0x10],0x0
    0x209e649: lea    rdi,[rsp+0x30]
    0x209e64e: lea    rsi,[rsp+0x10]
    0x209e653: call   1ee0130 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::IndexList(int const&)@plt>
    0x209e658: mov    DWORD PTR [rsp+0xc],0x0
    0x209e660: lea    rdi,[rsp+0x10]
    0x209e665: lea    rsi,[rsp+0xc]
    0x209e66a: call   1ee0130 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::IndexList(int const&)@plt>
    0x209e66f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209e674: mov    rdi,rax
    0x209e677: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x209e67c: mov    rbp,rax
    0x209e67f: mov    rdi,rbp
    0x209e682: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209e687: mov    rbx,rax
    0x209e68a: mov    rdi,rbp
    0x209e68d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209e692: mov    r12,rax
    0x209e695: cmp    rbx,r12
    0x209e698: je     209e700
    0x209e69a: lea    r13,[rsp+0x30]
    0x209e69f: nop
    0x209e6a0: mov    r14,QWORD PTR [rbx]
    0x209e6a3: mov    rdi,r14
    0x209e6a6: call   1eccb20 <GameCore::Player::Instance::GetMinorCivBonus() const@plt>
    0x209e6ab: mov    ebp,eax
    0x209e6ad: mov    rdi,r13
    0x209e6b0: mov    esi,ebp
    0x209e6b2: call   1ecde30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::IsValidIndex(unsigned int) const@plt>
    0x209e6b7: test   al,al
    0x209e6b9: je     209e6f7
    0x209e6bb: mov    rdi,r13
    0x209e6be: mov    esi,ebp
    0x209e6c0: call   1fb6580 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::operator[](int)@plt>
    0x209e6c5: add    DWORD PTR [rax],0x1
    0x209e6c8: mov    rdi,r14
    0x209e6cb: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x209e6d0: mov    rdi,rax
    0x209e6d3: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x209e6d8: mov    r14d,eax
    0x209e6db: mov    rdi,r15
    0x209e6de: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209e6e3: cmp    r14d,eax
    0x209e6e6: je     209e6f7
    0x209e6e8: lea    rdi,[rsp+0x10]
    0x209e6ed: mov    esi,ebp
    0x209e6ef: call   1fb6580 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::operator[](int)@plt>
    0x209e6f4: add    DWORD PTR [rax],0x1
    0x209e6f7: add    rbx,0x8
    0x209e6fb: cmp    r12,rbx
    0x209e6fe: jne    209e6a0
    0x209e700: lea    rdi,[rsp+0x10]
    0x209e705: call   1e058d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::begin()@plt>
    0x209e70a: mov    rbx,rax
    0x209e70d: lea    rdi,[rsp+0x10]
    0x209e712: call   1f3baa0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::end()@plt>
    0x209e717: cmp    rbx,rax
    0x209e71a: je     209e7ba
    0x209e720: mov    rcx,rbx
    0x209e723: add    rcx,0x4
    0x209e727: cmp    rcx,rax
    0x209e72a: je     209e7ba
    0x209e730: mov    edx,DWORD PTR [rbx]
    0x209e732: mov    rbp,rcx
    0x209e735: cmp    edx,DWORD PTR [rcx]
    0x209e737: jl     209e73c
    0x209e739: mov    rbp,rbx
    0x209e73c: add    rcx,0x4
    0x209e740: mov    rbx,rbp
    0x209e743: cmp    rax,rcx
    0x209e746: jne    209e730
    0x209e748: cmp    DWORD PTR [rbp+0x0],0x0
    0x209e74c: jle    209e7c3
    0x209e74e: lea    rdi,[rsp+0x10]
    0x209e753: call   1e058d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::begin()@plt>
    0x209e758: jmp    209e826
    0x209e75d: mov    rbp,rbx
    0x209e760: cmp    DWORD PTR [rbp+0x0],0x0
    0x209e764: jg     209e632
    0x209e76a: lea    rdi,[rsp+0x30]
    0x209e76f: call   1e058d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::begin()@plt>
    0x209e774: mov    rbx,rax
    0x209e777: lea    rdi,[rsp+0x30]
    0x209e77c: call   1f3baa0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::end()@plt>
    0x209e781: cmp    rbx,rax
    0x209e784: je     209e80a
    0x209e78a: mov    rcx,rbx
    0x209e78d: add    rcx,0x4
    0x209e791: cmp    rcx,rax
    0x209e794: je     209e80a
    0x209e796: cs nop WORD PTR [rax+rax*1+0x0]
    0x209e7a0: mov    edx,DWORD PTR [rbx]
    0x209e7a2: mov    rbp,rcx
    0x209e7a5: cmp    edx,DWORD PTR [rcx]
    0x209e7a7: jl     209e7ac
    0x209e7a9: mov    rbp,rbx
    0x209e7ac: add    rcx,0x4
    0x209e7b0: mov    rbx,rbp
    0x209e7b3: cmp    rax,rcx
    0x209e7b6: jne    209e7a0
    0x209e7b8: jmp    209e80d
    0x209e7ba: mov    rbp,rbx
    0x209e7bd: cmp    DWORD PTR [rbp+0x0],0x0
    0x209e7c1: jg     209e74e
    0x209e7c3: lea    rdi,[rsp+0x30]
    0x209e7c8: call   1e058d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::begin()@plt>
    0x209e7cd: mov    rbx,rax
    0x209e7d0: lea    rdi,[rsp+0x30]
    0x209e7d5: call   1f3baa0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::end()@plt>
    0x209e7da: cmp    rbx,rax
    0x209e7dd: je     209e819
    0x209e7df: mov    rcx,rbx
    0x209e7e2: add    rcx,0x4
    0x209e7e6: cmp    rcx,rax
    0x209e7e9: je     209e819
    0x209e7eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x209e7f0: mov    edx,DWORD PTR [rbx]
    0x209e7f2: mov    rbp,rcx
    0x209e7f5: cmp    edx,DWORD PTR [rcx]
    0x209e7f7: jl     209e7fc
    0x209e7f9: mov    rbp,rbx
    0x209e7fc: add    rcx,0x4
    0x209e800: mov    rbx,rbp
    0x209e803: cmp    rax,rcx
    0x209e806: jne    209e7f0
    0x209e808: jmp    209e81c
    0x209e80a: mov    rbp,rbx
    0x209e80d: lea    rdi,[rsp+0x30]
    0x209e812: call   1e058d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::begin()@plt>
    0x209e817: jmp    209e826
    0x209e819: mov    rbp,rbx
    0x209e81c: lea    rdi,[rsp+0x30]
    0x209e821: call   1e058d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::begin()@plt>
    0x209e826: sub    rbp,rax
    0x209e829: shr    rbp,0x2
    0x209e82d: mov    rax,QWORD PTR [rsp+0x50]
    0x209e832: mov    DWORD PTR [rax+0x3c],ebp
    0x209e835: lea    rdi,[rsp+0x10]
    0x209e83a: call   1f15940 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::~IndexList()@plt>
    0x209e83f: lea    rdi,[rsp+0x30]
    0x209e844: call   1f15940 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::~IndexList()@plt>
    0x209e849: mov    al,0x1
    0x209e84b: add    rsp,0x58
    0x209e84f: pop    rbx
    0x209e850: pop    r12
    0x209e852: pop    r13
    0x209e854: pop    r14
    0x209e856: pop    r15
    0x209e858: pop    rbp
    0x209e859: ret
    0x209e85a: jmp    209e86e
    0x209e85c: mov    rbx,rax
    0x209e85f: jmp    209e87b
    0x209e861: jmp    209e86e
    0x209e863: mov    rbx,rax
    0x209e866: jmp    209e87b
    0x209e868: jmp    209e86e
    0x209e86a: jmp    209e86e
    0x209e86c: jmp    209e86e
    0x209e86e: mov    rbx,rax
    0x209e871: lea    rdi,[rsp+0x10]
    0x209e876: call   1f15940 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::~IndexList()@plt>
    0x209e87b: lea    rdi,[rsp+0x30]
    0x209e880: call   1f15940 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::~IndexList()@plt>
    0x209e885: mov    rdi,rbx
    0x209e888: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209e4f0);
}

// XP2 pending 0x209e890
bool CongressSupport::MostCommonLuxury(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209e890: push   rbp
    0x209e891: push   r15
    0x209e893: push   r14
    0x209e895: push   r13
    0x209e897: push   r12
    0x209e899: push   rbx
    0x209e89a: sub    rsp,0x18
    0x209e89e: mov    QWORD PTR [rsp+0x8],rcx
    0x209e8a3: mov    rbp,rsi
    0x209e8a6: cmp    edx,0x2
    0x209e8a9: je     209e955
    0x209e8af: cmp    edx,0x1
    0x209e8b2: jne    209eac1
    0x209e8b8: mov    r12,rbp
    0x209e8bb: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x209e8c0: mov    rbx,rax
    0x209e8c3: mov    rdi,rbx
    0x209e8c6: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x209e8cb: mov    rbp,rax
    0x209e8ce: mov    rdi,rbx
    0x209e8d1: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x209e8d6: mov    r14,rax
    0x209e8d9: cmp    rbp,r14
    0x209e8dc: je     209eabd
    0x209e8e2: xor    r13d,r13d
    0x209e8e5: lea    r15,[rip+0xd69ebc]        # 2e087a8 <typeinfo name for GameCore::AI::StateVector+0x8f8>
    0x209e8ec: nop    DWORD PTR [rax+0x0]
    0x209e8f0: mov    rdi,QWORD PTR [rbp+0x0]
    0x209e8f4: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x209e8f9: mov    ebx,eax
    0x209e8fb: mov    rdi,r15
    0x209e8fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209e903: cmp    ebx,eax
    0x209e905: jne    209e947
    0x209e907: mov    rdi,r12
    0x209e90a: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x209e90f: mov    rbx,rax
    0x209e912: mov    rdi,QWORD PTR [rbp+0x0]
    0x209e916: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x209e91b: xor    edx,edx
    0x209e91d: mov    ecx,0x1
    0x209e922: mov    rdi,rbx
    0x209e925: mov    esi,eax
    0x209e927: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x209e92c: mov    ebx,eax
    0x209e92e: cmp    ebx,r13d
    0x209e931: jle    209e947
    0x209e933: mov    rdi,QWORD PTR [rbp+0x0]
    0x209e937: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x209e93c: mov    rcx,QWORD PTR [rsp+0x8]
    0x209e941: mov    DWORD PTR [rcx+0x4c],eax
    0x209e944: mov    r13d,ebx
    0x209e947: add    rbp,0x8
    0x209e94b: cmp    r14,rbp
    0x209e94e: jne    209e8f0
    0x209e950: jmp    209eabd
    0x209e955: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x209e95a: mov    rbx,rax
    0x209e95d: mov    rdi,rbx
    0x209e960: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x209e965: mov    r12,rax
    0x209e968: mov    rdi,rbx
    0x209e96b: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x209e970: mov    r14,rax
    0x209e973: cmp    r12,r14
    0x209e976: je     209eabd
    0x209e97c: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x209e984: lea    r15,[rip+0xd69e1d]        # 2e087a8 <typeinfo name for GameCore::AI::StateVector+0x8f8>
    0x209e98b: mov    QWORD PTR [rsp+0x10],r14
    0x209e990: mov    rdi,QWORD PTR [r12]
    0x209e994: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x209e999: mov    ebx,eax
    0x209e99b: mov    rdi,r15
    0x209e99e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209e9a3: cmp    ebx,eax
    0x209e9a5: jne    209eab0
    0x209e9ab: mov    rdi,rbp
    0x209e9ae: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x209e9b3: mov    rbx,rax
    0x209e9b6: mov    rdi,QWORD PTR [r12]
    0x209e9ba: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x209e9bf: xor    edx,edx
    0x209e9c1: mov    ecx,0x1
    0x209e9c6: mov    rdi,rbx
    0x209e9c9: mov    esi,eax
    0x209e9cb: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x209e9d0: test   eax,eax
    0x209e9d2: jne    209eab0
    0x209e9d8: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x209e9dd: mov    rdi,rax
    0x209e9e0: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x209e9e5: mov    rbx,rax
    0x209e9e8: mov    rdi,rbx
    0x209e9eb: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209e9f0: mov    r15,rax
    0x209e9f3: mov    rdi,rbx
    0x209e9f6: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209e9fb: mov    r14,rax
    0x209e9fe: xor    ebx,ebx
    0x209ea00: cmp    r15,r14
    0x209ea03: je     209ea81
    0x209ea05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209ea10: mov    r13d,DWORD PTR [r15]
    0x209ea13: mov    rdi,rbp
    0x209ea16: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209ea1b: cmp    r13d,eax
    0x209ea1e: je     209ea78
    0x209ea20: mov    rdi,rbp
    0x209ea23: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209ea28: mov    rdi,rax
    0x209ea2b: mov    esi,r13d
    0x209ea2e: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x209ea33: test   al,al
    0x209ea35: jne    209ea78
    0x209ea37: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209ea3c: mov    rdi,rax
    0x209ea3f: mov    esi,r13d
    0x209ea42: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x209ea47: mov    rdi,rax
    0x209ea4a: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x209ea4f: mov    r13,rbp
    0x209ea52: mov    ebp,ebx
    0x209ea54: mov    rbx,rax
    0x209ea57: mov    rdi,QWORD PTR [r12]
    0x209ea5b: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x209ea60: xor    edx,edx
    0x209ea62: mov    ecx,0x1
    0x209ea67: mov    rdi,rbx
    0x209ea6a: mov    ebx,ebp
    0x209ea6c: mov    rbp,r13
    0x209ea6f: mov    esi,eax
    0x209ea71: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x209ea76: add    ebx,eax
    0x209ea78: add    r15,0x4
    0x209ea7c: cmp    r14,r15
    0x209ea7f: jne    209ea10
    0x209ea81: cmp    ebx,DWORD PTR [rsp+0x4]
    0x209ea85: mov    r14,QWORD PTR [rsp+0x10]
    0x209ea8a: lea    r15,[rip+0xd69d17]        # 2e087a8 <typeinfo name for GameCore::AI::StateVector+0x8f8>
    0x209ea91: jle    209eab0
    0x209ea93: mov    rdi,QWORD PTR [r12]
    0x209ea97: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x209ea9c: mov    rcx,QWORD PTR [rsp+0x8]
    0x209eaa1: mov    DWORD PTR [rcx+0x4c],eax
    0x209eaa4: mov    DWORD PTR [rsp+0x4],ebx
    0x209eaa8: nop    DWORD PTR [rax+rax*1+0x0]
    0x209eab0: add    r12,0x8
    0x209eab4: cmp    r12,r14
    0x209eab7: jne    209e990
    0x209eabd: mov    al,0x1
    0x209eabf: jmp    209eac3
    0x209eac1: xor    eax,eax
    0x209eac3: add    rsp,0x18
    0x209eac7: pop    rbx
    0x209eac8: pop    r12
    0x209eaca: pop    r13
    0x209eacc: pop    r14
    0x209eace: pop    r15
    0x209ead0: pop    rbp
    0x209ead1: ret
    */
    xp2::unimplemented(0x209e890);
}

// XP2 pending 0x209eae0
bool CongressSupport::PlayerOrDiploLeader(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209eae0: push   rbp
    0x209eae1: push   r15
    0x209eae3: push   r14
    0x209eae5: push   r13
    0x209eae7: push   r12
    0x209eae9: push   rbx
    0x209eaea: sub    rsp,0x18
    0x209eaee: mov    r14,rcx
    0x209eaf1: mov    rbx,rsi
    0x209eaf4: cmp    edx,0x2
    0x209eaf7: je     209eb13
    0x209eaf9: cmp    edx,0x1
    0x209eafc: jne    209ec11
    0x209eb02: mov    rdi,rbx
    0x209eb05: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209eb0a: mov    DWORD PTR [r14+0x40],eax
    0x209eb0e: jmp    209ec0d
    0x209eb13: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209eb18: mov    rdi,rax
    0x209eb1b: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x209eb20: mov    r15,rax
    0x209eb23: mov    rdi,r15
    0x209eb26: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209eb2b: mov    rbp,rax
    0x209eb2e: mov    rdi,r15
    0x209eb31: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209eb36: mov    r12,rax
    0x209eb39: mov    al,0x1
    0x209eb3b: cmp    rbp,r12
    0x209eb3e: je     209ec13
    0x209eb44: mov    QWORD PTR [rsp],r14
    0x209eb48: mov    r15d,0xffffffff
    0x209eb4e: lea    r13,[rsp+0x10]
    0x209eb53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209eb60: cmp    QWORD PTR [rbp+0x0],rbx
    0x209eb64: je     209ec00
    0x209eb6a: mov    rdi,rbx
    0x209eb6d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209eb72: mov    r14,rax
    0x209eb75: mov    rdi,QWORD PTR [rbp+0x0]
    0x209eb79: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209eb7e: mov    rdi,r14
    0x209eb81: mov    esi,eax
    0x209eb83: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x209eb88: test   al,al
    0x209eb8a: je     209ec00
    0x209eb8c: mov    rdi,QWORD PTR [rbp+0x0]
    0x209eb90: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x209eb95: mov    rdi,rax
    0x209eb98: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x209eb9d: mov    rdi,r13
    0x209eba0: mov    rsi,rax
    0x209eba3: call   1e59960 <TrackedValue::Value() const@plt>
    0x209eba8: mov    rdi,r13
    0x209ebab: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x209ebb0: cmp    eax,r15d
    0x209ebb3: jle    209ec00
    0x209ebb5: mov    rdi,QWORD PTR [rbp+0x0]
    0x209ebb9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209ebbe: mov    rcx,QWORD PTR [rsp]
    0x209ebc2: mov    DWORD PTR [rcx+0x40],eax
    0x209ebc5: mov    rdi,QWORD PTR [rbp+0x0]
    0x209ebc9: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x209ebce: mov    rdi,rax
    0x209ebd1: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x209ebd6: lea    r14,[rsp+0x8]
    0x209ebdb: mov    rdi,r14
    0x209ebde: mov    rsi,rax
    0x209ebe1: call   1e59960 <TrackedValue::Value() const@plt>
    0x209ebe6: mov    rdi,r14
    0x209ebe9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x209ebee: mov    r15d,eax
    0x209ebf1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209ec00: add    rbp,0x8
    0x209ec04: cmp    r12,rbp
    0x209ec07: jne    209eb60
    0x209ec0d: mov    al,0x1
    0x209ec0f: jmp    209ec13
    0x209ec11: xor    eax,eax
    0x209ec13: add    rsp,0x18
    0x209ec17: pop    rbx
    0x209ec18: pop    r12
    0x209ec1a: pop    r13
    0x209ec1c: pop    r14
    0x209ec1e: pop    r15
    0x209ec20: pop    rbp
    0x209ec21: ret
    */
    xp2::unimplemented(0x209eae0);
}

// XP2 pending 0x209ec30
bool CongressSupport::Policy(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209ec30: push   rbp
    0x209ec31: push   r15
    0x209ec33: push   r14
    0x209ec35: push   r13
    0x209ec37: push   r12
    0x209ec39: push   rbx
    0x209ec3a: push   rax
    0x209ec3b: mov    r14,rcx
    0x209ec3e: mov    r12,rsi
    0x209ec41: mov    DWORD PTR [r14+0x44],0xffffffff
    0x209ec49: mov    rdi,r12
    0x209ec4c: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x209ec51: mov    rdi,rax
    0x209ec54: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x209ec59: test   eax,eax
    0x209ec5b: jle    209ece7
    0x209ec61: xor    ebp,ebp
    0x209ec63: mov    r15d,0xffffffff
    0x209ec69: nop    DWORD PTR [rax+0x0]
    0x209ec70: mov    rdi,r12
    0x209ec73: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x209ec78: mov    rdi,rax
    0x209ec7b: mov    esi,ebp
    0x209ec7d: call   1fb8ab0 <GameCore::Player::Culture::GetSlotPolicy(int) const@plt>
    0x209ec82: mov    r13d,eax
    0x209ec85: cmp    r13d,0xffffffff
    0x209ec89: je     209ecd0
    0x209ec8b: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x209ec90: mov    rdi,rax
    0x209ec93: mov    esi,r13d
    0x209ec96: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x209ec9b: mov    rdi,rax
    0x209ec9e: call   1e57aa0 <GameCore::Definition::Policy::GetPrereqCivicReference() const@plt>
    0x209eca3: mov    rbx,rax
    0x209eca6: test   rbx,rbx
    0x209eca9: je     209ecd0
    0x209ecab: mov    rdi,rbx
    0x209ecae: call   1eb87b0 <GameCore::Definition::Civic::GetCost() const@plt>
    0x209ecb3: cmp    eax,r15d
    0x209ecb6: jle    209ecd0
    0x209ecb8: mov    rdi,rbx
    0x209ecbb: call   1eb87b0 <GameCore::Definition::Civic::GetCost() const@plt>
    0x209ecc0: mov    r15d,eax
    0x209ecc3: mov    DWORD PTR [r14+0x44],r13d
    0x209ecc7: nop    WORD PTR [rax+rax*1+0x0]
    0x209ecd0: add    ebp,0x1
    0x209ecd3: mov    rdi,r12
    0x209ecd6: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x209ecdb: mov    rdi,rax
    0x209ecde: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x209ece3: cmp    ebp,eax
    0x209ece5: jl     209ec70
    0x209ece7: cmp    DWORD PTR [r14+0x44],0xffffffff
    0x209ecec: setne  al
    0x209ecef: add    rsp,0x8
    0x209ecf3: pop    rbx
    0x209ecf4: pop    r12
    0x209ecf6: pop    r13
    0x209ecf8: pop    r14
    0x209ecfa: pop    r15
    0x209ecfc: pop    rbp
    0x209ecfd: ret
    */
    xp2::unimplemented(0x209ec30);
}

// XP2 pending 0x209ed00
bool CongressSupport::PowerBuilding(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209ed00: push   rbp
    0x209ed01: push   r15
    0x209ed03: push   r14
    0x209ed05: push   r13
    0x209ed07: push   r12
    0x209ed09: push   rbx
    0x209ed0a: sub    rsp,0x38
    0x209ed0e: mov    QWORD PTR [rsp+0x30],rcx
    0x209ed13: mov    DWORD PTR [rsp+0x14],edx
    0x209ed17: mov    r15,rsi
    0x209ed1a: lea    rdi,[rip+0xd69ac0]        # 2e087e1 <typeinfo name for GameCore::AI::StateVector+0x931>
    0x209ed21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209ed26: mov    ebx,eax
    0x209ed28: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x209ed2d: mov    rdi,rax
    0x209ed30: mov    esi,ebx
    0x209ed32: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x209ed37: mov    rbx,rax
    0x209ed3a: test   rbx,rbx
    0x209ed3d: je     209ee9c
    0x209ed43: mov    rdi,r15
    0x209ed46: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x209ed4b: mov    rbp,rax
    0x209ed4e: mov    rdi,rbx
    0x209ed51: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x209ed56: mov    rdi,rbp
    0x209ed59: mov    esi,eax
    0x209ed5b: call   1f30da0 <GameCore::Player::Districts::GetBuildDistrict(GameCore::DistrictTypes) const@plt>
    0x209ed60: mov    r14d,eax
    0x209ed63: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x209ed68: mov    r12,rax
    0x209ed6b: mov    rdi,r15
    0x209ed6e: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x209ed73: mov    rbx,rax
    0x209ed76: mov    rdi,rbx
    0x209ed79: call   1e8d250 <GameCore::Player::Districts::begin() const@plt>
    0x209ed7e: mov    QWORD PTR [rsp],rax
    0x209ed82: mov    rdi,rbx
    0x209ed85: call   1eeddf0 <GameCore::Player::Districts::end() const@plt>
    0x209ed8a: mov    QWORD PTR [rsp+0x8],rax
    0x209ed8f: mov    rdi,rsp
    0x209ed92: lea    rsi,[rsp+0x8]
    0x209ed97: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209ed9c: test   al,al
    0x209ed9e: je     209ee9c
    0x209eda4: mov    rbp,rsp
    0x209eda7: mov    DWORD PTR [rsp+0x10],r14d
    0x209edac: mov    rdi,rbp
    0x209edaf: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209edb4: mov    rbx,rax
    0x209edb7: mov    rdi,rbx
    0x209edba: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x209edbf: cmp    eax,r14d
    0x209edc2: jne    209ee7f
    0x209edc8: mov    rdi,rbx
    0x209edcb: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x209edd0: mov    rbp,rax
    0x209edd3: lea    rdi,[rsp+0x18]
    0x209edd8: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x209eddd: mov    rdi,rbp
    0x209ede0: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x209ede5: mov    rbp,rax
    0x209ede8: mov    rdi,rbx
    0x209edeb: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x209edf0: mov    rdi,rax
    0x209edf3: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x209edf8: mov    rdi,rbp
    0x209edfb: mov    esi,eax
    0x209edfd: lea    rdx,[rsp+0x18]
    0x209ee02: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x209ee07: lea    rbp,[rsp+0x18]
    0x209ee0c: mov    rdi,rbp
    0x209ee0f: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x209ee14: mov    rbx,rax
    0x209ee17: mov    rdi,rbp
    0x209ee1a: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x209ee1f: mov    rbp,rax
    0x209ee22: cmp    rbx,rbp
    0x209ee25: je     209ee6d
    0x209ee27: nop    WORD PTR [rax+rax*1+0x0]
    0x209ee30: mov    esi,DWORD PTR [rbx]
    0x209ee32: mov    rdi,r12
    0x209ee35: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x209ee3a: mov    r14,rax
    0x209ee3d: call   1f20d10 <GameCore::Definitions::GetBuilding_XP2Definitions()@plt>
    0x209ee42: mov    r13,rax
    0x209ee45: mov    rdi,r14
    0x209ee48: call   1f4ee10 <GameCore::Definition::Building::GetBuildingTypeHash() const@plt>
    0x209ee4d: mov    rdi,r13
    0x209ee50: mov    esi,eax
    0x209ee52: call   1ef6f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::Find(unsigned int) const@plt>
    0x209ee57: test   rax,rax
    0x209ee5a: je     209ee64
    0x209ee5c: mov    rdi,rax
    0x209ee5f: call   1ef56d0 <GameCore::Definition::Building_XP2::GetResourceTypeConvertedToPowerReference() const@plt>
    0x209ee64: add    rbx,0x4
    0x209ee68: cmp    rbp,rbx
    0x209ee6b: jne    209ee30
    0x209ee6d: lea    rdi,[rsp+0x18]
    0x209ee72: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x209ee77: mov    r14d,DWORD PTR [rsp+0x10]
    0x209ee7c: mov    rbp,rsp
    0x209ee7f: mov    rdi,rbp
    0x209ee82: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209ee87: mov    rdi,rbp
    0x209ee8a: lea    rsi,[rsp+0x8]
    0x209ee8f: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209ee94: test   al,al
    0x209ee96: jne    209edac
    0x209ee9c: lea    rdi,[rsp+0x18]
    0x209eea1: mov    esi,0xffffffff
    0x209eea6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209eeab: call   1f20d10 <GameCore::Definitions::GetBuilding_XP2Definitions()@plt>
    0x209eeb0: mov    rbx,rax
    0x209eeb3: mov    rdi,rbx
    0x209eeb6: call   1f27d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::begin() const@plt>
    0x209eebb: mov    rbp,rax
    0x209eebe: mov    rdi,rbx
    0x209eec1: call   1e58130 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>::end() const@plt>
    0x209eec6: mov    r12,rax
    0x209eec9: cmp    rbp,r12
    0x209eecc: je     209efc3
    0x209eed2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209eee0: mov    rdi,QWORD PTR [rbp+0x0]
    0x209eee4: call   1ef56d0 <GameCore::Definition::Building_XP2::GetResourceTypeConvertedToPowerReference() const@plt>
    0x209eee9: test   rax,rax
    0x209eeec: je     209efb6
    0x209eef2: mov    rdi,QWORD PTR [rbp+0x0]
    0x209eef6: call   1f89e10 <GameCore::Definition::Building_XP2::GetBuildingReference() const@plt>
    0x209eefb: mov    rdi,rax
    0x209eefe: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x209ef03: mov    r13d,eax
    0x209ef06: mov    rdi,QWORD PTR [rbp+0x0]
    0x209ef0a: call   1ef56d0 <GameCore::Definition::Building_XP2::GetResourceTypeConvertedToPowerReference() const@plt>
    0x209ef0f: mov    rdi,rax
    0x209ef12: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x209ef17: mov    r14d,eax
    0x209ef1a: mov    rdi,r15
    0x209ef1d: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x209ef22: mov    rdi,rax
    0x209ef25: mov    esi,r14d
    0x209ef28: call   1e305a0 <GameCore::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const@plt>
    0x209ef2d: test   al,al
    0x209ef2f: je     209efb6
    0x209ef35: mov    rdi,r15
    0x209ef38: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x209ef3d: mov    rdi,rsp
    0x209ef40: mov    rsi,rax
    0x209ef43: mov    edx,r14d
    0x209ef46: call   1f9cd70 <GameCore::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x209ef4b: xor    esi,esi
    0x209ef4d: lea    rbx,[rsp+0x8]
    0x209ef52: mov    rdi,rbx
    0x209ef55: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209ef5a: lea    rdi,[rsp+0x18]
    0x209ef5f: mov    rsi,rbx
    0x209ef62: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209ef67: test   al,al
    0x209ef69: jne    209efa0
    0x209ef6b: mov    eax,DWORD PTR [rsp+0x14]
    0x209ef6f: cmp    eax,0x2
    0x209ef72: je     209ef8c
    0x209ef74: cmp    eax,0x1
    0x209ef77: jne    209efb6
    0x209ef79: mov    rdi,rsp
    0x209ef7c: lea    rsi,[rsp+0x18]
    0x209ef81: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209ef86: test   al,al
    0x209ef88: jne    209efa0
    0x209ef8a: jmp    209efb6
    0x209ef8c: mov    rdi,rsp
    0x209ef8f: lea    rsi,[rsp+0x18]
    0x209ef94: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209ef99: test   al,al
    0x209ef9b: je     209efb6
    0x209ef9d: nop    DWORD PTR [rax]
    0x209efa0: mov    rax,QWORD PTR [rsp+0x30]
    0x209efa5: mov    DWORD PTR [rax+0x4],r13d
    0x209efa9: lea    rdi,[rsp+0x18]
    0x209efae: mov    rsi,rsp
    0x209efb1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209efb6: add    rbp,0x8
    0x209efba: cmp    r12,rbp
    0x209efbd: jne    209eee0
    0x209efc3: mov    rax,QWORD PTR [rsp+0x30]
    0x209efc8: cmp    DWORD PTR [rax+0x4],0xffffffff
    0x209efcc: setne  al
    0x209efcf: add    rsp,0x38
    0x209efd3: pop    rbx
    0x209efd4: pop    r12
    0x209efd6: pop    r13
    0x209efd8: pop    r14
    0x209efda: pop    r15
    0x209efdc: pop    rbp
    0x209efdd: ret
    0x209efde: jmp    209efe2
    0x209efe0: jmp    209efe2
    0x209efe2: mov    rbx,rax
    0x209efe5: lea    rdi,[rsp+0x18]
    0x209efea: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x209efef: mov    rdi,rbx
    0x209eff2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209ed00);
}

// XP2 pending 0x209f000
bool CongressSupport::Project(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209f000: push   rbp
    0x209f001: push   r15
    0x209f003: push   r14
    0x209f005: push   r13
    0x209f007: push   r12
    0x209f009: push   rbx
    0x209f00a: sub    rsp,0x48
    0x209f00e: mov    r14,rcx
    0x209f011: mov    r15d,edx
    0x209f014: mov    QWORD PTR [rsp+0x28],rsi
    0x209f019: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x209f01e: mov    rbp,rax
    0x209f021: mov    rdi,rbp
    0x209f024: call   1e18cb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::begin() const@plt>
    0x209f029: mov    rbx,rax
    0x209f02c: mov    rdi,rbp
    0x209f02f: call   1f30530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::end() const@plt>
    0x209f034: mov    rbp,rax
    0x209f037: cmp    rbx,rbp
    0x209f03a: mov    QWORD PTR [rsp+0x10],r14
    0x209f03f: je     209f104
    0x209f045: mov    DWORD PTR [rsp+0x8],r15d
    0x209f04a: mov    DWORD PTR [rsp],0xffffffff
    0x209f051: lea    r13,[rip+0xd69765]        # 2e087bd <typeinfo name for GameCore::AI::StateVector+0x90d>
    0x209f058: mov    r12d,0xffffffff
    0x209f05e: xchg   ax,ax
    0x209f060: mov    r14,QWORD PTR [rbx]
    0x209f063: mov    rdi,r14
    0x209f066: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x209f06b: test   rax,rax
    0x209f06e: je     209f0c0
    0x209f070: mov    rdi,r14
    0x209f073: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x209f078: mov    rdi,rax
    0x209f07b: call   1e12d00 <GameCore::Definition::Victory::GetVictoryTypeHash() const@plt>
    0x209f080: mov    r15d,eax
    0x209f083: mov    rdi,r13
    0x209f086: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209f08b: cmp    r15d,eax
    0x209f08e: jne    209f0a0
    0x209f090: mov    rdi,r14
    0x209f093: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x209f098: mov    r12d,eax
    0x209f09b: jmp    209f0c0
    0x209f09d: nop    DWORD PTR [rax]
    0x209f0a0: lea    rdi,[rip+0xd69727]        # 2e087ce <typeinfo name for GameCore::AI::StateVector+0x91e>
    0x209f0a7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x209f0ac: cmp    r15d,eax
    0x209f0af: jne    209f0c0
    0x209f0b1: mov    rdi,r14
    0x209f0b4: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x209f0b9: mov    DWORD PTR [rsp],eax
    0x209f0bc: nop    DWORD PTR [rax+0x0]
    0x209f0c0: add    rbx,0x8
    0x209f0c4: cmp    rbp,rbx
    0x209f0c7: jne    209f060
    0x209f0c9: mov    ebx,DWORD PTR [rsp]
    0x209f0cc: cmp    ebx,0xffffffff
    0x209f0cf: je     209f10a
    0x209f0d1: mov    rdi,QWORD PTR [rsp+0x28]
    0x209f0d6: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x209f0db: mov    rdi,rax
    0x209f0de: mov    esi,ebx
    0x209f0e0: call   1e8faa0 <GameCore::AI::GrandStrategic::IsPursuingStrategy(int) const@plt>
    0x209f0e5: mov    ebx,eax
    0x209f0e7: cmp    r12d,0xffffffff
    0x209f0eb: je     209f112
    0x209f0ed: mov    rdi,QWORD PTR [rsp+0x28]
    0x209f0f2: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x209f0f7: mov    rdi,rax
    0x209f0fa: mov    esi,r12d
    0x209f0fd: call   1e8faa0 <GameCore::AI::GrandStrategic::IsPursuingStrategy(int) const@plt>
    0x209f102: jmp    209f114
    0x209f104: xor    ebx,ebx
    0x209f106: xor    eax,eax
    0x209f108: jmp    209f11e
    0x209f10a: xor    ebx,ebx
    0x209f10c: cmp    r12d,0xffffffff
    0x209f110: jne    209f0ed
    0x209f112: xor    eax,eax
    0x209f114: mov    r14,QWORD PTR [rsp+0x10]
    0x209f119: mov    r15d,DWORD PTR [rsp+0x8]
    0x209f11e: mov    DWORD PTR [r14+0x68],0xffffffff
    0x209f126: cmp    r15d,0x2
    0x209f12a: je     209f256
    0x209f130: cmp    r15d,0x1
    0x209f134: jne    209f6b4
    0x209f13a: test   bl,bl
    0x209f13c: je     209f419
    0x209f142: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x209f147: mov    rbp,rax
    0x209f14a: mov    rdi,rbp
    0x209f14d: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x209f152: mov    rbx,rax
    0x209f155: mov    rdi,rbp
    0x209f158: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x209f15d: mov    r14,rax
    0x209f160: cmp    rbx,r14
    0x209f163: je     209f6b4
    0x209f169: xor    r12d,r12d
    0x209f16c: lea    rbp,[rsp+0x20]
    0x209f171: mov    QWORD PTR [rsp],r14
    0x209f175: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209f180: mov    r13,QWORD PTR [rbx]
    0x209f183: mov    rdi,r13
    0x209f186: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x209f18b: test   al,al
    0x209f18d: je     209f244
    0x209f193: mov    rdi,r13
    0x209f196: call   1e5aef0 <GameCore::Definition::Project::GetCost() const@plt>
    0x209f19b: cmp    eax,r12d
    0x209f19e: jle    209f244
    0x209f1a4: mov    rdi,r13
    0x209f1a7: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x209f1ac: mov    r14d,eax
    0x209f1af: mov    rdi,QWORD PTR [rsp+0x28]
    0x209f1b4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209f1b9: mov    r15,rax
    0x209f1bc: mov    rdi,r15
    0x209f1bf: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209f1c4: mov    QWORD PTR [rsp+0x20],rax
    0x209f1c9: mov    rdi,r15
    0x209f1cc: lea    r15,[rsp+0x18]
    0x209f1d1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209f1d6: mov    QWORD PTR [rsp+0x18],rax
    0x209f1db: jmp    209f1e8
    0x209f1dd: nop    DWORD PTR [rax]
    0x209f1e0: mov    rdi,rbp
    0x209f1e3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209f1e8: mov    rdi,rbp
    0x209f1eb: mov    rsi,r15
    0x209f1ee: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209f1f3: test   al,al
    0x209f1f5: je     209f240
    0x209f1f7: mov    rdi,rbp
    0x209f1fa: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209f1ff: mov    rdi,rax
    0x209f202: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x209f207: mov    edx,0x1
    0x209f20c: xor    ecx,ecx
    0x209f20e: xor    r8d,r8d
    0x209f211: mov    rdi,rax
    0x209f214: mov    esi,r14d
    0x209f217: call   1f89ef0 <GameCore::City::BuildQueue::CanAdvance(GameCore::ProjectTypes, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209f21c: test   al,al
    0x209f21e: je     209f1e0
    0x209f220: mov    rax,QWORD PTR [rsp+0x10]
    0x209f225: mov    DWORD PTR [rax+0x68],r14d
    0x209f229: mov    rdi,r13
    0x209f22c: call   1e5aef0 <GameCore::Definition::Project::GetCost() const@plt>
    0x209f231: mov    r12d,eax
    0x209f234: jmp    209f1e0
    0x209f236: cs nop WORD PTR [rax+rax*1+0x0]
    0x209f240: mov    r14,QWORD PTR [rsp]
    0x209f244: add    rbx,0x8
    0x209f248: cmp    rbx,r14
    0x209f24b: jne    209f180
    0x209f251: jmp    209f6b4
    0x209f256: test   bl,bl
    0x209f258: je     209f536
    0x209f25e: test   al,al
    0x209f260: jne    209f6b4
    0x209f266: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x209f26b: mov    rbx,rax
    0x209f26e: mov    rdi,rbx
    0x209f271: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x209f276: mov    r14,rax
    0x209f279: mov    rdi,rbx
    0x209f27c: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x209f281: mov    QWORD PTR [rsp+0x40],rax
    0x209f286: cmp    r14,rax
    0x209f289: je     209f6b4
    0x209f28f: xor    r12d,r12d
    0x209f292: lea    rbx,[rsp+0x20]
    0x209f297: lea    rbp,[rsp+0x18]
    0x209f29c: nop    DWORD PTR [rax+0x0]
    0x209f2a0: mov    r15,QWORD PTR [r14]
    0x209f2a3: mov    rdi,r15
    0x209f2a6: call   1e1c7d0 <GameCore::Definition::Project::IsWMD() const@plt>
    0x209f2ab: test   al,al
    0x209f2ad: mov    QWORD PTR [rsp+0x30],r14
    0x209f2b2: je     209f400
    0x209f2b8: mov    rdi,r15
    0x209f2bb: call   1e5aef0 <GameCore::Definition::Project::GetCost() const@plt>
    0x209f2c0: cmp    eax,r12d
    0x209f2c3: jle    209f400
    0x209f2c9: mov    QWORD PTR [rsp+0x8],r12
    0x209f2ce: mov    QWORD PTR [rsp],r15
    0x209f2d2: mov    rdi,r15
    0x209f2d5: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x209f2da: mov    r15d,eax
    0x209f2dd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209f2e2: mov    rdi,rax
    0x209f2e5: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x209f2ea: mov    r12,rax
    0x209f2ed: mov    rdi,r12
    0x209f2f0: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209f2f5: mov    r13,rax
    0x209f2f8: mov    rdi,r12
    0x209f2fb: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209f300: mov    QWORD PTR [rsp+0x38],rax
    0x209f305: cmp    r13,rax
    0x209f308: je     209f3f1
    0x209f30e: mov    r12,QWORD PTR [rsp+0x8]
    0x209f313: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209f320: mov    QWORD PTR [rsp+0x8],r12
    0x209f325: mov    r12,QWORD PTR [r13+0x0]
    0x209f329: mov    rdi,r12
    0x209f32c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209f331: mov    r14d,eax
    0x209f334: mov    rdi,QWORD PTR [rsp+0x28]
    0x209f339: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209f33e: cmp    r14d,eax
    0x209f341: jne    209f350
    0x209f343: mov    r12,QWORD PTR [rsp+0x8]
    0x209f348: jmp    209f3e0
    0x209f34d: nop    DWORD PTR [rax]
    0x209f350: mov    rdi,r12
    0x209f353: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209f358: mov    r14,rax
    0x209f35b: mov    rdi,r14
    0x209f35e: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209f363: mov    QWORD PTR [rsp+0x20],rax
    0x209f368: mov    rdi,r14
    0x209f36b: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209f370: mov    QWORD PTR [rsp+0x18],rax
    0x209f375: mov    rdi,rbx
    0x209f378: mov    rsi,rbp
    0x209f37b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209f380: test   al,al
    0x209f382: mov    r14,QWORD PTR [rsp+0x10]
    0x209f387: mov    r12,QWORD PTR [rsp+0x8]
    0x209f38c: je     209f3e0
    0x209f38e: xchg   ax,ax
    0x209f390: mov    rdi,rbx
    0x209f393: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209f398: mov    rdi,rax
    0x209f39b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x209f3a0: mov    edx,0x1
    0x209f3a5: xor    ecx,ecx
    0x209f3a7: xor    r8d,r8d
    0x209f3aa: mov    rdi,rax
    0x209f3ad: mov    esi,r15d
    0x209f3b0: call   1f89ef0 <GameCore::City::BuildQueue::CanAdvance(GameCore::ProjectTypes, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209f3b5: test   al,al
    0x209f3b7: je     209f3c9
    0x209f3b9: mov    DWORD PTR [r14+0x68],r15d
    0x209f3bd: mov    rdi,QWORD PTR [rsp]
    0x209f3c1: call   1e5aef0 <GameCore::Definition::Project::GetCost() const@plt>
    0x209f3c6: mov    r12d,eax
    0x209f3c9: mov    rdi,rbx
    0x209f3cc: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209f3d1: mov    rdi,rbx
    0x209f3d4: mov    rsi,rbp
    0x209f3d7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209f3dc: test   al,al
    0x209f3de: jne    209f390
    0x209f3e0: add    r13,0x8
    0x209f3e4: cmp    r13,QWORD PTR [rsp+0x38]
    0x209f3e9: jne    209f320
    0x209f3ef: jmp    209f400
    0x209f3f1: mov    r12,QWORD PTR [rsp+0x8]
    0x209f3f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x209f400: mov    r14,QWORD PTR [rsp+0x30]
    0x209f405: add    r14,0x8
    0x209f409: cmp    r14,QWORD PTR [rsp+0x40]
    0x209f40e: jne    209f2a0
    0x209f414: jmp    209f6b4
    0x209f419: test   al,al
    0x209f41b: je     209f6b4
    0x209f421: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x209f426: mov    rbp,rax
    0x209f429: mov    rdi,rbp
    0x209f42c: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x209f431: mov    rbx,rax
    0x209f434: mov    rdi,rbp
    0x209f437: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x209f43c: mov    r14,rax
    0x209f43f: cmp    rbx,r14
    0x209f442: je     209f6b4
    0x209f448: xor    r12d,r12d
    0x209f44b: lea    rbp,[rsp+0x20]
    0x209f450: mov    QWORD PTR [rsp],r14
    0x209f454: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209f460: mov    r13,QWORD PTR [rbx]
    0x209f463: mov    rdi,r13
    0x209f466: call   1e1c7d0 <GameCore::Definition::Project::IsWMD() const@plt>
    0x209f46b: test   al,al
    0x209f46d: je     209f524
    0x209f473: mov    rdi,r13
    0x209f476: call   1e5aef0 <GameCore::Definition::Project::GetCost() const@plt>
    0x209f47b: cmp    eax,r12d
    0x209f47e: jle    209f524
    0x209f484: mov    rdi,r13
    0x209f487: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x209f48c: mov    r14d,eax
    0x209f48f: mov    rdi,QWORD PTR [rsp+0x28]
    0x209f494: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209f499: mov    r15,rax
    0x209f49c: mov    rdi,r15
    0x209f49f: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209f4a4: mov    QWORD PTR [rsp+0x20],rax
    0x209f4a9: mov    rdi,r15
    0x209f4ac: lea    r15,[rsp+0x18]
    0x209f4b1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209f4b6: mov    QWORD PTR [rsp+0x18],rax
    0x209f4bb: jmp    209f4c8
    0x209f4bd: nop    DWORD PTR [rax]
    0x209f4c0: mov    rdi,rbp
    0x209f4c3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209f4c8: mov    rdi,rbp
    0x209f4cb: mov    rsi,r15
    0x209f4ce: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209f4d3: test   al,al
    0x209f4d5: je     209f520
    0x209f4d7: mov    rdi,rbp
    0x209f4da: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209f4df: mov    rdi,rax
    0x209f4e2: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x209f4e7: mov    edx,0x1
    0x209f4ec: xor    ecx,ecx
    0x209f4ee: xor    r8d,r8d
    0x209f4f1: mov    rdi,rax
    0x209f4f4: mov    esi,r14d
    0x209f4f7: call   1f89ef0 <GameCore::City::BuildQueue::CanAdvance(GameCore::ProjectTypes, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209f4fc: test   al,al
    0x209f4fe: je     209f4c0
    0x209f500: mov    rax,QWORD PTR [rsp+0x10]
    0x209f505: mov    DWORD PTR [rax+0x68],r14d
    0x209f509: mov    rdi,r13
    0x209f50c: call   1e5aef0 <GameCore::Definition::Project::GetCost() const@plt>
    0x209f511: mov    r12d,eax
    0x209f514: jmp    209f4c0
    0x209f516: cs nop WORD PTR [rax+rax*1+0x0]
    0x209f520: mov    r14,QWORD PTR [rsp]
    0x209f524: add    rbx,0x8
    0x209f528: cmp    rbx,r14
    0x209f52b: jne    209f460
    0x209f531: jmp    209f6b4
    0x209f536: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x209f53b: mov    rbx,rax
    0x209f53e: mov    rdi,rbx
    0x209f541: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x209f546: mov    r15,rax
    0x209f549: mov    rdi,rbx
    0x209f54c: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x209f551: mov    QWORD PTR [rsp+0x30],rax
    0x209f556: cmp    r15,rax
    0x209f559: je     209f6b4
    0x209f55f: xor    eax,eax
    0x209f561: mov    QWORD PTR [rsp],rax
    0x209f565: lea    rbx,[rsp+0x20]
    0x209f56a: nop    WORD PTR [rax+rax*1+0x0]
    0x209f570: mov    r14,QWORD PTR [r15]
    0x209f573: mov    rdi,r14
    0x209f576: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x209f57b: test   al,al
    0x209f57d: mov    QWORD PTR [rsp+0x38],r15
    0x209f582: je     209f6a0
    0x209f588: mov    rdi,r14
    0x209f58b: call   1e5aef0 <GameCore::Definition::Project::GetCost() const@plt>
    0x209f590: cmp    eax,DWORD PTR [rsp]
    0x209f593: jle    209f6a0
    0x209f599: mov    rdi,r14
    0x209f59c: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x209f5a1: mov    r15d,eax
    0x209f5a4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209f5a9: mov    rdi,rax
    0x209f5ac: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x209f5b1: mov    r12,rax
    0x209f5b4: mov    rdi,r12
    0x209f5b7: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209f5bc: mov    r13,rax
    0x209f5bf: mov    rdi,r12
    0x209f5c2: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209f5c7: mov    QWORD PTR [rsp+0x8],rax
    0x209f5cc: cmp    r13,rax
    0x209f5cf: je     209f6a0
    0x209f5d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209f5e0: mov    r12,QWORD PTR [r13+0x0]
    0x209f5e4: mov    rdi,r12
    0x209f5e7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209f5ec: mov    ebp,eax
    0x209f5ee: mov    rdi,QWORD PTR [rsp+0x28]
    0x209f5f3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209f5f8: cmp    ebp,eax
    0x209f5fa: je     209f691
    0x209f600: mov    rdi,r12
    0x209f603: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209f608: mov    rbp,rax
    0x209f60b: mov    rdi,rbp
    0x209f60e: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209f613: mov    QWORD PTR [rsp+0x20],rax
    0x209f618: mov    rdi,rbp
    0x209f61b: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209f620: mov    QWORD PTR [rsp+0x18],rax
    0x209f625: mov    rdi,rbx
    0x209f628: lea    rbp,[rsp+0x18]
    0x209f62d: mov    rsi,rbp
    0x209f630: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209f635: test   al,al
    0x209f637: mov    r12,QWORD PTR [rsp+0x10]
    0x209f63c: je     209f691
    0x209f63e: xchg   ax,ax
    0x209f640: mov    rdi,rbx
    0x209f643: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209f648: mov    rdi,rax
    0x209f64b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x209f650: mov    edx,0x1
    0x209f655: xor    ecx,ecx
    0x209f657: xor    r8d,r8d
    0x209f65a: mov    rdi,rax
    0x209f65d: mov    esi,r15d
    0x209f660: call   1f89ef0 <GameCore::City::BuildQueue::CanAdvance(GameCore::ProjectTypes, bool, Data::TypedVariantMap*, bool) const@plt>
    0x209f665: test   al,al
    0x209f667: je     209f67a
    0x209f669: mov    DWORD PTR [r12+0x68],r15d
    0x209f66e: mov    rdi,r14
    0x209f671: call   1e5aef0 <GameCore::Definition::Project::GetCost() const@plt>
    0x209f676: mov    QWORD PTR [rsp],rax
    0x209f67a: mov    rdi,rbx
    0x209f67d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209f682: mov    rdi,rbx
    0x209f685: mov    rsi,rbp
    0x209f688: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209f68d: test   al,al
    0x209f68f: jne    209f640
    0x209f691: add    r13,0x8
    0x209f695: cmp    r13,QWORD PTR [rsp+0x8]
    0x209f69a: jne    209f5e0
    0x209f6a0: mov    r15,QWORD PTR [rsp+0x38]
    0x209f6a5: add    r15,0x8
    0x209f6a9: cmp    r15,QWORD PTR [rsp+0x30]
    0x209f6ae: jne    209f570
    0x209f6b4: mov    rax,QWORD PTR [rsp+0x10]
    0x209f6b9: cmp    DWORD PTR [rax+0x68],0xffffffff
    0x209f6bd: setne  al
    0x209f6c0: add    rsp,0x48
    0x209f6c4: pop    rbx
    0x209f6c5: pop    r12
    0x209f6c7: pop    r13
    0x209f6c9: pop    r14
    0x209f6cb: pop    r15
    0x209f6cd: pop    rbp
    0x209f6ce: ret
    */
    xp2::unimplemented(0x209f000);
}

// XP2 pending 0x209f6d0
bool CongressSupport::ReligiousTarget(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209f6d0: push   rbp
    0x209f6d1: push   r15
    0x209f6d3: push   r14
    0x209f6d5: push   r13
    0x209f6d7: push   r12
    0x209f6d9: push   rbx
    0x209f6da: push   rax
    0x209f6db: mov    rbp,rcx
    0x209f6de: mov    r14d,edx
    0x209f6e1: mov    r15,rsi
    0x209f6e4: mov    DWORD PTR [rbp+0x48],0xffffffff
    0x209f6eb: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x209f6f0: mov    rdi,rax
    0x209f6f3: call   1f3d1f0 <GameCore::Game::Religion::GetReligions() const@plt>
    0x209f6f8: mov    r12,rax
    0x209f6fb: mov    rdi,r12
    0x209f6fe: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x209f703: mov    rbx,rax
    0x209f706: mov    rdi,r12
    0x209f709: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x209f70e: mov    r12,rax
    0x209f711: cmp    rbx,r12
    0x209f714: je     209f7ac
    0x209f71a: mov    DWORD PTR [rsp+0x4],0x0
    0x209f722: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209f730: mov    r13d,DWORD PTR [rbx+0x4]
    0x209f734: mov    rdi,r15
    0x209f737: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209f73c: cmp    r14d,0x1
    0x209f740: jne    209f750
    0x209f742: cmp    r13d,eax
    0x209f745: jne    209f750
    0x209f747: mov    eax,DWORD PTR [rbx]
    0x209f749: mov    DWORD PTR [rbp+0x48],eax
    0x209f74c: jmp    209f7a0
    0x209f74e: xchg   ax,ax
    0x209f750: cmp    r14d,0x2
    0x209f754: jne    209f7a0
    0x209f756: mov    r13,rbp
    0x209f759: mov    ebp,DWORD PTR [rbx+0x4]
    0x209f75c: mov    rdi,r15
    0x209f75f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209f764: cmp    ebp,eax
    0x209f766: jne    209f76d
    0x209f768: mov    rbp,r13
    0x209f76b: jmp    209f7a0
    0x209f76d: mov    edi,DWORD PTR [rbx+0x4]
    0x209f770: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x209f775: mov    rdi,rax
    0x209f778: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x209f77d: mov    esi,0x1
    0x209f782: mov    rdi,rax
    0x209f785: call   1fa3f50 <GameCore::Player::Stats::GetNumCitiesFollowingReligion(bool) const@plt>
    0x209f78a: cmp    eax,DWORD PTR [rsp+0x4]
    0x209f78e: mov    rbp,r13
    0x209f791: jle    209f7a0
    0x209f793: mov    ecx,DWORD PTR [rbx]
    0x209f795: mov    DWORD PTR [rbp+0x48],ecx
    0x209f798: mov    DWORD PTR [rsp+0x4],eax
    0x209f79c: nop    DWORD PTR [rax+0x0]
    0x209f7a0: add    rbx,0x90
    0x209f7a7: cmp    r12,rbx
    0x209f7aa: jne    209f730
    0x209f7ac: cmp    DWORD PTR [rbp+0x48],0xffffffff
    0x209f7b0: setne  al
    0x209f7b3: add    rsp,0x8
    0x209f7b7: pop    rbx
    0x209f7b8: pop    r12
    0x209f7ba: pop    r13
    0x209f7bc: pop    r14
    0x209f7be: pop    r15
    0x209f7c0: pop    rbp
    0x209f7c1: ret
    */
    xp2::unimplemented(0x209f6d0);
}

// XP2 pending 0x209f7d0
bool CongressSupport::SpyOperation(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209f7d0: push   rbx
    0x209f7d1: mov    rbx,rcx
    0x209f7d4: mov    rdi,rsi
    0x209f7d7: call   1e75fa0 <GameCore::Player::Instance::GetEspionageAI() const@plt>
    0x209f7dc: mov    rdi,rax
    0x209f7df: call   1e0fd20 <GameCore::AI::Espionage::GetMostUsedSpyMission() const@plt>
    0x209f7e4: mov    DWORD PTR [rbx+0x54],eax
    0x209f7e7: cmp    eax,0xffffffff
    0x209f7ea: setne  al
    0x209f7ed: pop    rbx
    0x209f7ee: ret
    */
    xp2::unimplemented(0x209f7d0);
}

// XP2 pending 0x209f7f0
bool CongressSupport::TradingPartners(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209f7f0: push   rbp
    0x209f7f1: push   r15
    0x209f7f3: push   r14
    0x209f7f5: push   r13
    0x209f7f7: push   r12
    0x209f7f9: push   rbx
    0x209f7fa: sub    rsp,0x18
    0x209f7fe: mov    r15d,edx
    0x209f801: mov    rbx,rsi
    0x209f804: mov    QWORD PTR [rsp+0x8],rcx
    0x209f809: mov    DWORD PTR [rcx+0x40],0xffffffff
    0x209f810: mov    rdi,rsp
    0x209f813: xor    esi,esi
    0x209f815: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209f81a: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x209f81f: mov    rdi,rax
    0x209f822: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x209f827: mov    r14,rax
    0x209f82a: mov    rdi,r14
    0x209f82d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209f832: mov    rbp,rax
    0x209f835: mov    rdi,r14
    0x209f838: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209f83d: mov    r12,rax
    0x209f840: cmp    rbp,r12
    0x209f843: je     209f92d
    0x209f849: lea    r13,[rsp+0x10]
    0x209f84e: xchg   ax,ax
    0x209f850: mov    r14d,DWORD PTR [rbp+0x0]
    0x209f854: mov    rdi,rbx
    0x209f857: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209f85c: cmp    r14d,eax
    0x209f85f: je     209f920
    0x209f865: mov    rdi,rbx
    0x209f868: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209f86d: mov    rdi,rax
    0x209f870: mov    esi,r14d
    0x209f873: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x209f878: test   al,al
    0x209f87a: je     209f920
    0x209f880: mov    rdi,rbx
    0x209f883: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209f888: mov    rdi,rax
    0x209f88b: call   1f49a30 <GameCore::Player::Diplomacy::GetBlackboard() const@plt>
    0x209f890: mov    ecx,0xffffffff
    0x209f895: mov    rdi,r13
    0x209f898: mov    rsi,rax
    0x209f89b: mov    edx,r14d
    0x209f89e: call   1ea9430 <GameCore::Player::DiplomacyBlackboard::GetDiplomaticModifier(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) const@plt>
    0x209f8a3: cmp    r15d,0x2
    0x209f8a7: je     209f8d7
    0x209f8a9: cmp    r15d,0x1
    0x209f8ad: jne    209f8fd
    0x209f8af: mov    rdi,rbx
    0x209f8b2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209f8b7: mov    rdi,rax
    0x209f8ba: mov    esi,r14d
    0x209f8bd: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x209f8c2: test   al,al
    0x209f8c4: jne    209f920
    0x209f8c6: mov    rdi,r13
    0x209f8c9: mov    rsi,rsp
    0x209f8cc: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x209f8d1: test   al,al
    0x209f8d3: je     209f8fd
    0x209f8d5: jmp    209f920
    0x209f8d7: mov    rdi,rbx
    0x209f8da: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209f8df: mov    rdi,rax
    0x209f8e2: mov    esi,r14d
    0x209f8e5: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x209f8ea: test   al,al
    0x209f8ec: jne    209f920
    0x209f8ee: mov    rdi,r13
    0x209f8f1: mov    rsi,rsp
    0x209f8f4: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209f8f9: test   al,al
    0x209f8fb: jne    209f920
    0x209f8fd: mov    rdi,rsp
    0x209f900: mov    rsi,r13
    0x209f903: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209f908: mov    rax,QWORD PTR [rsp+0x8]
    0x209f90d: mov    DWORD PTR [rax+0x40],r14d
    0x209f911: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209f920: add    rbp,0x4
    0x209f924: cmp    r12,rbp
    0x209f927: jne    209f850
    0x209f92d: mov    rax,QWORD PTR [rsp+0x8]
    0x209f932: cmp    DWORD PTR [rax+0x40],0xffffffff
    0x209f936: setne  al
    0x209f939: add    rsp,0x18
    0x209f93d: pop    rbx
    0x209f93e: pop    r12
    0x209f940: pop    r13
    0x209f942: pop    r14
    0x209f944: pop    r15
    0x209f946: pop    rbp
    0x209f947: ret
    */
    xp2::unimplemented(0x209f7f0);
}

// XP2 pending 0x209f950
bool CongressSupport::UnitBuildYield(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209f950: push   rbp
    0x209f951: push   r15
    0x209f953: push   r14
    0x209f955: push   r12
    0x209f957: push   rbx
    0x209f958: sub    rsp,0x40
    0x209f95c: mov    r14,rcx
    0x209f95f: mov    ebp,edx
    0x209f961: mov    rbx,rsi
    0x209f964: mov    DWORD PTR [r14+0x64],0xffffffff
    0x209f96c: lea    rdi,[rsp+0x28]
    0x209f971: call   209fff0 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x209f976: mov    rdi,rbx
    0x209f979: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x209f97e: lea    rdi,[rsp+0x20]
    0x209f983: mov    edx,0x1
    0x209f988: mov    ecx,0x1
    0x209f98d: mov    rsi,rax
    0x209f990: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x209f995: lea    rdi,[rsp+0x8]
    0x209f99a: lea    rdx,[rsp+0x20]
    0x209f99f: mov    esi,0x1
    0x209f9a4: call   20a0060 <GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn::YieldPerTurn(GameCore::YieldTypes, FixedPointT<8u>)>
    0x209f9a9: lea    rdi,[rsp+0x28]
    0x209f9ae: lea    rsi,[rsp+0x8]
    0x209f9b3: call   20a0020 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn&&)>
    0x209f9b8: lea    rdi,[rsp+0x18]
    0x209f9bd: mov    edx,0x2
    0x209f9c2: mov    rsi,rbx
    0x209f9c5: call   1f16aa0 <GameCore::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x209f9ca: lea    rdi,[rsp+0x8]
    0x209f9cf: lea    rdx,[rsp+0x18]
    0x209f9d4: mov    esi,0x2
    0x209f9d9: call   20a0060 <GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn::YieldPerTurn(GameCore::YieldTypes, FixedPointT<8u>)>
    0x209f9de: lea    rdi,[rsp+0x28]
    0x209f9e3: lea    rsi,[rsp+0x8]
    0x209f9e8: call   20a0020 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn&&)>
    0x209f9ed: lea    rdi,[rsp+0x10]
    0x209f9f2: mov    edx,0x5
    0x209f9f7: mov    rsi,rbx
    0x209f9fa: call   1f16aa0 <GameCore::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x209f9ff: lea    rdi,[rsp+0x8]
    0x209fa04: lea    rdx,[rsp+0x10]
    0x209fa09: mov    esi,0x5
    0x209fa0e: call   20a0060 <GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn::YieldPerTurn(GameCore::YieldTypes, FixedPointT<8u>)>
    0x209fa13: lea    rdi,[rsp+0x28]
    0x209fa18: lea    rsi,[rsp+0x8]
    0x209fa1d: call   20a0020 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn&&)>
    0x209fa22: cmp    ebp,0x2
    0x209fa25: je     209fa93
    0x209fa27: cmp    ebp,0x1
    0x209fa2a: jne    209fb07
    0x209fa30: lea    rbp,[rsp+0x28]
    0x209fa35: mov    rdi,rbp
    0x209fa38: call   20a0070 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x209fa3d: mov    rbx,rax
    0x209fa40: mov    rdi,rbp
    0x209fa43: call   20a0080 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x209fa48: mov    r15,rax
    0x209fa4b: cmp    rbx,r15
    0x209fa4e: je     209fae8
    0x209fa54: mov    rbp,rbx
    0x209fa57: add    rbp,0x8
    0x209fa5b: cmp    rbp,r15
    0x209fa5e: je     209fae8
    0x209fa64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209fa70: mov    rdi,rbx
    0x209fa73: mov    rsi,rbp
    0x209fa76: call   20a00b0 <GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::$_0::operator()(GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn const&, GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn const&) const>
    0x209fa7b: mov    r12,rbp
    0x209fa7e: test   al,al
    0x209fa80: jne    209fa85
    0x209fa82: mov    r12,rbx
    0x209fa85: add    rbp,0x8
    0x209fa89: mov    rbx,r12
    0x209fa8c: cmp    r15,rbp
    0x209fa8f: jne    209fa70
    0x209fa91: jmp    209fae1
    0x209fa93: lea    rbp,[rsp+0x28]
    0x209fa98: mov    rdi,rbp
    0x209fa9b: call   20a0070 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x209faa0: mov    rbx,rax
    0x209faa3: mov    rdi,rbp
    0x209faa6: call   20a0080 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x209faab: mov    r15,rax
    0x209faae: cmp    rbx,r15
    0x209fab1: je     209fae8
    0x209fab3: mov    rbp,rbx
    0x209fab6: add    rbp,0x8
    0x209faba: cmp    rbp,r15
    0x209fabd: je     209fae8
    0x209fabf: nop
    0x209fac0: mov    rdi,rbp
    0x209fac3: mov    rsi,rbx
    0x209fac6: call   20a00c0 <GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::$_1::operator()(GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn const&, GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn const&) const>
    0x209facb: mov    r12,rbp
    0x209face: test   al,al
    0x209fad0: jne    209fad5
    0x209fad2: mov    r12,rbx
    0x209fad5: add    rbp,0x8
    0x209fad9: mov    rbx,r12
    0x209fadc: cmp    r15,rbp
    0x209fadf: jne    209fac0
    0x209fae1: test   r12,r12
    0x209fae4: jne    209faf0
    0x209fae6: jmp    209fb07
    0x209fae8: mov    r12,rbx
    0x209faeb: test   r12,r12
    0x209faee: je     209fb07
    0x209faf0: lea    rdi,[rsp+0x28]
    0x209faf5: call   20a0080 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x209fafa: cmp    r12,rax
    0x209fafd: je     209fb07
    0x209faff: mov    eax,DWORD PTR [r12]
    0x209fb03: mov    DWORD PTR [r14+0x64],eax
    0x209fb07: cmp    DWORD PTR [r14+0x64],0xffffffff
    0x209fb0c: setne  bl
    0x209fb0f: lea    rdi,[rsp+0x28]
    0x209fb14: call   20a00a0 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x209fb19: mov    eax,ebx
    0x209fb1b: add    rsp,0x40
    0x209fb1f: pop    rbx
    0x209fb20: pop    r12
    0x209fb22: pop    r14
    0x209fb24: pop    r15
    0x209fb26: pop    rbp
    0x209fb27: ret
    0x209fb28: jmp    209fb2c
    0x209fb2a: jmp    209fb2c
    0x209fb2c: mov    rbx,rax
    0x209fb2f: lea    rdi,[rsp+0x28]
    0x209fb34: call   20a00a0 <Types::Vector<GameCore::AI::CongressSupport::UnitBuildYield(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)::YieldPerTurn, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x209fb39: mov    rdi,rbx
    0x209fb3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209f950);
}

// XP2 pending 0x209fb50
bool CongressSupport::UnitPromotionClass(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) {
    /* XP2 assembly
    0x209fb50: push   rbp
    0x209fb51: push   r15
    0x209fb53: push   r14
    0x209fb55: push   r13
    0x209fb57: push   r12
    0x209fb59: push   rbx
    0x209fb5a: sub    rsp,0x48
    0x209fb5e: mov    r14,rcx
    0x209fb61: mov    ebp,edx
    0x209fb63: mov    rbx,rsi
    0x209fb66: mov    DWORD PTR [rsp+0xc],0x0
    0x209fb6e: lea    rdi,[rsp+0x28]
    0x209fb73: lea    rsi,[rsp+0xc]
    0x209fb78: call   1f483e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::IndexList(int const&)@plt>
    0x209fb7d: mov    QWORD PTR [rsp],rbx
    0x209fb81: mov    rdi,rbx
    0x209fb84: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x209fb89: mov    rdi,rax
    0x209fb8c: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x209fb91: mov    QWORD PTR [rsp+0x20],rax
    0x209fb96: mov    DWORD PTR [rsp+0x8],ebp
    0x209fb9a: mov    QWORD PTR [rsp+0x10],r14
    0x209fb9f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x209fba4: mov    rdi,rax
    0x209fba7: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x209fbac: mov    rbx,rax
    0x209fbaf: mov    rdi,rbx
    0x209fbb2: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x209fbb7: mov    rbp,rax
    0x209fbba: mov    rdi,rbx
    0x209fbbd: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x209fbc2: mov    QWORD PTR [rsp+0x18],rax
    0x209fbc7: cmp    rbp,rax
    0x209fbca: je     209fcfc
    0x209fbd0: mov    ebx,DWORD PTR [rbp+0x0]
    0x209fbd3: mov    rdi,QWORD PTR [rsp]
    0x209fbd7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209fbdc: cmp    ebx,eax
    0x209fbde: je     209fbfc
    0x209fbe0: mov    rdi,QWORD PTR [rsp]
    0x209fbe4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209fbe9: mov    esi,DWORD PTR [rbp+0x0]
    0x209fbec: mov    rdi,rax
    0x209fbef: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x209fbf4: test   al,al
    0x209fbf6: je     209fced
    0x209fbfc: mov    esi,DWORD PTR [rbp+0x0]
    0x209fbff: mov    rdi,QWORD PTR [rsp+0x20]
    0x209fc04: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x209fc09: mov    r15,rax
    0x209fc0c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x209fc11: mov    rbx,rax
    0x209fc14: mov    rdi,rbx
    0x209fc17: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x209fc1c: mov    r12,rax
    0x209fc1f: mov    rdi,rbx
    0x209fc22: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x209fc27: mov    r14,rax
    0x209fc2a: cmp    r12,r14
    0x209fc2d: je     209fced
    0x209fc33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209fc40: mov    rdi,QWORD PTR [r12]
    0x209fc44: call   1e14460 <GameCore::Definition::Unit::GetPromotionClassReference() const@plt>
    0x209fc49: test   rax,rax
    0x209fc4c: je     209fce0
    0x209fc52: mov    rdi,QWORD PTR [r12]
    0x209fc56: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x209fc5b: mov    rdi,r15
    0x209fc5e: mov    esi,eax
    0x209fc60: call   1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    0x209fc65: mov    r13d,eax
    0x209fc68: mov    ebx,DWORD PTR [rbp+0x0]
    0x209fc6b: mov    rdi,QWORD PTR [rsp]
    0x209fc6f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x209fc74: cmp    ebx,eax
    0x209fc76: jne    209fca0
    0x209fc78: mov    rdi,QWORD PTR [r12]
    0x209fc7c: call   1e14460 <GameCore::Definition::Unit::GetPromotionClassReference() const@plt>
    0x209fc81: mov    rdi,rax
    0x209fc84: call   1eb23e0 <GameCore::Definition::UnitPromotionClass::GetCollectionIndex() const@plt>
    0x209fc89: lea    rdi,[rsp+0x28]
    0x209fc8e: mov    esi,eax
    0x209fc90: call   1e2ddb0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::operator[](int)@plt>
    0x209fc95: add    DWORD PTR [rax],r13d
    0x209fc98: jmp    209fce0
    0x209fc9a: nop    WORD PTR [rax+rax*1+0x0]
    0x209fca0: mov    rdi,QWORD PTR [rsp]
    0x209fca4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x209fca9: mov    esi,DWORD PTR [rbp+0x0]
    0x209fcac: mov    rdi,rax
    0x209fcaf: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x209fcb4: test   al,al
    0x209fcb6: je     209fce0
    0x209fcb8: mov    rdi,QWORD PTR [r12]
    0x209fcbc: call   1e14460 <GameCore::Definition::Unit::GetPromotionClassReference() const@plt>
    0x209fcc1: mov    rdi,rax
    0x209fcc4: call   1eb23e0 <GameCore::Definition::UnitPromotionClass::GetCollectionIndex() const@plt>
    0x209fcc9: lea    rdi,[rsp+0x28]
    0x209fcce: mov    esi,eax
    0x209fcd0: call   1e2ddb0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::operator[](int)@plt>
    0x209fcd5: sub    DWORD PTR [rax],r13d
    0x209fcd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x209fce0: add    r12,0x8
    0x209fce4: cmp    r14,r12
    0x209fce7: jne    209fc40
    0x209fced: add    rbp,0x4
    0x209fcf1: cmp    rbp,QWORD PTR [rsp+0x18]
    0x209fcf6: jne    209fbd0
    0x209fcfc: lea    rbx,[rsp+0x28]
    0x209fd01: mov    rdi,rbx
    0x209fd04: call   1e4b240 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::begin()@plt>
    0x209fd09: mov    r14,rax
    0x209fd0c: mov    rdi,rbx
    0x209fd0f: call   1e4b240 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::begin()@plt>
    0x209fd14: mov    rbp,rax
    0x209fd17: mov    rdi,rbx
    0x209fd1a: call   1e1c2d0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::end()@plt>
    0x209fd1f: cmp    DWORD PTR [rsp+0x8],0x1
    0x209fd24: jne    209fd5b
    0x209fd26: cmp    rbp,rax
    0x209fd29: mov    rdi,QWORD PTR [rsp+0x10]
    0x209fd2e: je     209fd9b
    0x209fd30: mov    rdx,rbp
    0x209fd33: add    rdx,0x4
    0x209fd37: cmp    rdx,rax
    0x209fd3a: je     209fd9b
    0x209fd3c: nop    DWORD PTR [rax+0x0]
    0x209fd40: mov    esi,DWORD PTR [rbp+0x0]
    0x209fd43: mov    rcx,rdx
    0x209fd46: cmp    esi,DWORD PTR [rdx]
    0x209fd48: jl     209fd4d
    0x209fd4a: mov    rcx,rbp
    0x209fd4d: add    rdx,0x4
    0x209fd51: mov    rbp,rcx
    0x209fd54: cmp    rax,rdx
    0x209fd57: jne    209fd40
    0x209fd59: jmp    209fd9e
    0x209fd5b: cmp    rbp,rax
    0x209fd5e: mov    rdi,QWORD PTR [rsp+0x10]
    0x209fd63: je     209fd9b
    0x209fd65: mov    rdx,rbp
    0x209fd68: add    rdx,0x4
    0x209fd6c: cmp    rdx,rax
    0x209fd6f: je     209fd9b
    0x209fd71: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x209fd80: mov    esi,DWORD PTR [rdx]
    0x209fd82: mov    rcx,rdx
    0x209fd85: cmp    esi,DWORD PTR [rbp+0x0]
    0x209fd88: jl     209fd8d
    0x209fd8a: mov    rcx,rbp
    0x209fd8d: add    rdx,0x4
    0x209fd91: mov    rbp,rcx
    0x209fd94: cmp    rax,rdx
    0x209fd97: jne    209fd80
    0x209fd99: jmp    209fd9e
    0x209fd9b: mov    rcx,rbp
    0x209fd9e: sub    rcx,r14
    0x209fda1: shr    rcx,0x2
    0x209fda5: mov    DWORD PTR [rdi+0x58],ecx
    0x209fda8: cmp    ecx,0xffffffff
    0x209fdab: setne  bl
    0x209fdae: lea    rdi,[rsp+0x28]
    0x209fdb3: call   1f94ea0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::~IndexList()@plt>
    0x209fdb8: mov    eax,ebx
    0x209fdba: add    rsp,0x48
    0x209fdbe: pop    rbx
    0x209fdbf: pop    r12
    0x209fdc1: pop    r13
    0x209fdc3: pop    r14
    0x209fdc5: pop    r15
    0x209fdc7: pop    rbp
    0x209fdc8: ret
    0x209fdc9: jmp    209fdd1
    0x209fdcb: jmp    209fdd1
    0x209fdcd: jmp    209fdd1
    0x209fdcf: jmp    209fdd1
    0x209fdd1: mov    rbx,rax
    0x209fdd4: lea    rdi,[rsp+0x28]
    0x209fdd9: call   1f94ea0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::~IndexList()@plt>
    0x209fdde: mov    rdi,rbx
    0x209fde1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x209fb50);
}

// XP2 pending 0x209fdf0
void CongressSupport::Uninitialize() {
    /* XP2 assembly
    0x209fdf0: jmp    1e5aac0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    */
    xp2::unimplemented(0x209fdf0);
}

// XP2 pending 0x209fe00
bool CongressSupport::FindTarget(unsigned int hash, const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) const {
    /* XP2 assembly
    0x209fe00: push   rbp
    0x209fe01: push   r15
    0x209fe03: push   r14
    0x209fe05: push   rbx
    0x209fe06: sub    rsp,0x38
    0x209fe0a: mov    r14,r8
    0x209fe0d: mov    r15d,ecx
    0x209fe10: mov    rbx,rdx
    0x209fe13: mov    rbp,rdi
    0x209fe16: mov    DWORD PTR [rsp+0x4],esi
    0x209fe1a: lea    rsi,[rsp+0x4]
    0x209fe1f: call   1e70950 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&) const@plt>
    0x209fe24: mov    QWORD PTR [rsp+0x28],rax
    0x209fe29: mov    QWORD PTR [rsp+0x30],rdx
    0x209fe2e: mov    rdi,rbp
    0x209fe31: call   1f96870 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end() const@plt>
    0x209fe36: mov    QWORD PTR [rsp+0x18],rax
    0x209fe3b: mov    QWORD PTR [rsp+0x20],rdx
    0x209fe40: lea    rdi,[rsp+0x28]
    0x209fe45: lea    rsi,[rsp+0x18]
    0x209fe4a: call   1e941f0 <bool eastl::operator!=<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, false> const&)@plt>
    0x209fe4f: test   al,al
    0x209fe51: je     209fe88
    0x209fe53: lea    rsi,[rsp+0x4]
    0x209fe58: mov    rdi,rbp
    0x209fe5b: call   1e70950 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&) const@plt>
    0x209fe60: mov    QWORD PTR [rsp+0x8],rax
    0x209fe65: mov    QWORD PTR [rsp+0x10],rdx
    0x209fe6a: lea    rdi,[rsp+0x8]
    0x209fe6f: call   1e19dd0 <eastl::hashtable_iterator<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, true, false>::operator->() const@plt>
    0x209fe74: lea    rdi,[rax+0x10]
    0x209fe78: mov    rsi,rbx
    0x209fe7b: mov    edx,r15d
    0x209fe7e: mov    rcx,r14
    0x209fe81: call   1f2cdb0 <std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)>::operator()(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&) const@plt>
    0x209fe86: jmp    209fe8a
    0x209fe88: xor    eax,eax
    0x209fe8a: add    rsp,0x38
    0x209fe8e: pop    rbx
    0x209fe8f: pop    r14
    0x209fe91: pop    r15
    0x209fe93: pop    rbp
    0x209fe94: ret
    */
    xp2::unimplemented(0x209fe00);
}

// XP2 pending 0x209fea0
int CongressSupport::GetNumCitiesWithLoyaltyIssues(const GameCore::Player::Instance & owner) const {
    /* XP2 assembly
    0x209fea0: push   r15
    0x209fea2: push   r14
    0x209fea4: push   rbx
    0x209fea5: sub    rsp,0x10
    0x209fea9: mov    rdi,rsi
    0x209feac: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209feb1: mov    rbx,rax
    0x209feb4: mov    rdi,rbx
    0x209feb7: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209febc: mov    QWORD PTR [rsp+0x8],rax
    0x209fec1: mov    rdi,rbx
    0x209fec4: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209fec9: mov    QWORD PTR [rsp],rax
    0x209fecd: lea    rdi,[rsp+0x8]
    0x209fed2: mov    rsi,rsp
    0x209fed5: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209feda: xor    ebx,ebx
    0x209fedc: test   al,al
    0x209fede: je     209ff29
    0x209fee0: xor    ebx,ebx
    0x209fee2: lea    r14,[rsp+0x8]
    0x209fee7: mov    r15,rsp
    0x209feea: nop    WORD PTR [rax+rax*1+0x0]
    0x209fef0: mov    rdi,r14
    0x209fef3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209fef8: mov    rdi,rax
    0x209fefb: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x209ff00: mov    rdi,rax
    0x209ff03: call   1ee59f0 <GameCore::City::CulturalIdentity::GetConversionOutcome() const@plt>
    0x209ff08: xor    ecx,ecx
    0x209ff0a: cmp    eax,0x1
    0x209ff0d: sete   cl
    0x209ff10: add    ebx,ecx
    0x209ff12: mov    rdi,r14
    0x209ff15: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209ff1a: mov    rdi,r14
    0x209ff1d: mov    rsi,r15
    0x209ff20: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209ff25: test   al,al
    0x209ff27: jne    209fef0
    0x209ff29: mov    eax,ebx
    0x209ff2b: add    rsp,0x10
    0x209ff2f: pop    rbx
    0x209ff30: pop    r14
    0x209ff32: pop    r15
    0x209ff34: ret
    */
    xp2::unimplemented(0x209fea0);
}

// XP2 pending 0x209ff40
int CongressSupport::GetNumCitiesWithHousingRoom(const GameCore::Player::Instance & owner) const {
    /* XP2 assembly
    0x209ff40: push   rbp
    0x209ff41: push   r15
    0x209ff43: push   r14
    0x209ff45: push   r12
    0x209ff47: push   rbx
    0x209ff48: sub    rsp,0x10
    0x209ff4c: mov    rdi,rsi
    0x209ff4f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x209ff54: mov    rbx,rax
    0x209ff57: mov    rdi,rbx
    0x209ff5a: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x209ff5f: mov    QWORD PTR [rsp+0x8],rax
    0x209ff64: mov    rdi,rbx
    0x209ff67: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x209ff6c: mov    QWORD PTR [rsp],rax
    0x209ff70: lea    rdi,[rsp+0x8]
    0x209ff75: mov    rsi,rsp
    0x209ff78: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209ff7d: xor    ebp,ebp
    0x209ff7f: test   al,al
    0x209ff81: je     209ffda
    0x209ff83: xor    ebp,ebp
    0x209ff85: lea    r14,[rsp+0x8]
    0x209ff8a: mov    r15,rsp
    0x209ff8d: nop    DWORD PTR [rax]
    0x209ff90: mov    rdi,r14
    0x209ff93: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x209ff98: mov    rbx,rax
    0x209ff9b: mov    rdi,rbx
    0x209ff9e: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x209ffa3: mov    rdi,rax
    0x209ffa6: call   1fb9310 <GameCore::City::Growth::GetHousing() const@plt>
    0x209ffab: mov    r12d,eax
    0x209ffae: mov    rdi,rbx
    0x209ffb1: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x209ffb6: add    eax,0x1
    0x209ffb9: xor    ecx,ecx
    0x209ffbb: cmp    r12d,eax
    0x209ffbe: setg   cl
    0x209ffc1: add    ebp,ecx
    0x209ffc3: mov    rdi,r14
    0x209ffc6: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x209ffcb: mov    rdi,r14
    0x209ffce: mov    rsi,r15
    0x209ffd1: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x209ffd6: test   al,al
    0x209ffd8: jne    209ff90
    0x209ffda: mov    eax,ebp
    0x209ffdc: add    rsp,0x10
    0x209ffe0: pop    rbx
    0x209ffe1: pop    r12
    0x209ffe3: pop    r14
    0x209ffe5: pop    r15
    0x209ffe7: pop    rbp
    0x209ffe8: ret
    */
    xp2::unimplemented(0x209ff40);
}

// XP2 pending 0x21018c0
CongressSupport::~CongressSupport() {
    /* XP2 assembly
    0x21018c0: jmp    1f3c6e0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    */
    xp2::unimplemented(0x21018c0);
}

} // namespace GameCore::AI

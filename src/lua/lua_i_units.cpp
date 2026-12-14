
#if 0 // XP2 scaffold
// GameCore::Lua::IUnits
// XP2 pending 0x2ce9460
const char * GameCore::Lua::IUnits::GetInstanceName() {
    /* XP2 assembly
    0x2ce9460: lea    rax,[rip+0x21b33f]        # 2f047a6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x266>
    0x2ce9467: ret
    */
    throw "TODO: reconstruct 0x2ce9460";
}
// XP2 pending 0x2ce6850
GameCore::Map::UnitContainer * GameCore::Lua::IUnits::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ce6850: push   rax
    0x2ce6851: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce6856: mov    rcx,QWORD PTR [rax]
    0x2ce6859: mov    rdi,rax
    0x2ce685c: call   QWORD PTR [rcx+0xc0]
    0x2ce6862: pop    rcx
    0x2ce6863: ret
    */
    throw "TODO: reconstruct 0x2ce6850";
}
// XP2 pending 0x2ce6870
void GameCore::Lua::IUnits::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ce6870: push   rbx
    0x2ce6871: mov    rbx,rdi
    0x2ce6874: mov    rsi,QWORD PTR [rip+0xe238cd]        # 3b0a148 <GameCore::Lua::IUnits::lAreUnitsInPlot(lua_State*)+0xe23838>
    0x2ce687b: lea    rdx,[rip+0x22debc]        # 2f1473e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x9e>
    0x2ce6882: call   1ea4710 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ce6887: mov    rsi,QWORD PTR [rip+0xe22b12]        # 3b093a0 <GameCore::Lua::IUnits::lAreUnitsInPlotLayerID(lua_State*)+0xe22a20>
    0x2ce688e: lea    rdx,[rip+0x22deb8]        # 2f1474d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xad>
    0x2ce6895: mov    rdi,rbx
    0x2ce6898: call   1ea4710 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ce689d: mov    rsi,QWORD PTR [rip+0xe38924]        # 3b1f1c8 <GameCore::Lua::IUnits::lGetUnitCountInPlot(lua_State*)+0xe38768>
    0x2ce68a4: lea    rdx,[rip+0x22deb8]        # 2f14763 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xc3>
    0x2ce68ab: mov    rdi,rbx
    0x2ce68ae: call   1ea4710 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ce68b3: mov    rsi,QWORD PTR [rip+0xe31216]        # 3b17ad0 <GameCore::Lua::IUnits::lGetUnitCountInPlotLayerID(lua_State*)+0xe31000>
    0x2ce68ba: lea    rdx,[rip+0x22df39]        # 2f147fa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x15a>
    0x2ce68c1: mov    rdi,rbx
    0x2ce68c4: call   1ea4710 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ce68c9: mov    rsi,QWORD PTR [rip+0xe3a5d8]        # 3b20ea8 <GameCore::Lua::IUnits::lGetUnitByIndexInPlot(lua_State*)+0xe3a2f8>
    0x2ce68d0: lea    rdx,[rip+0x22de9f]        # 2f14776 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xd6>
    0x2ce68d7: mov    rdi,rbx
    0x2ce68da: call   1ea4710 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ce68df: mov    rsi,QWORD PTR [rip+0xe3af82]        # 3b21868 <GameCore::Lua::IUnits::lGetUnitsInPlot(lua_State*)+0xe3abc8>
    0x2ce68e6: lea    rdx,[rip+0x22de9e]        # 2f1478b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xeb>
    0x2ce68ed: mov    rdi,rbx
    0x2ce68f0: call   1ea4710 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ce68f5: mov    rsi,QWORD PTR [rip+0xe2b41c]        # 3b11d18 <GameCore::Lua::IUnits::lGetUnitsInPlotLayerID(lua_State*)+0xe2aed8>
    0x2ce68fc: lea    rdx,[rip+0x22dec8]        # 2f147cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x12b>
    0x2ce6903: mov    rdi,rbx
    0x2ce6906: pop    rbx
    0x2ce6907: jmp    1ea4710 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ce6870";
}
// XP2 pending 0x2ce6910
int32 GameCore::Lua::IUnits::lAreUnitsInPlot(lua_State * L) {
    /* XP2 assembly
    0x2ce6910: push   r14
    0x2ce6912: push   rbx
    0x2ce6913: push   rax
    0x2ce6914: mov    rbx,rdi
    0x2ce6917: mov    r14,rsp
    0x2ce691a: mov    rdi,r14
    0x2ce691d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce6922: mov    edx,0x1
    0x2ce6927: xor    ecx,ecx
    0x2ce6929: xor    r8d,r8d
    0x2ce692c: mov    rdi,rbx
    0x2ce692f: mov    rsi,r14
    0x2ce6932: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce6937: test   al,al
    0x2ce6939: je     2ce6961
    0x2ce693b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce6940: mov    rcx,QWORD PTR [rax]
    0x2ce6943: mov    rdi,rax
    0x2ce6946: call   QWORD PTR [rcx+0xc0]
    0x2ce694c: mov    rsi,rsp
    0x2ce694f: mov    rdi,rax
    0x2ce6952: call   1f0c200 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&) const@plt>
    0x2ce6957: xor    esi,esi
    0x2ce6959: test   eax,eax
    0x2ce695b: setg   sil
    0x2ce695f: jmp    2ce6963
    0x2ce6961: xor    esi,esi
    0x2ce6963: mov    rdi,rbx
    0x2ce6966: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce696b: mov    eax,0x1
    0x2ce6970: add    rsp,0x8
    0x2ce6974: pop    rbx
    0x2ce6975: pop    r14
    0x2ce6977: ret
    */
    throw "TODO: reconstruct 0x2ce6910";
}
// XP2 pending 0x2ce6980
int32 GameCore::Lua::IUnits::lAreUnitsInPlotLayerID(lua_State * L) {
    /* XP2 assembly
    0x2ce6980: push   rbp
    0x2ce6981: push   r15
    0x2ce6983: push   r14
    0x2ce6985: push   r12
    0x2ce6987: push   rbx
    0x2ce6988: sub    rsp,0x10
    0x2ce698c: mov    r14,rdi
    0x2ce698f: lea    rbx,[rsp+0x8]
    0x2ce6994: mov    rdi,rbx
    0x2ce6997: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce699c: lea    r8,[rsp+0x4]
    0x2ce69a1: mov    edx,0x1
    0x2ce69a6: mov    ecx,0x1
    0x2ce69ab: mov    rdi,r14
    0x2ce69ae: mov    rsi,rbx
    0x2ce69b1: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce69b6: test   al,al
    0x2ce69b8: je     2ce6a38
    0x2ce69ba: mov    esi,DWORD PTR [rsp+0x4]
    0x2ce69be: mov    rdi,r14
    0x2ce69c1: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ce69c6: mov    ebp,eax
    0x2ce69c8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce69cd: mov    rcx,QWORD PTR [rax]
    0x2ce69d0: mov    rdi,rax
    0x2ce69d3: call   QWORD PTR [rcx+0xc0]
    0x2ce69d9: mov    r12,rax
    0x2ce69dc: cmp    ebp,0xffffffff
    0x2ce69df: je     2ce69fa
    0x2ce69e1: lea    rsi,[rsp+0x8]
    0x2ce69e6: mov    rdi,r12
    0x2ce69e9: mov    edx,ebp
    0x2ce69eb: call   1f78c40 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2ce69f0: xor    esi,esi
    0x2ce69f2: test   eax,eax
    0x2ce69f4: setg   sil
    0x2ce69f8: jmp    2ce6a3a
    0x2ce69fa: mov    rdi,r12
    0x2ce69fd: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2ce6a02: test   eax,eax
    0x2ce6a04: jle    2ce6a38
    0x2ce6a06: xor    ebp,ebp
    0x2ce6a08: lea    r15,[rsp+0x8]
    0x2ce6a0d: xor    ebx,ebx
    0x2ce6a0f: nop
    0x2ce6a10: mov    rdi,r12
    0x2ce6a13: mov    rsi,r15
    0x2ce6a16: mov    edx,ebp
    0x2ce6a18: call   1efbc80 <GameCore::Map::UnitContainer::GetUnitCountByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x2ce6a1d: add    ebx,eax
    0x2ce6a1f: add    ebp,0x1
    0x2ce6a22: mov    rdi,r12
    0x2ce6a25: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2ce6a2a: cmp    ebp,eax
    0x2ce6a2c: jl     2ce6a10
    0x2ce6a2e: xor    esi,esi
    0x2ce6a30: test   ebx,ebx
    0x2ce6a32: setg   sil
    0x2ce6a36: jmp    2ce6a3a
    0x2ce6a38: xor    esi,esi
    0x2ce6a3a: mov    rdi,r14
    0x2ce6a3d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce6a42: mov    eax,0x1
    0x2ce6a47: add    rsp,0x10
    0x2ce6a4b: pop    rbx
    0x2ce6a4c: pop    r12
    0x2ce6a4e: pop    r14
    0x2ce6a50: pop    r15
    0x2ce6a52: pop    rbp
    0x2ce6a53: ret
    */
    throw "TODO: reconstruct 0x2ce6980";
}
// XP2 pending 0x2ce6a60
int32 GameCore::Lua::IUnits::lGetUnitCountInPlot(lua_State * L) {
    /* XP2 assembly
    0x2ce6a60: push   r14
    0x2ce6a62: push   rbx
    0x2ce6a63: push   rax
    0x2ce6a64: mov    rbx,rdi
    0x2ce6a67: mov    r14,rsp
    0x2ce6a6a: mov    rdi,r14
    0x2ce6a6d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce6a72: mov    edx,0x1
    0x2ce6a77: xor    ecx,ecx
    0x2ce6a79: xor    r8d,r8d
    0x2ce6a7c: mov    rdi,rbx
    0x2ce6a7f: mov    rsi,r14
    0x2ce6a82: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce6a87: test   al,al
    0x2ce6a89: je     2ce6aae
    0x2ce6a8b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce6a90: mov    rcx,QWORD PTR [rax]
    0x2ce6a93: mov    rdi,rax
    0x2ce6a96: call   QWORD PTR [rcx+0xc0]
    0x2ce6a9c: mov    rsi,rsp
    0x2ce6a9f: mov    rdi,rax
    0x2ce6aa2: call   1f0c200 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&) const@plt>
    0x2ce6aa7: mov    rdi,rbx
    0x2ce6aaa: mov    esi,eax
    0x2ce6aac: jmp    2ce6ab3
    0x2ce6aae: xor    esi,esi
    0x2ce6ab0: mov    rdi,rbx
    0x2ce6ab3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce6ab8: mov    eax,0x1
    0x2ce6abd: add    rsp,0x8
    0x2ce6ac1: pop    rbx
    0x2ce6ac2: pop    r14
    0x2ce6ac4: ret
    */
    throw "TODO: reconstruct 0x2ce6a60";
}
// XP2 pending 0x2ce6ad0
int32 GameCore::Lua::IUnits::lGetUnitCountInPlotLayerID(lua_State * L) {
    /* XP2 assembly
    0x2ce6ad0: push   rbp
    0x2ce6ad1: push   r15
    0x2ce6ad3: push   r14
    0x2ce6ad5: push   r12
    0x2ce6ad7: push   rbx
    0x2ce6ad8: sub    rsp,0x10
    0x2ce6adc: mov    r14,rdi
    0x2ce6adf: lea    rbx,[rsp+0x8]
    0x2ce6ae4: mov    rdi,rbx
    0x2ce6ae7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce6aec: lea    r8,[rsp+0x4]
    0x2ce6af1: mov    edx,0x1
    0x2ce6af6: mov    ecx,0x1
    0x2ce6afb: mov    rdi,r14
    0x2ce6afe: mov    rsi,rbx
    0x2ce6b01: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce6b06: test   al,al
    0x2ce6b08: je     2ce6b47
    0x2ce6b0a: mov    esi,DWORD PTR [rsp+0x4]
    0x2ce6b0e: mov    rdi,r14
    0x2ce6b11: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ce6b16: mov    ebx,eax
    0x2ce6b18: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce6b1d: mov    rcx,QWORD PTR [rax]
    0x2ce6b20: mov    rdi,rax
    0x2ce6b23: call   QWORD PTR [rcx+0xc0]
    0x2ce6b29: mov    r15,rax
    0x2ce6b2c: cmp    ebx,0xffffffff
    0x2ce6b2f: je     2ce6b4e
    0x2ce6b31: lea    rsi,[rsp+0x8]
    0x2ce6b36: mov    rdi,r15
    0x2ce6b39: mov    edx,ebx
    0x2ce6b3b: call   1f78c40 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2ce6b40: mov    rdi,r14
    0x2ce6b43: mov    esi,eax
    0x2ce6b45: jmp    2ce6b97
    0x2ce6b47: xor    esi,esi
    0x2ce6b49: mov    rdi,r14
    0x2ce6b4c: jmp    2ce6b97
    0x2ce6b4e: mov    rdi,r15
    0x2ce6b51: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2ce6b56: test   eax,eax
    0x2ce6b58: jle    2ce6b90
    0x2ce6b5a: xor    ebx,ebx
    0x2ce6b5c: lea    r12,[rsp+0x8]
    0x2ce6b61: xor    ebp,ebp
    0x2ce6b63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce6b70: mov    rdi,r15
    0x2ce6b73: mov    rsi,r12
    0x2ce6b76: mov    edx,ebx
    0x2ce6b78: call   1efbc80 <GameCore::Map::UnitContainer::GetUnitCountByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x2ce6b7d: add    ebp,eax
    0x2ce6b7f: add    ebx,0x1
    0x2ce6b82: mov    rdi,r15
    0x2ce6b85: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2ce6b8a: cmp    ebx,eax
    0x2ce6b8c: jl     2ce6b70
    0x2ce6b8e: jmp    2ce6b92
    0x2ce6b90: xor    ebp,ebp
    0x2ce6b92: mov    rdi,r14
    0x2ce6b95: mov    esi,ebp
    0x2ce6b97: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce6b9c: mov    eax,0x1
    0x2ce6ba1: add    rsp,0x10
    0x2ce6ba5: pop    rbx
    0x2ce6ba6: pop    r12
    0x2ce6ba8: pop    r14
    0x2ce6baa: pop    r15
    0x2ce6bac: pop    rbp
    0x2ce6bad: ret
    */
    throw "TODO: reconstruct 0x2ce6ad0";
}
// XP2 pending 0x2ce6bb0
int32 GameCore::Lua::IUnits::lGetUnitByIndexInPlot(lua_State * L) {
    /* XP2 assembly
    0x2ce6bb0: push   rbp
    0x2ce6bb1: push   r15
    0x2ce6bb3: push   r14
    0x2ce6bb5: push   rbx
    0x2ce6bb6: sub    rsp,0x18
    0x2ce6bba: mov    r14,rdi
    0x2ce6bbd: lea    rbx,[rsp+0x10]
    0x2ce6bc2: mov    rdi,rbx
    0x2ce6bc5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce6bca: lea    r8,[rsp+0xc]
    0x2ce6bcf: mov    edx,0x1
    0x2ce6bd4: mov    ecx,0x1
    0x2ce6bd9: mov    rdi,r14
    0x2ce6bdc: mov    rsi,rbx
    0x2ce6bdf: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce6be4: test   al,al
    0x2ce6be6: je     2ce6c78
    0x2ce6bec: mov    esi,DWORD PTR [rsp+0xc]
    0x2ce6bf0: mov    rdi,r14
    0x2ce6bf3: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ce6bf8: mov    r15d,eax
    0x2ce6bfb: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce6c00: mov    rcx,QWORD PTR [rax]
    0x2ce6c03: mov    rdi,rax
    0x2ce6c06: call   QWORD PTR [rcx+0xc0]
    0x2ce6c0c: lea    rsi,[rsp+0x10]
    0x2ce6c11: xor    ebx,ebx
    0x2ce6c13: xor    edx,edx
    0x2ce6c15: mov    rdi,rax
    0x2ce6c18: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2ce6c1d: mov    rbp,rax
    0x2ce6c20: mov    rdi,rbp
    0x2ce6c23: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2ce6c28: cmp    r15d,eax
    0x2ce6c2b: jae    2ce6c7a
    0x2ce6c2d: movsxd rsi,r15d
    0x2ce6c30: mov    rdi,rbp
    0x2ce6c33: call   1ed8ec0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::at(unsigned long) const@plt>
    0x2ce6c38: mov    rbx,rax
    0x2ce6c3b: mov    rdi,rbx
    0x2ce6c3e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce6c43: test   al,al
    0x2ce6c45: je     2ce6c78
    0x2ce6c47: mov    rdi,rbx
    0x2ce6c4a: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2ce6c4f: mov    edi,eax
    0x2ce6c51: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce6c56: mov    rdi,rax
    0x2ce6c59: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2ce6c5e: mov    rbp,rax
    0x2ce6c61: mov    rdi,rbx
    0x2ce6c64: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce6c69: mov    rdi,rbp
    0x2ce6c6c: mov    esi,eax
    0x2ce6c6e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2ce6c73: mov    rbx,rax
    0x2ce6c76: jmp    2ce6c7a
    0x2ce6c78: xor    ebx,ebx
    0x2ce6c7a: mov    rdi,r14
    0x2ce6c7d: mov    rsi,rbx
    0x2ce6c80: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce6c85: mov    eax,0x1
    0x2ce6c8a: add    rsp,0x18
    0x2ce6c8e: pop    rbx
    0x2ce6c8f: pop    r14
    0x2ce6c91: pop    r15
    0x2ce6c93: pop    rbp
    0x2ce6c94: ret
    */
    throw "TODO: reconstruct 0x2ce6bb0";
}
// XP2 pending 0x2ce6ca0
int32 GameCore::Lua::IUnits::lGetUnitsInPlot(lua_State * L) {
    /* XP2 assembly
    0x2ce6ca0: push   rbp
    0x2ce6ca1: push   r15
    0x2ce6ca3: push   r14
    0x2ce6ca5: push   r13
    0x2ce6ca7: push   r12
    0x2ce6ca9: push   rbx
    0x2ce6caa: sub    rsp,0x78
    0x2ce6cae: mov    r15,rdi
    0x2ce6cb1: lea    rdi,[rsp+0x10]
    0x2ce6cb6: call   1eb6d60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x2ce6cbb: mov    rdi,rsp
    0x2ce6cbe: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce6cc3: mov    rsi,rsp
    0x2ce6cc6: mov    edx,0x1
    0x2ce6ccb: xor    ecx,ecx
    0x2ce6ccd: xor    r8d,r8d
    0x2ce6cd0: mov    rdi,r15
    0x2ce6cd3: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce6cd8: test   al,al
    0x2ce6cda: je     2ce6d8e
    0x2ce6ce0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce6ce5: mov    rcx,QWORD PTR [rax]
    0x2ce6ce8: mov    rdi,rax
    0x2ce6ceb: call   QWORD PTR [rcx+0xc0]
    0x2ce6cf1: mov    rsi,rsp
    0x2ce6cf4: xor    edx,edx
    0x2ce6cf6: mov    rdi,rax
    0x2ce6cf9: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2ce6cfe: mov    r14,rax
    0x2ce6d01: mov    rdi,r14
    0x2ce6d04: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2ce6d09: mov    rbx,rax
    0x2ce6d0c: mov    rdi,r14
    0x2ce6d0f: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce6d14: cmp    rbx,rax
    0x2ce6d17: je     2ce6d8e
    0x2ce6d19: lea    r12,[rsp+0x10]
    0x2ce6d1e: lea    r13,[rsp+0x8]
    0x2ce6d23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce6d30: mov    rdi,rbx
    0x2ce6d33: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce6d38: test   al,al
    0x2ce6d3a: je     2ce6d7d
    0x2ce6d3c: mov    rdi,rbx
    0x2ce6d3f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2ce6d44: mov    edi,eax
    0x2ce6d46: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce6d4b: mov    rdi,rax
    0x2ce6d4e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2ce6d53: mov    rbp,rax
    0x2ce6d56: mov    rdi,rbx
    0x2ce6d59: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce6d5e: mov    rdi,rbp
    0x2ce6d61: mov    esi,eax
    0x2ce6d63: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2ce6d68: mov    QWORD PTR [rsp+0x8],rax
    0x2ce6d6d: test   rax,rax
    0x2ce6d70: je     2ce6d7d
    0x2ce6d72: mov    rdi,r12
    0x2ce6d75: mov    rsi,r13
    0x2ce6d78: call   1f0c7b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2ce6d7d: add    rbx,0x8
    0x2ce6d81: mov    rdi,r14
    0x2ce6d84: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce6d89: cmp    rbx,rax
    0x2ce6d8c: jne    2ce6d30
    0x2ce6d8e: lea    rdi,[rsp+0x10]
    0x2ce6d93: call   1fac0e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::size() const@plt>
    0x2ce6d98: xor    edx,edx
    0x2ce6d9a: mov    rdi,r15
    0x2ce6d9d: mov    esi,eax
    0x2ce6d9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce6da4: lea    rdi,[rsp+0x10]
    0x2ce6da9: call   1ee41f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::begin()@plt>
    0x2ce6dae: mov    rbx,rax
    0x2ce6db1: lea    rdi,[rsp+0x10]
    0x2ce6db6: call   1f2d120 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::end()@plt>
    0x2ce6dbb: cmp    rbx,rax
    0x2ce6dbe: je     2ce6dfe
    0x2ce6dc0: mov    ebp,0x1
    0x2ce6dc5: lea    r14,[rsp+0x10]
    0x2ce6dca: nop    WORD PTR [rax+rax*1+0x0]
    0x2ce6dd0: mov    rsi,QWORD PTR [rbx]
    0x2ce6dd3: mov    rdi,r15
    0x2ce6dd6: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce6ddb: mov    esi,0xfffffffe
    0x2ce6de0: mov    rdi,r15
    0x2ce6de3: mov    edx,ebp
    0x2ce6de5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce6dea: add    ebp,0x1
    0x2ce6ded: add    rbx,0x8
    0x2ce6df1: mov    rdi,r14
    0x2ce6df4: call   1f2d120 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::end()@plt>
    0x2ce6df9: cmp    rbx,rax
    0x2ce6dfc: jne    2ce6dd0
    0x2ce6dfe: lea    rdi,[rsp+0x10]
    0x2ce6e03: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2ce6e08: mov    eax,0x1
    0x2ce6e0d: add    rsp,0x78
    0x2ce6e11: pop    rbx
    0x2ce6e12: pop    r12
    0x2ce6e14: pop    r13
    0x2ce6e16: pop    r14
    0x2ce6e18: pop    r15
    0x2ce6e1a: pop    rbp
    0x2ce6e1b: ret
    0x2ce6e1c: jmp    2ce6e2a
    0x2ce6e1e: jmp    2ce6e2a
    0x2ce6e20: jmp    2ce6e2a
    0x2ce6e22: jmp    2ce6e2a
    0x2ce6e24: jmp    2ce6e2a
    0x2ce6e26: jmp    2ce6e2a
    0x2ce6e28: jmp    2ce6e2a
    0x2ce6e2a: mov    rbx,rax
    0x2ce6e2d: lea    rdi,[rsp+0x10]
    0x2ce6e32: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2ce6e37: mov    rdi,rbx
    0x2ce6e3a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce6ca0";
}
// XP2 pending 0x2ce6e40
int32 GameCore::Lua::IUnits::lGetUnitsInPlotLayerID(lua_State * L) {
    /* XP2 assembly
    0x2ce6e40: push   rbp
    0x2ce6e41: push   r15
    0x2ce6e43: push   r14
    0x2ce6e45: push   r13
    0x2ce6e47: push   r12
    0x2ce6e49: push   rbx
    0x2ce6e4a: sub    rsp,0x88
    0x2ce6e51: mov    r14,rdi
    0x2ce6e54: call   1e18980 <GameCore::Lua::IUnits::GetInstance(lua_State*, int)@plt>
    0x2ce6e59: lea    rdi,[rsp+0x20]
    0x2ce6e5e: call   1eb6d60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x2ce6e63: lea    rdi,[rsp+0x8]
    0x2ce6e68: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce6e6d: lea    rsi,[rsp+0x8]
    0x2ce6e72: lea    r8,[rsp+0x1c]
    0x2ce6e77: mov    edx,0x1
    0x2ce6e7c: mov    ecx,0x1
    0x2ce6e81: mov    rdi,r14
    0x2ce6e84: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce6e89: test   al,al
    0x2ce6e8b: je     2ce6f5e
    0x2ce6e91: mov    esi,DWORD PTR [rsp+0x1c]
    0x2ce6e95: mov    rdi,r14
    0x2ce6e98: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ce6e9d: mov    ebp,eax
    0x2ce6e9f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce6ea4: mov    rcx,QWORD PTR [rax]
    0x2ce6ea7: mov    rdi,rax
    0x2ce6eaa: call   QWORD PTR [rcx+0xc0]
    0x2ce6eb0: mov    rbx,rax
    0x2ce6eb3: cmp    ebp,0xffffffff
    0x2ce6eb6: je     2ce6f8c
    0x2ce6ebc: mov    esi,DWORD PTR [rsp+0x8]
    0x2ce6ec0: mov    edx,DWORD PTR [rsp+0xc]
    0x2ce6ec4: mov    rdi,rbx
    0x2ce6ec7: mov    ecx,ebp
    0x2ce6ec9: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x2ce6ece: mov    r13,rax
    0x2ce6ed1: mov    rdi,r13
    0x2ce6ed4: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2ce6ed9: mov    rbp,rax
    0x2ce6edc: mov    rdi,r13
    0x2ce6edf: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce6ee4: cmp    rbp,rax
    0x2ce6ee7: je     2ce6f5e
    0x2ce6ee9: lea    r15,[rsp+0x20]
    0x2ce6eee: lea    r12,[rsp+0x10]
    0x2ce6ef3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce6f00: mov    rdi,rbp
    0x2ce6f03: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce6f08: test   al,al
    0x2ce6f0a: je     2ce6f4d
    0x2ce6f0c: mov    rdi,rbp
    0x2ce6f0f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2ce6f14: mov    edi,eax
    0x2ce6f16: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce6f1b: mov    rdi,rax
    0x2ce6f1e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2ce6f23: mov    rbx,rax
    0x2ce6f26: mov    rdi,rbp
    0x2ce6f29: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce6f2e: mov    rdi,rbx
    0x2ce6f31: mov    esi,eax
    0x2ce6f33: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2ce6f38: mov    QWORD PTR [rsp+0x10],rax
    0x2ce6f3d: test   rax,rax
    0x2ce6f40: je     2ce6f4d
    0x2ce6f42: mov    rdi,r15
    0x2ce6f45: mov    rsi,r12
    0x2ce6f48: call   1f0c7b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2ce6f4d: add    rbp,0x8
    0x2ce6f51: mov    rdi,r13
    0x2ce6f54: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce6f59: cmp    rbp,rax
    0x2ce6f5c: jne    2ce6f00
    0x2ce6f5e: lea    rsi,[rsp+0x20]
    0x2ce6f63: mov    rdi,r14
    0x2ce6f66: call   2ce7070 <GameCore::Lua::Push(lua_State*, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >&)>
    0x2ce6f6b: lea    rdi,[rsp+0x20]
    0x2ce6f70: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2ce6f75: mov    eax,0x1
    0x2ce6f7a: add    rsp,0x88
    0x2ce6f81: pop    rbx
    0x2ce6f82: pop    r12
    0x2ce6f84: pop    r13
    0x2ce6f86: pop    r14
    0x2ce6f88: pop    r15
    0x2ce6f8a: pop    rbp
    0x2ce6f8b: ret
    0x2ce6f8c: xor    r13d,r13d
    0x2ce6f8f: jmp    2ce6fa4
    0x2ce6f91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce6fa0: add    r13d,0x1
    0x2ce6fa4: mov    rdi,rbx
    0x2ce6fa7: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2ce6fac: cmp    r13d,eax
    0x2ce6faf: jge    2ce6f5e
    0x2ce6fb1: mov    esi,DWORD PTR [rsp+0x8]
    0x2ce6fb5: mov    edx,DWORD PTR [rsp+0xc]
    0x2ce6fb9: mov    rdi,rbx
    0x2ce6fbc: mov    ecx,r13d
    0x2ce6fbf: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x2ce6fc4: mov    rbp,rax
    0x2ce6fc7: mov    rdi,rbp
    0x2ce6fca: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2ce6fcf: mov    r15,rax
    0x2ce6fd2: jmp    2ce6fe4
    0x2ce6fd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce6fe0: add    r15,0x8
    0x2ce6fe4: mov    rdi,rbp
    0x2ce6fe7: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce6fec: cmp    r15,rax
    0x2ce6fef: je     2ce6fa0
    0x2ce6ff1: mov    rdi,r15
    0x2ce6ff4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce6ff9: test   al,al
    0x2ce6ffb: je     2ce6fe0
    0x2ce6ffd: mov    rdi,r15
    0x2ce7000: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2ce7005: mov    edi,eax
    0x2ce7007: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce700c: mov    rdi,rax
    0x2ce700f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2ce7014: mov    r12,rax
    0x2ce7017: mov    rdi,r15
    0x2ce701a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce701f: mov    rdi,r12
    0x2ce7022: mov    esi,eax
    0x2ce7024: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2ce7029: mov    QWORD PTR [rsp+0x10],rax
    0x2ce702e: test   rax,rax
    0x2ce7031: je     2ce6fe0
    0x2ce7033: lea    rdi,[rsp+0x20]
    0x2ce7038: lea    rsi,[rsp+0x10]
    0x2ce703d: call   1f0c7b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2ce7042: jmp    2ce6fe0
    0x2ce7044: jmp    2ce705a
    0x2ce7046: jmp    2ce705a
    0x2ce7048: jmp    2ce705a
    0x2ce704a: jmp    2ce705a
    0x2ce704c: jmp    2ce705a
    0x2ce704e: jmp    2ce705a
    0x2ce7050: jmp    2ce705a
    0x2ce7052: jmp    2ce705a
    0x2ce7054: jmp    2ce705a
    0x2ce7056: jmp    2ce705a
    0x2ce7058: jmp    2ce705a
    0x2ce705a: mov    rbx,rax
    0x2ce705d: lea    rdi,[rsp+0x20]
    0x2ce7062: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2ce7067: mov    rdi,rbx
    0x2ce706a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce6e40";
}
// XP2 pending 0x2ce70f0
int32 GameCore::Lua::IUnits::lGetPlayerUnitsInPlot(lua_State * L) {
    /* XP2 assembly
    0x2ce70f0: push   rbp
    0x2ce70f1: push   r15
    0x2ce70f3: push   r14
    0x2ce70f5: push   r13
    0x2ce70f7: push   r12
    0x2ce70f9: push   rbx
    0x2ce70fa: sub    rsp,0x88
    0x2ce7101: mov    r15,rdi
    0x2ce7104: lea    rdi,[rsp+0x20]
    0x2ce7109: call   1eb6d60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x2ce710e: lea    rdi,[rsp+0x10]
    0x2ce7113: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce7118: lea    rsi,[rsp+0x10]
    0x2ce711d: lea    r8,[rsp+0xc]
    0x2ce7122: mov    edx,0x1
    0x2ce7127: mov    ecx,0x1
    0x2ce712c: mov    rdi,r15
    0x2ce712f: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce7134: test   al,al
    0x2ce7136: je     2ce7201
    0x2ce713c: mov    esi,DWORD PTR [rsp+0xc]
    0x2ce7140: mov    rdi,r15
    0x2ce7143: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ce7148: mov    r14d,eax
    0x2ce714b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce7150: mov    rcx,QWORD PTR [rax]
    0x2ce7153: mov    rdi,rax
    0x2ce7156: call   QWORD PTR [rcx+0xc0]
    0x2ce715c: lea    rsi,[rsp+0x10]
    0x2ce7161: xor    edx,edx
    0x2ce7163: mov    rdi,rax
    0x2ce7166: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2ce716b: mov    rbp,rax
    0x2ce716e: mov    rdi,rbp
    0x2ce7171: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2ce7176: mov    rbx,rax
    0x2ce7179: mov    rdi,rbp
    0x2ce717c: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce7181: cmp    rbx,rax
    0x2ce7184: je     2ce7201
    0x2ce7186: lea    r13,[rsp+0x18]
    0x2ce718b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ce7190: mov    rdi,rbx
    0x2ce7193: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce7198: test   al,al
    0x2ce719a: je     2ce71f0
    0x2ce719c: mov    rdi,rbx
    0x2ce719f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2ce71a4: mov    edi,eax
    0x2ce71a6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce71ab: mov    rdi,rax
    0x2ce71ae: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2ce71b3: mov    r12,rax
    0x2ce71b6: mov    rdi,rbx
    0x2ce71b9: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce71be: mov    rdi,r12
    0x2ce71c1: mov    esi,eax
    0x2ce71c3: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2ce71c8: mov    QWORD PTR [rsp+0x18],rax
    0x2ce71cd: test   rax,rax
    0x2ce71d0: je     2ce71f0
    0x2ce71d2: mov    rdi,rax
    0x2ce71d5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ce71da: cmp    eax,r14d
    0x2ce71dd: jne    2ce71f0
    0x2ce71df: lea    rdi,[rsp+0x20]
    0x2ce71e4: mov    rsi,r13
    0x2ce71e7: call   1f0c7b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2ce71ec: nop    DWORD PTR [rax+0x0]
    0x2ce71f0: add    rbx,0x8
    0x2ce71f4: mov    rdi,rbp
    0x2ce71f7: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce71fc: cmp    rbx,rax
    0x2ce71ff: jne    2ce7190
    0x2ce7201: lea    rsi,[rsp+0x20]
    0x2ce7206: mov    rdi,r15
    0x2ce7209: call   2ce7070 <GameCore::Lua::Push(lua_State*, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >&)>
    0x2ce720e: lea    rdi,[rsp+0x20]
    0x2ce7213: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2ce7218: mov    eax,0x1
    0x2ce721d: add    rsp,0x88
    0x2ce7224: pop    rbx
    0x2ce7225: pop    r12
    0x2ce7227: pop    r13
    0x2ce7229: pop    r14
    0x2ce722b: pop    r15
    0x2ce722d: pop    rbp
    0x2ce722e: ret
    0x2ce722f: jmp    2ce723d
    0x2ce7231: jmp    2ce723d
    0x2ce7233: jmp    2ce723d
    0x2ce7235: jmp    2ce723d
    0x2ce7237: jmp    2ce723d
    0x2ce7239: jmp    2ce723d
    0x2ce723b: jmp    2ce723d
    0x2ce723d: mov    rbx,rax
    0x2ce7240: lea    rdi,[rsp+0x20]
    0x2ce7245: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2ce724a: mov    rdi,rbx
    0x2ce724d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce70f0";
}
// XP2 pending 0x2ce7260
int32 GameCore::Lua::IUnits::lGetPlayerUnitsInPlotLayerID(lua_State * L) {
    /* XP2 assembly
    0x2ce7260: push   rbp
    0x2ce7261: push   r15
    0x2ce7263: push   r14
    0x2ce7265: push   r13
    0x2ce7267: push   r12
    0x2ce7269: push   rbx
    0x2ce726a: sub    rsp,0x88
    0x2ce7271: mov    r13,rdi
    0x2ce7274: lea    rdi,[rsp+0x20]
    0x2ce7279: call   1eb6d60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x2ce727e: mov    esi,0x1
    0x2ce7283: mov    rdi,r13
    0x2ce7286: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ce728b: mov    DWORD PTR [rsp+0xc],eax
    0x2ce728f: mov    rdi,rsp
    0x2ce7292: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2ce7297: mov    rsi,rsp
    0x2ce729a: lea    r8,[rsp+0x1c]
    0x2ce729f: mov    edx,0x2
    0x2ce72a4: mov    ecx,0x1
    0x2ce72a9: mov    rdi,r13
    0x2ce72ac: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2ce72b1: test   al,al
    0x2ce72b3: je     2ce7391
    0x2ce72b9: mov    esi,DWORD PTR [rsp+0x1c]
    0x2ce72bd: mov    rdi,r13
    0x2ce72c0: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ce72c5: mov    ebx,eax
    0x2ce72c7: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce72cc: mov    rcx,QWORD PTR [rax]
    0x2ce72cf: mov    rdi,rax
    0x2ce72d2: call   QWORD PTR [rcx+0xc0]
    0x2ce72d8: mov    rbp,rax
    0x2ce72db: cmp    ebx,0xffffffff
    0x2ce72de: je     2ce73bf
    0x2ce72e4: mov    esi,DWORD PTR [rsp]
    0x2ce72e7: mov    edx,DWORD PTR [rsp+0x4]
    0x2ce72eb: mov    rdi,rbp
    0x2ce72ee: mov    ecx,ebx
    0x2ce72f0: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x2ce72f5: mov    rbp,rax
    0x2ce72f8: mov    rdi,rbp
    0x2ce72fb: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2ce7300: mov    rbx,rax
    0x2ce7303: mov    rdi,rbp
    0x2ce7306: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce730b: cmp    rbx,rax
    0x2ce730e: je     2ce7391
    0x2ce7314: lea    r14,[rsp+0x20]
    0x2ce7319: lea    r12,[rsp+0x10]
    0x2ce731e: xchg   ax,ax
    0x2ce7320: mov    rdi,rbx
    0x2ce7323: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce7328: test   al,al
    0x2ce732a: je     2ce7380
    0x2ce732c: mov    rdi,rbx
    0x2ce732f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2ce7334: mov    edi,eax
    0x2ce7336: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce733b: mov    rdi,rax
    0x2ce733e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2ce7343: mov    r15,rax
    0x2ce7346: mov    rdi,rbx
    0x2ce7349: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce734e: mov    rdi,r15
    0x2ce7351: mov    esi,eax
    0x2ce7353: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2ce7358: mov    QWORD PTR [rsp+0x10],rax
    0x2ce735d: test   rax,rax
    0x2ce7360: je     2ce7380
    0x2ce7362: mov    rdi,rax
    0x2ce7365: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ce736a: cmp    eax,DWORD PTR [rsp+0xc]
    0x2ce736e: jne    2ce7380
    0x2ce7370: mov    rdi,r14
    0x2ce7373: mov    rsi,r12
    0x2ce7376: call   1f0c7b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2ce737b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ce7380: add    rbx,0x8
    0x2ce7384: mov    rdi,rbp
    0x2ce7387: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce738c: cmp    rbx,rax
    0x2ce738f: jne    2ce7320
    0x2ce7391: lea    rsi,[rsp+0x20]
    0x2ce7396: mov    rdi,r13
    0x2ce7399: call   2ce7070 <GameCore::Lua::Push(lua_State*, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >&)>
    0x2ce739e: lea    rdi,[rsp+0x20]
    0x2ce73a3: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2ce73a8: mov    eax,0x1
    0x2ce73ad: add    rsp,0x88
    0x2ce73b4: pop    rbx
    0x2ce73b5: pop    r12
    0x2ce73b7: pop    r13
    0x2ce73b9: pop    r14
    0x2ce73bb: pop    r15
    0x2ce73bd: pop    rbp
    0x2ce73be: ret
    0x2ce73bf: xor    r15d,r15d
    0x2ce73c2: jmp    2ce73d4
    0x2ce73c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce73d0: add    r15d,0x1
    0x2ce73d4: mov    rdi,rbp
    0x2ce73d7: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2ce73dc: cmp    r15d,eax
    0x2ce73df: jge    2ce7391
    0x2ce73e1: mov    esi,DWORD PTR [rsp]
    0x2ce73e4: mov    edx,DWORD PTR [rsp+0x4]
    0x2ce73e8: mov    rdi,rbp
    0x2ce73eb: mov    ecx,r15d
    0x2ce73ee: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x2ce73f3: mov    r12,rax
    0x2ce73f6: mov    rdi,r12
    0x2ce73f9: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2ce73fe: mov    rbx,rax
    0x2ce7401: jmp    2ce7414
    0x2ce7403: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce7410: add    rbx,0x8
    0x2ce7414: mov    rdi,r12
    0x2ce7417: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2ce741c: cmp    rbx,rax
    0x2ce741f: je     2ce73d0
    0x2ce7421: mov    rdi,rbx
    0x2ce7424: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce7429: test   al,al
    0x2ce742b: je     2ce7410
    0x2ce742d: mov    rdi,rbx
    0x2ce7430: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2ce7435: mov    edi,eax
    0x2ce7437: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce743c: mov    rdi,rax
    0x2ce743f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2ce7444: mov    r14,rax
    0x2ce7447: mov    rdi,rbx
    0x2ce744a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce744f: mov    rdi,r14
    0x2ce7452: mov    esi,eax
    0x2ce7454: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2ce7459: mov    QWORD PTR [rsp+0x10],rax
    0x2ce745e: test   rax,rax
    0x2ce7461: je     2ce7410
    0x2ce7463: mov    rdi,rax
    0x2ce7466: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ce746b: cmp    eax,DWORD PTR [rsp+0xc]
    0x2ce746f: jne    2ce7410
    0x2ce7471: lea    rdi,[rsp+0x20]
    0x2ce7476: lea    rsi,[rsp+0x10]
    0x2ce747b: call   1f0c7b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2ce7480: jmp    2ce7410
    0x2ce7482: jmp    2ce749a
    0x2ce7484: jmp    2ce749a
    0x2ce7486: jmp    2ce749a
    0x2ce7488: jmp    2ce749a
    0x2ce748a: jmp    2ce749a
    0x2ce748c: jmp    2ce749a
    0x2ce748e: jmp    2ce749a
    0x2ce7490: jmp    2ce749a
    0x2ce7492: jmp    2ce749a
    0x2ce7494: jmp    2ce749a
    0x2ce7496: jmp    2ce749a
    0x2ce7498: jmp    2ce749a
    0x2ce749a: mov    rbx,rax
    0x2ce749d: lea    rdi,[rsp+0x20]
    0x2ce74a2: call   1f279f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x2ce74a7: mov    rdi,rbx
    0x2ce74aa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce7260";
}
#endif // XP2 scaffold

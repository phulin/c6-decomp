#include "GameCore/Cache/Lua/IUnitArchaeology.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27afd60
void IUnitArchaeology::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IUnitArchaeology>();
}

// Linux XP2 RVA 0x27afde0
void IUnitArchaeology::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetUnit", lGetUnit);
    GameCore::Lua::detail::setMethod(L, t, "GetActivationHighlightPlots", lGetActivationHighlightPlots);
    GameCore::Lua::detail::setMethod(L, t, "GetAreaHighlightPlots", lGetAreaHighlightPlots);
    GameCore::Lua::detail::setMethod(L, t, "GetArtifactIndex", lGetArtifactIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatWorkIndex", lGetGreatWorkIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetHomeCityID", lGetHomeCityID);
    GameCore::Lua::detail::setMethod(L, t, "GetHomeBuilding", lGetHomeBuilding);
}

// XP2 pending 0x27aff30
int32_t IUnitArchaeology::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x27aff30: push   rbx
    0x27aff31: mov    rbx,rdi
    0x27aff34: mov    esi,0x1
    0x27aff39: mov    edx,0x1
    0x27aff3e: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27aff43: mov    rdi,rax
    0x27aff46: call   1fa3f80 <GameCore::Cache::Unit::Archaeology::GetUnit() const@plt>
    0x27aff4b: mov    rdi,rbx
    0x27aff4e: mov    rsi,rax
    0x27aff51: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27aff56: mov    eax,0x1
    0x27aff5b: pop    rbx
    0x27aff5c: ret
    */
    xp2::unimplemented(0x27aff30);
}

// XP2 pending 0x27aff60
int32_t IUnitArchaeology::lGetActivationHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27aff60: push   rbp
    0x27aff61: push   r15
    0x27aff63: push   r14
    0x27aff65: push   rbx
    0x27aff66: sub    rsp,0x428
    0x27aff6d: mov    r14,rdi
    0x27aff70: mov    esi,0x1
    0x27aff75: mov    edx,0x1
    0x27aff7a: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27aff7f: mov    rbx,rax
    0x27aff82: mov    esi,0x2
    0x27aff87: mov    edx,0xffffffff
    0x27aff8c: mov    rdi,r14
    0x27aff8f: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27aff94: mov    ebp,eax
    0x27aff96: mov    r15,rsp
    0x27aff99: mov    rdi,r15
    0x27aff9c: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27affa1: mov    rdi,rbx
    0x27affa4: mov    rsi,r15
    0x27affa7: mov    edx,ebp
    0x27affa9: call   1f466e0 <GameCore::Cache::Unit::Archaeology::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x27affae: mov    rdi,rsp
    0x27affb1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27affb6: test   eax,eax
    0x27affb8: je     27b0017
    0x27affba: mov    rdi,rsp
    0x27affbd: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27affc2: xor    edx,edx
    0x27affc4: mov    rdi,r14
    0x27affc7: mov    esi,eax
    0x27affc9: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27affce: mov    rdi,rsp
    0x27affd1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27affd6: test   eax,eax
    0x27affd8: jle    27b0017
    0x27affda: xor    ebx,ebx
    0x27affdc: mov    r15,rsp
    0x27affdf: nop
    0x27affe0: mov    rdi,r15
    0x27affe3: mov    rsi,rbx
    0x27affe6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27affeb: mov    esi,DWORD PTR [rax]
    0x27affed: mov    rdi,r14
    0x27afff0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27afff5: add    rbx,0x1
    0x27afff9: mov    esi,0xfffffffe
    0x27afffe: mov    rdi,r14
    0x27b0001: mov    edx,ebx
    0x27b0003: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b0008: mov    rdi,r15
    0x27b000b: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0010: cdqe
    0x27b0012: cmp    rbx,rax
    0x27b0015: jl     27affe0
    0x27b0017: mov    rdi,rsp
    0x27b001a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b001f: mov    eax,0x1
    0x27b0024: add    rsp,0x428
    0x27b002b: pop    rbx
    0x27b002c: pop    r14
    0x27b002e: pop    r15
    0x27b0030: pop    rbp
    0x27b0031: ret
    0x27b0032: jmp    27b0034
    0x27b0034: mov    rbx,rax
    0x27b0037: mov    rdi,rsp
    0x27b003a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b003f: mov    rdi,rbx
    0x27b0042: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27aff60);
}

// XP2 pending 0x27b0050
int32_t IUnitArchaeology::lGetAreaHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27b0050: push   r15
    0x27b0052: push   r14
    0x27b0054: push   rbx
    0x27b0055: sub    rsp,0x430
    0x27b005c: mov    r14,rdi
    0x27b005f: mov    esi,0x1
    0x27b0064: mov    edx,0x1
    0x27b0069: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27b006e: mov    rbx,rax
    0x27b0071: lea    r15,[rsp+0x8]
    0x27b0076: mov    rdi,r15
    0x27b0079: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b007e: mov    rdi,rbx
    0x27b0081: mov    rsi,r15
    0x27b0084: call   1e287a0 <GameCore::Cache::Unit::Archaeology::GetAreaHighlightPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&) const@plt>
    0x27b0089: lea    rdi,[rsp+0x8]
    0x27b008e: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0093: test   eax,eax
    0x27b0095: je     27b0107
    0x27b0097: lea    rdi,[rsp+0x8]
    0x27b009c: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b00a1: xor    edx,edx
    0x27b00a3: mov    rdi,r14
    0x27b00a6: mov    esi,eax
    0x27b00a8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b00ad: lea    rdi,[rsp+0x8]
    0x27b00b2: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b00b7: test   eax,eax
    0x27b00b9: jle    27b0107
    0x27b00bb: xor    ebx,ebx
    0x27b00bd: lea    r15,[rsp+0x8]
    0x27b00c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b00d0: mov    rdi,r15
    0x27b00d3: mov    rsi,rbx
    0x27b00d6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b00db: mov    esi,DWORD PTR [rax]
    0x27b00dd: mov    rdi,r14
    0x27b00e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b00e5: add    rbx,0x1
    0x27b00e9: mov    esi,0xfffffffe
    0x27b00ee: mov    rdi,r14
    0x27b00f1: mov    edx,ebx
    0x27b00f3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b00f8: mov    rdi,r15
    0x27b00fb: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0100: cdqe
    0x27b0102: cmp    rbx,rax
    0x27b0105: jl     27b00d0
    0x27b0107: lea    rdi,[rsp+0x8]
    0x27b010c: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0111: mov    eax,0x1
    0x27b0116: add    rsp,0x430
    0x27b011d: pop    rbx
    0x27b011e: pop    r14
    0x27b0120: pop    r15
    0x27b0122: ret
    0x27b0123: jmp    27b0125
    0x27b0125: mov    rbx,rax
    0x27b0128: lea    rdi,[rsp+0x8]
    0x27b012d: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0132: mov    rdi,rbx
    0x27b0135: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27b0050);
}

// Linux XP2 RVA 0x27b0140
IUnitArchaeology::IUnitArchaeology() = default;

// XP2 pending 0x27b0160
int32_t IUnitArchaeology::lGetArtifactIndex(lua_State * L) {
    /* XP2 assembly
    0x27b0160: mov    rsi,QWORD PTR [rip+0x136a6d9]        # 3b1a840 <GameCore::Cache::Unit::Archaeology::GetArtifactIndex() const+0x136a4a0>
    0x27b0167: xor    edx,edx
    0x27b0169: jmp    1f341d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Archaeology::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0160);
}

// XP2 pending 0x27b0170
int32_t IUnitArchaeology::lGetGreatWorkIndex(lua_State * L) {
    /* XP2 assembly
    0x27b0170: mov    rsi,QWORD PTR [rip+0x136fbb1]        # 3b1fd28 <GameCore::Cache::Unit::Archaeology::GetGreatWorkIndex() const+0x136f928>
    0x27b0177: xor    edx,edx
    0x27b0179: jmp    1f427d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::BasicLuaMethod<GameCore::GreatWorkListIndex>(lua_State*, GameCore::GreatWorkListIndex (GameCore::Cache::Unit::Archaeology::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0170);
}

// XP2 pending 0x27b0180
int32_t IUnitArchaeology::lGetHomeCityID(lua_State * L) {
    /* XP2 assembly
    0x27b0180: mov    rsi,QWORD PTR [rip+0x135ba41]        # 3b0bbc8 <GameCore::Cache::Unit::Archaeology::GetHomeCityID() const+0x135b768>
    0x27b0187: xor    edx,edx
    0x27b0189: jmp    1f97a80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Unit::Archaeology::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0180);
}

// XP2 pending 0x27b0190
int32_t IUnitArchaeology::lGetHomeBuilding(lua_State * L) {
    /* XP2 assembly
    0x27b0190: mov    rsi,QWORD PTR [rip+0x135ca21]        # 3b0cbb8 <GameCore::Cache::Unit::Archaeology::GetHomeBuilding() const+0x135c6f8>
    0x27b0197: xor    edx,edx
    0x27b0199: jmp    1e0c2d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::BasicLuaMethod<GameCore::BuildingTypes>(lua_State*, GameCore::BuildingTypes (GameCore::Cache::Unit::Archaeology::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0190);
}

// Linux XP2 RVA 0x27af690
const char* IUnitArchaeology::GetTypeName() { return "CacheUnitArchaeology"; }

// Linux XP2 RVA 0x27afdd0
void IUnitArchaeology::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua

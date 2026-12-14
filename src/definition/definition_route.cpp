
#if 0 // XP2 scaffold
// GameCore::Definition::RouteCollectionBuilder
// XP2 pending 0x2216920
GameCore::Definition::Route * GameCore::Definition::RouteCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216920: push   r14
    0x2216922: push   rbx
    0x2216923: push   rax
    0x2216924: mov    rbx,rdi
    0x2216927: mov    edi,0x78
    0x221692c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216931: mov    r14,rax
    0x2216934: xorps  xmm0,xmm0
    0x2216937: movaps XMMWORD PTR [r14+0x60],xmm0
    0x221693c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2216941: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2216946: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221694b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2216950: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2216955: movaps XMMWORD PTR [r14],xmm0
    0x2216959: mov    QWORD PTR [r14+0x70],0x0
    0x2216961: mov    rdi,r14
    0x2216964: call   1f7dab0 <GameCore::Definition::Route::Route()@plt>
    0x2216969: mov    rax,QWORD PTR [rbx]
    0x221696c: xor    esi,esi
    0x221696e: mov    rdi,rbx
    0x2216971: call   QWORD PTR [rax+0xf8]
    0x2216977: mov    rdi,r14
    0x221697a: mov    esi,eax
    0x221697c: call   1f752d0 <GameCore::Definition::Route::SetDatabaseRowId(int)@plt>
    0x2216981: mov    rax,QWORD PTR [rbx]
    0x2216984: mov    esi,0x1
    0x2216989: mov    rdi,rbx
    0x221698c: call   QWORD PTR [rax+0xe8]
    0x2216992: mov    rdi,r14
    0x2216995: mov    rsi,rax
    0x2216998: call   1ed2620 <GameCore::Definition::Route::SetDescription(char const*)@plt>
    0x221699d: mov    rax,QWORD PTR [rbx]
    0x22169a0: mov    esi,0x2
    0x22169a5: mov    rdi,rbx
    0x22169a8: call   QWORD PTR [rax+0x118]
    0x22169ae: mov    rdi,r14
    0x22169b1: call   1e44040 <GameCore::Definition::Route::SetMovementCost(float)@plt>
    0x22169b6: mov    rax,QWORD PTR [rbx]
    0x22169b9: mov    esi,0x3
    0x22169be: mov    rdi,rbx
    0x22169c1: call   QWORD PTR [rax+0xe8]
    0x22169c7: mov    rdi,r14
    0x22169ca: mov    rsi,rax
    0x22169cd: call   1e8dd40 <GameCore::Definition::Route::SetName(char const*)@plt>
    0x22169d2: mov    rax,QWORD PTR [rbx]
    0x22169d5: mov    esi,0x4
    0x22169da: mov    rdi,rbx
    0x22169dd: call   QWORD PTR [rax+0xf0]
    0x22169e3: movzx  esi,al
    0x22169e6: mov    rdi,r14
    0x22169e9: call   1f4d090 <GameCore::Definition::Route::SetIsPlacementRequiresOwnedTile(bool)@plt>
    0x22169ee: mov    rax,QWORD PTR [rbx]
    0x22169f1: mov    esi,0x5
    0x22169f6: mov    rdi,rbx
    0x22169f9: call   QWORD PTR [rax+0xf0]
    0x22169ff: movzx  esi,al
    0x2216a02: mov    rdi,r14
    0x2216a05: call   1f43ca0 <GameCore::Definition::Route::SetIsPlacementRequiresRoutePresent(bool)@plt>
    0x2216a0a: mov    rax,QWORD PTR [rbx]
    0x2216a0d: mov    esi,0x6
    0x2216a12: mov    rdi,rbx
    0x2216a15: call   QWORD PTR [rax+0xf8]
    0x2216a1b: mov    rdi,r14
    0x2216a1e: mov    esi,eax
    0x2216a20: call   1ec6540 <GameCore::Definition::Route::SetPlacementValue(int)@plt>
    0x2216a25: mov    rax,QWORD PTR [rbx]
    0x2216a28: mov    esi,0x7
    0x2216a2d: mov    rdi,rbx
    0x2216a30: call   QWORD PTR [rax+0xd0]
    0x2216a36: cmp    eax,0x5
    0x2216a39: jne    2216a42
    0x2216a3b: xor    esi,esi
    0x2216a3d: mov    rdi,r14
    0x2216a40: jmp    2216a59
    0x2216a42: mov    rax,QWORD PTR [rbx]
    0x2216a45: mov    esi,0x7
    0x2216a4a: mov    rdi,rbx
    0x2216a4d: call   QWORD PTR [rax+0xe8]
    0x2216a53: mov    rdi,r14
    0x2216a56: mov    rsi,rax
    0x2216a59: call   1ecfde0 <GameCore::Definition::Route::SetPrereqEra(char const*)@plt>
    0x2216a5e: mov    rax,QWORD PTR [rbx]
    0x2216a61: mov    esi,0x8
    0x2216a66: mov    rdi,rbx
    0x2216a69: call   QWORD PTR [rax+0xe8]
    0x2216a6f: mov    rdi,r14
    0x2216a72: mov    rsi,rax
    0x2216a75: call   1e38350 <GameCore::Definition::Route::SetRouteType(char const*)@plt>
    0x2216a7a: mov    rax,QWORD PTR [rbx]
    0x2216a7d: mov    esi,0x9
    0x2216a82: mov    rdi,rbx
    0x2216a85: call   QWORD PTR [rax+0xf0]
    0x2216a8b: movzx  esi,al
    0x2216a8e: mov    rdi,r14
    0x2216a91: call   1e1b780 <GameCore::Definition::Route::SetIsSupportsBridges(bool)@plt>
    0x2216a96: mov    rax,r14
    0x2216a99: add    rsp,0x8
    0x2216a9d: pop    rbx
    0x2216a9e: pop    r14
    0x2216aa0: ret
    0x2216aa1: mov    rbx,rax
    0x2216aa4: mov    rdi,r14
    0x2216aa7: call   1e79f60 <operator delete(void*)@plt>
    0x2216aac: mov    rdi,rbx
    0x2216aaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216920";
}
// XP2 pending 0x2216ac0
const char * GameCore::Definition::RouteCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216ac0: lea    rax,[rip+0xc2a491]        # 2e40f58 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb338>
    0x2216ac7: ret
    */
    throw "TODO: reconstruct 0x2216ac0";
}
// XP2 pending 0x2216ad0
const char * GameCore::Definition::RouteCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216ad0: lea    rax,[rip+0xc2a49d]        # 2e40f74 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb354>
    0x2216ad7: ret
    */
    throw "TODO: reconstruct 0x2216ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RoutePrereqEraReferencePropertyBuilder
// XP2 pending 0x23205e0
const char * GameCore::Definition::RoutePrereqEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23205e0: lea    rax,[rip+0xb34755]        # 2e54d3c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f11c>
    0x23205e7: ret
    */
    throw "TODO: reconstruct 0x23205e0";
}
// XP2 pending 0x2320600
void GameCore::Definition::RoutePrereqEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route * route, const GameCore::Definition::Era * prereqEraReference) {
    /* XP2 assembly
    0x2320600: jmp    1efb5c0 <GameCore::Definition::Route::SetPrereqEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2320600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RouteValidBuildUnitsPropertyBuilder
// XP2 pending 0x2320620
const char * GameCore::Definition::RouteValidBuildUnitsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320620: lea    rax,[rip+0xb3479b]        # 2e54dc2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f1a2>
    0x2320627: ret
    */
    throw "TODO: reconstruct 0x2320620";
}
// XP2 pending 0x23206b0
void GameCore::Definition::RouteValidBuildUnitsPropertyBuilder::AssignProperty(GameCore::Definition::Route * route, GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    /* XP2 assembly
    0x23206b0: jmp    1e75900 <GameCore::Definition::Route::SetValidBuildUnits(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>&&)@plt>
    */
    throw "TODO: reconstruct 0x23206b0";
}
#endif // XP2 scaffold

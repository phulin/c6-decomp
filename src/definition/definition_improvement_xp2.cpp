
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_XP2CollectionBuilder
// XP2 pending 0x2200f40
GameCore::Definition::Improvement_XP2 * GameCore::Definition::Improvement_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200f40: push   r14
    0x2200f42: push   rbx
    0x2200f43: push   rax
    0x2200f44: mov    rbx,rdi
    0x2200f47: mov    edi,0x30
    0x2200f4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200f51: mov    r14,rax
    0x2200f54: xorps  xmm0,xmm0
    0x2200f57: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2200f5c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2200f61: movaps XMMWORD PTR [r14],xmm0
    0x2200f65: mov    rdi,r14
    0x2200f68: call   1e94950 <GameCore::Definition::Improvement_XP2::Improvement_XP2()@plt>
    0x2200f6d: mov    rax,QWORD PTR [rbx]
    0x2200f70: xor    esi,esi
    0x2200f72: mov    rdi,rbx
    0x2200f75: call   QWORD PTR [rax+0xf8]
    0x2200f7b: mov    rdi,r14
    0x2200f7e: mov    esi,eax
    0x2200f80: call   1f525d0 <GameCore::Definition::Improvement_XP2::SetDatabaseRowId(int)@plt>
    0x2200f85: mov    rax,QWORD PTR [rbx]
    0x2200f88: mov    esi,0x1
    0x2200f8d: mov    rdi,rbx
    0x2200f90: call   QWORD PTR [rax+0xf0]
    0x2200f96: movzx  esi,al
    0x2200f99: mov    rdi,r14
    0x2200f9c: call   1e55090 <GameCore::Definition::Improvement_XP2::SetIsAllowImpassableMovement(bool)@plt>
    0x2200fa1: mov    rax,QWORD PTR [rbx]
    0x2200fa4: mov    esi,0x2
    0x2200fa9: mov    rdi,rbx
    0x2200fac: call   QWORD PTR [rax+0xf0]
    0x2200fb2: movzx  esi,al
    0x2200fb5: mov    rdi,r14
    0x2200fb8: call   1e9bb60 <GameCore::Definition::Improvement_XP2::SetIsBuildOnAdjacentPlot(bool)@plt>
    0x2200fbd: mov    rax,QWORD PTR [rbx]
    0x2200fc0: mov    esi,0x3
    0x2200fc5: mov    rdi,rbx
    0x2200fc8: call   QWORD PTR [rax+0xf0]
    0x2200fce: movzx  esi,al
    0x2200fd1: mov    rdi,r14
    0x2200fd4: call   1e48710 <GameCore::Definition::Improvement_XP2::SetIsDisasterResistant(bool)@plt>
    0x2200fd9: mov    rax,QWORD PTR [rbx]
    0x2200fdc: mov    esi,0x4
    0x2200fe1: mov    rdi,rbx
    0x2200fe4: call   QWORD PTR [rax+0xe8]
    0x2200fea: mov    rdi,r14
    0x2200fed: mov    rsi,rax
    0x2200ff0: call   1e11a00 <GameCore::Definition::Improvement_XP2::SetImprovementType(char const*)@plt>
    0x2200ff5: mov    rax,QWORD PTR [rbx]
    0x2200ff8: mov    esi,0x5
    0x2200ffd: mov    rdi,rbx
    0x2201000: call   QWORD PTR [rax+0xf0]
    0x2201006: movzx  esi,al
    0x2201009: mov    rdi,r14
    0x220100c: call   1edb580 <GameCore::Definition::Improvement_XP2::SetIsPreventsDrought(bool)@plt>
    0x2201011: mov    rax,r14
    0x2201014: add    rsp,0x8
    0x2201018: pop    rbx
    0x2201019: pop    r14
    0x220101b: ret
    0x220101c: mov    rbx,rax
    0x220101f: mov    rdi,r14
    0x2201022: call   1e79f60 <operator delete(void*)@plt>
    0x2201027: mov    rdi,rbx
    0x220102a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200f40";
}
// XP2 pending 0x2201030
const char * GameCore::Definition::Improvement_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201030: lea    rax,[rip+0xc3c735]        # 2e3d76c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7b4c>
    0x2201037: ret
    */
    throw "TODO: reconstruct 0x2201030";
}
// XP2 pending 0x2201040
const char * GameCore::Definition::Improvement_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201040: lea    rax,[rip+0xc3c74b]        # 2e3d792 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7b72>
    0x2201047: ret
    */
    throw "TODO: reconstruct 0x2201040";
}
#endif // XP2 scaffold

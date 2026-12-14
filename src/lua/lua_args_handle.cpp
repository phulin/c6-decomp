
#if 0 // XP2 scaffold
// GameCore::Lua::Args::Handle
// XP2 pending 0x2d3e750
GameCore::Lua::Args::Handle::Handle() {
    /* XP2 assembly
    0x2d3e750: push   rbx
    0x2d3e751: mov    rbx,rdi
    0x2d3e754: mov    QWORD PTR [rbx],0x0
    0x2d3e75b: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d3e760: test   rax,rax
    0x2d3e763: je     2d3e771
    0x2d3e765: mov    rcx,QWORD PTR [rax]
    0x2d3e768: mov    rdi,rax
    0x2d3e76b: call   QWORD PTR [rcx+0x38]
    0x2d3e76e: mov    QWORD PTR [rbx],rax
    0x2d3e771: pop    rbx
    0x2d3e772: ret
    */
    throw "TODO: reconstruct 0x2d3e750";
}
// XP2 pending 0x2d3e780
GameCore::Lua::Args::Handle::Handle(uint uiReserve) {
    /* XP2 assembly
    0x2d3e780: push   rbp
    0x2d3e781: push   rbx
    0x2d3e782: push   rax
    0x2d3e783: mov    ebp,esi
    0x2d3e785: mov    rbx,rdi
    0x2d3e788: mov    QWORD PTR [rbx],0x0
    0x2d3e78f: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d3e794: test   rax,rax
    0x2d3e797: je     2d3e7a7
    0x2d3e799: mov    rcx,QWORD PTR [rax]
    0x2d3e79c: mov    rdi,rax
    0x2d3e79f: mov    esi,ebp
    0x2d3e7a1: call   QWORD PTR [rcx+0x40]
    0x2d3e7a4: mov    QWORD PTR [rbx],rax
    0x2d3e7a7: add    rsp,0x8
    0x2d3e7ab: pop    rbx
    0x2d3e7ac: pop    rbp
    0x2d3e7ad: ret
    */
    throw "TODO: reconstruct 0x2d3e780";
}
// XP2 pending 0x2d3e7b0
GameCore::Lua::Args::Handle::~Handle() {
    /* XP2 assembly
    0x2d3e7b0: push   rbx
    0x2d3e7b1: mov    rbx,rdi
    0x2d3e7b4: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d3e7b9: test   rax,rax
    0x2d3e7bc: je     2d3e7ca
    0x2d3e7be: mov    rcx,QWORD PTR [rax]
    0x2d3e7c1: mov    rsi,QWORD PTR [rbx]
    0x2d3e7c4: mov    rdi,rax
    0x2d3e7c7: call   QWORD PTR [rcx+0x48]
    0x2d3e7ca: pop    rbx
    0x2d3e7cb: ret
    0x2d3e7cc: mov    rdi,rax
    0x2d3e7cf: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d3e7b0";
}
// XP2 pending 0x21de280
GameCore::Interfaces::IScriptSystemArgs1 * GameCore::Lua::Args::Handle::operator->() const {
    /* XP2 assembly
    0x21de280: mov    rax,QWORD PTR [rdi]
    0x21de283: ret
    */
    throw "TODO: reconstruct 0x21de280";
}
// XP2 pending 0x2171670
GameCore::Interfaces::IScriptSystemArgs1 * GameCore::Lua::Args::Handle::get() const {
    /* XP2 assembly
    0x2171670: mov    rax,QWORD PTR [rdi]
    0x2171673: ret
    */
    throw "TODO: reconstruct 0x2171670";
}
#endif // XP2 scaffold

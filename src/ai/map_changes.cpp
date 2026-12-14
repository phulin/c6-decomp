
#if 0 // XP2 scaffold
// GameCore::AI::AiMapChange
// XP2 pending 0x21d6b90
GameCore::AI::AiMapChange::AiMapChange(GameCore::AI::AiMapChange &&) {
    /* XP2 assembly
    0x21d6b90: push   r14
    0x21d6b92: push   rbx
    0x21d6b93: push   rax
    0x21d6b94: mov    rbx,rsi
    0x21d6b97: mov    r14,rdi
    0x21d6b9a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21d6b9f: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x21d6ba3: movups XMMWORD PTR [r14+0x8],xmm0
    0x21d6ba8: add    rsp,0x8
    0x21d6bac: pop    rbx
    0x21d6bad: pop    r14
    0x21d6baf: ret
    */
    throw "TODO: reconstruct 0x21d6b90";
}
// XP2 pending 0x21d6af0
GameCore::AI::AiMapChange::AiMapChange() {
    /* XP2 assembly
    0x21d6af0: push   rbx
    0x21d6af1: mov    rbx,rdi
    0x21d6af4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21d6af9: pcmpeqd xmm0,xmm0
    0x21d6afd: movdqu XMMWORD PTR [rbx+0x8],xmm0
    0x21d6b02: pop    rbx
    0x21d6b03: ret
    */
    throw "TODO: reconstruct 0x21d6af0";
}
#endif // XP2 scaffold

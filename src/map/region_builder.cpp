
#if 0 // XP2 scaffold
// GameCore::Map::Region::AreaContinentPair
// XP2 pending 0x2d09710
GameCore::Map::Region::AreaContinentPair::AreaContinentPair() {
    /* XP2 assembly
    0x2d09710: add    rdi,0x8
    0x2d09714: jmp    1ea41d0 <HEXVec_i::HEXVec_i()@plt>
    */
    throw "TODO: reconstruct 0x2d09710";
}
// XP2 pending 0x2d097a0
GameCore::Map::Region::AreaContinentPair::AreaContinentPair(GameCore::Map::Region::AreaContinentPair &&) {
    /* XP2 assembly
    0x2d097a0: push   r14
    0x2d097a2: push   rbx
    0x2d097a3: push   rax
    0x2d097a4: mov    rbx,rsi
    0x2d097a7: mov    r14,rdi
    0x2d097aa: mov    rax,QWORD PTR [rbx]
    0x2d097ad: mov    QWORD PTR [r14],rax
    0x2d097b0: lea    rdi,[r14+0x8]
    0x2d097b4: lea    rsi,[rbx+0x8]
    0x2d097b8: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d097bd: mov    eax,DWORD PTR [rbx+0x14]
    0x2d097c0: mov    DWORD PTR [r14+0x14],eax
    0x2d097c4: add    rsp,0x8
    0x2d097c8: pop    rbx
    0x2d097c9: pop    r14
    0x2d097cb: ret
    */
    throw "TODO: reconstruct 0x2d097a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::ContinentMarking
// XP2 pending 0x2d08ff0
GameCore::Map::Region::ContinentMarking::ContinentMarking(GameCore::Map::Region::ContinentMarking &&) {
    /* XP2 assembly
    0x2d08ff0: push   r14
    0x2d08ff2: push   rbx
    0x2d08ff3: push   rax
    0x2d08ff4: mov    rbx,rsi
    0x2d08ff7: mov    r14,rdi
    0x2d08ffa: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d08fff: mov    rax,QWORD PTR [rbx+0x8]
    0x2d09003: mov    QWORD PTR [r14+0x8],rax
    0x2d09007: add    rsp,0x8
    0x2d0900b: pop    rbx
    0x2d0900c: pop    r14
    0x2d0900e: ret
    */
    throw "TODO: reconstruct 0x2d08ff0";
}
// XP2 pending 0x2d08f50
GameCore::Map::Region::ContinentMarking::ContinentMarking() {
    /* XP2 assembly
    0x2d08f50: push   rbx
    0x2d08f51: mov    rbx,rdi
    0x2d08f54: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d08f59: mov    DWORD PTR [rbx+0x8],0x0
    0x2d08f60: pop    rbx
    0x2d08f61: ret
    */
    throw "TODO: reconstruct 0x2d08f50";
}
#endif // XP2 scaffold

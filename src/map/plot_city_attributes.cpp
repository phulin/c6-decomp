
#if 0 // XP2 scaffold
// GameCore::Map::Plot::ICityAttributes
// XP2 pending 0x243be60
GameCore::Map::Plot::ICityAttributes::ICityAttributes(const GameCore::Map::Plot::ICityAttributes &) {
    /* XP2 assembly
    0x243be60: mov    rax,QWORD PTR [rip+0x16d29f9]        # 3b0e860 <vtable for GameCore::Map::Plot::ICityAttributes+0x9de50>
    0x243be67: add    rax,0x10
    0x243be6b: mov    QWORD PTR [rdi],rax
    0x243be6e: ret
    */
    throw "TODO: reconstruct 0x243be60";
}
// XP2 pending 0x27bbb20
GameCore::Map::Plot::ICityAttributes::ICityAttributes(GameCore::Map::Plot::ICityAttributes &&) {
    /* XP2 assembly
    0x27bbb20: mov    rax,QWORD PTR [rip+0x1352d39]        # 3b0e860 <vtable for GameCore::Map::Plot::ICityAttributes+0x9de50>
    0x27bbb27: add    rax,0x10
    0x27bbb2b: mov    QWORD PTR [rdi],rax
    0x27bbb2e: ret
    */
    throw "TODO: reconstruct 0x27bbb20";
}
// XP2 pending 0x27bbc10
GameCore::Map::Plot::ICityAttributes::ICityAttributes() {
    /* XP2 assembly
    0x27bbc10: mov    rax,QWORD PTR [rip+0x1352c49]        # 3b0e860 <vtable for GameCore::Map::Plot::ICityAttributes+0x9de50>
    0x27bbc17: add    rax,0x10
    0x27bbc1b: mov    QWORD PTR [rdi],rax
    0x27bbc1e: ret
    */
    throw "TODO: reconstruct 0x27bbc10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Plot::CityAttributes
// XP2 pending 0x2426880
GameCore::Map::Plot::CityAttributes::CityAttributes(const GameCore::Map::Plot::CityAttributes &) {
    /* XP2 assembly
    0x2426880: push   r14
    0x2426882: push   rbx
    0x2426883: push   rax
    0x2426884: mov    r14,rsi
    0x2426887: mov    rbx,rdi
    0x242688a: call   1e14550 <GameCore::Map::Plot::ICityAttributes::ICityAttributes(GameCore::Map::Plot::ICityAttributes const&)@plt>
    0x242688f: mov    rax,QWORD PTR [rip+0x16f5a82]        # 3b1c318 <vtable for GameCore::Map::Plot::CityAttributes+0x39fc8>
    0x2426896: add    rax,0x10
    0x242689a: mov    QWORD PTR [rbx],rax
    0x242689d: mov    rax,QWORD PTR [r14+0x18]
    0x24268a1: mov    QWORD PTR [rbx+0x18],rax
    0x24268a5: movups xmm0,XMMWORD PTR [r14+0x8]
    0x24268aa: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24268ae: add    rsp,0x8
    0x24268b2: pop    rbx
    0x24268b3: pop    r14
    0x24268b5: ret
    */
    throw "TODO: reconstruct 0x2426880";
}
// XP2 pending 0x27bbae0
GameCore::Map::Plot::CityAttributes::CityAttributes(GameCore::Map::Plot::CityAttributes &&) {
    /* XP2 assembly
    0x27bbae0: push   r14
    0x27bbae2: push   rbx
    0x27bbae3: push   rax
    0x27bbae4: mov    r14,rsi
    0x27bbae7: mov    rbx,rdi
    0x27bbaea: call   1e92e20 <GameCore::Map::Plot::ICityAttributes::ICityAttributes(GameCore::Map::Plot::ICityAttributes&&)@plt>
    0x27bbaef: mov    rax,QWORD PTR [rip+0x1360822]        # 3b1c318 <vtable for GameCore::Map::Plot::CityAttributes+0x39fc8>
    0x27bbaf6: add    rax,0x10
    0x27bbafa: mov    QWORD PTR [rbx],rax
    0x27bbafd: mov    rax,QWORD PTR [r14+0x18]
    0x27bbb01: mov    QWORD PTR [rbx+0x18],rax
    0x27bbb05: movups xmm0,XMMWORD PTR [r14+0x8]
    0x27bbb0a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x27bbb0e: add    rsp,0x8
    0x27bbb12: pop    rbx
    0x27bbb13: pop    r14
    0x27bbb15: ret
    */
    throw "TODO: reconstruct 0x27bbae0";
}
// XP2 pending 0x27bbbf0
GameCore::Map::Plot::CityAttributes::CityAttributes() {
    /* XP2 assembly
    0x27bbbf0: push   rbx
    0x27bbbf1: mov    rbx,rdi
    0x27bbbf4: call   1f622a0 <GameCore::Map::Plot::ICityAttributes::ICityAttributes()@plt>
    0x27bbbf9: mov    rax,QWORD PTR [rip+0x1360718]        # 3b1c318 <vtable for GameCore::Map::Plot::CityAttributes+0x39fc8>
    0x27bbc00: add    rax,0x10
    0x27bbc04: mov    QWORD PTR [rbx],rax
    0x27bbc07: mov    rdi,rbx
    0x27bbc0a: pop    rbx
    0x27bbc0b: jmp    1ed53f0 <GameCore::Map::Plot::CityAttributes::Initialize()@plt>
    */
    throw "TODO: reconstruct 0x27bbbf0";
}
#endif // XP2 scaffold

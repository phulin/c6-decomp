
#if 0 // XP2 scaffold
// GameCore::Map::Feature::Eruption
// XP2 pending 0x2dd9750
GameCore::Map::Feature::Eruption::Eruption() {
    /* XP2 assembly
    0x2dd9750: mov    QWORD PTR [rdi],0x0
    0x2dd9757: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x2dd975e: ret
    */
    throw "TODO: reconstruct 0x2dd9750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::FeatureYields
// XP2 pending 0x2de1480
GameCore::Map::Feature::FeatureYields::~FeatureYields() {
    /* XP2 assembly
    0x2de1480: add    rdi,0x8
    0x2de1484: jmp    1f7bab0 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2de1480";
}
// XP2 pending 0x2de18c0
GameCore::Map::Feature::FeatureYields::FeatureYields(GameCore::Map::Feature::FeatureYields &&) {
    /* XP2 assembly
    0x2de18c0: mov    eax,DWORD PTR [rsi]
    0x2de18c2: mov    DWORD PTR [rdi],eax
    0x2de18c4: add    rdi,0x8
    0x2de18c8: add    rsi,0x8
    0x2de18cc: jmp    1e55700 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::vector(eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x2de18c0";
}
// XP2 pending 0x2de1b30
GameCore::Map::Feature::FeatureYields::FeatureYields() {
    /* XP2 assembly
    0x2de1b30: add    rdi,0x8
    0x2de1b34: jmp    1f578b0 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x2de1b30";
}
// XP2 pending 0x2de1c80
GameCore::Map::Feature::FeatureYields & GameCore::Map::Feature::FeatureYields::operator=(GameCore::Map::Feature::FeatureYields &&) {
    /* XP2 assembly
    0x2de1c80: push   rbx
    0x2de1c81: mov    rbx,rdi
    0x2de1c84: mov    eax,DWORD PTR [rsi]
    0x2de1c86: mov    DWORD PTR [rbx],eax
    0x2de1c88: lea    rdi,[rbx+0x8]
    0x2de1c8c: add    rsi,0x8
    0x2de1c90: call   1f85b40 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>&&)@plt>
    0x2de1c95: mov    rax,rbx
    0x2de1c98: pop    rbx
    0x2de1c99: ret
    */
    throw "TODO: reconstruct 0x2de1c80";
}
// XP2 pending 0x2dd9890
AutoVariableString GameCore::Map::Feature::FeatureYields::toString() const {
    /* XP2 assembly
    0x2dd9890: push   r14
    0x2dd9892: push   rbx
    0x2dd9893: push   rax
    0x2dd9894: mov    r14,rsi
    0x2dd9897: mov    rbx,rdi
    0x2dd989a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd989f: mov    esi,0x100
    0x2dd98a4: mov    rdi,rbx
    0x2dd98a7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd98ac: mov    edx,DWORD PTR [r14]
    0x2dd98af: lea    rsi,[rip+0x140589]        # 2f19e3f <typeinfo name for std::__1::__function::__base<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>+0x2cf>
    0x2dd98b6: xor    eax,eax
    0x2dd98b8: mov    rdi,rbx
    0x2dd98bb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd98c0: mov    rax,rbx
    0x2dd98c3: add    rsp,0x8
    0x2dd98c7: pop    rbx
    0x2dd98c8: pop    r14
    0x2dd98ca: ret
    0x2dd98cb: mov    r14,rax
    0x2dd98ce: mov    rdi,rbx
    0x2dd98d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd98d6: mov    rdi,r14
    0x2dd98d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dd9890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::IManager
// XP2 pending 0x28150b0
GameCore::Map::Feature::IManager::IManager() {
    /* XP2 assembly
    0x28150b0: mov    rax,QWORD PTR [rip+0x12f5099]        # 3b0a150 <vtable for GameCore::Map::Feature::IManager+0x51008>
    0x28150b7: add    rax,0x10
    0x28150bb: mov    QWORD PTR [rdi],rax
    0x28150be: ret
    */
    throw "TODO: reconstruct 0x28150b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::IVolcano
// XP2 pending 0x2dd9be0
GameCore::Map::Feature::IVolcano::IVolcano() {
    /* XP2 assembly
    0x2dd9be0: mov    rax,QWORD PTR [rip+0xd3ab69]        # 3b14750 <vtable for GameCore::Map::Feature::IVolcano+0xf9a8>
    0x2dd9be7: add    rax,0x10
    0x2dd9beb: mov    QWORD PTR [rdi],rax
    0x2dd9bee: ret
    */
    throw "TODO: reconstruct 0x2dd9be0";
}
// XP2 pending 0x2ddce30
GameCore::Map::Feature::IVolcano::IVolcano(const GameCore::Map::Feature::IVolcano &) {
    /* XP2 assembly
    0x2ddce30: mov    rax,QWORD PTR [rip+0xd37919]        # 3b14750 <vtable for GameCore::Map::Feature::IVolcano+0xf9a8>
    0x2ddce37: add    rax,0x10
    0x2ddce3b: mov    QWORD PTR [rdi],rax
    0x2ddce3e: ret
    */
    throw "TODO: reconstruct 0x2ddce30";
}
// XP2 pending 0x2ddd2b0
GameCore::Map::Feature::IVolcano & GameCore::Map::Feature::IVolcano::operator=(const GameCore::Map::Feature::IVolcano &) {
    /* XP2 assembly
    0x2ddd2b0: mov    rax,rdi
    0x2ddd2b3: ret
    */
    throw "TODO: reconstruct 0x2ddd2b0";
}
// XP2 pending 0x2dd9c20
GameCore::Map::Feature::IVolcano::~IVolcano() {
    /* XP2 assembly
    0x2dd9c20: ret
    */
    throw "TODO: reconstruct 0x2dd9c20";
}
// XP2 pending 0x2dd9c30
GameCore::Map::Feature::IVolcano::~IVolcano() {
    /* XP2 assembly
    0x2dd9c30: ud2
    */
    throw "TODO: reconstruct 0x2dd9c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::Ice
// XP2 pending 0x2dd98e0
AutoVariableString GameCore::Map::Feature::Ice::toString() const {
    /* XP2 assembly
    0x2dd98e0: push   r14
    0x2dd98e2: push   rbx
    0x2dd98e3: push   rax
    0x2dd98e4: mov    r14,rsi
    0x2dd98e7: mov    rbx,rdi
    0x2dd98ea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd98ef: mov    esi,0x100
    0x2dd98f4: mov    rdi,rbx
    0x2dd98f7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd98fc: mov    edx,DWORD PTR [r14]
    0x2dd98ff: mov    ecx,DWORD PTR [r14+0x4]
    0x2dd9903: lea    rsi,[rip+0x1c2f49]        # 2f9c853 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x503>
    0x2dd990a: xor    eax,eax
    0x2dd990c: mov    rdi,rbx
    0x2dd990f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd9914: mov    rax,rbx
    0x2dd9917: add    rsp,0x8
    0x2dd991b: pop    rbx
    0x2dd991c: pop    r14
    0x2dd991e: ret
    0x2dd991f: mov    r14,rax
    0x2dd9922: mov    rdi,rbx
    0x2dd9925: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd992a: mov    rdi,r14
    0x2dd992d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dd98e0";
}
// XP2 pending 0x2dd9840
GameCore::Map::Feature::Ice::Ice() {
    /* XP2 assembly
    0x2dd9840: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2dd9847: ret
    */
    throw "TODO: reconstruct 0x2dd9840";
}
#endif // XP2 scaffold

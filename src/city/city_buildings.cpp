
#if 0 // XP2 scaffold
// GameCore::City::BuildingName
// XP2 pending 0x2869ed0
GameCore::City::BuildingName::BuildingName(const GameCore::City::BuildingName &) {
    /* XP2 assembly
    0x2869ed0: mov    eax,DWORD PTR [rsi]
    0x2869ed2: mov    DWORD PTR [rdi],eax
    0x2869ed4: add    rdi,0x8
    0x2869ed8: add    rsi,0x8
    0x2869edc: jmp    1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    */
    throw "TODO: reconstruct 0x2869ed0";
}
// XP2 pending 0x2869ef0
GameCore::City::BuildingName::~BuildingName() {
    /* XP2 assembly
    0x2869ef0: add    rdi,0x8
    0x2869ef4: jmp    1e2f960 <Localization::String::~String()@plt>
    */
    throw "TODO: reconstruct 0x2869ef0";
}
// XP2 pending 0x286a000
GameCore::City::BuildingName::BuildingName() {
    /* XP2 assembly
    0x286a000: add    rdi,0x8
    0x286a004: jmp    1eeb740 <Localization::String::String()@plt>
    */
    throw "TODO: reconstruct 0x286a000";
}
// XP2 pending 0x286b5d0
GameCore::City::BuildingName::BuildingName(GameCore::City::BuildingName &&) {
    /* XP2 assembly
    0x286b5d0: mov    eax,DWORD PTR [rsi]
    0x286b5d2: mov    DWORD PTR [rdi],eax
    0x286b5d4: add    rdi,0x8
    0x286b5d8: add    rsi,0x8
    0x286b5dc: jmp    1f16c20 <Localization::String::String(Localization::String&&)@plt>
    */
    throw "TODO: reconstruct 0x286b5d0";
}
// XP2 pending 0x286b740
GameCore::City::BuildingName & GameCore::City::BuildingName::operator=(GameCore::City::BuildingName &&) {
    /* XP2 assembly
    0x286b740: push   rbx
    0x286b741: mov    rbx,rdi
    0x286b744: mov    eax,DWORD PTR [rsi]
    0x286b746: mov    DWORD PTR [rbx],eax
    0x286b748: lea    rdi,[rbx+0x8]
    0x286b74c: add    rsi,0x8
    0x286b750: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x286b755: mov    rax,rbx
    0x286b758: pop    rbx
    0x286b759: ret
    */
    throw "TODO: reconstruct 0x286b740";
}
// XP2 pending 0x286bc60
GameCore::City::BuildingName & GameCore::City::BuildingName::operator=(const GameCore::City::BuildingName &) {
    /* XP2 assembly
    0x286bc60: push   rbx
    0x286bc61: mov    rbx,rdi
    0x286bc64: mov    eax,DWORD PTR [rsi]
    0x286bc66: mov    DWORD PTR [rbx],eax
    0x286bc68: lea    rdi,[rbx+0x8]
    0x286bc6c: add    rsi,0x8
    0x286bc70: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x286bc75: mov    rax,rbx
    0x286bc78: pop    rbx
    0x286bc79: ret
    */
    throw "TODO: reconstruct 0x286bc60";
}
// XP2 pending 0x28634a0
AutoVariableString GameCore::City::BuildingName::toString() const {
    /* XP2 assembly
    0x28634a0: push   r14
    0x28634a2: push   rbx
    0x28634a3: push   rax
    0x28634a4: mov    r14,rsi
    0x28634a7: mov    rbx,rdi
    0x28634aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28634af: mov    esi,0x20
    0x28634b4: mov    rdi,rbx
    0x28634b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28634bc: mov    edx,DWORD PTR [r14]
    0x28634bf: lea    rsi,[rip+0x6bddac]        # 2f21272 <Serialization::CurrentVersion+0x82>
    0x28634c6: xor    eax,eax
    0x28634c8: mov    rdi,rbx
    0x28634cb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28634d0: mov    rax,rbx
    0x28634d3: add    rsp,0x8
    0x28634d7: pop    rbx
    0x28634d8: pop    r14
    0x28634da: ret
    0x28634db: mov    r14,rax
    0x28634de: mov    rdi,rbx
    0x28634e1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28634e6: mov    rdi,r14
    0x28634e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28634a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::BuildingYieldModifier
// XP2 pending 0x2863320
AutoVariableString GameCore::City::BuildingYieldModifier::toString() const {
    /* XP2 assembly
    0x2863320: push   r14
    0x2863322: push   rbx
    0x2863323: push   rax
    0x2863324: mov    rbx,rsi
    0x2863327: mov    r14,rdi
    0x286332a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286332f: mov    esi,0x20
    0x2863334: mov    rdi,r14
    0x2863337: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286333c: mov    edx,DWORD PTR [rbx]
    0x286333e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2863341: mov    r8d,DWORD PTR [rbx+0x8]
    0x2863345: lea    rsi,[rip+0x6bdea8]        # 2f211f4 <Serialization::CurrentVersion+0x4>
    0x286334c: xor    eax,eax
    0x286334e: mov    rdi,r14
    0x2863351: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2863356: mov    rax,r14
    0x2863359: add    rsp,0x8
    0x286335d: pop    rbx
    0x286335e: pop    r14
    0x2863360: ret
    0x2863361: mov    rbx,rax
    0x2863364: mov    rdi,r14
    0x2863367: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286336c: mov    rdi,rbx
    0x286336f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2863320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::ExtraGreatWorkSlots
// XP2 pending 0x28633e0
AutoVariableString GameCore::City::ExtraGreatWorkSlots::toString() const {
    /* XP2 assembly
    0x28633e0: push   r14
    0x28633e2: push   rbx
    0x28633e3: push   rax
    0x28633e4: mov    rbx,rsi
    0x28633e7: mov    r14,rdi
    0x28633ea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28633ef: mov    esi,0x20
    0x28633f4: mov    rdi,r14
    0x28633f7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28633fc: mov    edx,DWORD PTR [rbx]
    0x28633fe: mov    ecx,DWORD PTR [rbx+0x4]
    0x2863401: mov    r8d,DWORD PTR [rbx+0x8]
    0x2863405: lea    rsi,[rip+0x6bde14]        # 2f21220 <Serialization::CurrentVersion+0x30>
    0x286340c: xor    eax,eax
    0x286340e: mov    rdi,r14
    0x2863411: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2863416: mov    rax,r14
    0x2863419: add    rsp,0x8
    0x286341d: pop    rbx
    0x286341e: pop    r14
    0x2863420: ret
    0x2863421: mov    rbx,rax
    0x2863424: mov    rdi,r14
    0x2863427: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286342c: mov    rdi,rbx
    0x286342f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28633e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::GreatWorkBuilding
// XP2 pending 0x2868c30
GameCore::City::GreatWorkBuilding::~GreatWorkBuilding() {
    /* XP2 assembly
    0x2868c30: add    rdi,0x8
    0x2868c34: jmp    1f21520 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2868c30";
}
// XP2 pending 0x28634f0
GameCore::City::GreatWorkBuilding::GreatWorkBuilding() {
    /* XP2 assembly
    0x28634f0: push   rbx
    0x28634f1: mov    rbx,rdi
    0x28634f4: lea    rdi,[rbx+0x8]
    0x28634f8: call   1f44e10 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x28634fd: mov    DWORD PTR [rbx],0xffffffff
    0x2863503: pop    rbx
    0x2863504: ret
    */
    throw "TODO: reconstruct 0x28634f0";
}
// XP2 pending 0x2863560
GameCore::City::GreatWorkBuilding & GameCore::City::GreatWorkBuilding::operator=(const GameCore::City::GreatWorkBuilding & rhs) {
    /* XP2 assembly
    0x2863560: push   rbx
    0x2863561: mov    rbx,rdi
    0x2863564: mov    eax,DWORD PTR [rsi]
    0x2863566: mov    DWORD PTR [rbx],eax
    0x2863568: add    rsi,0x8
    0x286356c: lea    rdi,[rbx+0x8]
    0x2863570: call   1e328d0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2863575: mov    rax,rbx
    0x2863578: pop    rbx
    0x2863579: ret
    */
    throw "TODO: reconstruct 0x2863560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::WonderYieldModifier
// XP2 pending 0x2863380
AutoVariableString GameCore::City::WonderYieldModifier::toString() const {
    /* XP2 assembly
    0x2863380: push   r14
    0x2863382: push   rbx
    0x2863383: push   rax
    0x2863384: mov    r14,rsi
    0x2863387: mov    rbx,rdi
    0x286338a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286338f: mov    esi,0x20
    0x2863394: mov    rdi,rbx
    0x2863397: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286339c: mov    edx,DWORD PTR [r14]
    0x286339f: mov    ecx,DWORD PTR [r14+0x4]
    0x28633a3: lea    rsi,[rip+0x6bde5a]        # 2f21204 <Serialization::CurrentVersion+0x14>
    0x28633aa: xor    eax,eax
    0x28633ac: mov    rdi,rbx
    0x28633af: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28633b4: mov    rax,rbx
    0x28633b7: add    rsp,0x8
    0x28633bb: pop    rbx
    0x28633bc: pop    r14
    0x28633be: ret
    0x28633bf: mov    r14,rax
    0x28633c2: mov    rdi,rbx
    0x28633c5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28633ca: mov    rdi,r14
    0x28633cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2863380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::YieldChangeFromFeatures
// XP2 pending 0x2863440
AutoVariableString GameCore::City::YieldChangeFromFeatures::toString() const {
    /* XP2 assembly
    0x2863440: push   r14
    0x2863442: push   rbx
    0x2863443: push   rax
    0x2863444: mov    rbx,rsi
    0x2863447: mov    r14,rdi
    0x286344a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286344f: mov    esi,0x20
    0x2863454: mov    rdi,r14
    0x2863457: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286345c: mov    edx,DWORD PTR [rbx]
    0x286345e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2863461: mov    r8d,DWORD PTR [rbx+0x8]
    0x2863465: lea    rsi,[rip+0x6bdddd]        # 2f21249 <Serialization::CurrentVersion+0x59>
    0x286346c: xor    eax,eax
    0x286346e: mov    rdi,r14
    0x2863471: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2863476: mov    rax,r14
    0x2863479: add    rsp,0x8
    0x286347d: pop    rbx
    0x286347e: pop    r14
    0x2863480: ret
    0x2863481: mov    rbx,rax
    0x2863484: mov    rdi,r14
    0x2863487: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286348c: mov    rdi,rbx
    0x286348f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2863440";
}
#endif // XP2 scaffold

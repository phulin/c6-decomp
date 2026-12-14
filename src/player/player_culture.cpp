
#if 0 // XP2 scaffold
// GameCore::Player::BuildingFavor
// XP2 pending 0x2a81900
GameCore::Player::BuildingFavor::BuildingFavor() {
    /* XP2 assembly
    0x2a81900: mov    eax,0xffffffff
    0x2a81905: mov    QWORD PTR [rdi],rax
    0x2a81908: ret
    */
    throw "TODO: reconstruct 0x2a81900";
}
// XP2 pending 0x2a81d60
AutoVariableString GameCore::Player::BuildingFavor::toString() const {
    /* XP2 assembly
    0x2a81d60: push   r14
    0x2a81d62: push   rbx
    0x2a81d63: push   rax
    0x2a81d64: mov    r14,rsi
    0x2a81d67: mov    rbx,rdi
    0x2a81d6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81d6f: mov    esi,0x100
    0x2a81d74: mov    rdi,rbx
    0x2a81d77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81d7c: mov    edx,DWORD PTR [r14]
    0x2a81d7f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81d83: lea    rsi,[rip+0x4d7227]        # 2f58fb1 <Serialization::CurrentVersion+0x1055>
    0x2a81d8a: xor    eax,eax
    0x2a81d8c: mov    rdi,rbx
    0x2a81d8f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81d94: mov    rax,rbx
    0x2a81d97: add    rsp,0x8
    0x2a81d9b: pop    rbx
    0x2a81d9c: pop    r14
    0x2a81d9e: ret
    0x2a81d9f: mov    r14,rax
    0x2a81da2: mov    rdi,rbx
    0x2a81da5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81daa: mov    rdi,r14
    0x2a81dad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CultureBombTrigger
// XP2 pending 0x2a81340
GameCore::Player::CultureBombTrigger::CultureBombTrigger() {
    /* XP2 assembly
    0x2a81340: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2a81347: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x2a8134e: mov    BYTE PTR [rdi+0xc],0x1
    0x2a81352: ret
    */
    throw "TODO: reconstruct 0x2a81340";
}
// XP2 pending 0x2a81b80
AutoVariableString GameCore::Player::CultureBombTrigger::toString() const {
    /* XP2 assembly
    0x2a81b80: push   r14
    0x2a81b82: push   rbx
    0x2a81b83: push   rax
    0x2a81b84: mov    rbx,rsi
    0x2a81b87: mov    r14,rdi
    0x2a81b8a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81b8f: mov    esi,0x20
    0x2a81b94: mov    rdi,r14
    0x2a81b97: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81b9c: mov    edx,DWORD PTR [rbx]
    0x2a81b9e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a81ba1: mov    r8d,DWORD PTR [rbx+0x8]
    0x2a81ba5: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2a81baa: lea    rsi,[rip+0x4d733c]        # 2f58eed <Serialization::CurrentVersion+0xf91>
    0x2a81bb1: xor    eax,eax
    0x2a81bb3: mov    rdi,r14
    0x2a81bb6: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81bbb: mov    rax,r14
    0x2a81bbe: add    rsp,0x8
    0x2a81bc2: pop    rbx
    0x2a81bc3: pop    r14
    0x2a81bc5: ret
    0x2a81bc6: mov    rbx,rax
    0x2a81bc9: mov    rdi,r14
    0x2a81bcc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81bd1: mov    rdi,rbx
    0x2a81bd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::FeatureUnlock
// XP2 pending 0x2a81be0
AutoVariableString GameCore::Player::FeatureUnlock::toString() const {
    /* XP2 assembly
    0x2a81be0: push   r14
    0x2a81be2: push   rbx
    0x2a81be3: push   rax
    0x2a81be4: mov    r14,rsi
    0x2a81be7: mov    rbx,rdi
    0x2a81bea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81bef: mov    esi,0x100
    0x2a81bf4: mov    rdi,rbx
    0x2a81bf7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81bfc: mov    edx,DWORD PTR [r14]
    0x2a81bff: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81c03: lea    rsi,[rip+0x4d732b]        # 2f58f35 <Serialization::CurrentVersion+0xfd9>
    0x2a81c0a: xor    eax,eax
    0x2a81c0c: mov    rdi,rbx
    0x2a81c0f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81c14: mov    rax,rbx
    0x2a81c17: add    rsp,0x8
    0x2a81c1b: pop    rbx
    0x2a81c1c: pop    r14
    0x2a81c1e: ret
    0x2a81c1f: mov    r14,rax
    0x2a81c22: mov    rdi,rbx
    0x2a81c25: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81c2a: mov    rdi,r14
    0x2a81c2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81be0";
}
// XP2 pending 0x2a812a0
GameCore::Player::FeatureUnlock::FeatureUnlock() {
    /* XP2 assembly
    0x2a812a0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2a812a7: ret
    */
    throw "TODO: reconstruct 0x2a812a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GovernmentSlot
// XP2 pending 0x2a819a0
AutoVariableString GameCore::Player::GovernmentSlot::toString() const {
    /* XP2 assembly
    0x2a819a0: push   r14
    0x2a819a2: push   rbx
    0x2a819a3: push   rax
    0x2a819a4: mov    r14,rsi
    0x2a819a7: mov    rbx,rdi
    0x2a819aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a819af: mov    esi,0x20
    0x2a819b4: mov    rdi,rbx
    0x2a819b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a819bc: mov    edx,DWORD PTR [r14]
    0x2a819bf: mov    ecx,DWORD PTR [r14+0x4]
    0x2a819c3: lea    rsi,[rip+0x4d7479]        # 2f58e43 <Serialization::CurrentVersion+0xee7>
    0x2a819ca: xor    eax,eax
    0x2a819cc: mov    rdi,rbx
    0x2a819cf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a819d4: mov    rax,rbx
    0x2a819d7: add    rsp,0x8
    0x2a819db: pop    rbx
    0x2a819dc: pop    r14
    0x2a819de: ret
    0x2a819df: mov    r14,rax
    0x2a819e2: mov    rdi,rbx
    0x2a819e5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a819ea: mov    rdi,r14
    0x2a819ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a819a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GovernmentSlotReplacement
// XP2 pending 0x2a81a00
AutoVariableString GameCore::Player::GovernmentSlotReplacement::toString() const {
    /* XP2 assembly
    0x2a81a00: push   r14
    0x2a81a02: push   rbx
    0x2a81a03: push   rax
    0x2a81a04: mov    r14,rsi
    0x2a81a07: mov    rbx,rdi
    0x2a81a0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81a0f: mov    esi,0x20
    0x2a81a14: mov    rdi,rbx
    0x2a81a17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81a1c: mov    edx,DWORD PTR [r14]
    0x2a81a1f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81a23: lea    rsi,[rip+0x4d7437]        # 2f58e61 <Serialization::CurrentVersion+0xf05>
    0x2a81a2a: xor    eax,eax
    0x2a81a2c: mov    rdi,rbx
    0x2a81a2f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81a34: mov    rax,rbx
    0x2a81a37: add    rsp,0x8
    0x2a81a3b: pop    rbx
    0x2a81a3c: pop    r14
    0x2a81a3e: ret
    0x2a81a3f: mov    r14,rax
    0x2a81a42: mov    rdi,rbx
    0x2a81a45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81a4a: mov    rdi,r14
    0x2a81a4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GovernmentTypeSlotModifier
// XP2 pending 0x2a81a60
AutoVariableString GameCore::Player::GovernmentTypeSlotModifier::toString() const {
    /* XP2 assembly
    0x2a81a60: push   r14
    0x2a81a62: push   rbx
    0x2a81a63: push   rax
    0x2a81a64: mov    rbx,rsi
    0x2a81a67: mov    r14,rdi
    0x2a81a6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81a6f: mov    esi,0x20
    0x2a81a74: mov    rdi,r14
    0x2a81a77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81a7c: mov    edx,DWORD PTR [rbx]
    0x2a81a7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a81a81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2a81a85: lea    rsi,[rip+0x4d73f7]        # 2f58e83 <Serialization::CurrentVersion+0xf27>
    0x2a81a8c: xor    eax,eax
    0x2a81a8e: mov    rdi,r14
    0x2a81a91: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81a96: mov    rax,r14
    0x2a81a99: add    rsp,0x8
    0x2a81a9d: pop    rbx
    0x2a81a9e: pop    r14
    0x2a81aa0: ret
    0x2a81aa1: mov    rbx,rax
    0x2a81aa4: mov    rdi,r14
    0x2a81aa7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81aac: mov    rdi,rbx
    0x2a81aaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::PolicyFavor
// XP2 pending 0x2a81880
GameCore::Player::PolicyFavor::PolicyFavor() {
    /* XP2 assembly
    0x2a81880: mov    eax,0xffffffff
    0x2a81885: mov    QWORD PTR [rdi],rax
    0x2a81888: ret
    */
    throw "TODO: reconstruct 0x2a81880";
}
// XP2 pending 0x2a81d00
AutoVariableString GameCore::Player::PolicyFavor::toString() const {
    /* XP2 assembly
    0x2a81d00: push   r14
    0x2a81d02: push   rbx
    0x2a81d03: push   rax
    0x2a81d04: mov    r14,rsi
    0x2a81d07: mov    rbx,rdi
    0x2a81d0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81d0f: mov    esi,0x100
    0x2a81d14: mov    rdi,rbx
    0x2a81d17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81d1c: mov    edx,DWORD PTR [r14]
    0x2a81d1f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81d23: lea    rsi,[rip+0x4d7264]        # 2f58f8e <Serialization::CurrentVersion+0x1032>
    0x2a81d2a: xor    eax,eax
    0x2a81d2c: mov    rdi,rbx
    0x2a81d2f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81d34: mov    rax,rbx
    0x2a81d37: add    rsp,0x8
    0x2a81d3b: pop    rbx
    0x2a81d3c: pop    r14
    0x2a81d3e: ret
    0x2a81d3f: mov    r14,rax
    0x2a81d42: mov    rdi,rbx
    0x2a81d45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81d4a: mov    rdi,r14
    0x2a81d4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TourismIntoFavor
// XP2 pending 0x2a81760
GameCore::Player::TourismIntoFavor::TourismIntoFavor() {
    /* XP2 assembly
    0x2a81760: mov    QWORD PTR [rdi],0x0
    0x2a81767: ret
    */
    throw "TODO: reconstruct 0x2a81760";
}
// XP2 pending 0x2a81c40
AutoVariableString GameCore::Player::TourismIntoFavor::toString() const {
    /* XP2 assembly
    0x2a81c40: push   r14
    0x2a81c42: push   rbx
    0x2a81c43: push   rax
    0x2a81c44: mov    r14,rsi
    0x2a81c47: mov    rbx,rdi
    0x2a81c4a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81c4f: mov    esi,0x20
    0x2a81c54: mov    rdi,rbx
    0x2a81c57: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81c5c: mov    edx,DWORD PTR [r14]
    0x2a81c5f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81c63: lea    rsi,[rip+0x4d72e6]        # 2f58f50 <Serialization::CurrentVersion+0xff4>
    0x2a81c6a: xor    eax,eax
    0x2a81c6c: mov    rdi,rbx
    0x2a81c6f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81c74: mov    rax,rbx
    0x2a81c77: add    rsp,0x8
    0x2a81c7b: pop    rbx
    0x2a81c7c: pop    r14
    0x2a81c7e: ret
    0x2a81c7f: mov    r14,rax
    0x2a81c82: mov    rdi,rbx
    0x2a81c85: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81c8a: mov    rdi,r14
    0x2a81c8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TourismLocation
// XP2 pending 0x2a81580
GameCore::Player::TourismLocation::TourismLocation() {
    /* XP2 assembly
    0x2a81580: add    rdi,0x8
    0x2a81584: jmp    1e23410 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x2a81580";
}
// XP2 pending 0x2a815e0
GameCore::Player::TourismLocation::~TourismLocation() {
    /* XP2 assembly
    0x2a815e0: add    rdi,0x8
    0x2a815e4: jmp    1f834f0 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2a815e0";
}
// XP2 pending 0x2a8edc0
GameCore::Player::TourismLocation::TourismLocation(GameCore::Player::TourismLocation &&) {
    /* XP2 assembly
    0x2a8edc0: mov    rax,QWORD PTR [rsi]
    0x2a8edc3: mov    QWORD PTR [rdi],rax
    0x2a8edc6: add    rdi,0x8
    0x2a8edca: add    rsi,0x8
    0x2a8edce: jmp    1e7a930 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::vector(eastl::vector<GameCore::Player::TouristCount, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x2a8edc0";
}
// XP2 pending 0x2a8f140
GameCore::Player::TourismLocation & GameCore::Player::TourismLocation::operator=(GameCore::Player::TourismLocation &&) {
    /* XP2 assembly
    0x2a8f140: push   rbx
    0x2a8f141: mov    rbx,rdi
    0x2a8f144: mov    rax,QWORD PTR [rsi]
    0x2a8f147: mov    QWORD PTR [rbx],rax
    0x2a8f14a: lea    rdi,[rbx+0x8]
    0x2a8f14e: add    rsi,0x8
    0x2a8f152: call   1f66350 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::operator=(eastl::vector<GameCore::Player::TouristCount, eastl::allocator>&&)@plt>
    0x2a8f157: mov    rax,rbx
    0x2a8f15a: pop    rbx
    0x2a8f15b: ret
    */
    throw "TODO: reconstruct 0x2a8f140";
}
// XP2 pending 0x2a98c90
GameCore::Player::TourismLocation & GameCore::Player::TourismLocation::operator=(const GameCore::Player::TourismLocation &) {
    /* XP2 assembly
    0x2a98c90: push   rbx
    0x2a98c91: mov    rbx,rdi
    0x2a98c94: mov    rax,QWORD PTR [rsi]
    0x2a98c97: mov    QWORD PTR [rbx],rax
    0x2a98c9a: lea    rdi,[rbx+0x8]
    0x2a98c9e: add    rsi,0x8
    0x2a98ca2: call   1e56950 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::operator=(eastl::vector<GameCore::Player::TouristCount, eastl::allocator> const&)@plt>
    0x2a98ca7: mov    rax,rbx
    0x2a98caa: pop    rbx
    0x2a98cab: ret
    */
    throw "TODO: reconstruct 0x2a98c90";
}
// XP2 pending 0x2a98fd0
GameCore::Player::TourismLocation::TourismLocation(const GameCore::Player::TourismLocation &) {
    /* XP2 assembly
    0x2a98fd0: mov    rax,QWORD PTR [rsi]
    0x2a98fd3: mov    QWORD PTR [rdi],rax
    0x2a98fd6: add    rdi,0x8
    0x2a98fda: add    rsi,0x8
    0x2a98fde: jmp    1ec1b50 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::vector(eastl::vector<GameCore::Player::TouristCount, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2a98fd0";
}
// XP2 pending 0x2a81b20
AutoVariableString GameCore::Player::TourismLocation::toString() const {
    /* XP2 assembly
    0x2a81b20: push   r14
    0x2a81b22: push   rbx
    0x2a81b23: push   rax
    0x2a81b24: mov    r14,rsi
    0x2a81b27: mov    rbx,rdi
    0x2a81b2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81b2f: mov    esi,0x20
    0x2a81b34: mov    rdi,rbx
    0x2a81b37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81b3c: mov    edx,DWORD PTR [r14]
    0x2a81b3f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81b43: lea    rsi,[rip+0x4d737e]        # 2f58ec8 <Serialization::CurrentVersion+0xf6c>
    0x2a81b4a: xor    eax,eax
    0x2a81b4c: mov    rdi,rbx
    0x2a81b4f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81b54: mov    rax,rbx
    0x2a81b57: add    rsp,0x8
    0x2a81b5b: pop    rbx
    0x2a81b5c: pop    r14
    0x2a81b5e: ret
    0x2a81b5f: mov    r14,rax
    0x2a81b62: mov    rdi,rbx
    0x2a81b65: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81b6a: mov    rdi,r14
    0x2a81b6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TouristCount
// XP2 pending 0x2a81ac0
AutoVariableString GameCore::Player::TouristCount::toString() const {
    /* XP2 assembly
    0x2a81ac0: push   r14
    0x2a81ac2: push   rbx
    0x2a81ac3: push   rax
    0x2a81ac4: mov    r14,rsi
    0x2a81ac7: mov    rbx,rdi
    0x2a81aca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81acf: mov    esi,0x20
    0x2a81ad4: mov    rdi,rbx
    0x2a81ad7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81adc: mov    edx,DWORD PTR [r14]
    0x2a81adf: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81ae3: lea    rsi,[rip+0x4d73c0]        # 2f58eaa <Serialization::CurrentVersion+0xf4e>
    0x2a81aea: xor    eax,eax
    0x2a81aec: mov    rdi,rbx
    0x2a81aef: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81af4: mov    rax,rbx
    0x2a81af7: add    rsp,0x8
    0x2a81afb: pop    rbx
    0x2a81afc: pop    r14
    0x2a81afe: ret
    0x2a81aff: mov    r14,rax
    0x2a81b02: mov    rdi,rbx
    0x2a81b05: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81b0a: mov    rdi,r14
    0x2a81b0d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a81ac0";
}
#endif // XP2 scaffold

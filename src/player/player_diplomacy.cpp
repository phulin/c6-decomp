
#if 0 // XP2 scaffold
// GameCore::Player::BannedDiploActionsSpecificCivilizations
// XP2 pending 0x2ab8f20
AutoVariableString GameCore::Player::BannedDiploActionsSpecificCivilizations::toString() const {
    /* XP2 assembly
    0x2ab8f20: push   r14
    0x2ab8f22: push   rbx
    0x2ab8f23: push   rax
    0x2ab8f24: mov    r14,rsi
    0x2ab8f27: mov    rbx,rdi
    0x2ab8f2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8f2f: mov    esi,0x100
    0x2ab8f34: mov    rdi,rbx
    0x2ab8f37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8f3c: mov    edx,DWORD PTR [r14]
    0x2ab8f3f: mov    ecx,DWORD PTR [r14+0x4]
    0x2ab8f43: lea    rsi,[rip+0x4a2533]        # 2f5b47d <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x19ed>
    0x2ab8f4a: xor    eax,eax
    0x2ab8f4c: mov    rdi,rbx
    0x2ab8f4f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8f54: mov    rax,rbx
    0x2ab8f57: add    rsp,0x8
    0x2ab8f5b: pop    rbx
    0x2ab8f5c: pop    r14
    0x2ab8f5e: ret
    0x2ab8f5f: mov    r14,rax
    0x2ab8f62: mov    rdi,rbx
    0x2ab8f65: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8f6a: mov    rdi,r14
    0x2ab8f6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CasusBelliData
// XP2 pending 0x2ab8d10
AutoVariableString GameCore::Player::CasusBelliData::toString() const {
    /* XP2 assembly
    0x2ab8d10: push   r15
    0x2ab8d12: push   r14
    0x2ab8d14: push   r12
    0x2ab8d16: push   rbx
    0x2ab8d17: push   rax
    0x2ab8d18: mov    rbx,rsi
    0x2ab8d1b: mov    r14,rdi
    0x2ab8d1e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8d23: movzx  edx,BYTE PTR [rbx]
    0x2ab8d26: movzx  ecx,BYTE PTR [rbx+0x1]
    0x2ab8d2a: movzx  r8d,BYTE PTR [rbx+0x2]
    0x2ab8d2f: movzx  r9d,BYTE PTR [rbx+0x3]
    0x2ab8d34: movzx  r10d,BYTE PTR [rbx+0x4]
    0x2ab8d39: movzx  r11d,BYTE PTR [rbx+0x5]
    0x2ab8d3e: movzx  r15d,BYTE PTR [rbx+0x6]
    0x2ab8d43: movzx  r12d,BYTE PTR [rbx+0x7]
    0x2ab8d48: movzx  ebx,BYTE PTR [rbx+0x8]
    0x2ab8d4c: sub    rsp,0x8
    0x2ab8d50: lea    rsi,[rip+0x4a2557]        # 2f5b2ae <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x181e>
    0x2ab8d57: mov    eax,0x0
    0x2ab8d5c: mov    rdi,r14
    0x2ab8d5f: push   rbx
    0x2ab8d60: push   r12
    0x2ab8d62: push   r15
    0x2ab8d64: push   r11
    0x2ab8d66: push   r10
    0x2ab8d68: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8d6d: add    rsp,0x30
    0x2ab8d71: mov    rax,r14
    0x2ab8d74: add    rsp,0x8
    0x2ab8d78: pop    rbx
    0x2ab8d79: pop    r12
    0x2ab8d7b: pop    r14
    0x2ab8d7d: pop    r15
    0x2ab8d7f: ret
    0x2ab8d80: mov    rbx,rax
    0x2ab8d83: mov    rdi,r14
    0x2ab8d86: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8d8b: mov    rdi,rbx
    0x2ab8d8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8d10";
}
// XP2 pending 0x2acc2f0
GameCore::Player::CasusBelliData::CasusBelliData() {
    /* XP2 assembly
    0x2acc2f0: mov    BYTE PTR [rdi+0x8],0x0
    0x2acc2f4: mov    QWORD PTR [rdi],0x0
    0x2acc2fb: ret
    */
    throw "TODO: reconstruct 0x2acc2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CityWarWeariness
// XP2 pending 0x2ab8cc0
AutoVariableString GameCore::Player::CityWarWeariness::toString() const {
    /* XP2 assembly
    0x2ab8cc0: push   r14
    0x2ab8cc2: push   rbx
    0x2ab8cc3: push   rax
    0x2ab8cc4: mov    rbx,rsi
    0x2ab8cc7: mov    r14,rdi
    0x2ab8cca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8ccf: mov    edx,DWORD PTR [rbx]
    0x2ab8cd1: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8cd4: lea    rsi,[rip+0x4a25b2]        # 2f5b28d <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x17fd>
    0x2ab8cdb: xor    eax,eax
    0x2ab8cdd: mov    rdi,r14
    0x2ab8ce0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8ce5: mov    rax,r14
    0x2ab8ce8: add    rsp,0x8
    0x2ab8cec: pop    rbx
    0x2ab8ced: pop    r14
    0x2ab8cef: ret
    0x2ab8cf0: mov    rbx,rax
    0x2ab8cf3: mov    rdi,r14
    0x2ab8cf6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8cfb: mov    rdi,rbx
    0x2ab8cfe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiploActionPrereqOverride
// XP2 pending 0x2ab8ec0
AutoVariableString GameCore::Player::DiploActionPrereqOverride::toString() const {
    /* XP2 assembly
    0x2ab8ec0: push   r14
    0x2ab8ec2: push   rbx
    0x2ab8ec3: push   rax
    0x2ab8ec4: mov    rbx,rsi
    0x2ab8ec7: mov    r14,rdi
    0x2ab8eca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8ecf: mov    esi,0x100
    0x2ab8ed4: mov    rdi,r14
    0x2ab8ed7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8edc: mov    edx,DWORD PTR [rbx]
    0x2ab8ede: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8ee1: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8ee5: lea    rsi,[rip+0x4a2562]        # 2f5b44e <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x19be>
    0x2ab8eec: xor    eax,eax
    0x2ab8eee: mov    rdi,r14
    0x2ab8ef1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8ef6: mov    rax,r14
    0x2ab8ef9: add    rsp,0x8
    0x2ab8efd: pop    rbx
    0x2ab8efe: pop    r14
    0x2ab8f00: ret
    0x2ab8f01: mov    rbx,rax
    0x2ab8f04: mov    rdi,r14
    0x2ab8f07: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8f0c: mov    rdi,rbx
    0x2ab8f0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiploVisibilityAddition
// XP2 pending 0x2ab8c60
AutoVariableString GameCore::Player::DiploVisibilityAddition::toString() const {
    /* XP2 assembly
    0x2ab8c60: push   r14
    0x2ab8c62: push   rbx
    0x2ab8c63: push   rax
    0x2ab8c64: mov    rbx,rsi
    0x2ab8c67: mov    r14,rdi
    0x2ab8c6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8c6f: mov    esi,0x100
    0x2ab8c74: mov    rdi,r14
    0x2ab8c77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8c7c: mov    edx,DWORD PTR [rbx]
    0x2ab8c7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8c81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8c85: lea    rsi,[rip+0x4a25d4]        # 2f5b260 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x17d0>
    0x2ab8c8c: xor    eax,eax
    0x2ab8c8e: mov    rdi,r14
    0x2ab8c91: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8c96: mov    rax,r14
    0x2ab8c99: add    rsp,0x8
    0x2ab8c9d: pop    rbx
    0x2ab8c9e: pop    r14
    0x2ab8ca0: ret
    0x2ab8ca1: mov    rbx,rax
    0x2ab8ca4: mov    rdi,r14
    0x2ab8ca7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8cac: mov    rdi,rbx
    0x2ab8caf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiplomaticCombatModifier
// XP2 pending 0x2ab8e60
AutoVariableString GameCore::Player::DiplomaticCombatModifier::toString() const {
    /* XP2 assembly
    0x2ab8e60: push   r14
    0x2ab8e62: push   rbx
    0x2ab8e63: push   rax
    0x2ab8e64: mov    rbx,rsi
    0x2ab8e67: mov    r14,rdi
    0x2ab8e6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8e6f: mov    esi,0x100
    0x2ab8e74: mov    rdi,r14
    0x2ab8e77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8e7c: mov    edx,DWORD PTR [rbx]
    0x2ab8e7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8e81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8e85: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2ab8e8a: lea    rsi,[rip+0x4a2576]        # 2f5b407 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x1977>
    0x2ab8e91: xor    eax,eax
    0x2ab8e93: mov    rdi,r14
    0x2ab8e96: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8e9b: mov    rax,r14
    0x2ab8e9e: add    rsp,0x8
    0x2ab8ea2: pop    rbx
    0x2ab8ea3: pop    r14
    0x2ab8ea5: ret
    0x2ab8ea6: mov    rbx,rax
    0x2ab8ea9: mov    rdi,r14
    0x2ab8eac: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8eb1: mov    rdi,rbx
    0x2ab8eb4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiplomaticMovementModifier
// XP2 pending 0x2ab8e00
AutoVariableString GameCore::Player::DiplomaticMovementModifier::toString() const {
    /* XP2 assembly
    0x2ab8e00: push   r14
    0x2ab8e02: push   rbx
    0x2ab8e03: push   rax
    0x2ab8e04: mov    rbx,rsi
    0x2ab8e07: mov    r14,rdi
    0x2ab8e0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8e0f: mov    esi,0x100
    0x2ab8e14: mov    rdi,r14
    0x2ab8e17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8e1c: mov    edx,DWORD PTR [rbx]
    0x2ab8e1e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8e21: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8e25: lea    rsi,[rip+0x4a25a9]        # 2f5b3d5 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x1945>
    0x2ab8e2c: xor    eax,eax
    0x2ab8e2e: mov    rdi,r14
    0x2ab8e31: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8e36: mov    rax,r14
    0x2ab8e39: add    rsp,0x8
    0x2ab8e3d: pop    rbx
    0x2ab8e3e: pop    r14
    0x2ab8e40: ret
    0x2ab8e41: mov    rbx,rax
    0x2ab8e44: mov    rdi,r14
    0x2ab8e47: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8e4c: mov    rdi,rbx
    0x2ab8e4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiplomaticYieldModifier
// XP2 pending 0x2ab8da0
AutoVariableString GameCore::Player::DiplomaticYieldModifier::toString() const {
    /* XP2 assembly
    0x2ab8da0: push   r14
    0x2ab8da2: push   rbx
    0x2ab8da3: push   rax
    0x2ab8da4: mov    rbx,rsi
    0x2ab8da7: mov    r14,rdi
    0x2ab8daa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8daf: mov    esi,0x100
    0x2ab8db4: mov    rdi,r14
    0x2ab8db7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ab8dbc: mov    edx,DWORD PTR [rbx]
    0x2ab8dbe: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8dc1: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ab8dc5: mov    r9d,DWORD PTR [rbx+0xc]
    0x2ab8dc9: movzx  eax,BYTE PTR [rbx+0x10]
    0x2ab8dcd: mov    DWORD PTR [rsp],eax
    0x2ab8dd0: lea    rsi,[rip+0x4a258f]        # 2f5b366 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x18d6>
    0x2ab8dd7: xor    eax,eax
    0x2ab8dd9: mov    rdi,r14
    0x2ab8ddc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8de1: mov    rax,r14
    0x2ab8de4: add    rsp,0x8
    0x2ab8de8: pop    rbx
    0x2ab8de9: pop    r14
    0x2ab8deb: ret
    0x2ab8dec: mov    rbx,rax
    0x2ab8def: mov    rdi,r14
    0x2ab8df2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8df7: mov    rdi,rbx
    0x2ab8dfa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::MessageData
// XP2 pending 0x2ab8bf0
AutoVariableString GameCore::Player::MessageData::toString() const {
    /* XP2 assembly
    0x2ab8bf0: push   r14
    0x2ab8bf2: push   rbx
    0x2ab8bf3: push   rax
    0x2ab8bf4: mov    rbx,rsi
    0x2ab8bf7: mov    r14,rdi
    0x2ab8bfa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8bff: cmp    BYTE PTR [rbx],0x0
    0x2ab8c02: lea    rax,[rip+0x3e04e7]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x2ab8c09: lea    r8,[rip+0x3e432a]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x2ab8c10: mov    rdx,r8
    0x2ab8c13: cmove  rdx,rax
    0x2ab8c17: cmp    BYTE PTR [rbx+0xc],0x0
    0x2ab8c1b: cmove  r8,rax
    0x2ab8c1f: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ab8c22: mov    r9d,DWORD PTR [rbx+0x8]
    0x2ab8c26: lea    rsi,[rip+0x4a260e]        # 2f5b23b <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x17ab>
    0x2ab8c2d: xor    eax,eax
    0x2ab8c2f: mov    rdi,r14
    0x2ab8c32: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8c37: mov    rax,r14
    0x2ab8c3a: add    rsp,0x8
    0x2ab8c3e: pop    rbx
    0x2ab8c3f: pop    r14
    0x2ab8c41: ret
    0x2ab8c42: mov    rbx,rax
    0x2ab8c45: mov    rdi,r14
    0x2ab8c48: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8c4d: mov    rdi,rbx
    0x2ab8c50: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8bf0";
}
// XP2 pending 0x2abc6d0
GameCore::Player::MessageData::MessageData() {
    /* XP2 assembly
    0x2abc6d0: mov    BYTE PTR [rdi],0x1
    0x2abc6d3: mov    eax,0xffffffff
    0x2abc6d8: mov    QWORD PTR [rdi+0x4],rax
    0x2abc6dc: mov    BYTE PTR [rdi+0xc],0x0
    0x2abc6e0: ret
    */
    throw "TODO: reconstruct 0x2abc6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::OldPromiseData_Do_Not_Use
// XP2 pending 0x2ab8af0
AutoVariableString GameCore::Player::OldPromiseData_Do_Not_Use::toString() const {
    /* XP2 assembly
    0x2ab8af0: push   r14
    0x2ab8af2: push   rbx
    0x2ab8af3: push   rax
    0x2ab8af4: mov    rbx,rsi
    0x2ab8af7: mov    r14,rdi
    0x2ab8afa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8aff: mov    edx,DWORD PTR [rbx]
    0x2ab8b01: movzx  ecx,BYTE PTR [rbx+0x4]
    0x2ab8b05: movzx  r8d,BYTE PTR [rbx+0x5]
    0x2ab8b0a: lea    rsi,[rip+0x4a2641]        # 2f5b152 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x16c2>
    0x2ab8b11: xor    eax,eax
    0x2ab8b13: mov    rdi,r14
    0x2ab8b16: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8b1b: mov    rax,r14
    0x2ab8b1e: add    rsp,0x8
    0x2ab8b22: pop    rbx
    0x2ab8b23: pop    r14
    0x2ab8b25: ret
    0x2ab8b26: mov    rbx,rax
    0x2ab8b29: mov    rdi,r14
    0x2ab8b2c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8b31: mov    rdi,rbx
    0x2ab8b34: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ab8af0";
}
// XP2 pending 0x2abf040
GameCore::Player::OldPromiseData_Do_Not_Use::OldPromiseData_Do_Not_Use() {
    /* XP2 assembly
    0x2abf040: mov    DWORD PTR [rdi],0x0
    0x2abf046: mov    WORD PTR [rdi+0x4],0x0
    0x2abf04c: ret
    */
    throw "TODO: reconstruct 0x2abf040";
}
#endif // XP2 scaffold

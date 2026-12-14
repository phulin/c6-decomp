
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP1
// XP2 pending 0x222c2c0
GameCore::Definition::DiplomaticAction_XP1::DiplomaticAction_XP1() {
    /* XP2 assembly
    0x222c2c0: push   r15
    0x222c2c2: push   r14
    0x222c2c4: push   r12
    0x222c2c6: push   rbx
    0x222c2c7: push   rax
    0x222c2c8: mov    rbx,rdi
    0x222c2cb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c2d0: mov    rax,QWORD PTR [rip+0x18e1929]        # 3b0dc00 <vtable for GameCore::Definition::DiplomaticAction_XP1+0xe96d8>
    0x222c2d7: add    rax,0x10
    0x222c2db: mov    QWORD PTR [rbx],rax
    0x222c2de: lea    r14,[rbx+0x20]
    0x222c2e2: mov    rdi,r14
    0x222c2e5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c2ea: lea    r12,[rbx+0x28]
    0x222c2ee: mov    rdi,r12
    0x222c2f1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c2f6: lea    rdi,[rbx+0x38]
    0x222c2fa: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c2ff: add    rsp,0x8
    0x222c303: pop    rbx
    0x222c304: pop    r12
    0x222c306: pop    r14
    0x222c308: pop    r15
    0x222c30a: ret
    0x222c30b: mov    r15,rax
    0x222c30e: mov    rdi,r12
    0x222c311: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222c316: jmp    222c31b
    0x222c318: mov    r15,rax
    0x222c31b: mov    rdi,r14
    0x222c31e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222c323: jmp    222c328
    0x222c325: mov    r15,rax
    0x222c328: mov    rdi,rbx
    0x222c32b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222c330: mov    rdi,r15
    0x222c333: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c2c0";
}
// XP2 pending 0x227a720
GameCore::Definition::DiplomaticAction_XP1::~DiplomaticAction_XP1() {
    /* XP2 assembly
    0x227a720: push   rbx
    0x227a721: mov    rbx,rdi
    0x227a724: mov    rax,QWORD PTR [rip+0x18934d5]        # 3b0dc00 <vtable for GameCore::Definition::DiplomaticAction_XP1+0xe96d8>
    0x227a72b: add    rax,0x10
    0x227a72f: mov    QWORD PTR [rbx],rax
    0x227a732: lea    rdi,[rbx+0x38]
    0x227a736: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a73b: lea    rdi,[rbx+0x28]
    0x227a73f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a744: lea    rdi,[rbx+0x20]
    0x227a748: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a74d: mov    rdi,rbx
    0x227a750: pop    rbx
    0x227a751: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a720";
}
// XP2 pending 0x227a760
GameCore::Definition::DiplomaticAction_XP1::~DiplomaticAction_XP1() {
    /* XP2 assembly
    0x227a760: push   rbx
    0x227a761: mov    rbx,rdi
    0x227a764: call   1f4a980 <GameCore::Definition::DiplomaticAction_XP1::~DiplomaticAction_XP1()@plt>
    0x227a769: mov    rdi,rbx
    0x227a76c: pop    rbx
    0x227a76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a760";
}
// XP2 pending 0x228c090
int32 GameCore::Definition::DiplomaticAction_XP1::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228c090: mov    eax,DWORD PTR [rdi+0x10]
    0x228c093: ret
    */
    throw "TODO: reconstruct 0x228c090";
}
// XP2 pending 0x222c340
void GameCore::Definition::DiplomaticAction_XP1::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222c340: mov    DWORD PTR [rdi+0x10],esi
    0x222c343: ret
    */
    throw "TODO: reconstruct 0x222c340";
}
// XP2 pending 0x22be3a0
void GameCore::Definition::DiplomaticAction_XP1::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22be3a0: mov    DWORD PTR [rdi+0x14],esi
    0x22be3a3: ret
    */
    throw "TODO: reconstruct 0x22be3a0";
}
// XP2 pending 0x231b830
const char * GameCore::Definition::DiplomaticAction_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231b830: add    rdi,0x20
    0x231b834: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b830";
}
// XP2 pending 0x21f2d40
void GameCore::Definition::DiplomaticAction_XP1::SetAllianceType(const char * allianceType) {
    /* XP2 assembly
    0x21f2d40: push   r14
    0x21f2d42: push   rbx
    0x21f2d43: push   rax
    0x21f2d44: mov    rbx,rdi
    0x21f2d47: test   rsi,rsi
    0x21f2d4a: je     21f2d76
    0x21f2d4c: mov    r14,rsp
    0x21f2d4f: mov    rdi,r14
    0x21f2d52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2d57: add    rbx,0x28
    0x21f2d5b: mov    rdi,rbx
    0x21f2d5e: mov    rsi,r14
    0x21f2d61: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2d66: mov    rdi,rsp
    0x21f2d69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2d6e: add    rsp,0x8
    0x21f2d72: pop    rbx
    0x21f2d73: pop    r14
    0x21f2d75: ret
    0x21f2d76: add    rbx,0x28
    0x21f2d7a: mov    rdi,rbx
    0x21f2d7d: add    rsp,0x8
    0x21f2d81: pop    rbx
    0x21f2d82: pop    r14
    0x21f2d84: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f2d89: mov    rbx,rax
    0x21f2d8c: mov    rdi,rsp
    0x21f2d8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2d94: mov    rdi,rbx
    0x21f2d97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2d40";
}
// XP2 pending 0x21f2da0
void GameCore::Definition::DiplomaticAction_XP1::SetDiplomaticActionType(const char * diplomaticActionType) {
    /* XP2 assembly
    0x21f2da0: push   r14
    0x21f2da2: push   rbx
    0x21f2da3: push   rax
    0x21f2da4: mov    rbx,rsi
    0x21f2da7: mov    r14,rdi
    0x21f2daa: lea    rdi,[r14+0x20]
    0x21f2dae: test   rbx,rbx
    0x21f2db1: je     21f2dc5
    0x21f2db3: mov    rsi,rbx
    0x21f2db6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f2dbb: mov    rdi,rbx
    0x21f2dbe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f2dc3: jmp    21f2dcc
    0x21f2dc5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f2dca: xor    eax,eax
    0x21f2dcc: mov    DWORD PTR [r14+0x18],eax
    0x21f2dd0: add    rsp,0x8
    0x21f2dd4: pop    rbx
    0x21f2dd5: pop    r14
    0x21f2dd7: ret
    */
    throw "TODO: reconstruct 0x21f2da0";
}
// XP2 pending 0x222c350
void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd) {
    /* XP2 assembly
    0x222c350: mov    al,BYTE PTR [rdi+0x48]
    0x222c353: and    al,0xfe
    0x222c355: or     al,sil
    0x222c358: mov    BYTE PTR [rdi+0x48],al
    0x222c35b: ret
    */
    throw "TODO: reconstruct 0x222c350";
}
// XP2 pending 0x222c360
void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresBrokenPromise(bool requiresBrokenPromise) {
    /* XP2 assembly
    0x222c360: mov    al,BYTE PTR [rdi+0x48]
    0x222c363: add    sil,sil
    0x222c366: and    al,0xfd
    0x222c368: or     al,sil
    0x222c36b: mov    BYTE PTR [rdi+0x48],al
    0x222c36e: ret
    */
    throw "TODO: reconstruct 0x222c360";
}
// XP2 pending 0x222c370
void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment) {
    /* XP2 assembly
    0x222c370: mov    al,BYTE PTR [rdi+0x48]
    0x222c373: shl    sil,0x2
    0x222c377: and    al,0xfb
    0x222c379: or     al,sil
    0x222c37c: mov    BYTE PTR [rdi+0x48],al
    0x222c37f: ret
    */
    throw "TODO: reconstruct 0x222c370";
}
// XP2 pending 0x21f2de0
void GameCore::Definition::DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType) {
    /* XP2 assembly
    0x21f2de0: push   r14
    0x21f2de2: push   rbx
    0x21f2de3: push   rax
    0x21f2de4: mov    rbx,rdi
    0x21f2de7: test   rsi,rsi
    0x21f2dea: je     21f2e16
    0x21f2dec: mov    r14,rsp
    0x21f2def: mov    rdi,r14
    0x21f2df2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2df7: add    rbx,0x38
    0x21f2dfb: mov    rdi,rbx
    0x21f2dfe: mov    rsi,r14
    0x21f2e01: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2e06: mov    rdi,rsp
    0x21f2e09: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2e0e: add    rsp,0x8
    0x21f2e12: pop    rbx
    0x21f2e13: pop    r14
    0x21f2e15: ret
    0x21f2e16: add    rbx,0x38
    0x21f2e1a: mov    rdi,rbx
    0x21f2e1d: add    rsp,0x8
    0x21f2e21: pop    rbx
    0x21f2e22: pop    r14
    0x21f2e24: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f2e29: mov    rbx,rax
    0x21f2e2c: mov    rdi,rsp
    0x21f2e2f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2e34: mov    rdi,rbx
    0x21f2e37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2de0";
}
// XP2 pending 0x228c0b0
void GameCore::Definition::DiplomaticAction_XP1::SetAllianceReference(const GameCore::Definition::Alliance * allianceReference) {
    /* XP2 assembly
    0x228c0b0: mov    QWORD PTR [rdi+0x50],rsi
    0x228c0b4: ret
    */
    throw "TODO: reconstruct 0x228c0b0";
}
// XP2 pending 0x228c0e0
void GameCore::Definition::DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference) {
    /* XP2 assembly
    0x228c0e0: mov    QWORD PTR [rdi+0x58],rsi
    0x228c0e4: ret
    */
    throw "TODO: reconstruct 0x228c0e0";
}
// XP2 pending 0x231b800
void GameCore::Definition::DiplomaticAction_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b800: push   r14
    0x231b802: push   rbx
    0x231b803: push   rax
    0x231b804: mov    r14,rsi
    0x231b807: mov    rbx,rdi
    0x231b80a: call   1f69dc0 <GameCore::Definition::DiplomaticAction_XP1::GetTypeName() const@plt>
    0x231b80f: mov    rdi,rbx
    0x231b812: mov    rsi,r14
    0x231b815: mov    rdx,rax
    0x231b818: add    rsp,0x8
    0x231b81c: pop    rbx
    0x231b81d: pop    r14
    0x231b81f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder
// XP2 pending 0x228c060
const char * GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c060: lea    rax,[rip+0xbbcfed]        # 2e49054 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13434>
    0x228c067: ret
    */
    throw "TODO: reconstruct 0x228c060";
}
// XP2 pending 0x228c0a0
void GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::Alliance * allianceReference) {
    /* XP2 assembly
    0x228c0a0: jmp    1ee5530 <GameCore::Definition::DiplomaticAction_XP1::SetAllianceReference(GameCore::Definition::Alliance const*)@plt>
    */
    throw "TODO: reconstruct 0x228c0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP1CollectionBuilder
// XP2 pending 0x21f2e40
GameCore::Definition::DiplomaticAction_XP1 * GameCore::Definition::DiplomaticAction_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f2e40: push   r14
    0x21f2e42: push   rbx
    0x21f2e43: push   rax
    0x21f2e44: mov    rbx,rdi
    0x21f2e47: mov    edi,0x60
    0x21f2e4c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f2e51: mov    r14,rax
    0x21f2e54: xorps  xmm0,xmm0
    0x21f2e57: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f2e5c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f2e61: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f2e66: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f2e6b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f2e70: movaps XMMWORD PTR [r14],xmm0
    0x21f2e74: mov    rdi,r14
    0x21f2e77: call   1f52b70 <GameCore::Definition::DiplomaticAction_XP1::DiplomaticAction_XP1()@plt>
    0x21f2e7c: mov    rax,QWORD PTR [rbx]
    0x21f2e7f: xor    esi,esi
    0x21f2e81: mov    rdi,rbx
    0x21f2e84: call   QWORD PTR [rax+0xf8]
    0x21f2e8a: mov    rdi,r14
    0x21f2e8d: mov    esi,eax
    0x21f2e8f: call   1e20890 <GameCore::Definition::DiplomaticAction_XP1::SetDatabaseRowId(int)@plt>
    0x21f2e94: mov    rax,QWORD PTR [rbx]
    0x21f2e97: mov    esi,0x1
    0x21f2e9c: mov    rdi,rbx
    0x21f2e9f: call   QWORD PTR [rax+0xd0]
    0x21f2ea5: cmp    eax,0x5
    0x21f2ea8: jne    21f2eb1
    0x21f2eaa: xor    esi,esi
    0x21f2eac: mov    rdi,r14
    0x21f2eaf: jmp    21f2ec8
    0x21f2eb1: mov    rax,QWORD PTR [rbx]
    0x21f2eb4: mov    esi,0x1
    0x21f2eb9: mov    rdi,rbx
    0x21f2ebc: call   QWORD PTR [rax+0xe8]
    0x21f2ec2: mov    rdi,r14
    0x21f2ec5: mov    rsi,rax
    0x21f2ec8: call   1f41130 <GameCore::Definition::DiplomaticAction_XP1::SetAllianceType(char const*)@plt>
    0x21f2ecd: mov    rax,QWORD PTR [rbx]
    0x21f2ed0: mov    esi,0x2
    0x21f2ed5: mov    rdi,rbx
    0x21f2ed8: call   QWORD PTR [rax+0xe8]
    0x21f2ede: mov    rdi,r14
    0x21f2ee1: mov    rsi,rax
    0x21f2ee4: call   1f08850 <GameCore::Definition::DiplomaticAction_XP1::SetDiplomaticActionType(char const*)@plt>
    0x21f2ee9: mov    rax,QWORD PTR [rbx]
    0x21f2eec: mov    esi,0x3
    0x21f2ef1: mov    rdi,rbx
    0x21f2ef4: call   QWORD PTR [rax+0xf0]
    0x21f2efa: movzx  esi,al
    0x21f2efd: mov    rdi,r14
    0x21f2f00: call   1ec3020 <GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd(bool)@plt>
    0x21f2f05: mov    rax,QWORD PTR [rbx]
    0x21f2f08: mov    esi,0x4
    0x21f2f0d: mov    rdi,rbx
    0x21f2f10: call   QWORD PTR [rax+0xf0]
    0x21f2f16: movzx  esi,al
    0x21f2f19: mov    rdi,r14
    0x21f2f1c: call   1e5bf50 <GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresBrokenPromise(bool)@plt>
    0x21f2f21: mov    rax,QWORD PTR [rbx]
    0x21f2f24: mov    esi,0x5
    0x21f2f29: mov    rdi,rbx
    0x21f2f2c: call   QWORD PTR [rax+0xf0]
    0x21f2f32: movzx  esi,al
    0x21f2f35: mov    rdi,r14
    0x21f2f38: call   1f6e700 <GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment(bool)@plt>
    0x21f2f3d: mov    rax,QWORD PTR [rbx]
    0x21f2f40: mov    esi,0x6
    0x21f2f45: mov    rdi,rbx
    0x21f2f48: call   QWORD PTR [rax+0xd0]
    0x21f2f4e: cmp    eax,0x5
    0x21f2f51: jne    21f2f5a
    0x21f2f53: xor    esi,esi
    0x21f2f55: mov    rdi,r14
    0x21f2f58: jmp    21f2f71
    0x21f2f5a: mov    rax,QWORD PTR [rbx]
    0x21f2f5d: mov    esi,0x6
    0x21f2f62: mov    rdi,rbx
    0x21f2f65: call   QWORD PTR [rax+0xe8]
    0x21f2f6b: mov    rdi,r14
    0x21f2f6e: mov    rsi,rax
    0x21f2f71: call   1e4e150 <GameCore::Definition::DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(char const*)@plt>
    0x21f2f76: mov    rax,r14
    0x21f2f79: add    rsp,0x8
    0x21f2f7d: pop    rbx
    0x21f2f7e: pop    r14
    0x21f2f80: ret
    0x21f2f81: mov    rbx,rax
    0x21f2f84: mov    rdi,r14
    0x21f2f87: call   1e79f60 <operator delete(void*)@plt>
    0x21f2f8c: mov    rdi,rbx
    0x21f2f8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2e40";
}
// XP2 pending 0x21f2fa0
const char * GameCore::Definition::DiplomaticAction_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f2fa0: lea    rax,[rip+0xc46046]        # 2e38fed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x33cd>
    0x21f2fa7: ret
    */
    throw "TODO: reconstruct 0x21f2fa0";
}
// XP2 pending 0x21f2fb0
const char * GameCore::Definition::DiplomaticAction_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f2fb0: lea    rax,[rip+0xc46061]        # 2e39018 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x33f8>
    0x21f2fb7: ret
    */
    throw "TODO: reconstruct 0x21f2fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder
// XP2 pending 0x228c0c0
const char * GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c0c0: lea    rax,[rip+0xbbd02f]        # 2e490f6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x134d6>
    0x228c0c7: ret
    */
    throw "TODO: reconstruct 0x228c0c0";
}
// XP2 pending 0x228c0d0
void GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference) {
    /* XP2 assembly
    0x228c0d0: jmp    1e249d0 <GameCore::Definition::DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationTypeReference(GameCore::Definition::CommemorationType const*)@plt>
    */
    throw "TODO: reconstruct 0x228c0d0";
}
#endif // XP2 scaffold

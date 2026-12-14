
#if 0 // XP2 scaffold
// GameCore::Definition::Gossip
// XP2 pending 0x2235c10
GameCore::Definition::Gossip::Gossip() {
    /* XP2 assembly
    0x2235c10: push   r15
    0x2235c12: push   r14
    0x2235c14: push   r13
    0x2235c16: push   r12
    0x2235c18: push   rbx
    0x2235c19: mov    rbx,rdi
    0x2235c1c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235c21: mov    rax,QWORD PTR [rip+0x18d1670]        # 3b07298 <vtable for GameCore::Definition::Gossip+0xe20b0>
    0x2235c28: add    rax,0x10
    0x2235c2c: mov    QWORD PTR [rbx],rax
    0x2235c2f: lea    r14,[rbx+0x30]
    0x2235c33: mov    rdi,r14
    0x2235c36: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235c3b: lea    r15,[rbx+0x38]
    0x2235c3f: mov    rdi,r15
    0x2235c42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235c47: lea    r13,[rbx+0x40]
    0x2235c4b: mov    rdi,r13
    0x2235c4e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235c53: lea    rdi,[rbx+0x50]
    0x2235c57: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235c5c: pop    rbx
    0x2235c5d: pop    r12
    0x2235c5f: pop    r13
    0x2235c61: pop    r14
    0x2235c63: pop    r15
    0x2235c65: ret
    0x2235c66: mov    r12,rax
    0x2235c69: mov    rdi,r13
    0x2235c6c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2235c71: jmp    2235c76
    0x2235c73: mov    r12,rax
    0x2235c76: mov    rdi,r15
    0x2235c79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235c7e: jmp    2235c83
    0x2235c80: mov    r12,rax
    0x2235c83: mov    rdi,r14
    0x2235c86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235c8b: jmp    2235c90
    0x2235c8d: mov    r12,rax
    0x2235c90: mov    rdi,rbx
    0x2235c93: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235c98: mov    rdi,r12
    0x2235c9b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235c10";
}
// XP2 pending 0x227c460
GameCore::Definition::Gossip::~Gossip() {
    /* XP2 assembly
    0x227c460: push   rbx
    0x227c461: mov    rbx,rdi
    0x227c464: mov    rax,QWORD PTR [rip+0x188ae2d]        # 3b07298 <vtable for GameCore::Definition::Gossip+0xe20b0>
    0x227c46b: add    rax,0x10
    0x227c46f: mov    QWORD PTR [rbx],rax
    0x227c472: lea    rdi,[rbx+0x50]
    0x227c476: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c47b: lea    rdi,[rbx+0x40]
    0x227c47f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c484: lea    rdi,[rbx+0x38]
    0x227c488: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c48d: lea    rdi,[rbx+0x30]
    0x227c491: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c496: mov    rdi,rbx
    0x227c499: pop    rbx
    0x227c49a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c460";
}
// XP2 pending 0x227c4a0
GameCore::Definition::Gossip::~Gossip() {
    /* XP2 assembly
    0x227c4a0: push   rbx
    0x227c4a1: mov    rbx,rdi
    0x227c4a4: call   1e3ab40 <GameCore::Definition::Gossip::~Gossip()@plt>
    0x227c4a9: mov    rdi,rbx
    0x227c4ac: pop    rbx
    0x227c4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c4a0";
}
// XP2 pending 0x2235ca0
void GameCore::Definition::Gossip::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2235ca0: mov    DWORD PTR [rdi+0x10],esi
    0x2235ca3: ret
    */
    throw "TODO: reconstruct 0x2235ca0";
}
// XP2 pending 0x295be20
uint32 GameCore::Definition::Gossip::GetCollectionIndex() const {
    /* XP2 assembly
    0x295be20: mov    eax,DWORD PTR [rdi+0x14]
    0x295be23: ret
    */
    throw "TODO: reconstruct 0x295be20";
}
// XP2 pending 0x22d0ca0
void GameCore::Definition::Gossip::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d0ca0: mov    DWORD PTR [rdi+0x14],esi
    0x22d0ca3: ret
    */
    throw "TODO: reconstruct 0x22d0ca0";
}
// XP2 pending 0x22d11d0
uint32 GameCore::Definition::Gossip::GetTypeHash() const {
    /* XP2 assembly
    0x22d11d0: mov    eax,DWORD PTR [rdi+0x18]
    0x22d11d3: ret
    */
    throw "TODO: reconstruct 0x22d11d0";
}
// XP2 pending 0x231c2f0
const char * GameCore::Definition::Gossip::GetTypeName() const {
    /* XP2 assembly
    0x231c2f0: add    rdi,0x30
    0x231c2f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c2f0";
}
// XP2 pending 0x295be30
const char * GameCore::Definition::Gossip::GetDescription() const {
    /* XP2 assembly
    0x295be30: push   rbx
    0x295be31: mov    rbx,rdi
    0x295be34: add    rbx,0x40
    0x295be38: mov    rdi,rbx
    0x295be3b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x295be40: test   al,al
    0x295be42: je     295be55
    0x295be44: mov    rdi,rbx
    0x295be47: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x295be4c: mov    rdi,rax
    0x295be4f: pop    rbx
    0x295be50: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x295be55: xor    eax,eax
    0x295be57: pop    rbx
    0x295be58: ret
    */
    throw "TODO: reconstruct 0x295be30";
}
// XP2 pending 0x21fa680
void GameCore::Definition::Gossip::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fa680: push   r14
    0x21fa682: push   rbx
    0x21fa683: push   rax
    0x21fa684: mov    rbx,rdi
    0x21fa687: test   rsi,rsi
    0x21fa68a: je     21fa6b6
    0x21fa68c: mov    r14,rsp
    0x21fa68f: mov    rdi,r14
    0x21fa692: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fa697: add    rbx,0x40
    0x21fa69b: mov    rdi,rbx
    0x21fa69e: mov    rsi,r14
    0x21fa6a1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fa6a6: mov    rdi,rsp
    0x21fa6a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fa6ae: add    rsp,0x8
    0x21fa6b2: pop    rbx
    0x21fa6b3: pop    r14
    0x21fa6b5: ret
    0x21fa6b6: add    rbx,0x40
    0x21fa6ba: mov    rdi,rbx
    0x21fa6bd: add    rsp,0x8
    0x21fa6c1: pop    rbx
    0x21fa6c2: pop    r14
    0x21fa6c4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fa6c9: mov    rbx,rax
    0x21fa6cc: mov    rdi,rsp
    0x21fa6cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fa6d4: mov    rdi,rbx
    0x21fa6d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fa680";
}
// XP2 pending 0x29c43c0
int32 GameCore::Definition::Gossip::GetErasUntilObsolete() const {
    /* XP2 assembly
    0x29c43c0: mov    eax,DWORD PTR [rdi+0x20]
    0x29c43c3: ret
    */
    throw "TODO: reconstruct 0x29c43c0";
}
// XP2 pending 0x2235cb0
void GameCore::Definition::Gossip::SetErasUntilObsolete(int32 erasUntilObsolete) {
    /* XP2 assembly
    0x2235cb0: mov    DWORD PTR [rdi+0x20],esi
    0x2235cb3: ret
    */
    throw "TODO: reconstruct 0x2235cb0";
}
// XP2 pending 0x29b3620
bool GameCore::Definition::Gossip::IsFilter() const {
    /* XP2 assembly
    0x29b3620: mov    al,BYTE PTR [rdi+0x60]
    0x29b3623: and    al,0x1
    0x29b3625: ret
    */
    throw "TODO: reconstruct 0x29b3620";
}
// XP2 pending 0x2235cc0
void GameCore::Definition::Gossip::SetIsFilter(bool filter) {
    /* XP2 assembly
    0x2235cc0: mov    al,BYTE PTR [rdi+0x60]
    0x2235cc3: and    al,0xfe
    0x2235cc5: or     al,sil
    0x2235cc8: mov    BYTE PTR [rdi+0x60],al
    0x2235ccb: ret
    */
    throw "TODO: reconstruct 0x2235cc0";
}
// XP2 pending 0x29b3630
uint32 GameCore::Definition::Gossip::GetGossipTypeHash() const {
    /* XP2 assembly
    0x29b3630: mov    eax,DWORD PTR [rdi+0x18]
    0x29b3633: ret
    */
    throw "TODO: reconstruct 0x29b3630";
}
// XP2 pending 0x21fa6e0
void GameCore::Definition::Gossip::SetGossipType(const char * gossipType) {
    /* XP2 assembly
    0x21fa6e0: push   r14
    0x21fa6e2: push   rbx
    0x21fa6e3: push   rax
    0x21fa6e4: mov    rbx,rsi
    0x21fa6e7: mov    r14,rdi
    0x21fa6ea: lea    rdi,[r14+0x30]
    0x21fa6ee: test   rbx,rbx
    0x21fa6f1: je     21fa705
    0x21fa6f3: mov    rsi,rbx
    0x21fa6f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa6fb: mov    rdi,rbx
    0x21fa6fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fa703: jmp    21fa70c
    0x21fa705: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fa70a: xor    eax,eax
    0x21fa70c: mov    DWORD PTR [r14+0x18],eax
    0x21fa710: add    rsp,0x8
    0x21fa714: pop    rbx
    0x21fa715: pop    r14
    0x21fa717: ret
    */
    throw "TODO: reconstruct 0x21fa6e0";
}
// XP2 pending 0x21fa720
void GameCore::Definition::Gossip::SetGroupType(const char * groupType) {
    /* XP2 assembly
    0x21fa720: push   r15
    0x21fa722: push   r14
    0x21fa724: push   rbx
    0x21fa725: sub    rsp,0x10
    0x21fa729: mov    rbx,rsi
    0x21fa72c: mov    r14,rdi
    0x21fa72f: test   rbx,rbx
    0x21fa732: je     21fa764
    0x21fa734: lea    r15,[rsp+0x8]
    0x21fa739: mov    rdi,r15
    0x21fa73c: mov    rsi,rbx
    0x21fa73f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fa744: lea    rdi,[r14+0x50]
    0x21fa748: mov    rsi,r15
    0x21fa74b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fa750: lea    rdi,[rsp+0x8]
    0x21fa755: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fa75a: mov    rdi,rbx
    0x21fa75d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fa762: jmp    21fa76f
    0x21fa764: lea    rdi,[r14+0x50]
    0x21fa768: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fa76d: xor    eax,eax
    0x21fa76f: mov    DWORD PTR [r14+0x1c],eax
    0x21fa773: add    rsp,0x10
    0x21fa777: pop    rbx
    0x21fa778: pop    r14
    0x21fa77a: pop    r15
    0x21fa77c: ret
    0x21fa77d: mov    rbx,rax
    0x21fa780: lea    rdi,[rsp+0x8]
    0x21fa785: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fa78a: mov    rdi,rbx
    0x21fa78d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fa720";
}
// XP2 pending 0x29c5610
int32 GameCore::Definition::Gossip::GetLevelRequired() const {
    /* XP2 assembly
    0x29c5610: mov    eax,DWORD PTR [rdi+0x24]
    0x29c5613: ret
    */
    throw "TODO: reconstruct 0x29c5610";
}
// XP2 pending 0x2235cd0
void GameCore::Definition::Gossip::SetLevelRequired(int32 levelRequired) {
    /* XP2 assembly
    0x2235cd0: mov    DWORD PTR [rdi+0x24],esi
    0x2235cd3: ret
    */
    throw "TODO: reconstruct 0x2235cd0";
}
// XP2 pending 0x21fa7a0
void GameCore::Definition::Gossip::SetMessage(const char * message) {
    /* XP2 assembly
    0x21fa7a0: add    rdi,0x38
    0x21fa7a4: test   rsi,rsi
    0x21fa7a7: je     21fa7ae
    0x21fa7a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa7ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fa7a0";
}
// XP2 pending 0x2756e30
int32 GameCore::Definition::Gossip::GetVisibilityLevel() const {
    /* XP2 assembly
    0x2756e30: mov    eax,DWORD PTR [rdi+0x28]
    0x2756e33: ret
    */
    throw "TODO: reconstruct 0x2756e30";
}
// XP2 pending 0x2235ce0
void GameCore::Definition::Gossip::SetVisibilityLevel(int32 visibilityLevel) {
    /* XP2 assembly
    0x2235ce0: mov    DWORD PTR [rdi+0x28],esi
    0x2235ce3: ret
    */
    throw "TODO: reconstruct 0x2235ce0";
}
// XP2 pending 0x231c2c0
void GameCore::Definition::Gossip::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c2c0: push   r14
    0x231c2c2: push   rbx
    0x231c2c3: push   rax
    0x231c2c4: mov    r14,rsi
    0x231c2c7: mov    rbx,rdi
    0x231c2ca: call   1f7cf00 <GameCore::Definition::Gossip::GetTypeName() const@plt>
    0x231c2cf: mov    rdi,rbx
    0x231c2d2: mov    rsi,r14
    0x231c2d5: mov    rdx,rax
    0x231c2d8: add    rsp,0x8
    0x231c2dc: pop    rbx
    0x231c2dd: pop    r14
    0x231c2df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GossipCollectionBuilder
// XP2 pending 0x21fa7c0
GameCore::Definition::Gossip * GameCore::Definition::GossipCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fa7c0: push   r14
    0x21fa7c2: push   rbx
    0x21fa7c3: push   rax
    0x21fa7c4: mov    rbx,rdi
    0x21fa7c7: mov    edi,0x68
    0x21fa7cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa7d1: mov    r14,rax
    0x21fa7d4: xorps  xmm0,xmm0
    0x21fa7d7: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21fa7dc: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fa7e1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fa7e6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fa7eb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fa7f0: movaps XMMWORD PTR [r14],xmm0
    0x21fa7f4: mov    QWORD PTR [r14+0x60],0x0
    0x21fa7fc: mov    rdi,r14
    0x21fa7ff: call   1f02a10 <GameCore::Definition::Gossip::Gossip()@plt>
    0x21fa804: mov    rax,QWORD PTR [rbx]
    0x21fa807: xor    esi,esi
    0x21fa809: mov    rdi,rbx
    0x21fa80c: call   QWORD PTR [rax+0xf8]
    0x21fa812: mov    rdi,r14
    0x21fa815: mov    esi,eax
    0x21fa817: call   1f59b10 <GameCore::Definition::Gossip::SetDatabaseRowId(int)@plt>
    0x21fa81c: mov    rax,QWORD PTR [rbx]
    0x21fa81f: mov    esi,0x1
    0x21fa824: mov    rdi,rbx
    0x21fa827: call   QWORD PTR [rax+0xd0]
    0x21fa82d: cmp    eax,0x5
    0x21fa830: jne    21fa839
    0x21fa832: xor    esi,esi
    0x21fa834: mov    rdi,r14
    0x21fa837: jmp    21fa850
    0x21fa839: mov    rax,QWORD PTR [rbx]
    0x21fa83c: mov    esi,0x1
    0x21fa841: mov    rdi,rbx
    0x21fa844: call   QWORD PTR [rax+0xe8]
    0x21fa84a: mov    rdi,r14
    0x21fa84d: mov    rsi,rax
    0x21fa850: call   1e7af90 <GameCore::Definition::Gossip::SetDescription(char const*)@plt>
    0x21fa855: mov    rax,QWORD PTR [rbx]
    0x21fa858: mov    esi,0x2
    0x21fa85d: mov    rdi,rbx
    0x21fa860: call   QWORD PTR [rax+0xf8]
    0x21fa866: mov    rdi,r14
    0x21fa869: mov    esi,eax
    0x21fa86b: call   1eacb40 <GameCore::Definition::Gossip::SetErasUntilObsolete(int)@plt>
    0x21fa870: mov    rax,QWORD PTR [rbx]
    0x21fa873: mov    esi,0x3
    0x21fa878: mov    rdi,rbx
    0x21fa87b: call   QWORD PTR [rax+0xf0]
    0x21fa881: movzx  esi,al
    0x21fa884: mov    rdi,r14
    0x21fa887: call   1f70930 <GameCore::Definition::Gossip::SetIsFilter(bool)@plt>
    0x21fa88c: mov    rax,QWORD PTR [rbx]
    0x21fa88f: mov    esi,0x4
    0x21fa894: mov    rdi,rbx
    0x21fa897: call   QWORD PTR [rax+0xe8]
    0x21fa89d: mov    rdi,r14
    0x21fa8a0: mov    rsi,rax
    0x21fa8a3: call   1eabc40 <GameCore::Definition::Gossip::SetGossipType(char const*)@plt>
    0x21fa8a8: mov    rax,QWORD PTR [rbx]
    0x21fa8ab: mov    esi,0x5
    0x21fa8b0: mov    rdi,rbx
    0x21fa8b3: call   QWORD PTR [rax+0xd0]
    0x21fa8b9: cmp    eax,0x5
    0x21fa8bc: jne    21fa8c5
    0x21fa8be: xor    esi,esi
    0x21fa8c0: mov    rdi,r14
    0x21fa8c3: jmp    21fa8dc
    0x21fa8c5: mov    rax,QWORD PTR [rbx]
    0x21fa8c8: mov    esi,0x5
    0x21fa8cd: mov    rdi,rbx
    0x21fa8d0: call   QWORD PTR [rax+0xe8]
    0x21fa8d6: mov    rdi,r14
    0x21fa8d9: mov    rsi,rax
    0x21fa8dc: call   1f940c0 <GameCore::Definition::Gossip::SetGroupType(char const*)@plt>
    0x21fa8e1: mov    rax,QWORD PTR [rbx]
    0x21fa8e4: mov    esi,0x6
    0x21fa8e9: mov    rdi,rbx
    0x21fa8ec: call   QWORD PTR [rax+0xf8]
    0x21fa8f2: mov    rdi,r14
    0x21fa8f5: mov    esi,eax
    0x21fa8f7: call   1eddef0 <GameCore::Definition::Gossip::SetLevelRequired(int)@plt>
    0x21fa8fc: mov    rax,QWORD PTR [rbx]
    0x21fa8ff: mov    esi,0x7
    0x21fa904: mov    rdi,rbx
    0x21fa907: call   QWORD PTR [rax+0xe8]
    0x21fa90d: mov    rdi,r14
    0x21fa910: mov    rsi,rax
    0x21fa913: call   1f18050 <GameCore::Definition::Gossip::SetMessage(char const*)@plt>
    0x21fa918: mov    rax,QWORD PTR [rbx]
    0x21fa91b: mov    esi,0x8
    0x21fa920: mov    rdi,rbx
    0x21fa923: call   QWORD PTR [rax+0xf8]
    0x21fa929: mov    rdi,r14
    0x21fa92c: mov    esi,eax
    0x21fa92e: call   1f75fa0 <GameCore::Definition::Gossip::SetVisibilityLevel(int)@plt>
    0x21fa933: mov    rax,r14
    0x21fa936: add    rsp,0x8
    0x21fa93a: pop    rbx
    0x21fa93b: pop    r14
    0x21fa93d: ret
    0x21fa93e: mov    rbx,rax
    0x21fa941: mov    rdi,r14
    0x21fa944: call   1e79f60 <operator delete(void*)@plt>
    0x21fa949: mov    rdi,rbx
    0x21fa94c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fa7c0";
}
// XP2 pending 0x21fa960
const char * GameCore::Definition::GossipCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa960: lea    rax,[rip+0xc40c75]        # 2e3b5dc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x59bc>
    0x21fa967: ret
    */
    throw "TODO: reconstruct 0x21fa960";
}
// XP2 pending 0x21fa970
const char * GameCore::Definition::GossipCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa970: lea    rax,[rip+0xc40c82]        # 2e3b5f9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x59d9>
    0x21fa977: ret
    */
    throw "TODO: reconstruct 0x21fa970";
}
#endif // XP2 scaffold

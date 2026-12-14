#include "xp2/GameCore/Definition/Gossip.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fa680
void Gossip::SetDescription(const char * description) {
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
    xp2::unimplemented(0x21fa680);
}

// XP2 pending 0x21fa6e0
void Gossip::SetGossipType(const char * gossipType) {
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
    xp2::unimplemented(0x21fa6e0);
}

// XP2 pending 0x21fa720
void Gossip::SetGroupType(const char * groupType) {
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
    xp2::unimplemented(0x21fa720);
}

// XP2 pending 0x21fa7a0
void Gossip::SetMessage(const char * message) {
    /* XP2 assembly
    0x21fa7a0: add    rdi,0x38
    0x21fa7a4: test   rsi,rsi
    0x21fa7a7: je     21fa7ae
    0x21fa7a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa7ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fa7a0);
}

// XP2 pending 0x2235c10
Gossip::Gossip() {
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
    xp2::unimplemented(0x2235c10);
}

// XP2 pending 0x2235ca0
void Gossip::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2235ca0: mov    DWORD PTR [rdi+0x10],esi
    0x2235ca3: ret
    */
    xp2::unimplemented(0x2235ca0);
}

// XP2 pending 0x2235cb0
void Gossip::SetErasUntilObsolete(int32_t erasUntilObsolete) {
    /* XP2 assembly
    0x2235cb0: mov    DWORD PTR [rdi+0x20],esi
    0x2235cb3: ret
    */
    xp2::unimplemented(0x2235cb0);
}

// XP2 pending 0x2235cc0
void Gossip::SetIsFilter(bool filter) {
    /* XP2 assembly
    0x2235cc0: mov    al,BYTE PTR [rdi+0x60]
    0x2235cc3: and    al,0xfe
    0x2235cc5: or     al,sil
    0x2235cc8: mov    BYTE PTR [rdi+0x60],al
    0x2235ccb: ret
    */
    xp2::unimplemented(0x2235cc0);
}

// XP2 pending 0x2235cd0
void Gossip::SetLevelRequired(int32_t levelRequired) {
    /* XP2 assembly
    0x2235cd0: mov    DWORD PTR [rdi+0x24],esi
    0x2235cd3: ret
    */
    xp2::unimplemented(0x2235cd0);
}

// XP2 pending 0x2235ce0
void Gossip::SetVisibilityLevel(int32_t visibilityLevel) {
    /* XP2 assembly
    0x2235ce0: mov    DWORD PTR [rdi+0x28],esi
    0x2235ce3: ret
    */
    xp2::unimplemented(0x2235ce0);
}

// XP2 pending 0x227c460
// XP2 pending 0x227c4a0
Gossip::~Gossip() {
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
    /* XP2 assembly
    0x227c4a0: push   rbx
    0x227c4a1: mov    rbx,rdi
    0x227c4a4: call   1e3ab40 <GameCore::Definition::Gossip::~Gossip()@plt>
    0x227c4a9: mov    rdi,rbx
    0x227c4ac: pop    rbx
    0x227c4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c460);
}

// XP2 pending 0x22d0ca0
void Gossip::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d0ca0: mov    DWORD PTR [rdi+0x14],esi
    0x22d0ca3: ret
    */
    xp2::unimplemented(0x22d0ca0);
}

// XP2 pending 0x22d11d0
uint32_t Gossip::GetTypeHash() const {
    /* XP2 assembly
    0x22d11d0: mov    eax,DWORD PTR [rdi+0x18]
    0x22d11d3: ret
    */
    xp2::unimplemented(0x22d11d0);
}

// XP2 pending 0x231c2c0
void Gossip::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    xp2::unimplemented(0x231c2c0);
}

// XP2 pending 0x231c2f0
const char * Gossip::GetTypeName() const {
    /* XP2 assembly
    0x231c2f0: add    rdi,0x30
    0x231c2f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c2f0);
}

// XP2 pending 0x2756e30
int32_t Gossip::GetVisibilityLevel() const {
    /* XP2 assembly
    0x2756e30: mov    eax,DWORD PTR [rdi+0x28]
    0x2756e33: ret
    */
    xp2::unimplemented(0x2756e30);
}

// XP2 pending 0x295be20
uint32_t Gossip::GetCollectionIndex() const {
    /* XP2 assembly
    0x295be20: mov    eax,DWORD PTR [rdi+0x14]
    0x295be23: ret
    */
    xp2::unimplemented(0x295be20);
}

// XP2 pending 0x295be30
const char * Gossip::GetDescription() const {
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
    xp2::unimplemented(0x295be30);
}

// XP2 pending 0x29b3620
bool Gossip::IsFilter() const {
    /* XP2 assembly
    0x29b3620: mov    al,BYTE PTR [rdi+0x60]
    0x29b3623: and    al,0x1
    0x29b3625: ret
    */
    xp2::unimplemented(0x29b3620);
}

// XP2 pending 0x29b3630
uint32_t Gossip::GetGossipTypeHash() const {
    /* XP2 assembly
    0x29b3630: mov    eax,DWORD PTR [rdi+0x18]
    0x29b3633: ret
    */
    xp2::unimplemented(0x29b3630);
}

// XP2 pending 0x29c43c0
int32_t Gossip::GetErasUntilObsolete() const {
    /* XP2 assembly
    0x29c43c0: mov    eax,DWORD PTR [rdi+0x20]
    0x29c43c3: ret
    */
    xp2::unimplemented(0x29c43c0);
}

// XP2 pending 0x29c5610
int32_t Gossip::GetLevelRequired() const {
    /* XP2 assembly
    0x29c5610: mov    eax,DWORD PTR [rdi+0x24]
    0x29c5613: ret
    */
    xp2::unimplemented(0x29c5610);
}

} // namespace xp2::GameCore::Definition

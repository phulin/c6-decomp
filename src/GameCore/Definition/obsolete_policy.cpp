#include "GameCore/Definition/obsolete_policy.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2204e80
void ObsoletePolicy::SetObsoletePolicy(const char * obsoletePolicy) {
    /* XP2 assembly
    0x2204e80: push   r14
    0x2204e82: push   rbx
    0x2204e83: push   rax
    0x2204e84: mov    rbx,rdi
    0x2204e87: test   rsi,rsi
    0x2204e8a: je     2204eb6
    0x2204e8c: mov    r14,rsp
    0x2204e8f: mov    rdi,r14
    0x2204e92: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2204e97: add    rbx,0x20
    0x2204e9b: mov    rdi,rbx
    0x2204e9e: mov    rsi,r14
    0x2204ea1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204ea6: mov    rdi,rsp
    0x2204ea9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204eae: add    rsp,0x8
    0x2204eb2: pop    rbx
    0x2204eb3: pop    r14
    0x2204eb5: ret
    0x2204eb6: add    rbx,0x20
    0x2204eba: mov    rdi,rbx
    0x2204ebd: add    rsp,0x8
    0x2204ec1: pop    rbx
    0x2204ec2: pop    r14
    0x2204ec4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2204ec9: mov    rbx,rax
    0x2204ecc: mov    rdi,rsp
    0x2204ecf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204ed4: mov    rdi,rbx
    0x2204ed7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2204e80);
}

// XP2 pending 0x2204ee0
void ObsoletePolicy::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x2204ee0: add    rdi,0x18
    0x2204ee4: test   rsi,rsi
    0x2204ee7: je     2204eee
    0x2204ee9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2204eee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2204ee0);
}

// XP2 pending 0x2204f00
void ObsoletePolicy::SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass) {
    /* XP2 assembly
    0x2204f00: push   r14
    0x2204f02: push   rbx
    0x2204f03: push   rax
    0x2204f04: mov    rbx,rdi
    0x2204f07: test   rsi,rsi
    0x2204f0a: je     2204f36
    0x2204f0c: mov    r14,rsp
    0x2204f0f: mov    rdi,r14
    0x2204f12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2204f17: add    rbx,0x30
    0x2204f1b: mov    rdi,rbx
    0x2204f1e: mov    rsi,r14
    0x2204f21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204f26: mov    rdi,rsp
    0x2204f29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204f2e: add    rsp,0x8
    0x2204f32: pop    rbx
    0x2204f33: pop    r14
    0x2204f35: ret
    0x2204f36: add    rbx,0x30
    0x2204f3a: mov    rdi,rbx
    0x2204f3d: add    rsp,0x8
    0x2204f41: pop    rbx
    0x2204f42: pop    r14
    0x2204f44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2204f49: mov    rbx,rax
    0x2204f4c: mov    rdi,rsp
    0x2204f4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204f54: mov    rdi,rbx
    0x2204f57: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2204f00);
}

// XP2 pending 0x2241210
void ObsoletePolicy::Construct() {
    /* XP2 assembly
    0x2241210: push   r15
    0x2241212: push   r14
    0x2241214: push   r12
    0x2241216: push   rbx
    0x2241217: push   rax
    0x2241218: mov    rbx,rdi
    0x224121b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241220: mov    rax,QWORD PTR [rip+0x18c9d29]        # 3b0af50 <vtable for GameCore::Definition::ObsoletePolicy+0xe4928>
    0x2241227: add    rax,0x10
    0x224122b: mov    QWORD PTR [rbx],rax
    0x224122e: lea    r14,[rbx+0x18]
    0x2241232: mov    rdi,r14
    0x2241235: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224123a: lea    r12,[rbx+0x20]
    0x224123e: mov    rdi,r12
    0x2241241: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241246: lea    rdi,[rbx+0x30]
    0x224124a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224124f: add    rsp,0x8
    0x2241253: pop    rbx
    0x2241254: pop    r12
    0x2241256: pop    r14
    0x2241258: pop    r15
    0x224125a: ret
    0x224125b: mov    r15,rax
    0x224125e: mov    rdi,r12
    0x2241261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241266: jmp    224126b
    0x2241268: mov    r15,rax
    0x224126b: mov    rdi,r14
    0x224126e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241273: jmp    2241278
    0x2241275: mov    r15,rax
    0x2241278: mov    rdi,rbx
    0x224127b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241280: mov    rdi,r15
    0x2241283: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2241210);
}

// XP2 pending 0x2241290
void ObsoletePolicy::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241290: mov    DWORD PTR [rdi+0x10],esi
    0x2241293: ret
    */
    ::xp2::unimplemented(0x2241290);
}

// XP2 pending 0x227e7c0
// XP2 pending 0x227e800
void ObsoletePolicy::Destruct() {
    /* XP2 assembly
    0x227e7c0: push   rbx
    0x227e7c1: mov    rbx,rdi
    0x227e7c4: mov    rax,QWORD PTR [rip+0x188c785]        # 3b0af50 <vtable for GameCore::Definition::ObsoletePolicy+0xe4928>
    0x227e7cb: add    rax,0x10
    0x227e7cf: mov    QWORD PTR [rbx],rax
    0x227e7d2: lea    rdi,[rbx+0x30]
    0x227e7d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e7db: lea    rdi,[rbx+0x20]
    0x227e7df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e7e4: lea    rdi,[rbx+0x18]
    0x227e7e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e7ed: mov    rdi,rbx
    0x227e7f0: pop    rbx
    0x227e7f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e800: push   rbx
    0x227e801: mov    rbx,rdi
    0x227e804: call   1ecb870 <GameCore::Definition::ObsoletePolicy::~ObsoletePolicy()@plt>
    0x227e809: mov    rdi,rbx
    0x227e80c: pop    rbx
    0x227e80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e7c0);
}

// XP2 pending 0x229a690
int32_t ObsoletePolicy::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a690: mov    eax,DWORD PTR [rdi+0x10]
    0x229a693: ret
    */
    ::xp2::unimplemented(0x229a690);
}

// XP2 pending 0x229a6b0
void ObsoletePolicy::SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference) {
    /* XP2 assembly
    0x229a6b0: mov    QWORD PTR [rdi+0x40],rsi
    0x229a6b4: ret
    */
    ::xp2::unimplemented(0x229a6b0);
}

// XP2 pending 0x229a6e0
void ObsoletePolicy::SetPolicyReference(const GameCore::Definition::Policy * policyReference) {
    /* XP2 assembly
    0x229a6e0: mov    QWORD PTR [rdi+0x48],rsi
    0x229a6e4: ret
    */
    ::xp2::unimplemented(0x229a6e0);
}

// XP2 pending 0x229a710
void ObsoletePolicy::SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference) {
    /* XP2 assembly
    0x229a710: mov    QWORD PTR [rdi+0x50],rsi
    0x229a714: ret
    */
    ::xp2::unimplemented(0x229a710);
}

// XP2 pending 0x22eece0
void ObsoletePolicy::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22eece0: mov    DWORD PTR [rdi+0x14],esi
    0x22eece3: ret
    */
    ::xp2::unimplemented(0x22eece0);
}

// XP2 pending 0x231d3e0
void ObsoletePolicy::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d3e0: ret
    */
    ::xp2::unimplemented(0x231d3e0);
}

} // namespace GameCore::Definition

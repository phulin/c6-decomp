#include "GameCore/Definition/TurnPhase.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2272e60
void TurnPhase::Construct() {
    /* XP2 assembly
    0x2272e60: push   r15
    0x2272e62: push   r14
    0x2272e64: push   r13
    0x2272e66: push   r12
    0x2272e68: push   rbx
    0x2272e69: mov    rbx,rdi
    0x2272e6c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2272e71: mov    rax,QWORD PTR [rip+0x18a3518]        # 3b16390 <vtable for GameCore::Definition::TurnPhase+0xee6a8>
    0x2272e78: add    rax,0x10
    0x2272e7c: mov    QWORD PTR [rbx],rax
    0x2272e7f: lea    rdi,[rbx+0x2c]
    0x2272e83: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2272e88: lea    r14,[rbx+0x38]
    0x2272e8c: mov    rdi,r14
    0x2272e8f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272e94: lea    r15,[rbx+0x40]
    0x2272e98: mov    rdi,r15
    0x2272e9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272ea0: lea    r13,[rbx+0x48]
    0x2272ea4: mov    rdi,r13
    0x2272ea7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272eac: lea    rdi,[rbx+0x50]
    0x2272eb0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2272eb5: pop    rbx
    0x2272eb6: pop    r12
    0x2272eb8: pop    r13
    0x2272eba: pop    r14
    0x2272ebc: pop    r15
    0x2272ebe: ret
    0x2272ebf: mov    r12,rax
    0x2272ec2: mov    rdi,r13
    0x2272ec5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272eca: jmp    2272ecf
    0x2272ecc: mov    r12,rax
    0x2272ecf: mov    rdi,r15
    0x2272ed2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272ed7: jmp    2272edc
    0x2272ed9: mov    r12,rax
    0x2272edc: mov    rdi,r14
    0x2272edf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272ee4: jmp    2272ee9
    0x2272ee6: mov    r12,rax
    0x2272ee9: mov    rdi,rbx
    0x2272eec: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2272ef1: mov    rdi,r12
    0x2272ef4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2272e60);
}

// XP2 pending 0x2281020
// XP2 pending 0x2281060
void TurnPhase::Destruct() {
    /* XP2 assembly
    0x2281020: push   rbx
    0x2281021: mov    rbx,rdi
    0x2281024: mov    rax,QWORD PTR [rip+0x1895365]        # 3b16390 <vtable for GameCore::Definition::TurnPhase+0xee6a8>
    0x228102b: add    rax,0x10
    0x228102f: mov    QWORD PTR [rbx],rax
    0x2281032: lea    rdi,[rbx+0x50]
    0x2281036: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228103b: lea    rdi,[rbx+0x48]
    0x228103f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281044: lea    rdi,[rbx+0x40]
    0x2281048: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228104d: lea    rdi,[rbx+0x38]
    0x2281051: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281056: mov    rdi,rbx
    0x2281059: pop    rbx
    0x228105a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281060: push   rbx
    0x2281061: mov    rbx,rdi
    0x2281064: call   1f02060 <GameCore::Definition::TurnPhase::~TurnPhase()@plt>
    0x2281069: mov    rdi,rbx
    0x228106c: pop    rbx
    0x228106d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281020);
}

// XP2 pending 0x2273130
void TurnSegment::Construct() {
    /* XP2 assembly
    0x2273130: push   r15
    0x2273132: push   r14
    0x2273134: push   r12
    0x2273136: push   rbx
    0x2273137: push   rax
    0x2273138: mov    rbx,rdi
    0x227313b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2273140: mov    rax,QWORD PTR [rip+0x18aad29]        # 3b1de70 <vtable for GameCore::Definition::TurnSegment+0xf6148>
    0x2273147: add    rax,0x10
    0x227314b: mov    QWORD PTR [rbx],rax
    0x227314e: lea    r14,[rbx+0x28]
    0x2273152: mov    rdi,r14
    0x2273155: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227315a: lea    r12,[rbx+0x30]
    0x227315e: mov    rdi,r12
    0x2273161: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273166: lea    rdi,[rbx+0x40]
    0x227316a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227316f: add    rsp,0x8
    0x2273173: pop    rbx
    0x2273174: pop    r12
    0x2273176: pop    r14
    0x2273178: pop    r15
    0x227317a: ret
    0x227317b: mov    r15,rax
    0x227317e: mov    rdi,r12
    0x2273181: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273186: jmp    227318b
    0x2273188: mov    r15,rax
    0x227318b: mov    rdi,r14
    0x227318e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273193: jmp    2273198
    0x2273195: mov    r15,rax
    0x2273198: mov    rdi,rbx
    0x227319b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22731a0: mov    rdi,r15
    0x22731a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2273130);
}

// XP2 pending 0x2281080
// XP2 pending 0x22810c0
void TurnSegment::Destruct() {
    /* XP2 assembly
    0x2281080: push   rbx
    0x2281081: mov    rbx,rdi
    0x2281084: mov    rax,QWORD PTR [rip+0x189cde5]        # 3b1de70 <vtable for GameCore::Definition::TurnSegment+0xf6148>
    0x228108b: add    rax,0x10
    0x228108f: mov    QWORD PTR [rbx],rax
    0x2281092: lea    rdi,[rbx+0x40]
    0x2281096: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228109b: lea    rdi,[rbx+0x30]
    0x228109f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22810a4: lea    rdi,[rbx+0x28]
    0x22810a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22810ad: mov    rdi,rbx
    0x22810b0: pop    rbx
    0x22810b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22810c0: push   rbx
    0x22810c1: mov    rbx,rdi
    0x22810c4: call   1f18ec0 <GameCore::Definition::TurnSegment::~TurnSegment()@plt>
    0x22810c9: mov    rdi,rbx
    0x22810cc: pop    rbx
    0x22810cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281080);
}

} // namespace GameCore::Definition

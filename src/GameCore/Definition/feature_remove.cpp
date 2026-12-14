#include "GameCore/Definition/feature_remove.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f9430
void Feature_Remove::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9430: add    rdi,0x20
    0x21f9434: test   rsi,rsi
    0x21f9437: je     21f943e
    0x21f9439: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f943e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f9430);
}

// XP2 pending 0x21f9450
void Feature_Remove::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f9450: add    rdi,0x28
    0x21f9454: test   rsi,rsi
    0x21f9457: je     21f945e
    0x21f9459: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f945e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f9450);
}

// XP2 pending 0x2234b40
void Feature_Remove::Construct() {
    /* XP2 assembly
    0x2234b40: push   r15
    0x2234b42: push   r14
    0x2234b44: push   rbx
    0x2234b45: mov    rbx,rdi
    0x2234b48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234b4d: mov    rax,QWORD PTR [rip+0x18d809c]        # 3b0cbf0 <vtable for GameCore::Definition::Feature_Remove+0xe7d08>
    0x2234b54: add    rax,0x10
    0x2234b58: mov    QWORD PTR [rbx],rax
    0x2234b5b: lea    r14,[rbx+0x20]
    0x2234b5f: mov    rdi,r14
    0x2234b62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234b67: lea    rdi,[rbx+0x28]
    0x2234b6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234b70: pop    rbx
    0x2234b71: pop    r14
    0x2234b73: pop    r15
    0x2234b75: ret
    0x2234b76: mov    r15,rax
    0x2234b79: mov    rdi,r14
    0x2234b7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2234b81: jmp    2234b86
    0x2234b83: mov    r15,rax
    0x2234b86: mov    rdi,rbx
    0x2234b89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234b8e: mov    rdi,r15
    0x2234b91: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2234b40);
}

// XP2 pending 0x227bf50
// XP2 pending 0x227bf80
void Feature_Remove::Destruct() {
    /* XP2 assembly
    0x227bf50: push   rbx
    0x227bf51: mov    rbx,rdi
    0x227bf54: mov    rax,QWORD PTR [rip+0x1890c95]        # 3b0cbf0 <vtable for GameCore::Definition::Feature_Remove+0xe7d08>
    0x227bf5b: add    rax,0x10
    0x227bf5f: mov    QWORD PTR [rbx],rax
    0x227bf62: lea    rdi,[rbx+0x28]
    0x227bf66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bf6b: lea    rdi,[rbx+0x20]
    0x227bf6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bf74: mov    rdi,rbx
    0x227bf77: pop    rbx
    0x227bf78: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bf80: push   rbx
    0x227bf81: mov    rbx,rdi
    0x227bf84: call   1ec4f70 <GameCore::Definition::Feature_Remove::~Feature_Remove()@plt>
    0x227bf89: mov    rdi,rbx
    0x227bf8c: pop    rbx
    0x227bf8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227bf50);
}

// XP2 pending 0x231bfa0
void Feature_Remove::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bfa0: ret
    */
    ::xp2::unimplemented(0x231bfa0);
}

} // namespace GameCore::Definition

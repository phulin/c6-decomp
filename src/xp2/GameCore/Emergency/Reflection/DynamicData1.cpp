#include "xp2/GameCore/Emergency/Reflection/DynamicData1.hpp"

namespace xp2::GameCore::Emergency::Reflection {

// XP2 pending 0x27297b0
DynamicData1::~DynamicData1() {
    /* XP2 assembly
    0x27297b0: push   rbx
    0x27297b1: mov    rbx,rdi
    0x27297b4: lea    rdi,[rbx+0x48]
    0x27297b8: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297bd: lea    rdi,[rbx+0x30]
    0x27297c1: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297c6: lea    rdi,[rbx+0x18]
    0x27297ca: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297cf: mov    rdi,rbx
    0x27297d2: pop    rbx
    0x27297d3: jmp    1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x27297b0);
}

// XP2 pending 0x272ab30
DynamicData1::DynamicData1(GameCore::Emergency::Reflection::DynamicData1 &&) {
    /* XP2 assembly
    0x272ab30: push   r15
    0x272ab32: push   r14
    0x272ab34: push   r12
    0x272ab36: push   rbx
    0x272ab37: push   rax
    0x272ab38: mov    rbx,rsi
    0x272ab3b: mov    r15,rdi
    0x272ab3e: call   1f56ea0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272ab43: lea    r14,[r15+0x18]
    0x272ab47: lea    rsi,[rbx+0x18]
    0x272ab4b: mov    rdi,r14
    0x272ab4e: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272ab53: lea    r12,[r15+0x30]
    0x272ab57: lea    rsi,[rbx+0x30]
    0x272ab5b: mov    rdi,r12
    0x272ab5e: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272ab63: lea    rdi,[r15+0x48]
    0x272ab67: lea    rsi,[rbx+0x48]
    0x272ab6b: call   1f56ea0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272ab70: mov    al,BYTE PTR [rbx+0x60]
    0x272ab73: mov    BYTE PTR [r15+0x60],al
    0x272ab77: add    rsp,0x8
    0x272ab7b: pop    rbx
    0x272ab7c: pop    r12
    0x272ab7e: pop    r14
    0x272ab80: pop    r15
    0x272ab82: ret
    0x272ab83: mov    rbx,rax
    0x272ab86: mov    rdi,r12
    0x272ab89: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272ab8e: jmp    272ab93
    0x272ab90: mov    rbx,rax
    0x272ab93: mov    rdi,r14
    0x272ab96: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272ab9b: jmp    272aba0
    0x272ab9d: mov    rbx,rax
    0x272aba0: mov    rdi,r15
    0x272aba3: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272aba8: mov    rdi,rbx
    0x272abab: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x272ab30);
}

// XP2 pending 0x272b690
DynamicData1::DynamicData1(const GameCore::Emergency::Reflection::DynamicData1 &) {
    /* XP2 assembly
    0x272b690: push   r15
    0x272b692: push   r14
    0x272b694: push   r12
    0x272b696: push   rbx
    0x272b697: push   rax
    0x272b698: mov    rbx,rsi
    0x272b69b: mov    r15,rdi
    0x272b69e: call   1fb6890 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b6a3: lea    r14,[r15+0x18]
    0x272b6a7: lea    rsi,[rbx+0x18]
    0x272b6ab: mov    rdi,r14
    0x272b6ae: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b6b3: lea    r12,[r15+0x30]
    0x272b6b7: lea    rsi,[rbx+0x30]
    0x272b6bb: mov    rdi,r12
    0x272b6be: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b6c3: lea    rdi,[r15+0x48]
    0x272b6c7: lea    rsi,[rbx+0x48]
    0x272b6cb: call   1fb6890 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b6d0: mov    al,BYTE PTR [rbx+0x60]
    0x272b6d3: mov    BYTE PTR [r15+0x60],al
    0x272b6d7: add    rsp,0x8
    0x272b6db: pop    rbx
    0x272b6dc: pop    r12
    0x272b6de: pop    r14
    0x272b6e0: pop    r15
    0x272b6e2: ret
    0x272b6e3: mov    rbx,rax
    0x272b6e6: mov    rdi,r12
    0x272b6e9: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b6ee: jmp    272b6f3
    0x272b6f0: mov    rbx,rax
    0x272b6f3: mov    rdi,r14
    0x272b6f6: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b6fb: jmp    272b700
    0x272b6fd: mov    rbx,rax
    0x272b700: mov    rdi,r15
    0x272b703: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b708: mov    rdi,rbx
    0x272b70b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x272b690);
}

// XP2 pending 0x272f070
DynamicData1::DynamicData1() {
    /* XP2 assembly
    0x272f070: push   r15
    0x272f072: push   r14
    0x272f074: push   r12
    0x272f076: push   rbx
    0x272f077: push   rax
    0x272f078: mov    rbx,rdi
    0x272f07b: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f080: lea    r14,[rbx+0x18]
    0x272f084: mov    rdi,r14
    0x272f087: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f08c: lea    r12,[rbx+0x30]
    0x272f090: mov    rdi,r12
    0x272f093: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f098: lea    rdi,[rbx+0x48]
    0x272f09c: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f0a1: add    rsp,0x8
    0x272f0a5: pop    rbx
    0x272f0a6: pop    r12
    0x272f0a8: pop    r14
    0x272f0aa: pop    r15
    0x272f0ac: ret
    0x272f0ad: mov    r15,rax
    0x272f0b0: mov    rdi,r12
    0x272f0b3: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f0b8: jmp    272f0bd
    0x272f0ba: mov    r15,rax
    0x272f0bd: mov    rdi,r14
    0x272f0c0: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f0c5: jmp    272f0ca
    0x272f0c7: mov    r15,rax
    0x272f0ca: mov    rdi,rbx
    0x272f0cd: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f0d2: mov    rdi,r15
    0x272f0d5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x272f070);
}

// XP2 pending 0x2786100
GameCore::Emergency::Reflection::DynamicData1 & DynamicData1::operator=(const GameCore::Emergency::Reflection::DynamicData1 &) {
    /* XP2 assembly
    0x2786100: push   r14
    0x2786102: push   rbx
    0x2786103: push   rax
    0x2786104: mov    r14,rsi
    0x2786107: mov    rbx,rdi
    0x278610a: call   1e228d0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278610f: lea    rdi,[rbx+0x18]
    0x2786113: lea    rsi,[r14+0x18]
    0x2786117: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278611c: lea    rdi,[rbx+0x30]
    0x2786120: lea    rsi,[r14+0x30]
    0x2786124: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2786129: lea    rdi,[rbx+0x48]
    0x278612d: lea    rsi,[r14+0x48]
    0x2786131: call   1e228d0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2786136: mov    al,BYTE PTR [r14+0x60]
    0x278613a: mov    BYTE PTR [rbx+0x60],al
    0x278613d: mov    rax,rbx
    0x2786140: add    rsp,0x8
    0x2786144: pop    rbx
    0x2786145: pop    r14
    0x2786147: ret
    */
    xp2::unimplemented(0x2786100);
}

} // namespace xp2::GameCore::Emergency::Reflection

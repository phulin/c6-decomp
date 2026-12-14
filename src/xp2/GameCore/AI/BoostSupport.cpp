#include "xp2/GameCore/AI/BoostSupport.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fce3d0
BoostSupport::BoostSupport(const GameCore::AI::BoostSupport &) {
    /* XP2 assembly
    0x1fce3d0: push   r14
    0x1fce3d2: push   rbx
    0x1fce3d3: push   rax
    0x1fce3d4: mov    rbx,rsi
    0x1fce3d7: mov    r14,rdi
    0x1fce3da: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fce3df: mov    eax,DWORD PTR [rbx+0x10]
    0x1fce3e2: mov    DWORD PTR [r14+0x10],eax
    0x1fce3e6: mov    rax,QWORD PTR [rbx+0x8]
    0x1fce3ea: mov    QWORD PTR [r14+0x8],rax
    0x1fce3ee: lea    rdi,[r14+0x20]
    0x1fce3f2: add    rbx,0x20
    0x1fce3f6: mov    rsi,rbx
    0x1fce3f9: call   1e409c0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::function(std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> const&)@plt>
    0x1fce3fe: add    rsp,0x8
    0x1fce402: pop    rbx
    0x1fce403: pop    r14
    0x1fce405: ret
    0x1fce406: mov    rbx,rax
    0x1fce409: mov    rdi,r14
    0x1fce40c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fce411: mov    rdi,rbx
    0x1fce414: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fce3d0);
}

// XP2 pending 0x1fce4a0
BoostSupport::BoostSupport(GameCore::AI::BoostSupport &&) {
    /* XP2 assembly
    0x1fce4a0: push   r14
    0x1fce4a2: push   rbx
    0x1fce4a3: push   rax
    0x1fce4a4: mov    r14,rsi
    0x1fce4a7: mov    rbx,rdi
    0x1fce4aa: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x1fce4af: mov    eax,DWORD PTR [r14+0x10]
    0x1fce4b3: mov    DWORD PTR [rbx+0x10],eax
    0x1fce4b6: mov    rax,QWORD PTR [r14+0x8]
    0x1fce4ba: mov    QWORD PTR [rbx+0x8],rax
    0x1fce4be: add    rbx,0x20
    0x1fce4c2: add    r14,0x20
    0x1fce4c6: mov    rdi,rbx
    0x1fce4c9: mov    rsi,r14
    0x1fce4cc: add    rsp,0x8
    0x1fce4d0: pop    rbx
    0x1fce4d1: pop    r14
    0x1fce4d3: jmp    1e1e0a0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::function(std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>&&)@plt>
    */
    xp2::unimplemented(0x1fce4a0);
}

// XP2 pending 0x1fce580
BoostSupport::~BoostSupport() {
    /* XP2 assembly
    0x1fce580: push   rbx
    0x1fce581: mov    rbx,rdi
    0x1fce584: lea    rdi,[rbx+0x20]
    0x1fce588: call   1e452f0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x1fce58d: mov    rdi,rbx
    0x1fce590: pop    rbx
    0x1fce591: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x1fce580);
}

// XP2 pending 0x21037b0
BoostSupport::BoostSupport() {
    /* XP2 assembly
    0x21037b0: push   rbx
    0x21037b1: mov    rbx,rdi
    0x21037b4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21037b9: mov    eax,0xffffffff
    0x21037be: mov    QWORD PTR [rbx+0x8],rax
    0x21037c2: mov    DWORD PTR [rbx+0x10],0x0
    0x21037c9: mov    QWORD PTR [rbx+0x40],0x0
    0x21037d1: pop    rbx
    0x21037d2: ret
    */
    xp2::unimplemented(0x21037b0);
}

// XP2 pending 0x21135b0
GameCore::AI::BoostSupport & BoostSupport::operator=(const GameCore::AI::BoostSupport &) {
    /* XP2 assembly
    0x21135b0: push   r14
    0x21135b2: push   rbx
    0x21135b3: push   rax
    0x21135b4: mov    rbx,rsi
    0x21135b7: mov    r14,rdi
    0x21135ba: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21135bf: mov    rax,QWORD PTR [rbx+0x8]
    0x21135c3: mov    QWORD PTR [r14+0x8],rax
    0x21135c7: mov    eax,DWORD PTR [rbx+0x10]
    0x21135ca: mov    DWORD PTR [r14+0x10],eax
    0x21135ce: lea    rdi,[r14+0x20]
    0x21135d2: add    rbx,0x20
    0x21135d6: mov    rsi,rbx
    0x21135d9: call   1f2a180 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> const&)@plt>
    0x21135de: mov    rax,r14
    0x21135e1: add    rsp,0x8
    0x21135e5: pop    rbx
    0x21135e6: pop    r14
    0x21135e8: ret
    */
    xp2::unimplemented(0x21135b0);
}

} // namespace xp2::GameCore::AI

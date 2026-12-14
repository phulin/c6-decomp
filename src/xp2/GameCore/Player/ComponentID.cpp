#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x1fcd6d0
GameCore::Player::ComponentID & ComponentID::operator=(const GameCore::Player::ComponentID & rhs) {
    /* XP2 assembly
    0x1fcd6d0: movzx  eax,WORD PTR [rsi]
    0x1fcd6d3: mov    WORD PTR [rdi],ax
    0x1fcd6d6: mov    eax,DWORD PTR [rsi+0x4]
    0x1fcd6d9: mov    DWORD PTR [rdi+0x4],eax
    0x1fcd6dc: movzx  eax,WORD PTR [rsi+0x2]
    0x1fcd6e0: mov    WORD PTR [rdi+0x2],ax
    0x1fcd6e4: mov    rax,rdi
    0x1fcd6e7: ret
    */
    xp2::unimplemented(0x1fcd6d0);
}

// XP2 pending 0x1fd0e20
ComponentID::ComponentID(uint64_t newBits) {
    /* XP2 assembly
    0x1fd0e20: mov    QWORD PTR [rdi],rsi
    0x1fd0e23: ret
    */
    xp2::unimplemented(0x1fd0e20);
}

// XP2 pending 0x1fe21f0
ComponentID::ComponentID() {
    /* XP2 assembly
    0x1fe21f0: movabs rax,0xffffffff0000ffff
    0x1fe21fa: mov    QWORD PTR [rdi],rax
    0x1fe21fd: ret
    */
    xp2::unimplemented(0x1fe21f0);
}

// XP2 pending 0x1fe4710
ComponentID::ComponentID(GameCore::PlayerTypes playerID, unsigned int objectID, xp2::Type<"GameCore::Player::ComponentID::Type"> eType) {
    /* XP2 assembly
    0x1fe4710: mov    WORD PTR [rdi],si
    0x1fe4713: mov    WORD PTR [rdi+0x2],cx
    0x1fe4717: mov    DWORD PTR [rdi+0x4],edx
    0x1fe471a: ret
    */
    xp2::unimplemented(0x1fe4710);
}

// XP2 pending 0x1ff8e80
ComponentID::ComponentID(const GameCore::Player::ComponentID & rhs) {
    /* XP2 assembly
    0x1ff8e80: movzx  eax,WORD PTR [rsi]
    0x1ff8e83: mov    WORD PTR [rdi],ax
    0x1ff8e86: movzx  eax,WORD PTR [rsi+0x2]
    0x1ff8e8a: mov    WORD PTR [rdi+0x2],ax
    0x1ff8e8e: mov    eax,DWORD PTR [rsi+0x4]
    0x1ff8e91: mov    DWORD PTR [rdi+0x4],eax
    0x1ff8e94: ret
    */
    xp2::unimplemented(0x1ff8e80);
}

// XP2 pending 0x2697520
ComponentID::ComponentID(const GameCore::Player::ComponentID * prhs) {
    /* XP2 assembly
    0x2697520: movabs rax,0xffffffff0000ffff
    0x269752a: mov    QWORD PTR [rdi],rax
    0x269752d: test   rsi,rsi
    0x2697530: je     2697546
    0x2697532: movzx  eax,WORD PTR [rsi]
    0x2697535: mov    WORD PTR [rdi],ax
    0x2697538: movzx  eax,WORD PTR [rsi+0x2]
    0x269753c: mov    WORD PTR [rdi+0x2],ax
    0x2697540: mov    eax,DWORD PTR [rsi+0x4]
    0x2697543: mov    DWORD PTR [rdi+0x4],eax
    0x2697546: ret
    */
    xp2::unimplemented(0x2697520);
}

// XP2 pending 0x2d56260
xp2::Type<"AutoVariableString"> ComponentID::toString() const {
    /* XP2 assembly
    0x2d56260: push   r14
    0x2d56262: push   rbx
    0x2d56263: push   rax
    0x2d56264: mov    rbx,rsi
    0x2d56267: mov    r14,rdi
    0x2d5626a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d5626f: mov    esi,0x40
    0x2d56274: mov    rdi,r14
    0x2d56277: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d5627c: movsx  edx,WORD PTR [rbx+0x2]
    0x2d56280: movsx  ecx,WORD PTR [rbx]
    0x2d56283: mov    r8d,DWORD PTR [rbx+0x4]
    0x2d56287: lea    rsi,[rip+0x232f33]        # 2f891c1 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1a1>
    0x2d5628e: xor    eax,eax
    0x2d56290: mov    rdi,r14
    0x2d56293: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d56298: mov    rax,r14
    0x2d5629b: add    rsp,0x8
    0x2d5629f: pop    rbx
    0x2d562a0: pop    r14
    0x2d562a2: ret
    0x2d562a3: mov    rbx,rax
    0x2d562a6: mov    rdi,r14
    0x2d562a9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d562ae: mov    rdi,rbx
    0x2d562b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d56260);
}

} // namespace xp2::GameCore::Player

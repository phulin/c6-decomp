#include "xp2/GameCore/Game/SecretSociety.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2dcbf10
xp2::Type<"AutoVariableString"> SecretSociety::toString() const {
    /* XP2 assembly
    0x2dcbf10: push   r14
    0x2dcbf12: push   rbx
    0x2dcbf13: push   rax
    0x2dcbf14: mov    rbx,rsi
    0x2dcbf17: mov    r14,rdi
    0x2dcbf1a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dcbf1f: mov    esi,0x200
    0x2dcbf24: mov    rdi,r14
    0x2dcbf27: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dcbf2c: mov    edx,DWORD PTR [rbx]
    0x2dcbf2e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2dcbf31: mov    r8d,DWORD PTR [rbx+0x8]
    0x2dcbf35: mov    r9d,DWORD PTR [rbx+0xc]
    0x2dcbf39: mov    eax,DWORD PTR [rbx+0x10]
    0x2dcbf3c: mov    DWORD PTR [rsp],eax
    0x2dcbf3f: lea    rsi,[rip+0x1cf236]        # 2f9b17c <typeinfo name for GameCore::Game::SecretSocietyManager+0x7c>
    0x2dcbf46: xor    eax,eax
    0x2dcbf48: mov    rdi,r14
    0x2dcbf4b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dcbf50: lea    rsi,[rip+0x1cf274]        # 2f9b1cb <typeinfo name for GameCore::Game::SecretSocietyManager+0xcb>
    0x2dcbf57: mov    rdi,r14
    0x2dcbf5a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2dcbf5f: lea    rsi,[rbx+0x18]
    0x2dcbf63: mov    rdi,r14
    0x2dcbf66: call   1e400e0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::PlayerTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dcbf6b: lea    rsi,[rip+0x1cf26f]        # 2f9b1e1 <typeinfo name for GameCore::Game::SecretSocietyManager+0xe1>
    0x2dcbf72: mov    rdi,r14
    0x2dcbf75: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2dcbf7a: add    rbx,0x38
    0x2dcbf7e: mov    rdi,r14
    0x2dcbf81: mov    rsi,rbx
    0x2dcbf84: call   1e400e0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::PlayerTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dcbf89: mov    rax,r14
    0x2dcbf8c: add    rsp,0x8
    0x2dcbf90: pop    rbx
    0x2dcbf91: pop    r14
    0x2dcbf93: ret
    0x2dcbf94: mov    rbx,rax
    0x2dcbf97: mov    rdi,r14
    0x2dcbf9a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dcbf9f: mov    rdi,rbx
    0x2dcbfa2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dcbf10);
}

// XP2 pending 0x2dce850
SecretSociety::~SecretSociety() {
    /* XP2 assembly
    0x2dce850: push   rbx
    0x2dce851: mov    rbx,rdi
    0x2dce854: lea    rdi,[rbx+0x38]
    0x2dce858: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x2dce85d: add    rbx,0x18
    0x2dce861: mov    rdi,rbx
    0x2dce864: pop    rbx
    0x2dce865: jmp    1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2dce850);
}

// XP2 pending 0x2dcf2c0
SecretSociety::SecretSociety(GameCore::Game::SecretSociety &&) {
    /* XP2 assembly
    0x2dcf2c0: push   r15
    0x2dcf2c2: push   r14
    0x2dcf2c4: push   rbx
    0x2dcf2c5: mov    r15,rsi
    0x2dcf2c8: mov    rbx,rdi
    0x2dcf2cb: mov    eax,DWORD PTR [r15+0x8]
    0x2dcf2cf: mov    DWORD PTR [rbx+0x8],eax
    0x2dcf2d2: mov    rax,QWORD PTR [r15]
    0x2dcf2d5: mov    QWORD PTR [rbx],rax
    0x2dcf2d8: lea    rdi,[rbx+0xc]
    0x2dcf2dc: lea    rsi,[r15+0xc]
    0x2dcf2e0: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2dcf2e5: lea    r14,[rbx+0x18]
    0x2dcf2e9: lea    rsi,[r15+0x18]
    0x2dcf2ed: mov    rdi,r14
    0x2dcf2f0: call   1e2b270 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector(eastl::vector<GameCore::PlayerTypes, eastl::allocator>&&)@plt>
    0x2dcf2f5: add    rbx,0x38
    0x2dcf2f9: add    r15,0x38
    0x2dcf2fd: mov    rdi,rbx
    0x2dcf300: mov    rsi,r15
    0x2dcf303: call   1e2b270 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector(eastl::vector<GameCore::PlayerTypes, eastl::allocator>&&)@plt>
    0x2dcf308: pop    rbx
    0x2dcf309: pop    r14
    0x2dcf30b: pop    r15
    0x2dcf30d: ret
    0x2dcf30e: mov    rbx,rax
    0x2dcf311: mov    rdi,r14
    0x2dcf314: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x2dcf319: mov    rdi,rbx
    0x2dcf31c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dcf2c0);
}

// XP2 pending 0x2dcf4b0
GameCore::Game::SecretSociety & SecretSociety::operator=(GameCore::Game::SecretSociety &&) {
    /* XP2 assembly
    0x2dcf4b0: push   r14
    0x2dcf4b2: push   rbx
    0x2dcf4b3: push   rax
    0x2dcf4b4: mov    rbx,rsi
    0x2dcf4b7: mov    r14,rdi
    0x2dcf4ba: mov    eax,DWORD PTR [rbx+0x8]
    0x2dcf4bd: mov    DWORD PTR [r14+0x8],eax
    0x2dcf4c1: mov    rax,QWORD PTR [rbx]
    0x2dcf4c4: mov    QWORD PTR [r14],rax
    0x2dcf4c7: mov    rax,QWORD PTR [rbx+0xc]
    0x2dcf4cb: mov    QWORD PTR [r14+0xc],rax
    0x2dcf4cf: lea    rdi,[r14+0x18]
    0x2dcf4d3: lea    rsi,[rbx+0x18]
    0x2dcf4d7: call   1f7d0a0 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::operator=(eastl::vector<GameCore::PlayerTypes, eastl::allocator>&&)@plt>
    0x2dcf4dc: lea    rdi,[r14+0x38]
    0x2dcf4e0: add    rbx,0x38
    0x2dcf4e4: mov    rsi,rbx
    0x2dcf4e7: call   1f7d0a0 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::operator=(eastl::vector<GameCore::PlayerTypes, eastl::allocator>&&)@plt>
    0x2dcf4ec: mov    rax,r14
    0x2dcf4ef: add    rsp,0x8
    0x2dcf4f3: pop    rbx
    0x2dcf4f4: pop    r14
    0x2dcf4f6: ret
    */
    xp2::unimplemented(0x2dcf4b0);
}

// XP2 pending 0x2dd0610
SecretSociety::SecretSociety(const GameCore::Game::SecretSociety &) {
    /* XP2 assembly
    0x2dd0610: push   r15
    0x2dd0612: push   r14
    0x2dd0614: push   rbx
    0x2dd0615: mov    r15,rsi
    0x2dd0618: mov    rbx,rdi
    0x2dd061b: mov    eax,DWORD PTR [r15+0x8]
    0x2dd061f: mov    DWORD PTR [rbx+0x8],eax
    0x2dd0622: mov    rax,QWORD PTR [r15]
    0x2dd0625: mov    QWORD PTR [rbx],rax
    0x2dd0628: lea    rdi,[rbx+0xc]
    0x2dd062c: lea    rsi,[r15+0xc]
    0x2dd0630: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2dd0635: lea    r14,[rbx+0x18]
    0x2dd0639: lea    rsi,[r15+0x18]
    0x2dd063d: mov    rdi,r14
    0x2dd0640: call   1e29340 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector(eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dd0645: add    rbx,0x38
    0x2dd0649: add    r15,0x38
    0x2dd064d: mov    rdi,rbx
    0x2dd0650: mov    rsi,r15
    0x2dd0653: call   1e29340 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector(eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dd0658: pop    rbx
    0x2dd0659: pop    r14
    0x2dd065b: pop    r15
    0x2dd065d: ret
    0x2dd065e: mov    rbx,rax
    0x2dd0661: mov    rdi,r14
    0x2dd0664: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x2dd0669: mov    rdi,rbx
    0x2dd066c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd0610);
}

// XP2 pending 0x2dd0940
GameCore::Game::SecretSociety & SecretSociety::operator=(const GameCore::Game::SecretSociety &) {
    /* XP2 assembly
    0x2dd0940: push   r14
    0x2dd0942: push   rbx
    0x2dd0943: push   rax
    0x2dd0944: mov    rbx,rsi
    0x2dd0947: mov    r14,rdi
    0x2dd094a: mov    eax,DWORD PTR [rbx+0x10]
    0x2dd094d: mov    DWORD PTR [r14+0x10],eax
    0x2dd0951: movups xmm0,XMMWORD PTR [rbx]
    0x2dd0954: movups XMMWORD PTR [r14],xmm0
    0x2dd0958: lea    rdi,[r14+0x18]
    0x2dd095c: lea    rsi,[rbx+0x18]
    0x2dd0960: call   1f114d0 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::operator=(eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dd0965: lea    rdi,[r14+0x38]
    0x2dd0969: add    rbx,0x38
    0x2dd096d: mov    rsi,rbx
    0x2dd0970: call   1f114d0 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::operator=(eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dd0975: mov    rax,r14
    0x2dd0978: add    rsp,0x8
    0x2dd097c: pop    rbx
    0x2dd097d: pop    r14
    0x2dd097f: ret
    */
    xp2::unimplemented(0x2dd0940);
}

} // namespace xp2::GameCore::Game

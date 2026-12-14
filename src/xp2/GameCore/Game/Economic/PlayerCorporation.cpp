#include "xp2/GameCore/Game/Economic/PlayerCorporation.hpp"

namespace xp2::GameCore::Game::Economic {

// XP2 pending 0x264cc80
PlayerCorporation::~PlayerCorporation() {
    /* XP2 assembly
    0x264cc80: add    rdi,0x18
    0x264cc84: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    xp2::unimplemented(0x264cc80);
}

// XP2 pending 0x264d140
xp2::Type<"AutoVariableString"> PlayerCorporation::toString() const {
    /* XP2 assembly
    0x264d140: push   r14
    0x264d142: push   rbx
    0x264d143: push   rax
    0x264d144: mov    r14,rsi
    0x264d147: mov    rbx,rdi
    0x264d14a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x264d14f: lea    rsi,[rip+0x8a2ff0]        # 2ef0146 <typeinfo name for GameCore::Game::Economic::Manager+0x626>
    0x264d156: mov    rdi,rbx
    0x264d159: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d15e: mov    rdi,rbx
    0x264d161: mov    rsi,r14
    0x264d164: call   1ee4e20 <operator<<(AutoVariableString&, GameCore::PlayerTypes const&)@plt>
    0x264d169: lea    rsi,[rip+0x8a2fe2]        # 2ef0152 <typeinfo name for GameCore::Game::Economic::Manager+0x632>
    0x264d170: mov    rdi,rbx
    0x264d173: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d178: lea    rsi,[r14+0x4]
    0x264d17c: mov    rdi,rbx
    0x264d17f: call   1f2ef60 <operator<<(AutoVariableString&, GameCore::ResourceTypes const&)@plt>
    0x264d184: lea    rsi,[rip+0x8a2fd5]        # 2ef0160 <typeinfo name for GameCore::Game::Economic::Manager+0x640>
    0x264d18b: mov    rdi,rbx
    0x264d18e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d193: lea    rsi,[r14+0x8]
    0x264d197: mov    rdi,rbx
    0x264d19a: call   1f8c1b0 <operator<<(AutoVariableString&, bool const&)@plt>
    0x264d19f: lea    rsi,[rip+0x8a2fc8]        # 2ef016e <typeinfo name for GameCore::Game::Economic::Manager+0x64e>
    0x264d1a6: mov    rdi,rbx
    0x264d1a9: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d1ae: lea    rsi,[r14+0xc]
    0x264d1b2: mov    rdi,rbx
    0x264d1b5: call   1e65e20 <operator<<(AutoVariableString&, GameCore::PlotCoord const&)@plt>
    0x264d1ba: lea    rsi,[rip+0x8a2fbb]        # 2ef017c <typeinfo name for GameCore::Game::Economic::Manager+0x65c>
    0x264d1c1: mov    rdi,rbx
    0x264d1c4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d1c9: add    r14,0x18
    0x264d1cd: mov    rdi,r14
    0x264d1d0: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x264d1d5: mov    rdi,rbx
    0x264d1d8: mov    rsi,rax
    0x264d1db: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d1e0: mov    rax,rbx
    0x264d1e3: add    rsp,0x8
    0x264d1e7: pop    rbx
    0x264d1e8: pop    r14
    0x264d1ea: ret
    0x264d1eb: mov    r14,rax
    0x264d1ee: mov    rdi,rbx
    0x264d1f1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x264d1f6: mov    rdi,r14
    0x264d1f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x264d140);
}

// XP2 pending 0x2651ea0
PlayerCorporation::PlayerCorporation(GameCore::Game::Economic::PlayerCorporation &&) {
    /* XP2 assembly
    0x2651ea0: push   r14
    0x2651ea2: push   rbx
    0x2651ea3: push   rax
    0x2651ea4: mov    r14,rsi
    0x2651ea7: mov    rbx,rdi
    0x2651eaa: mov    al,BYTE PTR [r14+0x8]
    0x2651eae: mov    BYTE PTR [rbx+0x8],al
    0x2651eb1: mov    rax,QWORD PTR [r14]
    0x2651eb4: mov    QWORD PTR [rbx],rax
    0x2651eb7: lea    rdi,[rbx+0xc]
    0x2651ebb: lea    rsi,[r14+0xc]
    0x2651ebf: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2651ec4: add    rbx,0x18
    0x2651ec8: add    r14,0x18
    0x2651ecc: mov    rdi,rbx
    0x2651ecf: mov    rsi,r14
    0x2651ed2: add    rsp,0x8
    0x2651ed6: pop    rbx
    0x2651ed7: pop    r14
    0x2651ed9: jmp    1e3a4d0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    */
    xp2::unimplemented(0x2651ea0);
}

// XP2 pending 0x2652010
GameCore::Game::Economic::PlayerCorporation & PlayerCorporation::operator=(GameCore::Game::Economic::PlayerCorporation &&) {
    /* XP2 assembly
    0x2652010: push   rbx
    0x2652011: mov    rbx,rdi
    0x2652014: mov    al,BYTE PTR [rsi+0x8]
    0x2652017: mov    BYTE PTR [rbx+0x8],al
    0x265201a: mov    rax,QWORD PTR [rsi]
    0x265201d: mov    QWORD PTR [rbx],rax
    0x2652020: mov    rax,QWORD PTR [rsi+0xc]
    0x2652024: mov    QWORD PTR [rbx+0xc],rax
    0x2652028: lea    rdi,[rbx+0x18]
    0x265202c: add    rsi,0x18
    0x2652030: call   1e800b0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    0x2652035: mov    rax,rbx
    0x2652038: pop    rbx
    0x2652039: ret
    */
    xp2::unimplemented(0x2652010);
}

// XP2 pending 0x2654610
GameCore::Game::Economic::PlayerCorporation & PlayerCorporation::operator=(const GameCore::Game::Economic::PlayerCorporation &) {
    /* XP2 assembly
    0x2654610: push   rbx
    0x2654611: mov    rbx,rdi
    0x2654614: mov    eax,DWORD PTR [rsi+0x10]
    0x2654617: mov    DWORD PTR [rbx+0x10],eax
    0x265461a: movups xmm0,XMMWORD PTR [rsi]
    0x265461d: movups XMMWORD PTR [rbx],xmm0
    0x2654620: lea    rdi,[rbx+0x18]
    0x2654624: add    rsi,0x18
    0x2654628: call   1e67f40 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x265462d: mov    rax,rbx
    0x2654630: pop    rbx
    0x2654631: ret
    */
    xp2::unimplemented(0x2654610);
}

} // namespace xp2::GameCore::Game::Economic

#include "xp2/GameCore/City/BuildingName.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28634a0
xp2::Type<"AutoVariableString"> BuildingName::toString() const {
    /* XP2 assembly
    0x28634a0: push   r14
    0x28634a2: push   rbx
    0x28634a3: push   rax
    0x28634a4: mov    r14,rsi
    0x28634a7: mov    rbx,rdi
    0x28634aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28634af: mov    esi,0x20
    0x28634b4: mov    rdi,rbx
    0x28634b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28634bc: mov    edx,DWORD PTR [r14]
    0x28634bf: lea    rsi,[rip+0x6bddac]        # 2f21272 <Serialization::CurrentVersion+0x82>
    0x28634c6: xor    eax,eax
    0x28634c8: mov    rdi,rbx
    0x28634cb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28634d0: mov    rax,rbx
    0x28634d3: add    rsp,0x8
    0x28634d7: pop    rbx
    0x28634d8: pop    r14
    0x28634da: ret
    0x28634db: mov    r14,rax
    0x28634de: mov    rdi,rbx
    0x28634e1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28634e6: mov    rdi,r14
    0x28634e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28634a0);
}

// XP2 pending 0x2869ed0
BuildingName::BuildingName(const GameCore::City::BuildingName &) {
    /* XP2 assembly
    0x2869ed0: mov    eax,DWORD PTR [rsi]
    0x2869ed2: mov    DWORD PTR [rdi],eax
    0x2869ed4: add    rdi,0x8
    0x2869ed8: add    rsi,0x8
    0x2869edc: jmp    1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    */
    xp2::unimplemented(0x2869ed0);
}

// XP2 pending 0x2869ef0
BuildingName::~BuildingName() {
    /* XP2 assembly
    0x2869ef0: add    rdi,0x8
    0x2869ef4: jmp    1e2f960 <Localization::String::~String()@plt>
    */
    xp2::unimplemented(0x2869ef0);
}

// XP2 pending 0x286a000
BuildingName::BuildingName() {
    /* XP2 assembly
    0x286a000: add    rdi,0x8
    0x286a004: jmp    1eeb740 <Localization::String::String()@plt>
    */
    xp2::unimplemented(0x286a000);
}

// XP2 pending 0x286b5d0
BuildingName::BuildingName(GameCore::City::BuildingName &&) {
    /* XP2 assembly
    0x286b5d0: mov    eax,DWORD PTR [rsi]
    0x286b5d2: mov    DWORD PTR [rdi],eax
    0x286b5d4: add    rdi,0x8
    0x286b5d8: add    rsi,0x8
    0x286b5dc: jmp    1f16c20 <Localization::String::String(Localization::String&&)@plt>
    */
    xp2::unimplemented(0x286b5d0);
}

// XP2 pending 0x286b740
GameCore::City::BuildingName & BuildingName::operator=(GameCore::City::BuildingName &&) {
    /* XP2 assembly
    0x286b740: push   rbx
    0x286b741: mov    rbx,rdi
    0x286b744: mov    eax,DWORD PTR [rsi]
    0x286b746: mov    DWORD PTR [rbx],eax
    0x286b748: lea    rdi,[rbx+0x8]
    0x286b74c: add    rsi,0x8
    0x286b750: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x286b755: mov    rax,rbx
    0x286b758: pop    rbx
    0x286b759: ret
    */
    xp2::unimplemented(0x286b740);
}

// XP2 pending 0x286bc60
GameCore::City::BuildingName & BuildingName::operator=(const GameCore::City::BuildingName &) {
    /* XP2 assembly
    0x286bc60: push   rbx
    0x286bc61: mov    rbx,rdi
    0x286bc64: mov    eax,DWORD PTR [rsi]
    0x286bc66: mov    DWORD PTR [rbx],eax
    0x286bc68: lea    rdi,[rbx+0x8]
    0x286bc6c: add    rsi,0x8
    0x286bc70: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x286bc75: mov    rax,rbx
    0x286bc78: pop    rbx
    0x286bc79: ret
    */
    xp2::unimplemented(0x286bc60);
}

} // namespace xp2::GameCore::City

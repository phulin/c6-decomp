#include "xp2/GameEffects/Modifiers/DynamicModifier.hpp"

namespace xp2::GameEffects::Modifiers {

// XP2 pending 0x2331920
DynamicModifier::DynamicModifier(GameEffects::Instance & gameEffects, GameEffects::Modifiers::DynamicModifierDummy_t dummy) {
    /* XP2 assembly
    0x2331920: push   rbp
    0x2331921: push   r15
    0x2331923: push   r14
    0x2331925: push   r13
    0x2331927: push   r12
    0x2331929: push   rbx
    0x233192a: sub    rsp,0x78
    0x233192e: mov    r12,rsi
    0x2331931: mov    rbx,rdi
    0x2331934: call   1f9ed70 <GameEffects::IModifier::IModifier()@plt>
    0x2331939: mov    rax,QWORD PTR [rip+0x17e2e00]        # 3b14740 <vtable for GameEffects::Modifiers::DynamicModifier+0xec130>
    0x2331940: add    rax,0x10
    0x2331944: mov    QWORD PTR [rbx],rax
    0x2331947: lea    rbp,[rbx+0x18]
    0x233194b: mov    rdi,rbp
    0x233194e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2331953: lea    r14,[rbx+0x28]
    0x2331957: mov    rdi,r14
    0x233195a: mov    QWORD PTR [rsp+0x70],rbp
    0x233195f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2331964: lea    r15,[rbx+0x38]
    0x2331968: mov    rdi,r15
    0x233196b: mov    QWORD PTR [rsp+0x68],r14
    0x2331970: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2331975: lea    rsi,[rip+0xb648b3]        # 2e9622f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaff>
    0x233197c: lea    rdi,[rsp+0x10]
    0x2331981: mov    QWORD PTR [rsp+0x60],r15
    0x2331986: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x233198b: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2331990: lea    r13,[rbx+0x48]
    0x2331994: lea    rdx,[rsp+0x10]
    0x2331999: mov    rdi,r13
    0x233199c: mov    rsi,rbx
    0x233199f: mov    rcx,rax
    0x23319a2: call   1eae3d0 <FAutoArchiveClassContainer<GameEffects::Modifiers::DynamicModifier>::FAutoArchiveClassContainer(GameEffects::Modifiers::DynamicModifier&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x23319a7: mov    QWORD PTR [rsp],r12
    0x23319ab: lea    rdi,[rsp+0x10]
    0x23319b0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x23319b5: lea    rsi,[rip+0xacd325]        # 2dfece1 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xa1>
    0x23319bc: lea    rdi,[rsp+0x10]
    0x23319c1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x23319c6: lea    r12,[rbx+0xe0]
    0x23319cd: mov    DWORD PTR [rsp+0xc],0x0
    0x23319d5: lea    rsi,[rsp+0x10]
    0x23319da: lea    rcx,[rsp+0xc]
    0x23319df: xor    r8d,r8d
    0x23319e2: mov    rdi,r12
    0x23319e5: mov    rdx,r13
    0x23319e8: call   1e22370 <FAutoVariable<int, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x23319ed: lea    rdi,[rsp+0x10]
    0x23319f2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x23319f7: lea    rsi,[rip+0xb64841]        # 2e9623f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb0f>
    0x23319fe: lea    rdi,[rsp+0x10]
    0x2331a03: mov    QWORD PTR [rsp+0x58],r12
    0x2331a08: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331a0d: lea    rbp,[rbx+0xf8]
    0x2331a14: mov    BYTE PTR [rsp+0xc],0x0
    0x2331a19: lea    rsi,[rsp+0x10]
    0x2331a1e: lea    rcx,[rsp+0xc]
    0x2331a23: xor    r8d,r8d
    0x2331a26: mov    rdi,rbp
    0x2331a29: mov    rdx,r13
    0x2331a2c: call   1e17350 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2331a31: lea    rdi,[rsp+0x10]
    0x2331a36: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331a3b: lea    rsi,[rip+0xb6480b]        # 2e9624d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb1d>
    0x2331a42: lea    rdi,[rsp+0x10]
    0x2331a47: mov    QWORD PTR [rsp+0x50],rbp
    0x2331a4c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331a51: lea    rdi,[rbx+0x110]
    0x2331a58: mov    BYTE PTR [rsp+0xc],0x0
    0x2331a5d: lea    rsi,[rsp+0x10]
    0x2331a62: lea    rcx,[rsp+0xc]
    0x2331a67: xor    r8d,r8d
    0x2331a6a: mov    QWORD PTR [rsp+0x48],rdi
    0x2331a6f: mov    rdx,r13
    0x2331a72: call   1e17350 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2331a77: lea    rdi,[rsp+0x10]
    0x2331a7c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331a81: lea    rsi,[rip+0xb647d4]        # 2e9625c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb2c>
    0x2331a88: lea    rdi,[rsp+0x10]
    0x2331a8d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331a92: lea    rdi,[rbx+0x128]
    0x2331a99: mov    BYTE PTR [rsp+0xc],0x1
    0x2331a9e: lea    rsi,[rsp+0x10]
    0x2331aa3: lea    rcx,[rsp+0xc]
    0x2331aa8: xor    r8d,r8d
    0x2331aab: mov    QWORD PTR [rsp+0x40],rdi
    0x2331ab0: mov    rdx,r13
    0x2331ab3: call   1e17350 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2331ab8: lea    rdi,[rsp+0x10]
    0x2331abd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331ac2: lea    rsi,[rip+0xb647a0]        # 2e96269 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb39>
    0x2331ac9: lea    rdi,[rsp+0x10]
    0x2331ace: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331ad3: lea    rdi,[rbx+0x140]
    0x2331ada: lea    rsi,[rsp+0x10]
    0x2331adf: mov    QWORD PTR [rsp+0x38],rdi
    0x2331ae4: mov    rdx,r13
    0x2331ae7: call   1f66df0 <FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2331aec: lea    rdi,[rsp+0x10]
    0x2331af1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331af6: lea    rsi,[rip+0xb64774]        # 2e96271 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb41>
    0x2331afd: lea    rdi,[rsp+0x10]
    0x2331b02: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331b07: lea    r15,[rbx+0x160]
    0x2331b0e: lea    rsi,[rsp+0x10]
    0x2331b13: mov    rdi,r15
    0x2331b16: mov    rdx,r13
    0x2331b19: call   1e8d6a0 <FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2331b1e: lea    rdi,[rsp+0x10]
    0x2331b23: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331b28: lea    rsi,[rip+0xb6474f]        # 2e9627e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb4e>
    0x2331b2f: lea    rdi,[rsp+0x10]
    0x2331b34: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331b39: lea    r12,[rbx+0x180]
    0x2331b40: lea    rsi,[rsp+0x10]
    0x2331b45: mov    rdi,r12
    0x2331b48: mov    rdx,r13
    0x2331b4b: call   1ee0110 <FAutoVariable<std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2331b50: lea    rdi,[rsp+0x10]
    0x2331b55: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331b5a: mov    rax,QWORD PTR [rsp]
    0x2331b5e: mov    QWORD PTR [rbx+0x1a8],rax
    0x2331b65: xorps  xmm0,xmm0
    0x2331b68: movups XMMWORD PTR [rbx+0x1e8],xmm0
    0x2331b6f: mov    QWORD PTR [rbx+0x1f8],0x0
    0x2331b7a: movups XMMWORD PTR [rbx+0x1d0],xmm0
    0x2331b81: movups XMMWORD PTR [rbx+0x1c0],xmm0
    0x2331b88: lea    rbp,[rbx+0x200]
    0x2331b8f: movups XMMWORD PTR [rbx+0x1b0],xmm0
    0x2331b96: mov    DWORD PTR [rbx+0x1e0],0x0
    0x2331ba0: lea    rsi,[rsp+0x10]
    0x2331ba5: mov    rdi,rbp
    0x2331ba8: call   1ee3740 <std::__1::__tree<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, std::__1::__map_value_compare<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, GameEffects::Modifiers::DynamicModifierComparator, true>, GameEffects::Memory::Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > >::__tree(std::__1::__map_value_compare<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, GameEffects::Modifiers::DynamicModifierComparator, true> const&)@plt>
    0x2331bad: lea    r14,[rbx+0x218]
    0x2331bb4: mov    rdi,r14
    0x2331bb7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2331bbc: mov    rdi,rbx
    0x2331bbf: call   1ee5c90 <GameEffects::Modifiers::DynamicModifier::SubscribeToDesyncCallbacks()@plt>
    0x2331bc4: add    rsp,0x78
    0x2331bc8: pop    rbx
    0x2331bc9: pop    r12
    0x2331bcb: pop    r13
    0x2331bcd: pop    r14
    0x2331bcf: pop    r15
    0x2331bd1: pop    rbp
    0x2331bd2: ret
    0x2331bd3: mov    QWORD PTR [rsp],rax
    0x2331bd7: mov    rdi,r14
    0x2331bda: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2331bdf: jmp    2331be5
    0x2331be1: mov    QWORD PTR [rsp],rax
    0x2331be5: mov    rdi,rbp
    0x2331be8: call   1eb19a0 <std::__1::map<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject, GameEffects::Modifiers::DynamicModifierComparator, GameEffects::Memory::Allocator<std::__1::pair<std::__1::shared_ptr<GameEffects::IModifierObject> const, GameEffects::Modifiers::TrackedSubject> > >::~map()@plt>
    0x2331bed: jmp    2331bf3
    0x2331bef: mov    QWORD PTR [rsp],rax
    0x2331bf3: lea    rax,[rbx+0x1b0]
    0x2331bfa: mov    QWORD PTR [rsp+0x30],rax
    0x2331bff: lea    rbp,[rbx+0x1c0]
    0x2331c06: lea    r14,[rbx+0x1d0]
    0x2331c0d: lea    rdi,[rbx+0x1e8]
    0x2331c14: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2331c19: mov    rdi,r14
    0x2331c1c: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2331c21: mov    rdi,rbp
    0x2331c24: call   1f2f0b0 <std::__1::shared_ptr<GameEffects::IModifierEffect>::~shared_ptr()@plt>
    0x2331c29: mov    rdi,QWORD PTR [rsp+0x30]
    0x2331c2e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2331c33: mov    rdi,r12
    0x2331c36: call   1e0f340 <FAutoVariable<std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c3b: jmp    2331c51
    0x2331c3d: mov    QWORD PTR [rsp],rax
    0x2331c41: lea    rdi,[rsp+0x10]
    0x2331c46: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331c4b: jmp    2331c51
    0x2331c4d: mov    QWORD PTR [rsp],rax
    0x2331c51: mov    rdi,r15
    0x2331c54: call   1e7f7d0 <FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c59: mov    rdi,QWORD PTR [rsp+0x38]
    0x2331c5e: call   1f1f680 <FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c63: mov    rdi,QWORD PTR [rsp+0x40]
    0x2331c68: call   1fb8460 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c6d: mov    rdi,QWORD PTR [rsp+0x48]
    0x2331c72: call   1fb8460 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c77: mov    rdi,QWORD PTR [rsp+0x50]
    0x2331c7c: call   1fb8460 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c81: mov    rdi,QWORD PTR [rsp+0x58]
    0x2331c86: call   1e4c600 <FAutoVariable<int, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c8b: mov    rdi,r13
    0x2331c8e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2331c93: mov    rdi,QWORD PTR [rsp+0x60]
    0x2331c98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2331c9d: mov    rdi,QWORD PTR [rsp+0x68]
    0x2331ca2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2331ca7: mov    rdi,QWORD PTR [rsp+0x70]
    0x2331cac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2331cb1: mov    rdi,rbx
    0x2331cb4: call   1e1d130 <GameEffects::IModifier::~IModifier()@plt>
    0x2331cb9: mov    rdi,QWORD PTR [rsp]
    0x2331cbd: call   1f76d40 <_Unwind_Resume@plt>
    0x2331cc2: mov    QWORD PTR [rsp],rax
    0x2331cc6: lea    rdi,[rsp+0x10]
    0x2331ccb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331cd0: jmp    2331c59
    0x2331cd2: mov    QWORD PTR [rsp],rax
    0x2331cd6: jmp    2331c59
    0x2331cd8: mov    QWORD PTR [rsp],rax
    0x2331cdc: lea    rdi,[rsp+0x10]
    0x2331ce1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331ce6: jmp    2331c63
    0x2331ceb: mov    QWORD PTR [rsp],rax
    0x2331cef: jmp    2331c63
    0x2331cf4: mov    QWORD PTR [rsp],rax
    0x2331cf8: lea    rdi,[rsp+0x10]
    0x2331cfd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d02: jmp    2331c6d
    0x2331d07: mov    QWORD PTR [rsp],rax
    0x2331d0b: jmp    2331c6d
    0x2331d10: mov    QWORD PTR [rsp],rax
    0x2331d14: lea    rdi,[rsp+0x10]
    0x2331d19: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d1e: jmp    2331c77
    0x2331d23: mov    QWORD PTR [rsp],rax
    0x2331d27: jmp    2331c77
    0x2331d2c: mov    QWORD PTR [rsp],rax
    0x2331d30: lea    rdi,[rsp+0x10]
    0x2331d35: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d3a: jmp    2331c81
    0x2331d3f: mov    QWORD PTR [rsp],rax
    0x2331d43: jmp    2331c81
    0x2331d48: mov    QWORD PTR [rsp],rax
    0x2331d4c: lea    rdi,[rsp+0x10]
    0x2331d51: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d56: jmp    2331c8b
    0x2331d5b: mov    QWORD PTR [rsp],rax
    0x2331d5f: jmp    2331c8b
    0x2331d64: mov    QWORD PTR [rsp],rax
    0x2331d68: jmp    2331c93
    0x2331d6d: mov    QWORD PTR [rsp],rax
    0x2331d71: jmp    2331c9d
    0x2331d76: mov    QWORD PTR [rsp],rax
    0x2331d7a: jmp    2331ca7
    0x2331d7f: mov    QWORD PTR [rsp],rax
    0x2331d83: jmp    2331cb1
    0x2331d88: mov    QWORD PTR [rsp],rax
    0x2331d8c: lea    rdi,[rsp+0x10]
    0x2331d91: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d96: jmp    2331c93
    */
    xp2::unimplemented(0x2331920);
}

// XP2 pending 0x2333060
const xp2::Type<"std::__1::string"> & DynamicModifier::ToString() const {
    /* XP2 assembly
    0x2333060: push   rbp
    0x2333061: push   r15
    0x2333063: push   r14
    0x2333065: push   r13
    0x2333067: push   r12
    0x2333069: push   rbx
    0x233306a: sub    rsp,0x148
    0x2333071: mov    rbx,rdi
    0x2333074: mov    al,BYTE PTR [rbx+0x1e8]
    0x233307a: test   al,0x1
    0x233307c: jne    2333085
    0x233307e: shr    al,1
    0x2333080: movzx  eax,al
    0x2333083: jmp    233308c
    0x2333085: mov    rax,QWORD PTR [rbx+0x1f0]
    0x233308c: lea    r14,[rbx+0x1e8]
    0x2333093: test   rax,rax
    0x2333096: jne    2333241
    0x233309c: lea    r12,[rsp+0xb0]
    0x23330a4: mov    rbp,QWORD PTR [rip+0x17ea20d]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23330ab: lea    r13,[rbp+0x40]
    0x23330af: mov    QWORD PTR [rsp+0x40],r13
    0x23330b4: lea    r15,[rsp+0x48]
    0x23330b9: mov    rax,QWORD PTR [rip+0x17e5188]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23330c0: lea    rcx,[rax+0x18]
    0x23330c4: mov    QWORD PTR [rsp+0x30],rcx
    0x23330c9: add    rax,0x40
    0x23330cd: mov    QWORD PTR [rsp+0xb0],rax
    0x23330d5: mov    QWORD PTR [rsp+0x38],0x0
    0x23330de: mov    rdi,r12
    0x23330e1: mov    rsi,r15
    0x23330e4: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23330e9: mov    QWORD PTR [rsp+0x138],0x0
    0x23330f5: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23330fa: mov    DWORD PTR [rsp+0x140],eax
    0x2333101: lea    rax,[rbp+0x18]
    0x2333105: mov    QWORD PTR [rsp+0x30],rax
    0x233310a: add    rbp,0x68
    0x233310e: mov    QWORD PTR [rsp+0xb0],rbp
    0x2333116: mov    QWORD PTR [rsp+0x40],r13
    0x233311b: mov    rdi,r15
    0x233311e: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x2333123: mov    rax,QWORD PTR [rip+0x17d9bae]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x233312a: add    rax,0x10
    0x233312e: mov    QWORD PTR [rsp+0x48],rax
    0x2333133: xorps  xmm0,xmm0
    0x2333136: movups XMMWORD PTR [rsp+0x98],xmm0
    0x233313e: movups XMMWORD PTR [rsp+0x88],xmm0
    0x2333146: mov    DWORD PTR [rsp+0xa8],0x18
    0x2333151: mov    rdi,rbx
    0x2333154: call   1e60910 <GameEffects::Modifiers::DynamicModifier::GetDefinition() const@plt>
    0x2333159: mov    rdi,QWORD PTR [rax]
    0x233315c: test   rdi,rdi
    0x233315f: je     2333177
    0x2333161: mov    rax,QWORD PTR [rdi]
    0x2333164: call   QWORD PTR [rax+0x10]
    0x2333167: mov    r12,rax
    0x233316a: test   BYTE PTR [r12],0x1
    0x233316f: jne    2333180
    0x2333171: add    r12,0x1
    0x2333175: jmp    2333185
    0x2333177: lea    r12,[rip+0xb6317c]        # 2e962fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbca>
    0x233317e: jmp    2333185
    0x2333180: mov    r12,QWORD PTR [r12+0x10]
    0x2333185: mov    rdi,rbx
    0x2333188: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x233318d: lea    rdi,[rsp+0x40]
    0x2333192: mov    esi,eax
    0x2333194: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x2333199: lea    rsi,[rip+0xc1ea5e]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x23331a0: mov    rdi,rax
    0x23331a3: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23331a8: mov    rdi,rax
    0x23331ab: mov    rsi,r12
    0x23331ae: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23331b3: lea    rdi,[rsp+0x10]
    0x23331b8: mov    rsi,r15
    0x23331bb: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23331c0: test   BYTE PTR [r14],0x1
    0x23331c4: jne    23331df
    0x23331c6: lea    rdi,[r14+0x1]
    0x23331ca: mov    BYTE PTR [rsp+0xf],0x0
    0x23331cf: lea    rsi,[rsp+0xf]
    0x23331d4: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23331d9: mov    BYTE PTR [r14],0x0
    0x23331dd: jmp    2333200
    0x23331df: mov    rdi,QWORD PTR [rbx+0x1f8]
    0x23331e6: mov    BYTE PTR [rsp+0xf],0x0
    0x23331eb: lea    rsi,[rsp+0xf]
    0x23331f0: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23331f5: mov    QWORD PTR [rbx+0x1f0],0x0
    0x2333200: xor    esi,esi
    0x2333202: mov    rdi,r14
    0x2333205: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233320a: mov    rax,QWORD PTR [rsp+0x20]
    0x233320f: mov    QWORD PTR [r14+0x10],rax
    0x2333213: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x2333218: movups XMMWORD PTR [r14],xmm0
    0x233321c: xorps  xmm0,xmm0
    0x233321f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2333224: mov    QWORD PTR [rsp+0x20],0x0
    0x233322d: lea    rdi,[rsp+0x10]
    0x2333232: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2333237: lea    rdi,[rsp+0x30]
    0x233323c: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2333241: mov    rax,r14
    0x2333244: add    rsp,0x148
    0x233324b: pop    rbx
    0x233324c: pop    r12
    0x233324e: pop    r13
    0x2333250: pop    r14
    0x2333252: pop    r15
    0x2333254: pop    rbp
    0x2333255: ret
    0x2333256: mov    rdi,rax
    0x2333259: call   1fcd1f0 <__clang_call_terminate>
    0x233325e: jmp    233328d
    0x2333260: mov    rbx,rax
    0x2333263: mov    rsi,QWORD PTR [rip+0x17dbdce]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x233326a: add    rsi,0x8
    0x233326e: lea    rdi,[rsp+0x30]
    0x2333273: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x2333278: jmp    233327d
    0x233327a: mov    rbx,rax
    0x233327d: mov    rdi,r12
    0x2333280: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x2333285: mov    rdi,rbx
    0x2333288: call   1f76d40 <_Unwind_Resume@plt>
    0x233328d: mov    rbx,rax
    0x2333290: lea    rdi,[rsp+0x30]
    0x2333295: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233329a: mov    rdi,rbx
    0x233329d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2333060);
}

// XP2 pending 0x23334d0
DynamicModifier::~DynamicModifier() {
    /* XP2 assembly
    0x23334d0: push   rbx
    0x23334d1: mov    rbx,rdi
    0x23334d4: call   1efcbf0 <GameEffects::Modifiers::DynamicModifier::~DynamicModifier()@plt>
    0x23334d9: mov    rdi,rbx
    0x23334dc: pop    rbx
    0x23334dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23334d0);
}

// XP2 pending 0x2333610
void DynamicModifier::CheckIntegrity() const {
    /* XP2 assembly
    0x2333610: ret
    */
    xp2::unimplemented(0x2333610);
}

// XP2 pending 0x2334270
void DynamicModifier::PushTextArguments(GameEffects::LocalizedString & str, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2334270: push   r15
    0x2334272: push   r14
    0x2334274: push   r13
    0x2334276: push   r12
    0x2334278: push   rbx
    0x2334279: sub    rsp,0x40
    0x233427d: mov    r14,rdx
    0x2334280: mov    r12,rsi
    0x2334283: mov    r15,rdi
    0x2334286: mov    rsi,QWORD PTR [r15+0x150]
    0x233428d: mov    rax,QWORD PTR [rsi]
    0x2334290: lea    rdi,[rsp+0x28]
    0x2334295: call   QWORD PTR [rax+0x38]
    0x2334298: test   BYTE PTR [rsp+0x28],0x1
    0x233429d: lea    rsi,[rsp+0x29]
    0x23342a2: cmovne rsi,QWORD PTR [rsp+0x38]
    0x23342a8: mov    rdi,r12
    0x23342ab: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x23342b0: mov    rdi,r12
    0x23342b3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23342b8: lea    rdx,[rip+0xc4ea07]        # 2f82cc6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x3c6>
    0x23342bf: mov    rdi,r12
    0x23342c2: mov    esi,eax
    0x23342c4: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23342c9: mov    rsi,QWORD PTR [r14]
    0x23342cc: test   rsi,rsi
    0x23342cf: je     233431a
    0x23342d1: mov    rax,QWORD PTR [rsi]
    0x23342d4: lea    rdi,[rsp+0x10]
    0x23342d9: call   QWORD PTR [rax+0x38]
    0x23342dc: test   BYTE PTR [rsp+0x10],0x1
    0x23342e1: je     23342ea
    0x23342e3: mov    rsi,QWORD PTR [rsp+0x20]
    0x23342e8: jmp    23342ef
    0x23342ea: lea    rsi,[rsp+0x11]
    0x23342ef: mov    rdi,r12
    0x23342f2: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x23342f7: mov    rdi,r12
    0x23342fa: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23342ff: lea    rdx,[rip+0xb62007]        # 2e9630d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbdd>
    0x2334306: mov    rdi,r12
    0x2334309: mov    esi,eax
    0x233430b: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2334310: lea    rdi,[rsp+0x10]
    0x2334315: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233431a: mov    rdi,QWORD PTR [r15+0x1b0]
    0x2334321: test   rdi,rdi
    0x2334324: je     233432f
    0x2334326: mov    rax,QWORD PTR [rdi]
    0x2334329: mov    rsi,r12
    0x233432c: call   QWORD PTR [rax+0x28]
    0x233432f: mov    rbx,QWORD PTR [r15+0x1c0]
    0x2334336: test   rbx,rbx
    0x2334339: je     233437e
    0x233433b: mov    rax,QWORD PTR [rbx]
    0x233433e: mov    r13,QWORD PTR [rax+0x40]
    0x2334342: mov    rdi,r15
    0x2334345: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x233434a: mov    rcx,QWORD PTR [r14]
    0x233434d: mov    QWORD PTR [rsp],rcx
    0x2334351: mov    rcx,QWORD PTR [r14+0x8]
    0x2334355: mov    QWORD PTR [rsp+0x8],rcx
    0x233435a: test   rcx,rcx
    0x233435d: je     2334368
    0x233435f: lock add QWORD PTR [rcx+0x8],0x1
    0x2334368: mov    rcx,rsp
    0x233436b: mov    rdi,rbx
    0x233436e: mov    rsi,r12
    0x2334371: mov    edx,eax
    0x2334373: call   r13
    0x2334376: mov    rdi,rsp
    0x2334379: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233437e: lea    rdi,[rsp+0x28]
    0x2334383: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2334388: add    rsp,0x40
    0x233438c: pop    rbx
    0x233438d: pop    r12
    0x233438f: pop    r13
    0x2334391: pop    r14
    0x2334393: pop    r15
    0x2334395: ret
    0x2334396: mov    rbx,rax
    0x2334399: mov    rdi,rsp
    0x233439c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23343a1: jmp    23343b7
    0x23343a3: jmp    23343b4
    0x23343a5: mov    rbx,rax
    0x23343a8: lea    rdi,[rsp+0x10]
    0x23343ad: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23343b2: jmp    23343b7
    0x23343b4: mov    rbx,rax
    0x23343b7: lea    rdi,[rsp+0x28]
    0x23343bc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23343c1: mov    rdi,rbx
    0x23343c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2334270);
}

// XP2 pending 0x23343d0
bool DynamicModifier::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x23343d0: push   rbp
    0x23343d1: push   r15
    0x23343d3: push   r14
    0x23343d5: push   r13
    0x23343d7: push   r12
    0x23343d9: push   rbx
    0x23343da: sub    rsp,0x28
    0x23343de: mov    r13,rcx
    0x23343e1: mov    r14,rdx
    0x23343e4: mov    r15,rsi
    0x23343e7: mov    r12,rdi
    0x23343ea: mov    rbp,QWORD PTR [r12+0x1c0]
    0x23343f2: mov    rax,QWORD PTR [rbp+0x0]
    0x23343f6: mov    rbx,QWORD PTR [rax+0x48]
    0x23343fa: mov    rax,QWORD PTR [r14]
    0x23343fd: mov    QWORD PTR [rsp+0x18],rax
    0x2334402: mov    rax,QWORD PTR [r14+0x8]
    0x2334406: mov    QWORD PTR [rsp+0x20],rax
    0x233440b: test   rax,rax
    0x233440e: je     2334419
    0x2334410: lock add QWORD PTR [rax+0x8],0x1
    0x2334419: mov    rdi,r12
    0x233441c: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x2334421: lea    rdx,[rsp+0x18]
    0x2334426: mov    rdi,rbp
    0x2334429: mov    rsi,r15
    0x233442c: mov    ecx,eax
    0x233442e: mov    r8,r13
    0x2334431: call   rbx
    0x2334433: mov    ebx,eax
    0x2334435: lea    rdi,[rsp+0x18]
    0x233443a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233443f: mov    bpl,0x1
    0x2334442: test   bl,bl
    0x2334444: jne    23344a7
    0x2334446: mov    rbp,r13
    0x2334449: mov    r13,QWORD PTR [r12+0x1b0]
    0x2334451: test   r13,r13
    0x2334454: je     23344a5
    0x2334456: mov    rax,QWORD PTR [r13+0x0]
    0x233445a: mov    rbx,QWORD PTR [rax+0x30]
    0x233445e: mov    rax,QWORD PTR [r14]
    0x2334461: mov    QWORD PTR [rsp+0x8],rax
    0x2334466: mov    rax,QWORD PTR [r14+0x8]
    0x233446a: mov    QWORD PTR [rsp+0x10],rax
    0x233446f: test   rax,rax
    0x2334472: je     233447d
    0x2334474: lock add QWORD PTR [rax+0x8],0x1
    0x233447d: mov    rdi,r12
    0x2334480: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x2334485: lea    rdx,[rsp+0x8]
    0x233448a: mov    rdi,r13
    0x233448d: mov    rsi,r15
    0x2334490: mov    ecx,eax
    0x2334492: mov    r8,rbp
    0x2334495: call   rbx
    0x2334497: mov    ebp,eax
    0x2334499: lea    rdi,[rsp+0x8]
    0x233449e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23344a3: jmp    23344a7
    0x23344a5: xor    ebp,ebp
    0x23344a7: mov    eax,ebp
    0x23344a9: add    rsp,0x28
    0x23344ad: pop    rbx
    0x23344ae: pop    r12
    0x23344b0: pop    r13
    0x23344b2: pop    r14
    0x23344b4: pop    r15
    0x23344b6: pop    rbp
    0x23344b7: ret
    0x23344b8: mov    rbx,rax
    0x23344bb: lea    rdi,[rsp+0x8]
    0x23344c0: jmp    23344ca
    0x23344c2: mov    rbx,rax
    0x23344c5: lea    rdi,[rsp+0x18]
    0x23344ca: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23344cf: mov    rdi,rbx
    0x23344d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23343d0);
}

// XP2 pending 0x23344e0
bool DynamicModifier::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x23344e0: push   rbp
    0x23344e1: push   r15
    0x23344e3: push   r14
    0x23344e5: push   r13
    0x23344e7: push   r12
    0x23344e9: push   rbx
    0x23344ea: sub    rsp,0x28
    0x23344ee: mov    r13,rcx
    0x23344f1: mov    r14,rdx
    0x23344f4: mov    r15,rsi
    0x23344f7: mov    r12,rdi
    0x23344fa: mov    rbp,QWORD PTR [r12+0x1c0]
    0x2334502: mov    rax,QWORD PTR [rbp+0x0]
    0x2334506: mov    rbx,QWORD PTR [rax+0x50]
    0x233450a: mov    rax,QWORD PTR [r14]
    0x233450d: mov    QWORD PTR [rsp+0x18],rax
    0x2334512: mov    rax,QWORD PTR [r14+0x8]
    0x2334516: mov    QWORD PTR [rsp+0x20],rax
    0x233451b: test   rax,rax
    0x233451e: je     2334529
    0x2334520: lock add QWORD PTR [rax+0x8],0x1
    0x2334529: mov    rdi,r12
    0x233452c: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x2334531: lea    rdx,[rsp+0x18]
    0x2334536: mov    rdi,rbp
    0x2334539: mov    rsi,r15
    0x233453c: mov    ecx,eax
    0x233453e: mov    r8,r13
    0x2334541: call   rbx
    0x2334543: mov    ebx,eax
    0x2334545: lea    rdi,[rsp+0x18]
    0x233454a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233454f: mov    bpl,0x1
    0x2334552: test   bl,bl
    0x2334554: jne    23345b7
    0x2334556: mov    rbp,r13
    0x2334559: mov    r13,QWORD PTR [r12+0x1b0]
    0x2334561: test   r13,r13
    0x2334564: je     23345b5
    0x2334566: mov    rax,QWORD PTR [r13+0x0]
    0x233456a: mov    rbx,QWORD PTR [rax+0x38]
    0x233456e: mov    rax,QWORD PTR [r14]
    0x2334571: mov    QWORD PTR [rsp+0x8],rax
    0x2334576: mov    rax,QWORD PTR [r14+0x8]
    0x233457a: mov    QWORD PTR [rsp+0x10],rax
    0x233457f: test   rax,rax
    0x2334582: je     233458d
    0x2334584: lock add QWORD PTR [rax+0x8],0x1
    0x233458d: mov    rdi,r12
    0x2334590: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x2334595: lea    rdx,[rsp+0x8]
    0x233459a: mov    rdi,r13
    0x233459d: mov    rsi,r15
    0x23345a0: mov    ecx,eax
    0x23345a2: mov    r8,rbp
    0x23345a5: call   rbx
    0x23345a7: mov    ebp,eax
    0x23345a9: lea    rdi,[rsp+0x8]
    0x23345ae: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23345b3: jmp    23345b7
    0x23345b5: xor    ebp,ebp
    0x23345b7: mov    eax,ebp
    0x23345b9: add    rsp,0x28
    0x23345bd: pop    rbx
    0x23345be: pop    r12
    0x23345c0: pop    r13
    0x23345c2: pop    r14
    0x23345c4: pop    r15
    0x23345c6: pop    rbp
    0x23345c7: ret
    0x23345c8: mov    rbx,rax
    0x23345cb: lea    rdi,[rsp+0x8]
    0x23345d0: jmp    23345da
    0x23345d2: mov    rbx,rax
    0x23345d5: lea    rdi,[rsp+0x18]
    0x23345da: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23345df: mov    rdi,rbx
    0x23345e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23344e0);
}

// XP2 pending 0x241bd40
xp2::Type<"FAutoArchive"> & DynamicModifier::GetAutoArchive() {
    /* XP2 assembly
    0x241bd40: lea    rax,[rdi+0x48]
    0x241bd44: ret
    */
    xp2::unimplemented(0x241bd40);
}

} // namespace xp2::GameEffects::Modifiers

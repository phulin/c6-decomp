#include "xp2/GameCore/Map/Player/Visibility/Instance.hpp"

namespace xp2::GameCore::Map::Player::Visibility {

// XP2 pending 0x28e04c0
GameCore::Map::Player::Visibility::Manager & Instance::GetParent() const {
    /* XP2 assembly
    0x28e04c0: mov    rax,QWORD PTR [rdi+0x98]
    0x28e04c7: ret
    */
    xp2::unimplemented(0x28e04c0);
}

// XP2 pending 0x2bba740
xp2::Type<"AutoVariableString"> Instance::toString() const {
    /* XP2 assembly
    0x2bba740: push   r14
    0x2bba742: push   rbx
    0x2bba743: push   rax
    0x2bba744: mov    r14,rsi
    0x2bba747: mov    rbx,rdi
    0x2bba74a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bba74f: mov    esi,0x200
    0x2bba754: mov    rdi,rbx
    0x2bba757: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2bba75c: mov    edx,DWORD PTR [r14+0xa0]
    0x2bba763: lea    rsi,[rip+0x3b030c]        # 2f6aa76 <Serialization::CurrentVersion+0x186>
    0x2bba76a: xor    eax,eax
    0x2bba76c: mov    rdi,rbx
    0x2bba76f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2bba774: mov    edx,DWORD PTR [r14+0x100]
    0x2bba77b: lea    rsi,[rip+0x3b0300]        # 2f6aa82 <Serialization::CurrentVersion+0x192>
    0x2bba782: xor    eax,eax
    0x2bba784: mov    rdi,rbx
    0x2bba787: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2bba78c: movzx  edx,BYTE PTR [r14+0x148]
    0x2bba794: lea    rsi,[rip+0x3b02f8]        # 2f6aa93 <Serialization::CurrentVersion+0x1a3>
    0x2bba79b: xor    eax,eax
    0x2bba79d: mov    rdi,rbx
    0x2bba7a0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2bba7a5: add    r14,0x160
    0x2bba7ac: mov    rdi,rbx
    0x2bba7af: mov    rsi,r14
    0x2bba7b2: call   1e1f940 <AutoVariableString& operator<< <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>(AutoVariableString&, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance> const&)@plt>
    0x2bba7b7: mov    rax,rbx
    0x2bba7ba: add    rsp,0x8
    0x2bba7be: pop    rbx
    0x2bba7bf: pop    r14
    0x2bba7c1: ret
    0x2bba7c2: mov    r14,rax
    0x2bba7c5: mov    rdi,rbx
    0x2bba7c8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bba7cd: mov    rdi,r14
    0x2bba7d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bba740);
}

// XP2 pending 0x2bbb120
void Instance::OnLayerDesync(xp2::Type<"FAutoVariableBase"> * desyncedVariableBase) {
    /* XP2 assembly
    0x2bbb120: jmp    1ea2b80 <GameCore::Map::Player::Visibility::Instance::InitializeVisibilityLayer()@plt>
    */
    xp2::unimplemented(0x2bbb120);
}

// XP2 pending 0x2bbb130
Instance::~Instance() {
    /* XP2 assembly
    0x2bbb130: push   r14
    0x2bbb132: push   rbx
    0x2bbb133: push   rax
    0x2bbb134: mov    rbx,rdi
    0x2bbb137: call   1ef9570 <GameCore::Map::Player::Visibility::Instance::Destroy()@plt>
    0x2bbb13c: lea    rdi,[rbx+0x3a0]
    0x2bbb143: call   1e28300 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb148: lea    rdi,[rbx+0x378]
    0x2bbb14f: call   1e28300 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb154: lea    rdi,[rbx+0x280]
    0x2bbb15b: call   1fb6550 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb160: lea    rdi,[rbx+0x188]
    0x2bbb167: call   1fb6550 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb16c: lea    rdi,[rbx+0x160]
    0x2bbb173: call   1f3aa10 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb178: lea    rdi,[rbx+0x138]
    0x2bbb17f: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb184: lea    rdi,[rbx+0x120]
    0x2bbb18b: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb190: lea    rdi,[rbx+0x108]
    0x2bbb197: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb19c: lea    rdi,[rbx+0xf0]
    0x2bbb1a3: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1a8: lea    rdi,[rbx+0xd8]
    0x2bbb1af: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1b4: lea    rdi,[rbx+0xc0]
    0x2bbb1bb: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1c0: lea    rdi,[rbx+0xa8]
    0x2bbb1c7: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1cc: mov    rdi,rbx
    0x2bbb1cf: add    rsp,0x8
    0x2bbb1d3: pop    rbx
    0x2bbb1d4: pop    r14
    0x2bbb1d6: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2bbb1db: mov    r14,rax
    0x2bbb1de: lea    rdi,[rbx+0x3a0]
    0x2bbb1e5: call   1e28300 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1ea: lea    rdi,[rbx+0x378]
    0x2bbb1f1: call   1e28300 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::PlayerTypeCount, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb1f6: lea    rdi,[rbx+0x280]
    0x2bbb1fd: call   1fb6550 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb202: lea    rdi,[rbx+0x188]
    0x2bbb209: call   1fb6550 <FAutoVariable<Types::Vector<GameCore::Map::Player::Visibility::Instance::Layer, Types::LinearAlloc::DefaultInline<GameCore::Map::Player::Visibility::Instance::Layer, 8u, 51u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb20e: lea    rdi,[rbx+0x160]
    0x2bbb215: call   1f3aa10 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb21a: lea    rdi,[rbx+0x138]
    0x2bbb221: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb226: lea    rdi,[rbx+0x120]
    0x2bbb22d: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb232: lea    rdi,[rbx+0x108]
    0x2bbb239: call   1f39290 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb23e: lea    rdi,[rbx+0xf0]
    0x2bbb245: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb24a: lea    rdi,[rbx+0xd8]
    0x2bbb251: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb256: lea    rdi,[rbx+0xc0]
    0x2bbb25d: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb262: lea    rdi,[rbx+0xa8]
    0x2bbb269: call   1ec39a0 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::~FAutoVariable()@plt>
    0x2bbb26e: mov    rdi,rbx
    0x2bbb271: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2bbb276: mov    rdi,r14
    0x2bbb279: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2bbb130);
}

// XP2 pending 0x2bbb6d0
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2bbb6d0: push   rbx
    0x2bbb6d1: sub    rsp,0x10
    0x2bbb6d5: mov    rbx,rdi
    0x2bbb6d8: mov    esi,0xffffffff
    0x2bbb6dd: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2bbb6e2: mov    BYTE PTR [rbx+0x3c8],0x0
    0x2bbb6e9: mov    QWORD PTR [rbx+0x98],0x0
    0x2bbb6f4: mov    DWORD PTR [rbx+0xa0],0xffffffff
    0x2bbb6fe: mov    DWORD PTR [rsp+0xc],0x0
    0x2bbb706: lea    rdi,[rbx+0xf0]
    0x2bbb70d: lea    rsi,[rsp+0xc]
    0x2bbb712: call   1ee9c30 <FAutoVariable<unsigned int, GameCore::Map::Player::Visibility::Instance>::operator=(unsigned int&&)@plt>
    0x2bbb717: mov    BYTE PTR [rsp+0xb],0x0
    0x2bbb71c: add    rbx,0x138
    0x2bbb723: lea    rsi,[rsp+0xb]
    0x2bbb728: mov    rdi,rbx
    0x2bbb72b: call   1e983f0 <FAutoVariable<bool, GameCore::Map::Player::Visibility::Instance>::operator=(bool&&)@plt>
    0x2bbb730: add    rsp,0x10
    0x2bbb734: pop    rbx
    0x2bbb735: ret
    */
    xp2::unimplemented(0x2bbb6d0);
}

// XP2 pending 0x2bbb760
const xp2::Type<"GameCore::Map::Player::Visibility::Instance::LayerArray"> & Instance::GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const {
    /* XP2 assembly
    0x2bbb760: lea    rcx,[rdi+0x198]
    0x2bbb767: lea    rax,[rdi+0x290]
    0x2bbb76e: test   esi,esi
    0x2bbb770: cmove  rax,rcx
    0x2bbb774: ret
    */
    xp2::unimplemented(0x2bbb760);
}

// XP2 pending 0x2bbb890
bool Instance::IsGroupLayerIndexVisible(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, unsigned int uiPlotIndex, unsigned int uiLayerIndex) const {
    /* XP2 assembly
    0x2bbb890: push   rbx
    0x2bbb891: mov    ebx,edx
    0x2bbb893: mov    edx,ecx
    0x2bbb895: call   1e73ed0 <GameCore::Map::Player::Visibility::Instance::GetLayerIndex(GameCore::Map::Player::Visibility::VisibilityGroup, unsigned int) const@plt>
    0x2bbb89a: test   rax,rax
    0x2bbb89d: je     2bbb8b1
    0x2bbb89f: mov    rdi,rax
    0x2bbb8a2: mov    esi,ebx
    0x2bbb8a4: call   1f479b0 <GameCore::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x2bbb8a9: test   ax,ax
    0x2bbb8ac: setg   al
    0x2bbb8af: jmp    2bbb8b3
    0x2bbb8b1: xor    eax,eax
    0x2bbb8b3: pop    rbx
    0x2bbb8b4: ret
    */
    xp2::unimplemented(0x2bbb890);
}

// XP2 pending 0x2bba5f0
bool Instance::Layer::ReadCountData(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2bba5f0: push   rax
    0x2bba5f1: mov    rax,QWORD PTR [rdi+0x10]
    0x2bba5f5: mov    edx,DWORD PTR [rdi+0x8]
    0x2bba5f8: mov    rdi,rsi
    0x2bba5fb: mov    rsi,rax
    0x2bba5fe: call   1e93ef0 <Serialization::ReadArray(Serialization::IStream&, short*, unsigned long)@plt>
    0x2bba603: mov    al,0x1
    0x2bba605: pop    rcx
    0x2bba606: ret
    */
    xp2::unimplemented(0x2bba5f0);
}

// XP2 pending 0x2bba830
xp2::Type<"AutoVariableString"> Instance::Layer::toString() const {
    /* XP2 assembly
    0x2bba830: push   rbp
    0x2bba831: push   r15
    0x2bba833: push   r14
    0x2bba835: push   r13
    0x2bba837: push   r12
    0x2bba839: push   rbx
    0x2bba83a: push   rax
    0x2bba83b: mov    r14,rsi
    0x2bba83e: mov    r13,rdi
    0x2bba841: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2bba846: lea    rsi,[rip+0x3b00fd]        # 2f6a94a <Serialization::CurrentVersion+0x5a>
    0x2bba84d: mov    rdi,r13
    0x2bba850: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba855: mov    rdi,r13
    0x2bba858: mov    rsi,r14
    0x2bba85b: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2bba860: lea    rsi,[rip+0x3b00e7]        # 2f6a94e <Serialization::CurrentVersion+0x5e>
    0x2bba867: mov    rdi,r13
    0x2bba86a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba86f: lea    rsi,[r14+0x4]
    0x2bba873: mov    rdi,r13
    0x2bba876: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2bba87b: lea    rsi,[rip+0x3b00d5]        # 2f6a957 <Serialization::CurrentVersion+0x67>
    0x2bba882: mov    rdi,r13
    0x2bba885: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba88a: lea    r15,[r14+0x8]
    0x2bba88e: mov    rdi,r13
    0x2bba891: mov    rsi,r15
    0x2bba894: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2bba899: lea    rsi,[rip+0x3b00c0]        # 2f6a960 <Serialization::CurrentVersion+0x70>
    0x2bba8a0: mov    rdi,r13
    0x2bba8a3: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba8a8: lea    rsi,[r14+0xc]
    0x2bba8ac: mov    rdi,r13
    0x2bba8af: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2bba8b4: lea    rsi,[rip+0x3b00b2]        # 2f6a96d <Serialization::CurrentVersion+0x7d>
    0x2bba8bb: mov    rdi,r13
    0x2bba8be: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba8c3: cmp    DWORD PTR [r15],0x0
    0x2bba8c7: je     2bba90f
    0x2bba8c9: xor    ebx,ebx
    0x2bba8cb: lea    r12,[rip+0x271e92]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2bba8d2: xor    ebp,ebp
    0x2bba8d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2bba8e0: test   rbp,rbp
    0x2bba8e3: je     2bba8f0
    0x2bba8e5: mov    rdi,r13
    0x2bba8e8: mov    rsi,r12
    0x2bba8eb: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba8f0: mov    rsi,QWORD PTR [r14+0x10]
    0x2bba8f4: add    rsi,rbx
    0x2bba8f7: mov    rdi,r13
    0x2bba8fa: call   1f7ea40 <operator<<(AutoVariableString&, short const&)@plt>
    0x2bba8ff: add    rbp,0x1
    0x2bba903: mov    eax,DWORD PTR [r15]
    0x2bba906: add    rbx,0x2
    0x2bba90a: cmp    rbp,rax
    0x2bba90d: jb     2bba8e0
    0x2bba90f: lea    rsi,[rip+0x2db4a4]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2bba916: mov    rdi,r13
    0x2bba919: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2bba91e: mov    rax,r13
    0x2bba921: add    rsp,0x8
    0x2bba925: pop    rbx
    0x2bba926: pop    r12
    0x2bba928: pop    r13
    0x2bba92a: pop    r14
    0x2bba92c: pop    r15
    0x2bba92e: pop    rbp
    0x2bba92f: ret
    0x2bba930: jmp    2bba932
    0x2bba932: mov    r14,rax
    0x2bba935: mov    rdi,r13
    0x2bba938: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2bba93d: mov    rdi,r14
    0x2bba940: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bba830);
}

// XP2 pending 0x2bba970
bool Instance::Layer::Write(Serialization::OStream & writeTo) const {
    /* XP2 assembly
    0x2bba970: push   r14
    0x2bba972: push   rbx
    0x2bba973: push   rax
    0x2bba974: mov    r14,rsi
    0x2bba977: mov    rbx,rdi
    0x2bba97a: mov    rdi,r14
    0x2bba97d: mov    rsi,rbx
    0x2bba980: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2bba985: lea    rsi,[rbx+0x4]
    0x2bba989: mov    rdi,r14
    0x2bba98c: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2bba991: lea    rsi,[rbx+0x8]
    0x2bba995: mov    rdi,r14
    0x2bba998: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2bba99d: lea    rsi,[rbx+0xc]
    0x2bba9a1: mov    rdi,r14
    0x2bba9a4: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2bba9a9: mov    rdi,rbx
    0x2bba9ac: mov    rsi,r14
    0x2bba9af: call   1e15370 <GameCore::Map::Player::Visibility::Instance::Layer::WriteCountData(Serialization::OStream&) const@plt>
    0x2bba9b4: mov    al,0x1
    0x2bba9b6: add    rsp,0x8
    0x2bba9ba: pop    rbx
    0x2bba9bb: pop    r14
    0x2bba9bd: ret
    */
    xp2::unimplemented(0x2bba970);
}

// XP2 pending 0x2bba9e0
bool Instance::Layer::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2bba9e0: push   r14
    0x2bba9e2: push   rbx
    0x2bba9e3: push   rax
    0x2bba9e4: mov    r14,rsi
    0x2bba9e7: mov    rbx,rdi
    0x2bba9ea: mov    rdi,r14
    0x2bba9ed: mov    rsi,rbx
    0x2bba9f0: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2bba9f5: lea    rsi,[rbx+0x4]
    0x2bba9f9: mov    rdi,r14
    0x2bba9fc: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2bbaa01: lea    rsi,[rbx+0x8]
    0x2bbaa05: mov    rdi,r14
    0x2bbaa08: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2bbaa0d: lea    rsi,[rbx+0xc]
    0x2bbaa11: mov    rdi,r14
    0x2bbaa14: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2bbaa19: mov    esi,DWORD PTR [rbx+0x8]
    0x2bbaa1c: mov    edx,DWORD PTR [rbx+0xc]
    0x2bbaa1f: mov    rdi,rbx
    0x2bbaa22: call   1f24fd0 <GameCore::Map::Player::Visibility::Instance::Layer::Initialize(unsigned int, unsigned int)@plt>
    0x2bbaa27: mov    rdi,rbx
    0x2bbaa2a: mov    rsi,r14
    0x2bbaa2d: call   1eb69f0 <GameCore::Map::Player::Visibility::Instance::Layer::ReadCountData(Serialization::IStream&)@plt>
    0x2bbaa32: mov    al,0x1
    0x2bbaa34: add    rsp,0x8
    0x2bbaa38: pop    rbx
    0x2bbaa39: pop    r14
    0x2bbaa3b: ret
    */
    xp2::unimplemented(0x2bba9e0);
}

// XP2 pending 0x2bbaa40
Instance::Layer::~Layer() {
    /* XP2 assembly
    0x2bbaa40: jmp    1e6a5e0 <GameCore::Map::Player::Visibility::Instance::Layer::Destroy()@plt>
    */
    xp2::unimplemented(0x2bbaa40);
}

// XP2 pending 0x2bbab20
bool Instance::Layer::WriteCountData(Serialization::OStream & writeTo) const {
    /* XP2 assembly
    0x2bbab20: push   rax
    0x2bbab21: mov    rax,QWORD PTR [rdi+0x10]
    0x2bbab25: mov    edx,DWORD PTR [rdi+0x8]
    0x2bbab28: mov    rdi,rsi
    0x2bbab2b: mov    rsi,rax
    0x2bbab2e: call   1f06500 <Serialization::WriteArray(Serialization::OStream&, short const*, unsigned long)@plt>
    0x2bbab33: mov    al,0x1
    0x2bbab35: pop    rcx
    0x2bbab36: ret
    */
    xp2::unimplemented(0x2bbab20);
}

// XP2 pending 0x2bbfb90
Instance::Layer::Layer() {
    /* XP2 assembly
    0x2bbfb90: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2bbfb97: xorps  xmm0,xmm0
    0x2bbfb9a: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2bbfb9e: ret
    */
    xp2::unimplemented(0x2bbfb90);
}

} // namespace xp2::GameCore::Map::Player::Visibility

#include "xp2/GameCore/AI/Control/Manager.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x2018e10
bool Manager::IsInitialized() const {
    /* XP2 assembly
    0x2018e10: mov    al,BYTE PTR [rdi+0xc8]
    0x2018e16: ret
    */
    xp2::unimplemented(0x2018e10);
}

// XP2 pending 0x201cf80
void Manager::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x201cf80: push   r15
    0x201cf82: push   r14
    0x201cf84: push   r12
    0x201cf86: push   rbx
    0x201cf87: push   rax
    0x201cf88: mov    r15,rsi
    0x201cf8b: mov    r14,rdi
    0x201cf8e: mov    DWORD PTR [rsp+0x4],0x2
    0x201cf96: lea    rsi,[rsp+0x4]
    0x201cf9b: mov    rdi,r15
    0x201cf9e: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x201cfa3: mov    rdi,QWORD PTR [r14+0x98]
    0x201cfaa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x201cfaf: mov    DWORD PTR [rsp],eax
    0x201cfb2: mov    rsi,rsp
    0x201cfb5: mov    rdi,r15
    0x201cfb8: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x201cfbd: lea    rsi,[r14+0x100]
    0x201cfc4: mov    rdi,r15
    0x201cfc7: call   1e72370 <Serialization::OStream& operator<< <GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager> const&)@plt>
    0x201cfcc: lea    rsi,[r14+0x118]
    0x201cfd3: mov    rdi,r15
    0x201cfd6: call   1f9e0c0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::Control::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u> const&)@plt>
    0x201cfdb: lea    rsi,[r14+0xa0]
    0x201cfe2: mov    rdi,r15
    0x201cfe5: call   1f293b0 <Serialization::OStream& operator<< <bool, GameCore::AI::Control::Manager>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Control::Manager> const&)@plt>
    0x201cfea: lea    rsi,[r14+0xe8]
    0x201cff1: mov    rdi,r15
    0x201cff4: call   1f293b0 <Serialization::OStream& operator<< <bool, GameCore::AI::Control::Manager>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Control::Manager> const&)@plt>
    0x201cff9: add    r14,0x178
    0x201d000: mov    rdi,r14
    0x201d003: call   1e01000 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x201d008: mov    DWORD PTR [rsp],eax
    0x201d00b: mov    rsi,rsp
    0x201d00e: mov    rdi,r15
    0x201d011: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x201d016: mov    rdi,r14
    0x201d019: call   1ec62b0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x201d01e: mov    rbx,rax
    0x201d021: mov    rdi,r14
    0x201d024: call   1e07950 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x201d029: mov    r14,rax
    0x201d02c: cmp    rbx,r14
    0x201d02f: je     201d08b
    0x201d031: mov    r12,rsp
    0x201d034: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201d040: mov    rsi,QWORD PTR [rbx]
    0x201d043: test   rsi,rsi
    0x201d046: je     201d070
    0x201d048: add    rsi,0xa0
    0x201d04f: mov    rdi,r15
    0x201d052: call   1e89ad0 <void Serialization::EnumToStream<GameCore::AI::Control::ContractType>(Serialization::OStream&, GameCore::AI::Control::ContractType const&)@plt>
    0x201d057: mov    rsi,QWORD PTR [rbx]
    0x201d05a: mov    rdi,r15
    0x201d05d: call   1f02160 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::Control::Contract const&)@plt>
    0x201d062: jmp    201d082
    0x201d064: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201d070: mov    DWORD PTR [rsp],0xffffffff
    0x201d077: mov    rdi,r15
    0x201d07a: mov    rsi,r12
    0x201d07d: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x201d082: add    rbx,0x8
    0x201d086: cmp    r14,rbx
    0x201d089: jne    201d040
    0x201d08b: add    rsp,0x8
    0x201d08f: pop    rbx
    0x201d090: pop    r12
    0x201d092: pop    r14
    0x201d094: pop    r15
    0x201d096: ret
    */
    xp2::unimplemented(0x201cf80);
}

// XP2 pending 0x201d0c0
void Manager::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x201d0c0: push   rbp
    0x201d0c1: push   r15
    0x201d0c3: push   r14
    0x201d0c5: push   r13
    0x201d0c7: push   r12
    0x201d0c9: push   rbx
    0x201d0ca: sub    rsp,0x28
    0x201d0ce: mov    rbx,rsi
    0x201d0d1: mov    r14,rdi
    0x201d0d4: lea    rsi,[rsp+0x24]
    0x201d0d9: mov    rdi,rbx
    0x201d0dc: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x201d0e1: lea    rsi,[rsp+0x20]
    0x201d0e6: mov    rdi,rbx
    0x201d0e9: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x201d0ee: mov    edi,DWORD PTR [rsp+0x20]
    0x201d0f2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x201d0f7: mov    QWORD PTR [r14+0x98],rax
    0x201d0fe: mov    rdi,r14
    0x201d101: mov    rsi,rax
    0x201d104: call   1ef3fe0 <GameCore::AI::Control::Manager::Initialize(GameCore::Player::Instance*)@plt>
    0x201d109: mov    rdi,r14
    0x201d10c: call   1eca8a0 <GameCore::AI::Control::Manager::InitArchive()@plt>
    0x201d111: lea    rsi,[r14+0x100]
    0x201d118: mov    rdi,rbx
    0x201d11b: call   1eb8550 <Serialization::IStream& operator>><GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>(Serialization::IStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>&)@plt>
    0x201d120: lea    rsi,[r14+0x118]
    0x201d127: mov    rdi,rbx
    0x201d12a: call   1ea5da0 <Serialization::IStream& Serialization::operator>><GameCore::AI::Control::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>&)@plt>
    0x201d12f: lea    rsi,[r14+0xa0]
    0x201d136: mov    rdi,rbx
    0x201d139: call   1f1c040 <Serialization::IStream& operator>><bool, GameCore::AI::Control::Manager>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::Control::Manager>&)@plt>
    0x201d13e: lea    rdi,[r14+0xe8]
    0x201d145: call   1e6f730 <FAutoVariable<bool, GameCore::AI::Control::Manager>::edit()@plt>
    0x201d14a: mov    edx,DWORD PTR [rsp+0x24]
    0x201d14e: mov    DWORD PTR [rsp+0x10],0x2
    0x201d156: mov    BYTE PTR [rsp+0xc],0x0
    0x201d15b: lea    rcx,[rsp+0x10]
    0x201d160: lea    r8,[rsp+0xc]
    0x201d165: mov    rdi,rbx
    0x201d168: mov    rsi,rax
    0x201d16b: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x201d170: lea    rsi,[rsp+0xc]
    0x201d175: mov    rdi,rbx
    0x201d178: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x201d17d: lea    r15,[r14+0x178]
    0x201d184: movsxd rsi,DWORD PTR [rsp+0xc]
    0x201d189: mov    rdi,r15
    0x201d18c: call   1f85d90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x201d191: cmp    DWORD PTR [rsp+0xc],0x0
    0x201d196: jle    201d207
    0x201d198: xor    ebp,ebp
    0x201d19a: lea    r12,[rsp+0x1c]
    0x201d19f: lea    r13,[rsp+0x10]
    0x201d1a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201d1b0: mov    rdi,rbx
    0x201d1b3: mov    rsi,r12
    0x201d1b6: call   1fa8ff0 <void Serialization::EnumFromStream<GameCore::AI::Control::ContractType>(Serialization::IStream&, GameCore::AI::Control::ContractType&)@plt>
    0x201d1bb: cmp    DWORD PTR [rsp+0x1c],0xffffffff
    0x201d1c0: je     201d1fe
    0x201d1c2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201d1c7: mov    rdi,rax
    0x201d1ca: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x201d1cf: mov    rdi,rax
    0x201d1d2: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x201d1d7: mov    esi,DWORD PTR [rsp+0x1c]
    0x201d1db: mov    rdi,rax
    0x201d1de: call   1f88480 <GameCore::AI::Control::Factory::CreateRawContract(GameCore::AI::Control::ContractType)@plt>
    0x201d1e3: mov    QWORD PTR [rsp+0x10],rax
    0x201d1e8: mov    rdi,rbx
    0x201d1eb: mov    rsi,rax
    0x201d1ee: call   1e5dba0 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::Control::Contract&)@plt>
    0x201d1f3: mov    rdi,r15
    0x201d1f6: mov    rsi,r13
    0x201d1f9: call   1f717a0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Contract* const&)@plt>
    0x201d1fe: add    ebp,0x1
    0x201d201: cmp    ebp,DWORD PTR [rsp+0xc]
    0x201d205: jl     201d1b0
    0x201d207: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x201d20c: mov    rdi,rax
    0x201d20f: call   1f4b370 <GameCore::Configuration::Game::Instance::IsNetworkMultiplayer() const@plt>
    0x201d214: mov    BYTE PTR [rsp+0x10],al
    0x201d218: lea    rdi,[r14+0xd0]
    0x201d21f: lea    rsi,[rsp+0x10]
    0x201d224: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d229: mov    BYTE PTR [rsp+0x10],0x1
    0x201d22e: add    r14,0xb8
    0x201d235: lea    rsi,[rsp+0x10]
    0x201d23a: mov    rdi,r14
    0x201d23d: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d242: add    rsp,0x28
    0x201d246: pop    rbx
    0x201d247: pop    r12
    0x201d249: pop    r13
    0x201d24b: pop    r14
    0x201d24d: pop    r15
    0x201d24f: pop    rbp
    0x201d250: ret
    */
    xp2::unimplemented(0x201d0c0);
}

// XP2 pending 0x201d2b0
Manager::Manager() {
    /* XP2 assembly
    0x201d2b0: push   rbp
    0x201d2b1: push   r15
    0x201d2b3: push   r14
    0x201d2b5: push   r13
    0x201d2b7: push   r12
    0x201d2b9: push   rbx
    0x201d2ba: sub    rsp,0x78
    0x201d2be: mov    rbx,rdi
    0x201d2c1: lea    rsi,[rip+0xde1d1a]        # 2dfefe2 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xb2>
    0x201d2c8: lea    rdi,[rsp+0x10]
    0x201d2cd: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d2d2: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x201d2d7: lea    rdx,[rsp+0x10]
    0x201d2dc: mov    rdi,rbx
    0x201d2df: mov    rsi,rbx
    0x201d2e2: mov    rcx,rax
    0x201d2e5: call   1eb8490 <FAutoArchiveClassContainer<GameCore::AI::Control::Manager>::FAutoArchiveClassContainer(GameCore::AI::Control::Manager&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x201d2ea: lea    rdi,[rsp+0x10]
    0x201d2ef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d2f4: mov    QWORD PTR [rbx+0x98],0x0
    0x201d2ff: lea    rsi,[rip+0xde1cf1]        # 2dfeff7 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xc7>
    0x201d306: lea    rdi,[rsp+0x10]
    0x201d30b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d310: lea    r14,[rbx+0xa0]
    0x201d317: mov    BYTE PTR [rsp+0xc],0x0
    0x201d31c: lea    rsi,[rsp+0x10]
    0x201d321: lea    rcx,[rsp+0xc]
    0x201d326: xor    r8d,r8d
    0x201d329: mov    rdi,r14
    0x201d32c: mov    rdx,rbx
    0x201d32f: call   1f02750 <FAutoVariable<bool, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x201d334: lea    rdi,[rsp+0x10]
    0x201d339: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d33e: lea    rsi,[rip+0xde1ccb]        # 2dff010 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xe0>
    0x201d345: lea    rdi,[rsp+0x10]
    0x201d34a: mov    QWORD PTR [rsp+0x70],r14
    0x201d34f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d354: lea    r13,[rbx+0xb8]
    0x201d35b: mov    BYTE PTR [rsp+0xc],0x0
    0x201d360: lea    rsi,[rsp+0x10]
    0x201d365: lea    rcx,[rsp+0xc]
    0x201d36a: xor    r8d,r8d
    0x201d36d: mov    rdi,r13
    0x201d370: mov    rdx,rbx
    0x201d373: call   1f02750 <FAutoVariable<bool, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x201d378: lea    rdi,[rsp+0x10]
    0x201d37d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d382: lea    rsi,[rip+0xde1c96]        # 2dff01f <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xef>
    0x201d389: lea    rdi,[rsp+0x10]
    0x201d38e: mov    QWORD PTR [rsp+0x68],r13
    0x201d393: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d398: lea    r15,[rbx+0xd0]
    0x201d39f: mov    BYTE PTR [rsp+0xc],0x0
    0x201d3a4: lea    rsi,[rsp+0x10]
    0x201d3a9: lea    rcx,[rsp+0xc]
    0x201d3ae: xor    r8d,r8d
    0x201d3b1: mov    rdi,r15
    0x201d3b4: mov    rdx,rbx
    0x201d3b7: call   1f02750 <FAutoVariable<bool, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x201d3bc: lea    rdi,[rsp+0x10]
    0x201d3c1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d3c6: lea    rsi,[rip+0xde1c5f]        # 2dff02c <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xfc>
    0x201d3cd: lea    rdi,[rsp+0x10]
    0x201d3d2: mov    QWORD PTR [rsp+0x60],r15
    0x201d3d7: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d3dc: lea    r12,[rbx+0xe8]
    0x201d3e3: mov    BYTE PTR [rsp+0xc],0x0
    0x201d3e8: lea    rsi,[rsp+0x10]
    0x201d3ed: lea    rcx,[rsp+0xc]
    0x201d3f2: xor    r8d,r8d
    0x201d3f5: mov    rdi,r12
    0x201d3f8: mov    rdx,rbx
    0x201d3fb: call   1f02750 <FAutoVariable<bool, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x201d400: lea    rdi,[rsp+0x10]
    0x201d405: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d40a: lea    rsi,[rip+0xde1c2d]        # 2dff03e <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x10e>
    0x201d411: lea    rdi,[rsp+0x10]
    0x201d416: mov    QWORD PTR [rsp+0x58],r12
    0x201d41b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d420: lea    rbp,[rbx+0x100]
    0x201d427: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x201d42f: lea    rsi,[rsp+0x10]
    0x201d434: lea    rcx,[rsp+0xc]
    0x201d439: xor    r8d,r8d
    0x201d43c: mov    rdi,rbp
    0x201d43f: mov    rdx,rbx
    0x201d442: call   1f95920 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x201d447: lea    rdi,[rsp+0x10]
    0x201d44c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d451: lea    rdi,[rbx+0x118]
    0x201d458: mov    QWORD PTR [rsp+0x48],rdi
    0x201d45d: mov    QWORD PTR [rsp+0x50],rbp
    0x201d462: call   1ef1bc0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::RecycledIDContainer()@plt>
    0x201d467: lea    rsi,[rip+0xde1be2]        # 2dff050 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x120>
    0x201d46e: lea    rdi,[rsp+0x10]
    0x201d473: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x201d478: lea    rdi,[rbx+0x160]
    0x201d47f: lea    rcx,[rip+0xde1bda]        # 2dff060 <GameCore::INVALID_ID>
    0x201d486: lea    rsi,[rsp+0x10]
    0x201d48b: xor    r8d,r8d
    0x201d48e: mov    QWORD PTR [rsp+0x40],rdi
    0x201d493: mov    rdx,rbx
    0x201d496: call   1e32ea0 <FAutoVariable<unsigned int, GameCore::AI::Control::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x201d49b: lea    rdi,[rsp+0x10]
    0x201d4a0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d4a5: lea    rdi,[rbx+0x178]
    0x201d4ac: mov    QWORD PTR [rsp+0x38],rdi
    0x201d4b1: call   1fade90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201d4b6: lea    rbp,[rbx+0x190]
    0x201d4bd: mov    rdi,rbp
    0x201d4c0: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x201d4c5: lea    r13,[rbx+0x1a0]
    0x201d4cc: mov    rdi,r13
    0x201d4cf: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x201d4d4: lea    r14,[rbx+0x1b0]
    0x201d4db: mov    rdi,r14
    0x201d4de: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x201d4e3: lea    r15,[rbx+0x1c0]
    0x201d4ea: mov    rdi,r15
    0x201d4ed: call   1e78570 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201d4f2: lea    r12,[rbx+0x1d8]
    0x201d4f9: mov    rdi,r12
    0x201d4fc: call   1f90fe0 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201d501: lea    rdi,[rbx+0x1f0]
    0x201d508: call   1e5e8d0 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201d50d: add    rsp,0x78
    0x201d511: pop    rbx
    0x201d512: pop    r12
    0x201d514: pop    r13
    0x201d516: pop    r14
    0x201d518: pop    r15
    0x201d51a: pop    rbp
    0x201d51b: ret
    0x201d51c: mov    QWORD PTR [rsp+0x30],rbp
    0x201d521: mov    rbp,rax
    0x201d524: mov    rdi,r12
    0x201d527: call   1e66d80 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d52c: jmp    201d536
    0x201d52e: mov    QWORD PTR [rsp+0x30],rbp
    0x201d533: mov    rbp,rax
    0x201d536: mov    rdi,r15
    0x201d539: call   1f2ebc0 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d53e: jmp    201d548
    0x201d540: mov    QWORD PTR [rsp+0x30],rbp
    0x201d545: mov    rbp,rax
    0x201d548: mov    rdi,r14
    0x201d54b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d550: jmp    201d55a
    0x201d552: mov    QWORD PTR [rsp+0x30],rbp
    0x201d557: mov    rbp,rax
    0x201d55a: mov    rdi,r13
    0x201d55d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d562: jmp    201d56c
    0x201d564: mov    QWORD PTR [rsp+0x30],rbp
    0x201d569: mov    rbp,rax
    0x201d56c: mov    rdi,QWORD PTR [rsp+0x30]
    0x201d571: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d576: mov    rdi,QWORD PTR [rsp+0x38]
    0x201d57b: call   1efd5f0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d580: mov    rdi,QWORD PTR [rsp+0x40]
    0x201d585: call   1e12030 <FAutoVariable<unsigned int, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d58a: mov    rdi,QWORD PTR [rsp+0x48]
    0x201d58f: call   1eea440 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x201d594: mov    rdi,QWORD PTR [rsp+0x50]
    0x201d599: call   1e25360 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d59e: mov    rdi,QWORD PTR [rsp+0x58]
    0x201d5a3: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d5a8: mov    rdi,QWORD PTR [rsp+0x60]
    0x201d5ad: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d5b2: mov    rdi,QWORD PTR [rsp+0x68]
    0x201d5b7: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d5bc: mov    rdi,QWORD PTR [rsp+0x70]
    0x201d5c1: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d5c6: mov    rdi,rbx
    0x201d5c9: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x201d5ce: mov    rdi,rbp
    0x201d5d1: call   1f76d40 <_Unwind_Resume@plt>
    0x201d5d6: mov    rbp,rax
    0x201d5d9: jmp    201d576
    0x201d5db: mov    rbp,rax
    0x201d5de: jmp    201d580
    0x201d5e0: mov    rbp,rax
    0x201d5e3: lea    rdi,[rsp+0x10]
    0x201d5e8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d5ed: jmp    201d58a
    0x201d5ef: mov    rbp,rax
    0x201d5f2: jmp    201d58a
    0x201d5f4: mov    rbp,rax
    0x201d5f7: jmp    201d594
    0x201d5f9: mov    rbp,rax
    0x201d5fc: lea    rdi,[rsp+0x10]
    0x201d601: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d606: jmp    201d59e
    0x201d608: mov    rbp,rax
    0x201d60b: jmp    201d59e
    0x201d60d: mov    rbp,rax
    0x201d610: lea    rdi,[rsp+0x10]
    0x201d615: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d61a: jmp    201d5a8
    0x201d61c: mov    rbp,rax
    0x201d61f: jmp    201d5a8
    0x201d621: mov    rbp,rax
    0x201d624: lea    rdi,[rsp+0x10]
    0x201d629: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d62e: jmp    201d5b2
    0x201d630: mov    rbp,rax
    0x201d633: jmp    201d5b2
    0x201d638: mov    rbp,rax
    0x201d63b: lea    rdi,[rsp+0x10]
    0x201d640: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d645: jmp    201d5bc
    0x201d64a: mov    rbp,rax
    0x201d64d: jmp    201d5bc
    0x201d652: mov    rbp,rax
    0x201d655: lea    rdi,[rsp+0x10]
    0x201d65a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d65f: jmp    201d5c6
    0x201d664: mov    rbp,rax
    0x201d667: jmp    201d5c6
    0x201d66c: mov    rbp,rax
    0x201d66f: lea    rdi,[rsp+0x10]
    0x201d674: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201d679: mov    rdi,rbp
    0x201d67c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x201d2b0);
}

// XP2 pending 0x201d690
Manager::~Manager() {
    /* XP2 assembly
    0x201d690: push   r14
    0x201d692: push   rbx
    0x201d693: push   rax
    0x201d694: mov    rbx,rdi
    0x201d697: call   1ee45d0 <GameCore::AI::Control::Manager::Uninitialize()@plt>
    0x201d69c: lea    rdi,[rbx+0x1f0]
    0x201d6a3: call   1ea9c70 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d6a8: lea    rdi,[rbx+0x1d8]
    0x201d6af: call   1e66d80 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d6b4: lea    rdi,[rbx+0x1c0]
    0x201d6bb: call   1f2ebc0 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d6c0: lea    rdi,[rbx+0x1b0]
    0x201d6c7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d6cc: lea    rdi,[rbx+0x1a0]
    0x201d6d3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d6d8: lea    rdi,[rbx+0x190]
    0x201d6df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d6e4: lea    rdi,[rbx+0x178]
    0x201d6eb: call   1efd5f0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d6f0: lea    rdi,[rbx+0x160]
    0x201d6f7: call   1e12030 <FAutoVariable<unsigned int, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d6fc: lea    rdi,[rbx+0x118]
    0x201d703: call   1eea440 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x201d708: lea    rdi,[rbx+0x100]
    0x201d70f: call   1e25360 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d714: lea    rdi,[rbx+0xe8]
    0x201d71b: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d720: lea    rdi,[rbx+0xd0]
    0x201d727: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d72c: lea    rdi,[rbx+0xb8]
    0x201d733: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d738: lea    rdi,[rbx+0xa0]
    0x201d73f: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d744: mov    rdi,rbx
    0x201d747: add    rsp,0x8
    0x201d74b: pop    rbx
    0x201d74c: pop    r14
    0x201d74e: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x201d753: mov    r14,rax
    0x201d756: lea    rdi,[rbx+0x1f0]
    0x201d75d: call   1ea9c70 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d762: lea    rdi,[rbx+0x1d8]
    0x201d769: call   1e66d80 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d76e: lea    rdi,[rbx+0x1c0]
    0x201d775: call   1f2ebc0 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d77a: lea    rdi,[rbx+0x1b0]
    0x201d781: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d786: lea    rdi,[rbx+0x1a0]
    0x201d78d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d792: lea    rdi,[rbx+0x190]
    0x201d799: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201d79e: lea    rdi,[rbx+0x178]
    0x201d7a5: call   1efd5f0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201d7aa: lea    rdi,[rbx+0x160]
    0x201d7b1: call   1e12030 <FAutoVariable<unsigned int, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7b6: lea    rdi,[rbx+0x118]
    0x201d7bd: call   1eea440 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x201d7c2: lea    rdi,[rbx+0x100]
    0x201d7c9: call   1e25360 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7ce: lea    rdi,[rbx+0xe8]
    0x201d7d5: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7da: lea    rdi,[rbx+0xd0]
    0x201d7e1: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7e6: lea    rdi,[rbx+0xb8]
    0x201d7ed: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7f2: lea    rdi,[rbx+0xa0]
    0x201d7f9: call   1efca10 <FAutoVariable<bool, GameCore::AI::Control::Manager>::~FAutoVariable()@plt>
    0x201d7fe: mov    rdi,rbx
    0x201d801: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x201d806: mov    rdi,r14
    0x201d809: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x201d690);
}

// XP2 pending 0x201d810
void Manager::Uninitialize() {
    /* XP2 assembly
    0x201d810: push   r15
    0x201d812: push   r14
    0x201d814: push   rbx
    0x201d815: sub    rsp,0x10
    0x201d819: mov    r14,rdi
    0x201d81c: mov    esi,0xffffffff
    0x201d821: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x201d826: lea    rbx,[r14+0x118]
    0x201d82d: mov    rdi,rbx
    0x201d830: call   1e86b40 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Size() const@plt>
    0x201d835: test   eax,eax
    0x201d837: je     201d873
    0x201d839: lea    r15,[rsp+0x8]
    0x201d83e: xchg   ax,ax
    0x201d840: mov    rdi,rbx
    0x201d843: call   1f5f160 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Begin()@plt>
    0x201d848: mov    QWORD PTR [rsp+0x8],rax
    0x201d84d: mov    rdi,r15
    0x201d850: call   1ee9230 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201d855: mov    rdi,rax
    0x201d858: call   1f91f40 <GameCore::AI::Control::Instance::GetID() const@plt>
    0x201d85d: mov    rdi,rbx
    0x201d860: mov    esi,eax
    0x201d862: call   1f835b0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x201d867: mov    rdi,rbx
    0x201d86a: call   1e86b40 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Size() const@plt>
    0x201d86f: test   eax,eax
    0x201d871: jne    201d840
    0x201d873: mov    rdi,QWORD PTR [r14+0x98]
    0x201d87a: test   rdi,rdi
    0x201d87d: je     201d8d4
    0x201d87f: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x201d884: lea    rdi,[rax+0x60]
    0x201d888: lea    rsi,[r14+0x190]
    0x201d88f: call   1e459e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x201d894: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201d899: mov    rdi,rax
    0x201d89c: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x201d8a1: lea    rdi,[rax+0x1878]
    0x201d8a8: lea    rsi,[r14+0x1a0]
    0x201d8af: call   1ee52a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x201d8b4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201d8b9: mov    rdi,rax
    0x201d8bc: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x201d8c1: lea    rdi,[rax+0x1890]
    0x201d8c8: lea    rsi,[r14+0x1b0]
    0x201d8cf: call   1ee52a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x201d8d4: mov    QWORD PTR [r14+0x98],0x0
    0x201d8df: mov    BYTE PTR [rsp+0x3],0x0
    0x201d8e4: lea    rdi,[r14+0xa0]
    0x201d8eb: lea    rsi,[rsp+0x3]
    0x201d8f0: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d8f5: mov    BYTE PTR [rsp+0x2],0x0
    0x201d8fa: lea    rdi,[r14+0xb8]
    0x201d901: lea    rsi,[rsp+0x2]
    0x201d906: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d90b: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x201d913: lea    rdi,[r14+0x100]
    0x201d91a: lea    rsi,[rsp+0x4]
    0x201d91f: call   1f09150 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x201d924: lea    rdi,[r14+0x160]
    0x201d92b: lea    rsi,[rip+0xde172e]        # 2dff060 <GameCore::INVALID_ID>
    0x201d932: call   1e813e0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Control::Manager> >(FAutoVariable<unsigned int, GameCore::AI::Control::Manager>&, unsigned int const&)@plt>
    0x201d937: add    r14,0x178
    0x201d93e: jmp    201d946
    0x201d940: mov    rax,QWORD PTR [rdi]
    0x201d943: call   QWORD PTR [rax+0x8]
    0x201d946: mov    rdi,r14
    0x201d949: call   1e01000 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x201d94e: test   eax,eax
    0x201d950: je     201d989
    0x201d952: mov    rdi,r14
    0x201d955: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201d95a: mov    rbx,rax
    0x201d95d: mov    rdi,r14
    0x201d960: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201d965: cmp    rbx,rax
    0x201d968: je     201d981
    0x201d96a: nop    WORD PTR [rax+rax*1+0x0]
    0x201d970: mov    rdi,QWORD PTR [rbx]
    0x201d973: test   rdi,rdi
    0x201d976: jne    201d940
    0x201d978: add    rbx,0x8
    0x201d97c: cmp    rax,rbx
    0x201d97f: jne    201d970
    0x201d981: mov    rdi,r14
    0x201d984: call   1e01000 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x201d989: mov    rdi,r14
    0x201d98c: call   1f65330 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201d991: add    rsp,0x10
    0x201d995: pop    rbx
    0x201d996: pop    r14
    0x201d998: pop    r15
    0x201d99a: ret
    */
    xp2::unimplemented(0x201d810);
}

// XP2 pending 0x201d9a0
void Manager::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x201d9a0: push   r15
    0x201d9a2: push   r14
    0x201d9a4: push   rbx
    0x201d9a5: sub    rsp,0xa0
    0x201d9ac: mov    r14,rsi
    0x201d9af: mov    rbx,rdi
    0x201d9b2: lea    rdi,[rbx+0x118]
    0x201d9b9: call   1f57d90 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Clear()@plt>
    0x201d9be: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x201d9c3: mov    rdi,rax
    0x201d9c6: call   1f4b370 <GameCore::Configuration::Game::Instance::IsNetworkMultiplayer() const@plt>
    0x201d9cb: mov    BYTE PTR [rsp],al
    0x201d9ce: lea    rdi,[rbx+0xd0]
    0x201d9d5: mov    rsi,rsp
    0x201d9d8: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d9dd: mov    QWORD PTR [rbx+0x98],r14
    0x201d9e4: mov    BYTE PTR [rsp],0x1
    0x201d9e8: lea    rdi,[rbx+0xb8]
    0x201d9ef: mov    rsi,rsp
    0x201d9f2: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201d9f7: mov    BYTE PTR [rsp],0x0
    0x201d9fb: lea    rdi,[rbx+0xa0]
    0x201da02: mov    rsi,rsp
    0x201da05: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201da0a: mov    BYTE PTR [rsp],0x0
    0x201da0e: lea    rdi,[rbx+0xe8]
    0x201da15: mov    rsi,rsp
    0x201da18: call   1ef8910 <FAutoVariable<bool, GameCore::AI::Control::Manager>::operator=(bool&&)@plt>
    0x201da1d: mov    DWORD PTR [rsp],0xffffffff
    0x201da24: lea    rdi,[rbx+0x100]
    0x201da2b: mov    rsi,rsp
    0x201da2e: call   1f09150 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x201da33: lea    rdi,[rbx+0x160]
    0x201da3a: lea    rsi,[rip+0xde161f]        # 2dff060 <GameCore::INVALID_ID>
    0x201da41: call   1e813e0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Control::Manager> >(FAutoVariable<unsigned int, GameCore::AI::Control::Manager>&, unsigned int const&)@plt>
    0x201da46: mov    rdi,rbx
    0x201da49: call   1eca8a0 <GameCore::AI::Control::Manager::InitArchive()@plt>
    0x201da4e: mov    rdi,r14
    0x201da51: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x201da56: lea    r14,[rax+0x60]
    0x201da5a: mov    rdx,QWORD PTR [rip+0x1af6a9f]        # 3b14500 <GameCore::AI::Control::Manager::OnUnitCreated(GameCore::Unit::Instance*)+0x1af68a0>
    0x201da61: lea    r15,[rsp+0x70]
    0x201da66: xor    ecx,ecx
    0x201da68: mov    rdi,r15
    0x201da6b: mov    rsi,rbx
    0x201da6e: call   1fb5000 <std::__1::function<void (GameCore::Unit::Instance*)> GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::Unit::Instance*>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::Unit::Instance*))@plt>
    0x201da73: mov    rdi,rsp
    0x201da76: mov    rsi,r14
    0x201da79: mov    rdx,r15
    0x201da7c: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x201da81: lea    rdi,[rbx+0x190]
    0x201da88: mov    rsi,rsp
    0x201da8b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x201da90: mov    rdi,rsp
    0x201da93: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201da98: lea    rdi,[rsp+0x70]
    0x201da9d: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x201daa2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201daa7: mov    rdi,rax
    0x201daaa: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x201daaf: lea    r14,[rax+0x1878]
    0x201dab6: mov    rdx,QWORD PTR [rip+0x1afef23]        # 3b1c9e0 <GameCore::AI::Control::Manager::OnPlayerConnectionChange(GameCore::PlayerTypes)+0x1afec70>
    0x201dabd: lea    r15,[rsp+0x40]
    0x201dac2: xor    ecx,ecx
    0x201dac4: mov    rdi,r15
    0x201dac7: mov    rsi,rbx
    0x201daca: call   1f4cf10 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::PlayerTypes>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::PlayerTypes))@plt>
    0x201dacf: mov    rdi,rsp
    0x201dad2: mov    rsi,r14
    0x201dad5: mov    rdx,r15
    0x201dad8: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x201dadd: lea    rdi,[rbx+0x1a0]
    0x201dae4: mov    rsi,rsp
    0x201dae7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x201daec: mov    rdi,rsp
    0x201daef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201daf4: lea    rdi,[rsp+0x40]
    0x201daf9: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x201dafe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201db03: mov    rdi,rax
    0x201db06: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x201db0b: lea    r14,[rax+0x1890]
    0x201db12: mov    rdx,QWORD PTR [rip+0x1afeec7]        # 3b1c9e0 <GameCore::AI::Control::Manager::OnPlayerConnectionChange(GameCore::PlayerTypes)+0x1afec70>
    0x201db19: lea    r15,[rsp+0x10]
    0x201db1e: xor    ecx,ecx
    0x201db20: mov    rdi,r15
    0x201db23: mov    rsi,rbx
    0x201db26: call   1f4cf10 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::Control::Manager, void, GameCore::PlayerTypes>(GameCore::AI::Control::Manager*, void (GameCore::AI::Control::Manager::*)(GameCore::PlayerTypes))@plt>
    0x201db2b: mov    rdi,rsp
    0x201db2e: mov    rsi,r14
    0x201db31: mov    rdx,r15
    0x201db34: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x201db39: add    rbx,0x1b0
    0x201db40: mov    rsi,rsp
    0x201db43: mov    rdi,rbx
    0x201db46: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x201db4b: mov    rdi,rsp
    0x201db4e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201db53: lea    rdi,[rsp+0x10]
    0x201db58: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x201db5d: add    rsp,0xa0
    0x201db64: pop    rbx
    0x201db65: pop    r14
    0x201db67: pop    r15
    0x201db69: ret
    0x201db6a: mov    rbx,rax
    0x201db6d: mov    rdi,rsp
    0x201db70: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201db75: jmp    201db7a
    0x201db77: mov    rbx,rax
    0x201db7a: lea    rdi,[rsp+0x10]
    0x201db7f: jmp    201db96
    0x201db81: mov    rbx,rax
    0x201db84: mov    rdi,rsp
    0x201db87: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201db8c: jmp    201db91
    0x201db8e: mov    rbx,rax
    0x201db91: lea    rdi,[rsp+0x40]
    0x201db96: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x201db9b: mov    rdi,rbx
    0x201db9e: call   1f76d40 <_Unwind_Resume@plt>
    0x201dba3: mov    rbx,rax
    0x201dba6: mov    rdi,rsp
    0x201dba9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x201dbae: jmp    201dbb3
    0x201dbb0: mov    rbx,rax
    0x201dbb3: lea    rdi,[rsp+0x70]
    0x201dbb8: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x201dbbd: mov    rdi,rbx
    0x201dbc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x201d9a0);
}

// XP2 pending 0x201dbd0
void Manager::InitArchive() {
    /* XP2 assembly
    0x201dbd0: push   r14
    0x201dbd2: push   rbx
    0x201dbd3: push   rax
    0x201dbd4: mov    rbx,rdi
    0x201dbd7: mov    rdi,QWORD PTR [rbx+0x98]
    0x201dbde: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x201dbe3: test   al,al
    0x201dbe5: je     201dc17
    0x201dbe7: mov    rdi,QWORD PTR [rbx+0x98]
    0x201dbee: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x201dbf3: mov    r14,rsp
    0x201dbf6: xor    edx,edx
    0x201dbf8: mov    ecx,0x40
    0x201dbfd: mov    rdi,r14
    0x201dc00: mov    esi,eax
    0x201dc02: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x201dc07: mov    rdi,r14
    0x201dc0a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x201dc0f: mov    rdi,rbx
    0x201dc12: mov    rsi,rax
    0x201dc15: jmp    201dc1f
    0x201dc17: mov    esi,0xffffffff
    0x201dc1c: mov    rdi,rbx
    0x201dc1f: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x201dc24: lea    rdi,[rbx+0x1c0]
    0x201dc2b: call   1f78320 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201dc30: lea    rdi,[rbx+0x1d8]
    0x201dc37: call   1eb0f00 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201dc3c: add    rbx,0x1f0
    0x201dc43: mov    rdi,rbx
    0x201dc46: call   1ed0d00 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201dc4b: add    rsp,0x8
    0x201dc4f: pop    rbx
    0x201dc50: pop    r14
    0x201dc52: ret
    */
    xp2::unimplemented(0x201dbd0);
}

// XP2 pending 0x201dc60
void Manager::OnUnitCreated(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x201dc60: push   r15
    0x201dc62: push   r14
    0x201dc64: push   r13
    0x201dc66: push   r12
    0x201dc68: push   rbx
    0x201dc69: sub    rsp,0x10
    0x201dc6d: mov    r14,rsi
    0x201dc70: mov    r15,rdi
    0x201dc73: mov    rdi,QWORD PTR [r15+0x98]
    0x201dc7a: call   1e317a0 <GameCore::Player::Instance::IsTurnActive() const@plt>
    0x201dc7f: test   al,al
    0x201dc81: je     201dd5e
    0x201dc87: mov    rdi,QWORD PTR [r15+0x98]
    0x201dc8e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x201dc93: test   al,al
    0x201dc95: jne    201dd5e
    0x201dc9b: lea    r12,[r15+0x118]
    0x201dca2: mov    rdi,r12
    0x201dca5: call   1f5f160 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Begin()@plt>
    0x201dcaa: mov    QWORD PTR [rsp],rax
    0x201dcae: mov    rdi,r12
    0x201dcb1: call   1eaf420 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::End()@plt>
    0x201dcb6: mov    QWORD PTR [rsp+0x8],rax
    0x201dcbb: mov    rdi,rsp
    0x201dcbe: lea    rsi,[rsp+0x8]
    0x201dcc3: call   1edd7b0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator const&)@plt>
    0x201dcc8: test   al,al
    0x201dcca: je     201dd2f
    0x201dccc: mov    rbx,rsp
    0x201dccf: lea    r13,[rsp+0x8]
    0x201dcd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201dce0: mov    rdi,rbx
    0x201dce3: call   1ee9230 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201dce8: mov    rdi,rax
    0x201dceb: call   1f9d070 <GameCore::AI::Control::Instance::GetRecruitPriority() const@plt>
    0x201dcf0: test   eax,eax
    0x201dcf2: je     201dd1a
    0x201dcf4: mov    rdi,rbx
    0x201dcf7: call   1e0f580 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x201dcfc: mov    rdi,r12
    0x201dcff: call   1eaf420 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::End()@plt>
    0x201dd04: mov    QWORD PTR [rsp+0x8],rax
    0x201dd09: mov    rdi,rbx
    0x201dd0c: mov    rsi,r13
    0x201dd0f: call   1edd7b0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::iterator const&)@plt>
    0x201dd14: test   al,al
    0x201dd16: jne    201dce0
    0x201dd18: jmp    201dd2f
    0x201dd1a: mov    esi,0x1
    0x201dd1f: mov    rdi,r14
    0x201dd22: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x201dd27: mov    rdi,r14
    0x201dd2a: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x201dd2f: add    r15,0x100
    0x201dd36: mov    DWORD PTR [rsp],0xffffffff
    0x201dd3d: mov    rsi,rsp
    0x201dd40: mov    rdi,r15
    0x201dd43: call   1e9cc70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x201dd48: test   al,al
    0x201dd4a: je     201dd5e
    0x201dd4c: mov    DWORD PTR [rsp],0x0
    0x201dd53: mov    rsi,rsp
    0x201dd56: mov    rdi,r15
    0x201dd59: call   1f09150 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x201dd5e: add    rsp,0x10
    0x201dd62: pop    rbx
    0x201dd63: pop    r12
    0x201dd65: pop    r13
    0x201dd67: pop    r14
    0x201dd69: pop    r15
    0x201dd6b: ret
    */
    xp2::unimplemented(0x201dc60);
}

// XP2 pending 0x201dd70
void Manager::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x201dd70: push   r14
    0x201dd72: push   rbx
    0x201dd73: push   rax
    0x201dd74: mov    ebx,esi
    0x201dd76: mov    r14,rdi
    0x201dd79: mov    rdi,QWORD PTR [r14+0x98]
    0x201dd80: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x201dd85: cmp    eax,ebx
    0x201dd87: jne    201ddd1
    0x201dd89: mov    rdi,QWORD PTR [r14+0x98]
    0x201dd90: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x201dd95: test   al,al
    0x201dd97: je     201ddd1
    0x201dd99: add    r14,0x178
    0x201dda0: mov    rdi,r14
    0x201dda3: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201dda8: mov    rbx,rax
    0x201ddab: mov    rdi,r14
    0x201ddae: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201ddb3: mov    r14,rax
    0x201ddb6: cmp    rbx,r14
    0x201ddb9: je     201ddd1
    0x201ddbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x201ddc0: mov    rdi,QWORD PTR [rbx]
    0x201ddc3: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x201ddc8: add    rbx,0x8
    0x201ddcc: cmp    r14,rbx
    0x201ddcf: jne    201ddc0
    0x201ddd1: add    rsp,0x8
    0x201ddd5: pop    rbx
    0x201ddd6: pop    r14
    0x201ddd8: ret
    */
    xp2::unimplemented(0x201dd70);
}

// XP2 pending 0x201dde0
void Manager::InitializePostLoad() {
    /* XP2 assembly
    0x201dde0: push   r15
    0x201dde2: push   r14
    0x201dde4: push   r12
    0x201dde6: push   rbx
    0x201dde7: sub    rsp,0x38
    0x201ddeb: mov    r14,rdi
    0x201ddee: mov    rdi,QWORD PTR [r14+0x98]
    0x201ddf5: test   rdi,rdi
    0x201ddf8: je     201e397
    0x201ddfe: lea    r15,[r14+0x1c0]
    0x201de05: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x201de0a: mov    rdx,QWORD PTR [rip+0x1b00497]        # 3b1e2a8 <GameCore::AI::CityManager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1b4e8b8>
    0x201de11: mov    rbx,rsp
    0x201de14: xor    ecx,ecx
    0x201de16: mov    rdi,rbx
    0x201de19: mov    rsi,rax
    0x201de1c: call   1e35a50 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CityManager&, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de21: mov    rdi,r15
    0x201de24: mov    rsi,rbx
    0x201de27: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201de2c: lea    r12,[r14+0x98]
    0x201de33: mov    rdi,rsp
    0x201de36: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201de3b: mov    rdi,QWORD PTR [r12]
    0x201de3f: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x201de44: test   al,al
    0x201de46: je     201de71
    0x201de48: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x201de4d: mov    rdx,QWORD PTR [rip+0x1af9a0c]        # 3b17860 <GameCore::Barbarian::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x12e7ee0>
    0x201de54: mov    rbx,rsp
    0x201de57: xor    ecx,ecx
    0x201de59: mov    rdi,rbx
    0x201de5c: mov    rsi,rax
    0x201de5f: call   1e89eb0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::Barbarian::Manager, GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::Barbarian::Manager&, void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de64: mov    rdi,r15
    0x201de67: mov    rsi,rbx
    0x201de6a: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201de6f: jmp    201dea5
    0x201de71: mov    rdi,QWORD PTR [r12]
    0x201de75: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x201de7a: test   al,al
    0x201de7c: je     201dead
    0x201de7e: call   1e42900 <GameCore::FreeCities::Manager::Edit()@plt>
    0x201de83: mov    rdx,QWORD PTR [rip+0x1aee6ee]        # 3b0c578 <GameCore::FreeCities::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x11be388>
    0x201de8a: mov    rbx,rsp
    0x201de8d: xor    ecx,ecx
    0x201de8f: mov    rdi,rbx
    0x201de92: mov    rsi,rax
    0x201de95: call   1f6a810 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::FreeCities::Manager, GameCore::FreeCities::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::FreeCities::Manager&, void (GameCore::FreeCities::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de9a: mov    rdi,r15
    0x201de9d: mov    rsi,rbx
    0x201dea0: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dea5: mov    rdi,rsp
    0x201dea8: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dead: mov    rdi,QWORD PTR [r12]
    0x201deb1: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201deb6: mov    rdx,QWORD PTR [rip+0x1af7253]        # 3b15110 <GameCore::AI::BehaviorTree::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1430310>
    0x201debd: mov    rbx,rsp
    0x201dec0: xor    ecx,ecx
    0x201dec2: mov    rdi,rbx
    0x201dec5: mov    rsi,rax
    0x201dec8: call   1f936c0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201decd: mov    rdi,r15
    0x201ded0: mov    rsi,rbx
    0x201ded3: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201ded8: mov    rdi,rsp
    0x201dedb: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dee0: mov    rdi,QWORD PTR [r12]
    0x201dee4: call   1ec35a0 <GameCore::Player::Instance::EditUnitPlanning()@plt>
    0x201dee9: mov    rdx,QWORD PTR [rip+0x1aeedb8]        # 3b0cca8 <GameCore::AI::Planning::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1953a28>
    0x201def0: mov    rbx,rsp
    0x201def3: xor    ecx,ecx
    0x201def5: mov    rdi,rbx
    0x201def8: mov    rsi,rax
    0x201defb: call   1e3d360 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Planning::Manager, GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager&, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df00: mov    rdi,r15
    0x201df03: mov    rsi,rbx
    0x201df06: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df0b: mov    rdi,rsp
    0x201df0e: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df13: mov    rdi,QWORD PTR [r12]
    0x201df17: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x201df1c: mov    rdx,QWORD PTR [rip+0x1b02985]        # 3b208a8 <GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ac1948>
    0x201df23: mov    rbx,rsp
    0x201df26: xor    ecx,ecx
    0x201df28: mov    rdi,rbx
    0x201df2b: mov    rsi,rax
    0x201df2e: call   1ec6420 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic&, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df33: mov    rdi,r15
    0x201df36: mov    rsi,rbx
    0x201df39: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df3e: mov    rdi,rsp
    0x201df41: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df46: mov    rdi,QWORD PTR [r12]
    0x201df4a: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x201df4f: mov    rdx,QWORD PTR [rip+0x1af716a]        # 3b150c0 <GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19a1730>
    0x201df56: mov    rbx,rsp
    0x201df59: xor    ecx,ecx
    0x201df5b: mov    rdi,rbx
    0x201df5e: mov    rsi,rax
    0x201df61: call   1ea2dc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious&, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df66: mov    rdi,r15
    0x201df69: mov    rsi,rbx
    0x201df6c: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df71: mov    rdi,rsp
    0x201df74: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df79: mov    rdi,QWORD PTR [r12]
    0x201df7d: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x201df82: mov    rdx,QWORD PTR [rip+0x1b00707]        # 3b1e690 <GameCore::AI::Targets::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19737e0>
    0x201df89: mov    rbx,rsp
    0x201df8c: xor    ecx,ecx
    0x201df8e: mov    rdi,rbx
    0x201df91: mov    rsi,rax
    0x201df94: call   1f74320 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Targets&, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df99: mov    rdi,r15
    0x201df9c: mov    rsi,rbx
    0x201df9f: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dfa4: mov    rdi,rsp
    0x201dfa7: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dfac: mov    rdi,QWORD PTR [r12]
    0x201dfb0: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x201dfb5: mov    rdx,QWORD PTR [rip+0x1af35a4]        # 3b11560 <GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19efdc0>
    0x201dfbc: mov    rbx,rsp
    0x201dfbf: xor    ecx,ecx
    0x201dfc1: mov    rdi,rbx
    0x201dfc4: mov    rsi,rax
    0x201dfc7: call   1ee33e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::GrandStrategic&, void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201dfcc: mov    rdi,r15
    0x201dfcf: mov    rsi,rbx
    0x201dfd2: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dfd7: mov    rdi,rsp
    0x201dfda: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dfdf: mov    rdi,QWORD PTR [r12]
    0x201dfe3: call   1e8f930 <GameCore::AI::Governors::Edit(GameCore::Player::IInstance*)@plt>
    0x201dfe8: mov    rdx,QWORD PTR [rip+0x1af6ea9]        # 3b14e98 <GameCore::AI::Governors::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19fdd78>
    0x201dfef: mov    rbx,rsp
    0x201dff2: xor    ecx,ecx
    0x201dff4: mov    rdi,rbx
    0x201dff7: mov    rsi,rax
    0x201dffa: call   1fb0dc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Governors, GameCore::AI::Governors, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Governors&, void (GameCore::AI::Governors::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201dfff: mov    rdi,r15
    0x201e002: mov    rsi,rbx
    0x201e005: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e00a: mov    rdi,rsp
    0x201e00d: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e012: mov    rdi,QWORD PTR [r12]
    0x201e016: call   1ed0390 <GameCore::Player::Instance::GetResearchAI()@plt>
    0x201e01b: mov    rdx,QWORD PTR [rip+0x1b015e6]        # 3b1f608 <GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1999b98>
    0x201e022: mov    rbx,rsp
    0x201e025: xor    ecx,ecx
    0x201e027: mov    rdi,rbx
    0x201e02a: mov    rsi,rax
    0x201e02d: call   1f20630 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research&, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e032: mov    rdi,r15
    0x201e035: mov    rsi,rbx
    0x201e038: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e03d: mov    rdi,rsp
    0x201e040: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e045: mov    rdi,QWORD PTR [r12]
    0x201e049: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x201e04e: mov    rdx,QWORD PTR [rip+0x1aefc0b]        # 3b0dc60 <GameCore::AI::Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1a681d0>
    0x201e055: mov    rbx,rsp
    0x201e058: xor    ecx,ecx
    0x201e05a: mov    rdi,rbx
    0x201e05d: mov    rsi,rax
    0x201e060: call   1f64960 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Economic, GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Economic&, void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e065: mov    rdi,r15
    0x201e068: mov    rsi,rbx
    0x201e06b: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e070: mov    rdi,rsp
    0x201e073: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e078: mov    rdi,QWORD PTR [r12]
    0x201e07c: call   1e48680 <GameCore::Player::Instance::GetEspionageAI()@plt>
    0x201e081: mov    rdx,QWORD PTR [rip+0x1afce88]        # 3b1af10 <GameCore::AI::Espionage::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1a68ed0>
    0x201e088: mov    rbx,rsp
    0x201e08b: xor    ecx,ecx
    0x201e08d: mov    rdi,rbx
    0x201e090: mov    rsi,rax
    0x201e093: call   1e3b4e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Espionage, GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Espionage&, void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e098: mov    rdi,r15
    0x201e09b: mov    rsi,rbx
    0x201e09e: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e0a3: mov    rdi,rsp
    0x201e0a6: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e0ab: mov    rdi,QWORD PTR [r12]
    0x201e0af: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e0b4: mov    rdx,QWORD PTR [rip+0x1af6f65]        # 3b15020 <GameCore::AI::Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19dfdf0>
    0x201e0bb: mov    rbx,rsp
    0x201e0be: xor    ecx,ecx
    0x201e0c0: mov    rdi,rbx
    0x201e0c3: mov    rsi,rax
    0x201e0c6: call   1f580b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e0cb: mov    rdi,r15
    0x201e0ce: mov    rsi,rbx
    0x201e0d1: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e0d6: mov    rdi,rsp
    0x201e0d9: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e0de: mov    rdi,QWORD PTR [r12]
    0x201e0e2: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x201e0e7: mov    rdx,QWORD PTR [rip+0x1af4f1a]        # 3b13008 <GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ae4088>
    0x201e0ee: mov    rbx,rsp
    0x201e0f1: xor    ecx,ecx
    0x201e0f3: mov    rdi,rbx
    0x201e0f6: mov    rsi,rax
    0x201e0f9: call   1e3bea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::CultureAi, GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CultureAi&, void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e0fe: mov    rdi,r15
    0x201e101: mov    rsi,rbx
    0x201e104: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e109: mov    rdi,rsp
    0x201e10c: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e111: mov    rdi,QWORD PTR [r12]
    0x201e115: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x201e11a: mov    rdx,QWORD PTR [rip+0x1b02837]        # 3b20958 <GameCore::AI::Military::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19d6c58>
    0x201e121: mov    rbx,rsp
    0x201e124: xor    ecx,ecx
    0x201e126: mov    rdi,rbx
    0x201e129: mov    rsi,rax
    0x201e12c: call   1e9f8d0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military&, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e131: mov    rdi,r15
    0x201e134: mov    rsi,rbx
    0x201e137: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e13c: mov    rdi,rsp
    0x201e13f: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e144: mov    rdi,QWORD PTR [r12]
    0x201e148: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e14d: mov    rdx,QWORD PTR [rip+0x1afb6b4]        # 3b19808 <GameCore::AI::Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19838c8>
    0x201e154: mov    rbx,rsp
    0x201e157: xor    ecx,ecx
    0x201e159: mov    rdi,rbx
    0x201e15c: mov    rsi,rax
    0x201e15f: call   1f5f970 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e164: mov    rdi,r15
    0x201e167: mov    rsi,rbx
    0x201e16a: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e16f: mov    rdi,rsp
    0x201e172: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e177: lea    r15,[r14+0x1d8]
    0x201e17e: mov    rdi,QWORD PTR [r14+0x98]
    0x201e185: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x201e18a: mov    rdx,QWORD PTR [rip+0x1af8787]        # 3b16918 <GameCore::AI::Targets::DoTurn(GameCore::AI::Control::ControlPriority)+0x196b9f8>
    0x201e191: mov    rbx,rsp
    0x201e194: xor    ecx,ecx
    0x201e196: mov    rdi,rbx
    0x201e199: mov    rsi,rax
    0x201e19c: call   1eed350 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Targets&, bool (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e1a1: mov    rdi,r15
    0x201e1a4: mov    rsi,rbx
    0x201e1a7: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e1ac: mov    rdi,rsp
    0x201e1af: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e1b4: mov    rdi,QWORD PTR [r12]
    0x201e1b8: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x201e1bd: mov    rdx,QWORD PTR [rip+0x1affaf4]        # 3b1dcb8 <GameCore::AI::CityManager::DoTurn(GameCore::AI::Control::ControlPriority)+0x1b4e228>
    0x201e1c4: mov    rbx,rsp
    0x201e1c7: xor    ecx,ecx
    0x201e1c9: mov    rdi,rbx
    0x201e1cc: mov    rsi,rax
    0x201e1cf: call   1e21c30 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager&, bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e1d4: mov    rdi,r15
    0x201e1d7: mov    rsi,rbx
    0x201e1da: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e1df: mov    rdi,rsp
    0x201e1e2: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e1e7: mov    rdi,QWORD PTR [r12]
    0x201e1eb: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201e1f0: mov    rdx,QWORD PTR [rip+0x1aede41]        # 3b0c038 <GameCore::AI::BehaviorTree::Manager::DoTurn(GameCore::AI::Control::ControlPriority)+0x1427198>
    0x201e1f7: mov    rbx,rsp
    0x201e1fa: xor    ecx,ecx
    0x201e1fc: mov    rdi,rbx
    0x201e1ff: mov    rsi,rax
    0x201e202: call   1fa7260 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e207: mov    rdi,r15
    0x201e20a: mov    rsi,rbx
    0x201e20d: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e212: mov    rdi,rsp
    0x201e215: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e21a: mov    rdi,QWORD PTR [r12]
    0x201e21e: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x201e223: mov    rdx,QWORD PTR [rip+0x1aeb136]        # 3b09360 <GameCore::AI::Religious::DoTurn(GameCore::AI::Control::ControlPriority)+0x1995480>
    0x201e22a: mov    rbx,rsp
    0x201e22d: xor    ecx,ecx
    0x201e22f: mov    rdi,rbx
    0x201e232: mov    rsi,rax
    0x201e235: call   1f9ee30 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious&, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e23a: mov    rdi,r15
    0x201e23d: mov    rsi,rbx
    0x201e240: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e245: mov    rdi,rsp
    0x201e248: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e24d: mov    rdi,QWORD PTR [r12]
    0x201e251: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e256: mov    rdx,QWORD PTR [rip+0x1af90ab]        # 3b17308 <GameCore::AI::Homeland::DoTurn(GameCore::AI::Control::ControlPriority)+0x19e1fd8>
    0x201e25d: mov    rbx,rsp
    0x201e260: xor    ecx,ecx
    0x201e262: mov    rdi,rbx
    0x201e265: mov    rsi,rax
    0x201e268: call   1e430a0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e26d: mov    rdi,r15
    0x201e270: mov    rsi,rbx
    0x201e273: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e278: mov    rdi,rsp
    0x201e27b: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e280: mov    rdi,QWORD PTR [r12]
    0x201e284: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e289: mov    rdx,QWORD PTR [rip+0x1b019e8]        # 3b1fc78 <GameCore::AI::Tactical::DoTurn(GameCore::AI::Control::ControlPriority)+0x1989d18>
    0x201e290: mov    rbx,rsp
    0x201e293: xor    ecx,ecx
    0x201e295: mov    rdi,rbx
    0x201e298: mov    rsi,rax
    0x201e29b: call   1f340c0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e2a0: mov    rdi,r15
    0x201e2a3: mov    rsi,rbx
    0x201e2a6: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e2ab: mov    rdi,rsp
    0x201e2ae: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e2b3: lea    r15,[r14+0x1f0]
    0x201e2ba: mov    rdi,QWORD PTR [r14+0x98]
    0x201e2c1: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e2c6: mov    rdx,QWORD PTR [rip+0x1b00f53]        # 3b1f220 <GameCore::AI::Homeland::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x19e9e90>
    0x201e2cd: mov    rbx,rsp
    0x201e2d0: xor    ecx,ecx
    0x201e2d2: mov    rdi,rbx
    0x201e2d5: mov    rsi,rax
    0x201e2d8: call   1f0fac0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e2dd: mov    rdi,r15
    0x201e2e0: mov    rsi,rbx
    0x201e2e3: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e2e8: mov    rdi,rsp
    0x201e2eb: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e2f0: mov    rdi,QWORD PTR [r12]
    0x201e2f4: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e2f9: mov    rdx,QWORD PTR [rip+0x1afa308]        # 3b18608 <GameCore::AI::Tactical::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x1982678>
    0x201e300: mov    rbx,rsp
    0x201e303: xor    ecx,ecx
    0x201e305: mov    rdi,rbx
    0x201e308: mov    rsi,rax
    0x201e30b: call   1fb8180 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e310: mov    rdi,r15
    0x201e313: mov    rsi,rbx
    0x201e316: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e31b: mov    rdi,rsp
    0x201e31e: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e323: mov    rdi,QWORD PTR [r12]
    0x201e327: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201e32c: mov    rdx,QWORD PTR [rip+0x1af52fd]        # 3b13630 <GameCore::AI::BehaviorTree::Manager::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x142e290>
    0x201e333: mov    rbx,rsp
    0x201e336: xor    ecx,ecx
    0x201e338: mov    rdi,rbx
    0x201e33b: mov    rsi,rax
    0x201e33e: call   1ece7b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e343: mov    rdi,r15
    0x201e346: mov    rsi,rbx
    0x201e349: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e34e: mov    rdi,rsp
    0x201e351: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e356: add    r14,0x178
    0x201e35d: mov    rdi,r14
    0x201e360: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201e365: mov    rbx,rax
    0x201e368: mov    rdi,r14
    0x201e36b: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201e370: mov    r14,rax
    0x201e373: cmp    rbx,r14
    0x201e376: je     201e397
    0x201e378: nop    DWORD PTR [rax+rax*1+0x0]
    0x201e380: mov    rdi,QWORD PTR [rbx]
    0x201e383: test   rdi,rdi
    0x201e386: je     201e38e
    0x201e388: mov    rax,QWORD PTR [rdi]
    0x201e38b: call   QWORD PTR [rax+0x10]
    0x201e38e: add    rbx,0x8
    0x201e392: cmp    r14,rbx
    0x201e395: jne    201e380
    0x201e397: add    rsp,0x38
    0x201e39b: pop    rbx
    0x201e39c: pop    r12
    0x201e39e: pop    r14
    0x201e3a0: pop    r15
    0x201e3a2: ret
    0x201e3a3: jmp    201e3f7
    0x201e3a5: jmp    201e3f7
    0x201e3a7: jmp    201e3ab
    0x201e3a9: jmp    201e3ab
    0x201e3ab: mov    rbx,rax
    0x201e3ae: mov    rdi,rsp
    0x201e3b1: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e3b6: mov    rdi,rbx
    0x201e3b9: call   1f76d40 <_Unwind_Resume@plt>
    0x201e3be: jmp    201e3c8
    0x201e3c0: jmp    201e3c8
    0x201e3c2: jmp    201e3c8
    0x201e3c4: jmp    201e3c8
    0x201e3c6: jmp    201e3c8
    0x201e3c8: mov    rbx,rax
    0x201e3cb: mov    rdi,rsp
    0x201e3ce: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e3d3: mov    rdi,rbx
    0x201e3d6: call   1f76d40 <_Unwind_Resume@plt>
    0x201e3db: jmp    201e3f7
    0x201e3dd: jmp    201e3f7
    0x201e3df: jmp    201e3f7
    0x201e3e1: jmp    201e3f7
    0x201e3e3: jmp    201e3f7
    0x201e3e5: jmp    201e3f7
    0x201e3e7: jmp    201e3f7
    0x201e3e9: jmp    201e3f7
    0x201e3eb: jmp    201e3f7
    0x201e3ed: jmp    201e3f7
    0x201e3ef: jmp    201e3f7
    0x201e3f1: jmp    201e3f7
    0x201e3f3: jmp    201e3f7
    0x201e3f5: jmp    201e3f7
    0x201e3f7: mov    rbx,rax
    0x201e3fa: mov    rdi,rsp
    0x201e3fd: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e402: mov    rdi,rbx
    0x201e405: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x201dde0);
}

// XP2 pending 0x201e410
GameCore::AI::Control::Instance * Manager::CreateController(GameCore::AI::Control::Callbacks * functionoid) {
    /* XP2 assembly
    0x201e410: push   rbp
    0x201e411: push   r14
    0x201e413: push   rbx
    0x201e414: sub    rsp,0x10
    0x201e418: mov    r14,rsi
    0x201e41b: mov    rbx,rdi
    0x201e41e: cmp    BYTE PTR [rbx+0xc8],0x0
    0x201e425: je     201e46a
    0x201e427: add    rbx,0x118
    0x201e42e: lea    rsi,[rsp+0x8]
    0x201e433: mov    rdi,rbx
    0x201e436: call   1f4c130 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Add(GameCore::AI::Control::Instance**)@plt>
    0x201e43b: mov    ebp,eax
    0x201e43d: mov    rdi,QWORD PTR [rsp+0x8]
    0x201e442: mov    esi,ebp
    0x201e444: mov    rdx,r14
    0x201e447: call   1e8be50 <GameCore::AI::Control::Instance::Initialize(unsigned int, GameCore::AI::Control::Callbacks*)@plt>
    0x201e44c: test   al,al
    0x201e44e: jne    201e463
    0x201e450: mov    rdi,rbx
    0x201e453: mov    esi,ebp
    0x201e455: call   1f835b0 <RecycledIDContainer<GameCore::AI::Control::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x201e45a: mov    QWORD PTR [rsp+0x8],0x0
    0x201e463: mov    rax,QWORD PTR [rsp+0x8]
    0x201e468: jmp    201e46c
    0x201e46a: xor    eax,eax
    0x201e46c: add    rsp,0x10
    0x201e470: pop    rbx
    0x201e471: pop    r14
    0x201e473: pop    rbp
    0x201e474: ret
    */
    xp2::unimplemented(0x201e410);
}

// XP2 pending 0x201f040
void Manager::SubmitContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x201f040: push   r15
    0x201f042: push   r14
    0x201f044: push   rbx
    0x201f045: sub    rsp,0x10
    0x201f049: mov    rbx,rsi
    0x201f04c: mov    r14,rdi
    0x201f04f: xor    esi,esi
    0x201f051: mov    rdi,rbx
    0x201f054: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x201f059: test   al,al
    0x201f05b: je     201f0d2
    0x201f05d: mov    rdi,rbx
    0x201f060: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x201f065: mov    rdi,rax
    0x201f068: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x201f06d: cmp    eax,0x1
    0x201f070: jg     201f0d2
    0x201f072: mov    rdi,rbx
    0x201f075: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x201f07a: mov    rdi,rax
    0x201f07d: call   1e1ec60 <GameCore::AI::Control::Contract::SubmitContract()@plt>
    0x201f082: lea    r15,[r14+0x178]
    0x201f089: mov    rdi,rbx
    0x201f08c: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x201f091: mov    QWORD PTR [rsp+0x8],rax
    0x201f096: lea    rsi,[rsp+0x8]
    0x201f09b: mov    rdi,r15
    0x201f09e: call   1ead760 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Contract*&&)@plt>
    0x201f0a3: mov    rdi,QWORD PTR [r14+0x98]
    0x201f0aa: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x201f0af: lea    rdi,[rax+0x270]
    0x201f0b6: mov    rsi,rbx
    0x201f0b9: call   1f1bcf0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Dispatch(GameCore::AI::Control::Handle&)@plt>
    0x201f0be: test   al,al
    0x201f0c0: je     201f0d2
    0x201f0c2: mov    rdi,rbx
    0x201f0c5: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x201f0ca: mov    rdi,rax
    0x201f0cd: call   1ebd900 <GameCore::AI::Control::Contract::MarkContractAccepted()@plt>
    0x201f0d2: add    rsp,0x10
    0x201f0d6: pop    rbx
    0x201f0d7: pop    r14
    0x201f0d9: pop    r15
    0x201f0db: ret
    */
    xp2::unimplemented(0x201f040);
}

// XP2 pending 0x201f0e0
void Manager::DirectlyAddContract(GameCore::AI::Control::Contract * contract) {
    /* XP2 assembly
    0x201f0e0: push   rax
    0x201f0e1: mov    QWORD PTR [rsp],rsi
    0x201f0e5: test   rsi,rsi
    0x201f0e8: je     201f0f9
    0x201f0ea: add    rdi,0x178
    0x201f0f1: mov    rsi,rsp
    0x201f0f4: call   1f717a0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Contract* const&)@plt>
    0x201f0f9: pop    rax
    0x201f0fa: ret
    */
    xp2::unimplemented(0x201f0e0);
}

// XP2 pending 0x201f100
void Manager::RemoveContract(GameCore::IDType id) {
    /* XP2 assembly
    0x201f100: push   rbp
    0x201f101: push   r14
    0x201f103: push   rbx
    0x201f104: mov    r14d,esi
    0x201f107: mov    rbx,rdi
    0x201f10a: add    rbx,0x178
    0x201f111: mov    rdi,rbx
    0x201f114: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f119: mov    rbp,rax
    0x201f11c: mov    rdi,rbx
    0x201f11f: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f124: mov    rdi,rbp
    0x201f127: mov    rsi,rax
    0x201f12a: mov    edx,r14d
    0x201f12d: call   201f150 <GameCore::AI::Control::Contract** std::__1::remove_if<GameCore::AI::Control::Contract**, GameCore::AI::Control::Manager::RemoveContract(unsigned int)::$_2>(GameCore::AI::Control::Contract**, GameCore::AI::Control::Contract**, GameCore::AI::Control::Manager::RemoveContract(unsigned int)::$_2)>
    0x201f132: mov    rdi,rbx
    0x201f135: mov    rsi,rax
    0x201f138: pop    rbx
    0x201f139: pop    r14
    0x201f13b: pop    rbp
    0x201f13c: jmp    1f2edc0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Contract**)@plt>
    */
    xp2::unimplemented(0x201f100);
}

// XP2 pending 0x201f1e0
GameCore::AI::Control::Contract * Manager::FindContract(GameCore::IDType id) {
    /* XP2 assembly
    0x201f1e0: push   rbp
    0x201f1e1: push   r15
    0x201f1e3: push   r14
    0x201f1e5: push   rbx
    0x201f1e6: push   rax
    0x201f1e7: mov    r15d,esi
    0x201f1ea: mov    rbp,rdi
    0x201f1ed: add    rbp,0x178
    0x201f1f4: mov    rdi,rbp
    0x201f1f7: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f1fc: mov    rbx,rax
    0x201f1ff: mov    rdi,rbp
    0x201f202: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f207: mov    rbp,rax
    0x201f20a: xor    r14d,r14d
    0x201f20d: cmp    rbx,rbp
    0x201f210: je     201f240
    0x201f212: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201f220: mov    rdi,QWORD PTR [rbx]
    0x201f223: test   rdi,rdi
    0x201f226: je     201f232
    0x201f228: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x201f22d: cmp    eax,r15d
    0x201f230: je     201f23d
    0x201f232: add    rbx,0x8
    0x201f236: cmp    rbp,rbx
    0x201f239: jne    201f220
    0x201f23b: jmp    201f240
    0x201f23d: mov    r14,QWORD PTR [rbx]
    0x201f240: mov    rax,r14
    0x201f243: add    rsp,0x8
    0x201f247: pop    rbx
    0x201f248: pop    r14
    0x201f24a: pop    r15
    0x201f24c: pop    rbp
    0x201f24d: ret
    */
    xp2::unimplemented(0x201f1e0);
}

// XP2 pending 0x201f250
bool Manager::CheckContract(GameCore::IDType id) const {
    /* XP2 assembly
    0x201f250: push   rbp
    0x201f251: push   r14
    0x201f253: push   rbx
    0x201f254: mov    r14d,esi
    0x201f257: mov    rbp,rdi
    0x201f25a: add    rbp,0x178
    0x201f261: mov    rdi,rbp
    0x201f264: call   1ec62b0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x201f269: mov    rbx,rax
    0x201f26c: mov    rdi,rbp
    0x201f26f: call   1e07950 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x201f274: mov    rbp,rax
    0x201f277: cmp    rbx,rbp
    0x201f27a: je     201f29b
    0x201f27c: nop    DWORD PTR [rax+0x0]
    0x201f280: mov    rdi,QWORD PTR [rbx]
    0x201f283: test   rdi,rdi
    0x201f286: je     201f292
    0x201f288: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x201f28d: cmp    eax,r14d
    0x201f290: je     201f29f
    0x201f292: add    rbx,0x8
    0x201f296: cmp    rbp,rbx
    0x201f299: jne    201f280
    0x201f29b: xor    eax,eax
    0x201f29d: jmp    201f2a1
    0x201f29f: mov    al,0x1
    0x201f2a1: pop    rbx
    0x201f2a2: pop    r14
    0x201f2a4: pop    rbp
    0x201f2a5: ret
    */
    xp2::unimplemented(0x201f250);
}

// XP2 pending 0x201f3a0
void Manager::GetMyCities(GameCore::IDType id, GameCore::IdList & cityList) const {
    /* XP2 assembly
    0x201f3a0: push   rbp
    0x201f3a1: push   r15
    0x201f3a3: push   r14
    0x201f3a5: push   r12
    0x201f3a7: push   rbx
    0x201f3a8: sub    rsp,0x10
    0x201f3ac: mov    r14,rdx
    0x201f3af: mov    r15d,esi
    0x201f3b2: mov    rbx,rdi
    0x201f3b5: mov    rdi,r14
    0x201f3b8: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201f3bd: mov    rdi,QWORD PTR [rbx+0x98]
    0x201f3c4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x201f3c9: mov    rbx,rax
    0x201f3cc: mov    rdi,rbx
    0x201f3cf: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x201f3d4: mov    QWORD PTR [rsp+0x8],rax
    0x201f3d9: mov    rdi,rbx
    0x201f3dc: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x201f3e1: mov    QWORD PTR [rsp],rax
    0x201f3e5: lea    rdi,[rsp+0x8]
    0x201f3ea: mov    rsi,rsp
    0x201f3ed: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x201f3f2: test   al,al
    0x201f3f4: je     201f456
    0x201f3f6: lea    rbp,[rsp+0x8]
    0x201f3fb: mov    r12,rsp
    0x201f3fe: xchg   ax,ax
    0x201f400: mov    rdi,rbp
    0x201f403: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x201f408: mov    rdi,rax
    0x201f40b: call   1ef4380 <GameCore::City::Instance::GetAiController() const@plt>
    0x201f410: cmp    eax,r15d
    0x201f413: jne    201f433
    0x201f415: mov    rdi,rbp
    0x201f418: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x201f41d: mov    rdi,rax
    0x201f420: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x201f425: mov    DWORD PTR [rsp],eax
    0x201f428: mov    rdi,r14
    0x201f42b: mov    rsi,r12
    0x201f42e: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x201f433: mov    rdi,rbp
    0x201f436: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x201f43b: mov    rdi,rbx
    0x201f43e: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x201f443: mov    QWORD PTR [rsp],rax
    0x201f447: mov    rdi,rbp
    0x201f44a: mov    rsi,r12
    0x201f44d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x201f452: test   al,al
    0x201f454: jne    201f400
    0x201f456: add    rsp,0x10
    0x201f45a: pop    rbx
    0x201f45b: pop    r12
    0x201f45d: pop    r14
    0x201f45f: pop    r15
    0x201f461: pop    rbp
    0x201f462: ret
    */
    xp2::unimplemented(0x201f3a0);
}

// XP2 pending 0x201f470
void Manager::RecruitUnits(GameCore::AI::Control::ControlPriority priority, GameCore::IDType id, GameCore::AI::Control::UnitEvaluator * evaluator, int value, bool overrideLocks) const {
    /* XP2 assembly
    0x201f470: push   rbp
    0x201f471: push   r15
    0x201f473: push   r14
    0x201f475: push   r13
    0x201f477: push   r12
    0x201f479: push   rbx
    0x201f47a: sub    rsp,0x98
    0x201f481: mov    r12,rcx
    0x201f484: mov    r13d,edx
    0x201f487: mov    rbx,rdi
    0x201f48a: test   r12,r12
    0x201f48d: je     201f8ba
    0x201f493: mov    DWORD PTR [rsp+0xc],r9d
    0x201f498: mov    DWORD PTR [rsp+0x10],esi
    0x201f49c: mov    DWORD PTR [rsp+0x14],r8d
    0x201f4a1: lea    rdi,[rsp+0x30]
    0x201f4a6: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201f4ab: mov    QWORD PTR [rsp+0x48],rbx
    0x201f4b0: mov    rdi,QWORD PTR [rbx+0x98]
    0x201f4b7: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x201f4bc: mov    r14,rax
    0x201f4bf: mov    rdi,r14
    0x201f4c2: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x201f4c7: mov    QWORD PTR [rsp+0x68],rax
    0x201f4cc: lea    rbp,[rsp+0x68]
    0x201f4d1: lea    rbx,[rsp+0x18]
    0x201f4d6: lea    r15,[rsp+0x30]
    0x201f4db: jmp    201f4e8
    0x201f4dd: nop    DWORD PTR [rax]
    0x201f4e0: mov    rdi,rbp
    0x201f4e3: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x201f4e8: mov    rdi,r14
    0x201f4eb: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x201f4f0: mov    QWORD PTR [rsp+0x18],rax
    0x201f4f5: mov    rdi,rbp
    0x201f4f8: mov    rsi,rbx
    0x201f4fb: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x201f500: test   al,al
    0x201f502: je     201f55b
    0x201f504: mov    rdi,rbp
    0x201f507: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201f50c: mov    rdi,rax
    0x201f50f: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x201f514: cmp    eax,0xffffffff
    0x201f517: jne    201f4e0
    0x201f519: mov    rdi,rbp
    0x201f51c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201f521: mov    rdi,rax
    0x201f524: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x201f529: test   al,al
    0x201f52b: jne    201f4e0
    0x201f52d: mov    rdi,rbp
    0x201f530: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x201f535: mov    rdi,rax
    0x201f538: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x201f53d: test   al,al
    0x201f53f: jne    201f4e0
    0x201f541: mov    rdi,rbp
    0x201f544: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x201f549: mov    QWORD PTR [rsp+0x18],rax
    0x201f54e: mov    rdi,r15
    0x201f551: mov    rsi,rbx
    0x201f554: call   1f56bb0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance*&&)@plt>
    0x201f559: jmp    201f4e0
    0x201f55b: lea    rdi,[rsp+0x68]
    0x201f560: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x201f565: lea    rdi,[rsp+0x68]
    0x201f56a: call   1ebccf0 <GameCore::Unit::Commands::ExitFormation::MakeRequests(GameCore::Unit::Commands::Request*)@plt>
    0x201f56f: mov    rax,QWORD PTR [r12]
    0x201f573: lea    rsi,[rsp+0x30]
    0x201f578: mov    rdi,r12
    0x201f57b: call   QWORD PTR [rax]
    0x201f57d: mov    QWORD PTR [rsp+0x90],r12
    0x201f585: test   al,al
    0x201f587: je     201f6b0
    0x201f58d: lea    rbx,[rsp+0x30]
    0x201f592: mov    rdi,rbx
    0x201f595: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f59a: mov    r15,rax
    0x201f59d: mov    rdi,rbx
    0x201f5a0: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f5a5: mov    QWORD PTR [rsp+0x88],rax
    0x201f5ad: cmp    r15,rax
    0x201f5b0: je     201f6b0
    0x201f5b6: mov    DWORD PTR [rsp+0x8],r13d
    0x201f5bb: mov    r12,QWORD PTR [r15]
    0x201f5be: mov    rdi,r12
    0x201f5c1: mov    esi,r13d
    0x201f5c4: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x201f5c9: mov    rdi,r12
    0x201f5cc: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x201f5d1: mov    rdi,rax
    0x201f5d4: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x201f5d9: cmp    eax,0x2
    0x201f5dc: jb     201f699
    0x201f5e2: mov    rdi,r12
    0x201f5e5: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x201f5ea: mov    rdi,rax
    0x201f5ed: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x201f5f2: mov    rbx,rax
    0x201f5f5: mov    rdi,rbx
    0x201f5f8: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x201f5fd: mov    r13,rax
    0x201f600: mov    rdi,rbx
    0x201f603: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x201f608: mov    rbp,rax
    0x201f60b: cmp    r13,rbp
    0x201f60e: je     201f699
    0x201f614: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201f620: mov    ebx,DWORD PTR [r13+0x0]
    0x201f624: mov    rdi,r12
    0x201f627: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x201f62c: cmp    ebx,eax
    0x201f62e: je     201f690
    0x201f630: mov    rdi,r14
    0x201f633: mov    esi,ebx
    0x201f635: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x201f63a: test   rax,rax
    0x201f63d: je     201f690
    0x201f63f: mov    rdi,rax
    0x201f642: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x201f647: cmp    eax,0xffffffff
    0x201f64a: je     201f690
    0x201f64c: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x201f651: mov    rbx,QWORD PTR [rax]
    0x201f654: xor    ecx,ecx
    0x201f656: xor    r8d,r8d
    0x201f659: mov    rdi,rax
    0x201f65c: mov    rsi,r12
    0x201f65f: lea    rdx,[rsp+0x68]
    0x201f664: call   QWORD PTR [rbx+0x50]
    0x201f667: test   al,al
    0x201f669: je     201f690
    0x201f66b: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x201f670: mov    rcx,QWORD PTR [rax]
    0x201f673: mov    rdi,rax
    0x201f676: mov    rsi,r12
    0x201f679: lea    rdx,[rsp+0x68]
    0x201f67e: call   QWORD PTR [rcx+0x60]
    0x201f681: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201f690: add    r13,0x4
    0x201f694: cmp    rbp,r13
    0x201f697: jne    201f620
    0x201f699: add    r15,0x8
    0x201f69d: cmp    r15,QWORD PTR [rsp+0x88]
    0x201f6a5: mov    r13d,DWORD PTR [rsp+0x8]
    0x201f6aa: jne    201f5bb
    0x201f6b0: mov    r12,QWORD PTR [rsp+0x90]
    0x201f6b8: mov    rax,QWORD PTR [r12]
    0x201f6bc: mov    rdi,r12
    0x201f6bf: call   QWORD PTR [rax+0x8]
    0x201f6c2: test   al,al
    0x201f6c4: jne    201f8a6
    0x201f6ca: lea    rdi,[rsp+0x18]
    0x201f6cf: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x201f6d4: lea    rdi,[rsp+0x18]
    0x201f6d9: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201f6de: lea    rdi,[rsp+0x30]
    0x201f6e3: call   1ed3450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x201f6e8: mov    rax,QWORD PTR [rsp+0x48]
    0x201f6ed: mov    rdi,QWORD PTR [rax+0x98]
    0x201f6f4: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x201f6f9: lea    rsi,[rax+0x1c8]
    0x201f700: movzx  r8d,BYTE PTR [rsp+0xc]
    0x201f706: lea    rdi,[rsp+0x50]
    0x201f70b: mov    edx,DWORD PTR [rsp+0x10]
    0x201f70f: mov    ecx,DWORD PTR [rsp+0x14]
    0x201f713: mov    r9d,r13d
    0x201f716: call   1f7e3d0 <GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > > >::Dispatch(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)@plt>
    0x201f71b: lea    rdi,[rsp+0x18]
    0x201f720: lea    rsi,[rsp+0x50]
    0x201f725: call   1e97d60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x201f72a: lea    rdi,[rsp+0x50]
    0x201f72f: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f734: lea    rbx,[rsp+0x18]
    0x201f739: mov    rdi,rbx
    0x201f73c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f741: mov    rbp,rax
    0x201f744: mov    rdi,rbx
    0x201f747: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f74c: mov    rdi,rbp
    0x201f74f: mov    rsi,rax
    0x201f752: call   1ed6f90 <void ASL::StdLib::Sort::sort<unsigned int*>(unsigned int*, unsigned int*)@plt>
    0x201f757: lea    rbp,[rsp+0x18]
    0x201f75c: mov    rdi,rbp
    0x201f75f: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f764: mov    rbx,rax
    0x201f767: mov    rdi,rbp
    0x201f76a: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f76f: cmp    rbx,rax
    0x201f772: je     201f7f1
    0x201f774: lea    rbp,[rsp+0x18]
    0x201f779: lea    r14,[rsp+0x30]
    0x201f77e: lea    r15,[rsp+0x50]
    0x201f783: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x201f790: mov    rax,QWORD PTR [rsp+0x48]
    0x201f795: mov    rdi,QWORD PTR [rax+0x98]
    0x201f79c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x201f7a1: mov    esi,DWORD PTR [rbx]
    0x201f7a3: mov    rdi,rax
    0x201f7a6: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x201f7ab: mov    QWORD PTR [rsp+0x50],rax
    0x201f7b0: test   rax,rax
    0x201f7b3: je     201f7e0
    0x201f7b5: mov    rdi,rax
    0x201f7b8: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x201f7bd: test   al,al
    0x201f7bf: jne    201f7e0
    0x201f7c1: mov    rdi,QWORD PTR [rsp+0x50]
    0x201f7c6: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x201f7cb: test   al,al
    0x201f7cd: jne    201f7e0
    0x201f7cf: mov    rdi,r14
    0x201f7d2: mov    rsi,r15
    0x201f7d5: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x201f7da: nop    WORD PTR [rax+rax*1+0x0]
    0x201f7e0: add    rbx,0x4
    0x201f7e4: mov    rdi,rbp
    0x201f7e7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f7ec: cmp    rbx,rax
    0x201f7ef: jne    201f790
    0x201f7f1: lea    rdi,[rsp+0x30]
    0x201f7f6: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x201f7fb: test   eax,eax
    0x201f7fd: je     201f89c
    0x201f803: mov    rax,QWORD PTR [r12]
    0x201f807: lea    rsi,[rsp+0x30]
    0x201f80c: mov    rdi,r12
    0x201f80f: call   QWORD PTR [rax]
    0x201f811: test   al,al
    0x201f813: je     201f89c
    0x201f819: lea    rbp,[rsp+0x30]
    0x201f81e: mov    rdi,rbp
    0x201f821: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201f826: mov    rbx,rax
    0x201f829: mov    rdi,rbp
    0x201f82c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201f831: mov    r15,rax
    0x201f834: cmp    rbx,r15
    0x201f837: je     201f89c
    0x201f839: lea    r14,[rsp+0x68]
    0x201f83e: mov    rbp,QWORD PTR [rbx]
    0x201f841: mov    rdi,rbp
    0x201f844: mov    esi,r13d
    0x201f847: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x201f84c: mov    rdi,rbp
    0x201f84f: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x201f854: mov    rdi,rax
    0x201f857: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x201f85c: cmp    eax,0x2
    0x201f85f: jb     201f893
    0x201f861: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x201f866: mov    r9,QWORD PTR [rax]
    0x201f869: xor    ecx,ecx
    0x201f86b: xor    r8d,r8d
    0x201f86e: mov    rdi,rax
    0x201f871: mov    rsi,rbp
    0x201f874: mov    rdx,r14
    0x201f877: call   QWORD PTR [r9+0x50]
    0x201f87b: test   al,al
    0x201f87d: je     201f893
    0x201f87f: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x201f884: mov    rcx,QWORD PTR [rax]
    0x201f887: mov    rdi,rax
    0x201f88a: mov    rsi,rbp
    0x201f88d: mov    rdx,r14
    0x201f890: call   QWORD PTR [rcx+0x60]
    0x201f893: add    rbx,0x8
    0x201f897: cmp    r15,rbx
    0x201f89a: jne    201f83e
    0x201f89c: lea    rdi,[rsp+0x18]
    0x201f8a1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f8a6: lea    rdi,[rsp+0x68]
    0x201f8ab: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x201f8b0: lea    rdi,[rsp+0x30]
    0x201f8b5: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f8ba: add    rsp,0x98
    0x201f8c1: pop    rbx
    0x201f8c2: pop    r12
    0x201f8c4: pop    r13
    0x201f8c6: pop    r14
    0x201f8c8: pop    r15
    0x201f8ca: pop    rbp
    0x201f8cb: ret
    0x201f8cc: mov    rbx,rax
    0x201f8cf: lea    rdi,[rsp+0x50]
    0x201f8d4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f8d9: jmp    201f903
    0x201f8db: jmp    201f900
    0x201f8dd: mov    rbx,rax
    0x201f8e0: jmp    201f90d
    0x201f8e2: jmp    201f900
    0x201f8e4: jmp    201f91b
    0x201f8e6: mov    rbx,rax
    0x201f8e9: jmp    201f90d
    0x201f8eb: jmp    201f91b
    0x201f8ed: jmp    201f900
    0x201f8ef: mov    rbx,rax
    0x201f8f2: jmp    201f90d
    0x201f8f4: jmp    201f91b
    0x201f8f6: mov    rbx,rax
    0x201f8f9: jmp    201f90d
    0x201f8fb: mov    rbx,rax
    0x201f8fe: jmp    201f90d
    0x201f900: mov    rbx,rax
    0x201f903: lea    rdi,[rsp+0x18]
    0x201f908: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f90d: lea    rdi,[rsp+0x68]
    0x201f912: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x201f917: jmp    201f91e
    0x201f919: jmp    201f91b
    0x201f91b: mov    rbx,rax
    0x201f91e: lea    rdi,[rsp+0x30]
    0x201f923: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x201f928: mov    rdi,rbx
    0x201f92b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x201f470);
}

// XP2 pending 0x201f930
void Manager::AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const {
    /* XP2 assembly
    0x201f930: push   rbp
    0x201f931: push   r14
    0x201f933: push   rbx
    0x201f934: sub    rsp,0x10
    0x201f938: mov    r14d,edx
    0x201f93b: mov    ebp,esi
    0x201f93d: mov    rdi,QWORD PTR [rdi+0x98]
    0x201f944: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x201f949: lea    rbx,[rsp+0x8]
    0x201f94e: mov    ecx,0x2
    0x201f953: mov    rdi,rbx
    0x201f956: mov    esi,eax
    0x201f958: mov    edx,ebp
    0x201f95a: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x201f95f: mov    rdi,rbx
    0x201f962: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x201f967: test   rax,rax
    0x201f96a: je     201f977
    0x201f96c: mov    rdi,rax
    0x201f96f: mov    esi,r14d
    0x201f972: call   1f67800 <GameCore::City::Instance::SetAiController(unsigned int)@plt>
    0x201f977: add    rsp,0x10
    0x201f97b: pop    rbx
    0x201f97c: pop    r14
    0x201f97e: pop    rbp
    0x201f97f: ret
    */
    xp2::unimplemented(0x201f930);
}

} // namespace xp2::GameCore::AI::Control

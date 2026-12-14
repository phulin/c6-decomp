#include "xp2/GameCore/AI/Economic.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20a3110
void Economic::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x20a3110: push   r15
    0x20a3112: push   r14
    0x20a3114: push   rbx
    0x20a3115: sub    rsp,0x10
    0x20a3119: mov    rbx,rsi
    0x20a311c: mov    r14,rdi
    0x20a311f: mov    DWORD PTR [rsp+0xc],0x4
    0x20a3127: lea    rsi,[rsp+0xc]
    0x20a312c: mov    rdi,rbx
    0x20a312f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x20a3134: mov    rdi,QWORD PTR [r14+0xa0]
    0x20a313b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a3140: mov    DWORD PTR [rsp+0x8],eax
    0x20a3144: lea    rsi,[rsp+0x8]
    0x20a3149: mov    rdi,rbx
    0x20a314c: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x20a3151: lea    rsi,[r14+0x118]
    0x20a3158: mov    rdi,rbx
    0x20a315b: call   1ed9560 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic> const&)@plt>
    0x20a3160: lea    rsi,[r14+0x130]
    0x20a3167: mov    rdi,rbx
    0x20a316a: call   1ed9560 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic> const&)@plt>
    0x20a316f: lea    rsi,[r14+0x148]
    0x20a3176: mov    rdi,rbx
    0x20a3179: call   1ed9560 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic> const&)@plt>
    0x20a317e: lea    rsi,[r14+0x160]
    0x20a3185: mov    rdi,rbx
    0x20a3188: call   1ed9560 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic> const&)@plt>
    0x20a318d: lea    rsi,[r14+0x178]
    0x20a3194: mov    rdi,rbx
    0x20a3197: call   1ed9560 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic> const&)@plt>
    0x20a319c: lea    rsi,[r14+0x190]
    0x20a31a3: mov    rdi,rbx
    0x20a31a6: call   1ed9560 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic> const&)@plt>
    0x20a31ab: lea    rsi,[r14+0x1a8]
    0x20a31b2: mov    rdi,rbx
    0x20a31b5: call   1e5d330 <Serialization::OStream& operator<< <int, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Economic> const&)@plt>
    0x20a31ba: lea    rsi,[r14+0x1c0]
    0x20a31c1: mov    rdi,rbx
    0x20a31c4: call   1e5d330 <Serialization::OStream& operator<< <int, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Economic> const&)@plt>
    0x20a31c9: lea    rsi,[r14+0x1d8]
    0x20a31d0: mov    rdi,rbx
    0x20a31d3: call   1f960c0 <Serialization::OStream& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic> const&)@plt>
    0x20a31d8: lea    rsi,[r14+0x228]
    0x20a31df: mov    rdi,rbx
    0x20a31e2: call   1f35cc0 <Serialization::OStream& operator<< <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic> const&)@plt>
    0x20a31e7: lea    rdi,[r14+0x210]
    0x20a31ee: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x20a31f3: mov    r15,rax
    0x20a31f6: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20a31fb: mov    rdi,rbx
    0x20a31fe: mov    rsi,r15
    0x20a3201: mov    rdx,rax
    0x20a3204: call   1f98670 <bool Serialization::WriteIndexHashArray<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, FixedPointT<8u> const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x20a3209: lea    rsi,[r14+0x270]
    0x20a3210: mov    rdi,rbx
    0x20a3213: call   1e0e660 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic> const&)@plt>
    0x20a3218: lea    rsi,[r14+0x298]
    0x20a321f: mov    rdi,rbx
    0x20a3222: call   1eb9850 <Serialization::OStream& operator<< <GameCore::AI::Trade::Player, GameCore::AI::Economic>(Serialization::OStream&, FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic> const&)@plt>
    0x20a3227: add    rsp,0x10
    0x20a322b: pop    rbx
    0x20a322c: pop    r14
    0x20a322e: pop    r15
    0x20a3230: ret
    */
    xp2::unimplemented(0x20a3110);
}

// XP2 pending 0x20a3260
void Economic::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x20a3260: push   rbp
    0x20a3261: push   r15
    0x20a3263: push   r14
    0x20a3265: push   r13
    0x20a3267: push   r12
    0x20a3269: push   rbx
    0x20a326a: sub    rsp,0x18
    0x20a326e: mov    r14,rsi
    0x20a3271: mov    rbx,rdi
    0x20a3274: lea    rsi,[rsp+0xc]
    0x20a3279: mov    rdi,r14
    0x20a327c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x20a3281: lea    rsi,[rsp+0x14]
    0x20a3286: mov    rdi,r14
    0x20a3289: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x20a328e: lea    rsi,[rbx+0x118]
    0x20a3295: mov    rdi,r14
    0x20a3298: call   1e9ec40 <Serialization::IStream& operator>><FixedPointT<8u>, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>&)@plt>
    0x20a329d: lea    rsi,[rbx+0x130]
    0x20a32a4: mov    rdi,r14
    0x20a32a7: call   1e9ec40 <Serialization::IStream& operator>><FixedPointT<8u>, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>&)@plt>
    0x20a32ac: lea    rdi,[rbx+0x148]
    0x20a32b3: call   1f92f30 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::edit()@plt>
    0x20a32b8: mov    r15,rax
    0x20a32bb: mov    ebp,DWORD PTR [rsp+0xc]
    0x20a32bf: mov    DWORD PTR [rsp+0x8],0x2
    0x20a32c7: lea    r12,[rsp+0x10]
    0x20a32cc: xor    esi,esi
    0x20a32ce: mov    rdi,r12
    0x20a32d1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a32d6: lea    rcx,[rsp+0x8]
    0x20a32db: mov    rdi,r14
    0x20a32de: mov    rsi,r15
    0x20a32e1: mov    edx,ebp
    0x20a32e3: mov    r8,r12
    0x20a32e6: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x20a32eb: lea    rdi,[rbx+0x160]
    0x20a32f2: call   1f92f30 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::edit()@plt>
    0x20a32f7: mov    rbp,rax
    0x20a32fa: mov    r15d,DWORD PTR [rsp+0xc]
    0x20a32ff: mov    DWORD PTR [rsp+0x8],0x2
    0x20a3307: lea    r12,[rsp+0x10]
    0x20a330c: xor    esi,esi
    0x20a330e: mov    rdi,r12
    0x20a3311: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3316: lea    rcx,[rsp+0x8]
    0x20a331b: mov    rdi,r14
    0x20a331e: mov    rsi,rbp
    0x20a3321: mov    edx,r15d
    0x20a3324: mov    r8,r12
    0x20a3327: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x20a332c: lea    rdi,[rbx+0x178]
    0x20a3333: call   1f92f30 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::edit()@plt>
    0x20a3338: mov    rbp,rax
    0x20a333b: mov    r15d,DWORD PTR [rsp+0xc]
    0x20a3340: mov    DWORD PTR [rsp+0x8],0x3
    0x20a3348: lea    r12,[rsp+0x10]
    0x20a334d: xor    esi,esi
    0x20a334f: mov    rdi,r12
    0x20a3352: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3357: lea    rcx,[rsp+0x8]
    0x20a335c: mov    rdi,r14
    0x20a335f: mov    rsi,rbp
    0x20a3362: mov    edx,r15d
    0x20a3365: mov    r8,r12
    0x20a3368: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x20a336d: lea    rsi,[rbx+0x190]
    0x20a3374: mov    rdi,r14
    0x20a3377: call   1e9ec40 <Serialization::IStream& operator>><FixedPointT<8u>, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>&)@plt>
    0x20a337c: mov    edi,DWORD PTR [rsp+0x14]
    0x20a3380: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20a3385: mov    QWORD PTR [rbx+0xa0],rax
    0x20a338c: mov    rdi,rax
    0x20a338f: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20a3394: test   al,al
    0x20a3396: jne    20a33a0
    0x20a3398: mov    rdi,rbx
    0x20a339b: call   1f5d560 <GameCore::AI::Economic::InitializeSignals()@plt>
    0x20a33a0: mov    rdi,rbx
    0x20a33a3: call   1e136c0 <GameCore::AI::Economic::InitArchive()@plt>
    0x20a33a8: lea    rsi,[rbx+0x1a8]
    0x20a33af: mov    rdi,r14
    0x20a33b2: call   1e6c850 <Serialization::IStream& operator>><int, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Economic>&)@plt>
    0x20a33b7: lea    rsi,[rbx+0x1c0]
    0x20a33be: mov    rdi,r14
    0x20a33c1: call   1e6c850 <Serialization::IStream& operator>><int, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Economic>&)@plt>
    0x20a33c6: lea    rsi,[rbx+0x1d8]
    0x20a33cd: mov    rdi,r14
    0x20a33d0: call   1e5c820 <Serialization::IStream& operator>><Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>&)@plt>
    0x20a33d5: lea    rsi,[rbx+0x228]
    0x20a33dc: mov    rdi,r14
    0x20a33df: call   1ea4b90 <Serialization::IStream& operator>><Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>&)@plt>
    0x20a33e4: lea    r12,[rbx+0x200]
    0x20a33eb: mov    rdi,r12
    0x20a33ee: call   1f9fbf0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a33f3: mov    r15,rax
    0x20a33f6: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20a33fb: mov    rdi,rax
    0x20a33fe: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x20a3403: mov    ebp,eax
    0x20a3405: lea    r13,[rsp+0x8]
    0x20a340a: xor    esi,esi
    0x20a340c: mov    rdi,r13
    0x20a340f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3414: mov    rdi,r15
    0x20a3417: mov    esi,ebp
    0x20a3419: mov    rdx,r13
    0x20a341c: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20a3421: mov    rdi,r12
    0x20a3424: call   1f9fbf0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a3429: mov    rdi,rax
    0x20a342c: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x20a3431: mov    r15,rax
    0x20a3434: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20a3439: mov    rbp,rax
    0x20a343c: mov    r12d,DWORD PTR [rsp+0xc]
    0x20a3441: mov    DWORD PTR [rsp+0x8],0x4
    0x20a3449: lea    r13,[rsp+0x10]
    0x20a344e: xor    esi,esi
    0x20a3450: mov    rdi,r13
    0x20a3453: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3458: lea    r8,[rsp+0x8]
    0x20a345d: mov    rdi,r14
    0x20a3460: mov    rsi,r15
    0x20a3463: mov    rdx,rbp
    0x20a3466: mov    ecx,r12d
    0x20a3469: mov    r9,r13
    0x20a346c: call   1f68520 <bool Serialization::ReadIndexHashArrayVersioned<FixedPointT<8u>, FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, FixedPointT<8u>*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, int, int&&, FixedPointT<8u>&&)@plt>
    0x20a3471: lea    rsi,[rbx+0x270]
    0x20a3478: mov    rdi,r14
    0x20a347b: call   1fa0120 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>&)@plt>
    0x20a3480: lea    rsi,[rbx+0x298]
    0x20a3487: mov    rdi,r14
    0x20a348a: call   1f7b500 <Serialization::IStream& operator>><GameCore::AI::Trade::Player, GameCore::AI::Economic>(Serialization::IStream&, FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic>&)@plt>
    0x20a348f: mov    BYTE PTR [rbx+0x98],0x1
    0x20a3496: add    rsp,0x18
    0x20a349a: pop    rbx
    0x20a349b: pop    r12
    0x20a349d: pop    r13
    0x20a349f: pop    r14
    0x20a34a1: pop    r15
    0x20a34a3: pop    rbp
    0x20a34a4: ret
    */
    xp2::unimplemented(0x20a3260);
}

// XP2 pending 0x20a34b0
Economic::Economic() {
    /* XP2 assembly
    0x20a34b0: push   rbp
    0x20a34b1: push   r15
    0x20a34b3: push   r14
    0x20a34b5: push   r13
    0x20a34b7: push   r12
    0x20a34b9: push   rbx
    0x20a34ba: sub    rsp,0x98
    0x20a34c1: mov    rbx,rdi
    0x20a34c4: lea    rsi,[rip+0xd6586d]        # 2e08d38 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0xa8>
    0x20a34cb: lea    rdi,[rsp+0x10]
    0x20a34d0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a34d5: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x20a34da: lea    rdx,[rsp+0x10]
    0x20a34df: mov    rdi,rbx
    0x20a34e2: mov    rsi,rbx
    0x20a34e5: mov    rcx,rax
    0x20a34e8: call   1f0e390 <FAutoArchiveClassContainer<GameCore::AI::Economic>::FAutoArchiveClassContainer(GameCore::AI::Economic&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x20a34ed: lea    rdi,[rsp+0x10]
    0x20a34f2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a34f7: mov    BYTE PTR [rbx+0x98],0x0
    0x20a34fe: mov    QWORD PTR [rbx+0xa0],0x0
    0x20a3509: lea    rsi,[rip+0xd593ac]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x20a3510: lea    rdi,[rsp+0x10]
    0x20a3515: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a351a: lea    r14,[rbx+0xa8]
    0x20a3521: mov    DWORD PTR [rsp],0x3
    0x20a3528: lea    rsi,[rsp+0x10]
    0x20a352d: mov    rcx,rsp
    0x20a3530: xor    r8d,r8d
    0x20a3533: mov    rdi,r14
    0x20a3536: mov    rdx,rbx
    0x20a3539: call   1e398a0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x20a353e: lea    rdi,[rsp+0x10]
    0x20a3543: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3548: lea    r15,[rbx+0xc0]
    0x20a354f: mov    rdi,r15
    0x20a3552: mov    QWORD PTR [rsp+0x90],r14
    0x20a355a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20a355f: lea    r12,[rbx+0xd0]
    0x20a3566: mov    rdi,r12
    0x20a3569: mov    QWORD PTR [rsp+0x88],r15
    0x20a3571: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20a3576: lea    r13,[rbx+0xe0]
    0x20a357d: mov    rdi,r13
    0x20a3580: mov    QWORD PTR [rsp+0x80],r12
    0x20a3588: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20a358d: lea    rbp,[rbx+0xf0]
    0x20a3594: mov    rdi,rbp
    0x20a3597: mov    QWORD PTR [rsp+0x78],r13
    0x20a359c: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20a35a1: lea    rdi,[rbx+0x100]
    0x20a35a8: mov    QWORD PTR [rsp+0x68],rdi
    0x20a35ad: mov    QWORD PTR [rsp+0x70],rbp
    0x20a35b2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20a35b7: mov    BYTE PTR [rbx+0x110],0x0
    0x20a35be: lea    rsi,[rip+0xd65780]        # 2e08d45 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0xb5>
    0x20a35c5: lea    rdi,[rsp+0x10]
    0x20a35ca: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a35cf: mov    rdi,rsp
    0x20a35d2: xor    esi,esi
    0x20a35d4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a35d9: lea    rdi,[rbx+0x118]
    0x20a35e0: lea    rsi,[rsp+0x10]
    0x20a35e5: mov    rcx,rsp
    0x20a35e8: xor    r8d,r8d
    0x20a35eb: mov    QWORD PTR [rsp+0x60],rdi
    0x20a35f0: mov    rdx,rbx
    0x20a35f3: call   1f6e1e0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x20a35f8: lea    rdi,[rsp+0x10]
    0x20a35fd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3602: lea    rsi,[rip+0xd6574d]        # 2e08d56 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0xc6>
    0x20a3609: lea    rdi,[rsp+0x10]
    0x20a360e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a3613: mov    rdi,rsp
    0x20a3616: xor    esi,esi
    0x20a3618: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a361d: lea    rdi,[rbx+0x130]
    0x20a3624: lea    rsi,[rsp+0x10]
    0x20a3629: mov    rcx,rsp
    0x20a362c: xor    r8d,r8d
    0x20a362f: mov    QWORD PTR [rsp+0x58],rdi
    0x20a3634: mov    rdx,rbx
    0x20a3637: call   1f6e1e0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x20a363c: lea    rdi,[rsp+0x10]
    0x20a3641: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3646: lea    rsi,[rip+0xd65716]        # 2e08d63 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0xd3>
    0x20a364d: lea    rdi,[rsp+0x10]
    0x20a3652: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a3657: mov    rdi,rsp
    0x20a365a: xor    esi,esi
    0x20a365c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3661: lea    rdi,[rbx+0x148]
    0x20a3668: lea    rsi,[rsp+0x10]
    0x20a366d: mov    rcx,rsp
    0x20a3670: xor    r8d,r8d
    0x20a3673: mov    QWORD PTR [rsp+0x50],rdi
    0x20a3678: mov    rdx,rbx
    0x20a367b: call   1f6e1e0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x20a3680: lea    rdi,[rsp+0x10]
    0x20a3685: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a368a: lea    rsi,[rip+0xd656e4]        # 2e08d75 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0xe5>
    0x20a3691: lea    rdi,[rsp+0x10]
    0x20a3696: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a369b: mov    rdi,rsp
    0x20a369e: xor    esi,esi
    0x20a36a0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a36a5: lea    rdi,[rbx+0x160]
    0x20a36ac: lea    rsi,[rsp+0x10]
    0x20a36b1: mov    rcx,rsp
    0x20a36b4: xor    r8d,r8d
    0x20a36b7: mov    QWORD PTR [rsp+0x48],rdi
    0x20a36bc: mov    rdx,rbx
    0x20a36bf: call   1f6e1e0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x20a36c4: lea    rdi,[rsp+0x10]
    0x20a36c9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a36ce: lea    rsi,[rip+0xd656b3]        # 2e08d88 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0xf8>
    0x20a36d5: lea    rdi,[rsp+0x10]
    0x20a36da: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a36df: mov    rdi,rsp
    0x20a36e2: xor    esi,esi
    0x20a36e4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a36e9: lea    rdi,[rbx+0x178]
    0x20a36f0: lea    rsi,[rsp+0x10]
    0x20a36f5: mov    rcx,rsp
    0x20a36f8: xor    r8d,r8d
    0x20a36fb: mov    QWORD PTR [rsp+0x40],rdi
    0x20a3700: mov    rdx,rbx
    0x20a3703: call   1f6e1e0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x20a3708: lea    rdi,[rsp+0x10]
    0x20a370d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3712: lea    rsi,[rip+0xd65689]        # 2e08da2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x112>
    0x20a3719: lea    rdi,[rsp+0x10]
    0x20a371e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a3723: mov    rdi,rsp
    0x20a3726: xor    esi,esi
    0x20a3728: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a372d: lea    rdi,[rbx+0x190]
    0x20a3734: lea    rsi,[rsp+0x10]
    0x20a3739: mov    rcx,rsp
    0x20a373c: xor    r8d,r8d
    0x20a373f: mov    QWORD PTR [rsp+0x38],rdi
    0x20a3744: mov    rdx,rbx
    0x20a3747: call   1f6e1e0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x20a374c: lea    rdi,[rsp+0x10]
    0x20a3751: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3756: lea    rsi,[rip+0xd65654]        # 2e08db1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x121>
    0x20a375d: lea    rdi,[rsp+0x10]
    0x20a3762: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a3767: lea    rdi,[rbx+0x1a8]
    0x20a376e: mov    DWORD PTR [rsp],0x0
    0x20a3775: lea    rsi,[rsp+0x10]
    0x20a377a: mov    rcx,rsp
    0x20a377d: xor    r8d,r8d
    0x20a3780: mov    QWORD PTR [rsp+0x30],rdi
    0x20a3785: mov    rdx,rbx
    0x20a3788: call   1edfb00 <FAutoVariable<int, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x20a378d: lea    rdi,[rsp+0x10]
    0x20a3792: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3797: lea    rsi,[rip+0xd6562d]        # 2e08dcb <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x13b>
    0x20a379e: lea    rdi,[rsp+0x10]
    0x20a37a3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a37a8: lea    r13,[rbx+0x1c0]
    0x20a37af: mov    DWORD PTR [rsp],0x0
    0x20a37b6: lea    rsi,[rsp+0x10]
    0x20a37bb: mov    rcx,rsp
    0x20a37be: xor    r8d,r8d
    0x20a37c1: mov    rdi,r13
    0x20a37c4: mov    rdx,rbx
    0x20a37c7: call   1edfb00 <FAutoVariable<int, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x20a37cc: lea    rdi,[rsp+0x10]
    0x20a37d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a37d6: lea    rsi,[rip+0xd65602]        # 2e08ddf <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x14f>
    0x20a37dd: lea    rdi,[rsp+0x10]
    0x20a37e2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a37e7: lea    rbp,[rbx+0x1d8]
    0x20a37ee: lea    rsi,[rsp+0x10]
    0x20a37f3: mov    rdi,rbp
    0x20a37f6: mov    rdx,rbx
    0x20a37f9: call   1f90640 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20a37fe: lea    rdi,[rsp+0x10]
    0x20a3803: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3808: lea    rsi,[rip+0xd655e0]        # 2e08def <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x15f>
    0x20a380f: lea    rdi,[rsp+0x10]
    0x20a3814: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a3819: lea    r14,[rbx+0x200]
    0x20a3820: lea    rsi,[rsp+0x10]
    0x20a3825: mov    rdi,r14
    0x20a3828: mov    rdx,rbx
    0x20a382b: call   1ee9ba0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20a3830: lea    rdi,[rsp+0x10]
    0x20a3835: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a383a: lea    rsi,[rip+0xd655c3]        # 2e08e04 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x174>
    0x20a3841: lea    rdi,[rsp+0x10]
    0x20a3846: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a384b: lea    r15,[rbx+0x228]
    0x20a3852: lea    rsi,[rsp+0x10]
    0x20a3857: mov    rdi,r15
    0x20a385a: mov    rdx,rbx
    0x20a385d: call   1f55180 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20a3862: lea    rdi,[rsp+0x10]
    0x20a3867: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a386c: lea    rsi,[rip+0xd59036]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x20a3873: lea    rdi,[rsp+0x10]
    0x20a3878: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a387d: lea    r12,[rbx+0x270]
    0x20a3884: lea    rsi,[rsp+0x10]
    0x20a3889: mov    rdi,r12
    0x20a388c: mov    rdx,rbx
    0x20a388f: call   1f5dbb0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20a3894: lea    rdi,[rsp+0x10]
    0x20a3899: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a389e: lea    rsi,[rip+0xd65569]        # 2e08e0e <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x17e>
    0x20a38a5: lea    rdi,[rsp+0x10]
    0x20a38aa: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20a38af: lea    rdi,[rbx+0x298]
    0x20a38b6: lea    rsi,[rsp+0x10]
    0x20a38bb: mov    rdx,rbx
    0x20a38be: call   1e23d10 <FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20a38c3: lea    rdi,[rsp+0x10]
    0x20a38c8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a38cd: add    rsp,0x98
    0x20a38d4: pop    rbx
    0x20a38d5: pop    r12
    0x20a38d7: pop    r13
    0x20a38d9: pop    r14
    0x20a38db: pop    r15
    0x20a38dd: pop    rbp
    0x20a38de: ret
    0x20a38df: mov    QWORD PTR [rsp+0x8],rax
    0x20a38e4: lea    rdi,[rsp+0x10]
    0x20a38e9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a38ee: jmp    20a38f5
    0x20a38f0: mov    QWORD PTR [rsp+0x8],rax
    0x20a38f5: mov    rdi,r12
    0x20a38f8: call   1e20200 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a38fd: jmp    20a3915
    0x20a38ff: mov    QWORD PTR [rsp+0x8],rax
    0x20a3904: lea    rdi,[rsp+0x10]
    0x20a3909: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a390e: jmp    20a3915
    0x20a3910: mov    QWORD PTR [rsp+0x8],rax
    0x20a3915: mov    rdi,r15
    0x20a3918: call   1f45040 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a391d: jmp    20a3935
    0x20a391f: mov    QWORD PTR [rsp+0x8],rax
    0x20a3924: lea    rdi,[rsp+0x10]
    0x20a3929: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a392e: jmp    20a3935
    0x20a3930: mov    QWORD PTR [rsp+0x8],rax
    0x20a3935: mov    rdi,r14
    0x20a3938: call   1e65cc0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a393d: mov    rdi,rbp
    0x20a3940: call   1f52db0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3945: mov    rdi,r13
    0x20a3948: call   1e62d20 <FAutoVariable<int, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a394d: mov    rdi,QWORD PTR [rsp+0x30]
    0x20a3952: call   1e62d20 <FAutoVariable<int, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3957: mov    rdi,QWORD PTR [rsp+0x38]
    0x20a395c: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3961: mov    rdi,QWORD PTR [rsp+0x40]
    0x20a3966: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a396b: mov    rdi,QWORD PTR [rsp+0x48]
    0x20a3970: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3975: mov    rdi,QWORD PTR [rsp+0x50]
    0x20a397a: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a397f: mov    rdi,QWORD PTR [rsp+0x58]
    0x20a3984: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3989: mov    rdi,QWORD PTR [rsp+0x60]
    0x20a398e: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3993: mov    rdi,QWORD PTR [rsp+0x68]
    0x20a3998: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a399d: mov    rdi,QWORD PTR [rsp+0x70]
    0x20a39a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a39a7: mov    rdi,QWORD PTR [rsp+0x78]
    0x20a39ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a39b1: mov    rdi,QWORD PTR [rsp+0x80]
    0x20a39b9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a39be: mov    rdi,QWORD PTR [rsp+0x88]
    0x20a39c6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a39cb: mov    rdi,QWORD PTR [rsp+0x90]
    0x20a39d3: call   1e6b040 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a39d8: mov    rdi,rbx
    0x20a39db: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x20a39e0: mov    rdi,QWORD PTR [rsp+0x8]
    0x20a39e5: call   1f76d40 <_Unwind_Resume@plt>
    0x20a39ea: mov    QWORD PTR [rsp+0x8],rax
    0x20a39ef: lea    rdi,[rsp+0x10]
    0x20a39f4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a39f9: jmp    20a393d
    0x20a39fe: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a03: jmp    20a393d
    0x20a3a08: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a0d: lea    rdi,[rsp+0x10]
    0x20a3a12: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3a17: jmp    20a3945
    0x20a3a1c: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a21: jmp    20a3945
    0x20a3a26: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a2b: lea    rdi,[rsp+0x10]
    0x20a3a30: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3a35: jmp    20a394d
    0x20a3a3a: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a3f: jmp    20a394d
    0x20a3a44: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a49: lea    rdi,[rsp+0x10]
    0x20a3a4e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3a53: jmp    20a3957
    0x20a3a58: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a5d: jmp    20a3957
    0x20a3a62: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a67: jmp    20a3961
    0x20a3a6c: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a71: jmp    20a396b
    0x20a3a76: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a7b: jmp    20a3975
    0x20a3a80: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a85: jmp    20a397f
    0x20a3a8a: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a8f: jmp    20a3989
    0x20a3a94: mov    QWORD PTR [rsp+0x8],rax
    0x20a3a99: jmp    20a3993
    0x20a3a9e: mov    QWORD PTR [rsp+0x8],rax
    0x20a3aa3: jmp    20a399d
    0x20a3aa8: mov    QWORD PTR [rsp+0x8],rax
    0x20a3aad: jmp    20a39a7
    0x20a3ab2: mov    QWORD PTR [rsp+0x8],rax
    0x20a3ab7: jmp    20a39b1
    0x20a3abc: mov    QWORD PTR [rsp+0x8],rax
    0x20a3ac1: jmp    20a39be
    0x20a3ac6: mov    QWORD PTR [rsp+0x8],rax
    0x20a3acb: jmp    20a39cb
    0x20a3ad0: mov    QWORD PTR [rsp+0x8],rax
    0x20a3ad5: lea    rdi,[rsp+0x10]
    0x20a3ada: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3adf: jmp    20a39d8
    0x20a3ae4: mov    QWORD PTR [rsp+0x8],rax
    0x20a3ae9: jmp    20a39d8
    0x20a3aee: mov    QWORD PTR [rsp+0x8],rax
    0x20a3af3: lea    rdi,[rsp+0x10]
    0x20a3af8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3afd: jmp    20a3961
    0x20a3b02: mov    QWORD PTR [rsp+0x8],rax
    0x20a3b07: lea    rdi,[rsp+0x10]
    0x20a3b0c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3b11: jmp    20a396b
    0x20a3b16: mov    QWORD PTR [rsp+0x8],rax
    0x20a3b1b: lea    rdi,[rsp+0x10]
    0x20a3b20: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3b25: jmp    20a3975
    0x20a3b2a: mov    QWORD PTR [rsp+0x8],rax
    0x20a3b2f: lea    rdi,[rsp+0x10]
    0x20a3b34: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3b39: jmp    20a397f
    0x20a3b3e: mov    QWORD PTR [rsp+0x8],rax
    0x20a3b43: lea    rdi,[rsp+0x10]
    0x20a3b48: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3b4d: jmp    20a3989
    0x20a3b52: mov    QWORD PTR [rsp+0x8],rax
    0x20a3b57: lea    rdi,[rsp+0x10]
    0x20a3b5c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3b61: jmp    20a3993
    0x20a3b66: mov    QWORD PTR [rsp+0x8],rax
    0x20a3b6b: lea    rdi,[rsp+0x10]
    0x20a3b70: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20a3b75: mov    rdi,QWORD PTR [rsp+0x8]
    0x20a3b7a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a34b0);
}

// XP2 pending 0x20a3b80
Economic::~Economic() {
    /* XP2 assembly
    0x20a3b80: push   rbx
    0x20a3b81: mov    rbx,rdi
    0x20a3b84: lea    rdi,[rbx+0x298]
    0x20a3b8b: call   1e33d70 <FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3b90: lea    rdi,[rbx+0x270]
    0x20a3b97: call   1e20200 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3b9c: lea    rdi,[rbx+0x228]
    0x20a3ba3: call   1f45040 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3ba8: lea    rdi,[rbx+0x200]
    0x20a3baf: call   1e65cc0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3bb4: lea    rdi,[rbx+0x1d8]
    0x20a3bbb: call   1f52db0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3bc0: lea    rdi,[rbx+0x1c0]
    0x20a3bc7: call   1e62d20 <FAutoVariable<int, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3bcc: lea    rdi,[rbx+0x1a8]
    0x20a3bd3: call   1e62d20 <FAutoVariable<int, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3bd8: lea    rdi,[rbx+0x190]
    0x20a3bdf: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3be4: lea    rdi,[rbx+0x178]
    0x20a3beb: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3bf0: lea    rdi,[rbx+0x160]
    0x20a3bf7: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3bfc: lea    rdi,[rbx+0x148]
    0x20a3c03: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3c08: lea    rdi,[rbx+0x130]
    0x20a3c0f: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3c14: lea    rdi,[rbx+0x118]
    0x20a3c1b: call   1f14700 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3c20: lea    rdi,[rbx+0x100]
    0x20a3c27: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a3c2c: lea    rdi,[rbx+0xf0]
    0x20a3c33: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a3c38: lea    rdi,[rbx+0xe0]
    0x20a3c3f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a3c44: lea    rdi,[rbx+0xd0]
    0x20a3c4b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a3c50: lea    rdi,[rbx+0xc0]
    0x20a3c57: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a3c5c: lea    rdi,[rbx+0xa8]
    0x20a3c63: call   1e6b040 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Economic>::~FAutoVariable()@plt>
    0x20a3c68: mov    rdi,rbx
    0x20a3c6b: pop    rbx
    0x20a3c6c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x20a3b80);
}

// XP2 pending 0x20a3c80
bool Economic::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20a3c80: push   rbp
    0x20a3c81: push   r15
    0x20a3c83: push   r14
    0x20a3c85: push   r13
    0x20a3c87: push   r12
    0x20a3c89: push   rbx
    0x20a3c8a: push   rax
    0x20a3c8b: mov    r14,rsi
    0x20a3c8e: mov    r12,rdi
    0x20a3c91: cmp    BYTE PTR [r12+0x98],0x0
    0x20a3c9a: jne    20a3f52
    0x20a3ca0: mov    QWORD PTR [r12+0xa0],r14
    0x20a3ca8: mov    rdi,r12
    0x20a3cab: call   1e136c0 <GameCore::AI::Economic::InitArchive()@plt>
    0x20a3cb0: mov    rdi,r14
    0x20a3cb3: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x20a3cb8: test   al,al
    0x20a3cba: je     20a3d42
    0x20a3cc0: mov    rdi,r14
    0x20a3cc3: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20a3cc8: test   al,al
    0x20a3cca: jne    20a3d42
    0x20a3ccc: mov    rdi,r14
    0x20a3ccf: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x20a3cd4: mov    ebp,eax
    0x20a3cd6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20a3cdb: mov    rdi,rax
    0x20a3cde: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20a3ce3: mov    rdi,rax
    0x20a3ce6: call   1e58740 <GameCore::AI::GlobalAi::GetSavingsHandler()@plt>
    0x20a3ceb: mov    r15,rax
    0x20a3cee: cmp    ebp,0xffffffff
    0x20a3cf1: je     20a3d42
    0x20a3cf3: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x20a3cf8: mov    rdi,rax
    0x20a3cfb: mov    esi,ebp
    0x20a3cfd: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x20a3d02: mov    rdi,rax
    0x20a3d05: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x20a3d0a: mov    r13,rax
    0x20a3d0d: lea    rdi,[r12+0x1d8]
    0x20a3d15: call   1dff5b0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a3d1a: mov    rbx,rax
    0x20a3d1d: mov    rdi,r14
    0x20a3d20: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x20a3d25: mov    ebp,eax
    0x20a3d27: mov    rdi,r14
    0x20a3d2a: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x20a3d2f: mov    rdi,r15
    0x20a3d32: mov    rsi,rbx
    0x20a3d35: mov    rdx,r13
    0x20a3d38: mov    ecx,ebp
    0x20a3d3a: mov    r8d,eax
    0x20a3d3d: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x20a3d42: lea    r15,[r12+0x1e8]
    0x20a3d4a: mov    rdi,r15
    0x20a3d4d: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20a3d52: mov    rbx,rax
    0x20a3d55: mov    rdi,r15
    0x20a3d58: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20a3d5d: xor    ecx,ecx
    0x20a3d5f: cmp    rbx,rax
    0x20a3d62: je     20a3d7b
    0x20a3d64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20a3d70: add    ecx,DWORD PTR [rbx]
    0x20a3d72: add    rbx,0x4
    0x20a3d76: cmp    rax,rbx
    0x20a3d79: jne    20a3d70
    0x20a3d7b: mov    DWORD PTR [rsp],ecx
    0x20a3d7e: lea    rdi,[r12+0x1c0]
    0x20a3d86: mov    rsi,rsp
    0x20a3d89: call   1f15f10 <FAutoVariable<int, GameCore::AI::Economic>::operator=(int&&)@plt>
    0x20a3d8e: lea    r13,[r12+0x228]
    0x20a3d96: mov    rdi,r13
    0x20a3d99: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a3d9e: mov    rbx,rax
    0x20a3da1: mov    rdi,r15
    0x20a3da4: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a3da9: mov    ebp,eax
    0x20a3dab: mov    r15,rsp
    0x20a3dae: xor    esi,esi
    0x20a3db0: mov    rdi,r15
    0x20a3db3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3db8: mov    rdi,rbx
    0x20a3dbb: mov    esi,ebp
    0x20a3dbd: mov    rdx,r15
    0x20a3dc0: call   1efa670 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20a3dc5: mov    rdi,r13
    0x20a3dc8: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a3dcd: mov    rdi,rax
    0x20a3dd0: call   1dfffa0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::begin()@plt>
    0x20a3dd5: mov    r15,rax
    0x20a3dd8: mov    rdi,r13
    0x20a3ddb: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a3de0: mov    rdi,rax
    0x20a3de3: call   1ef83b0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::end()@plt>
    0x20a3de8: mov    rbx,rax
    0x20a3deb: sub    rbx,r15
    0x20a3dee: test   rbx,rbx
    0x20a3df1: jle    20a3e18
    0x20a3df3: shr    rbx,0x2
    0x20a3df7: add    rbx,0x1
    0x20a3dfb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20a3e00: xor    esi,esi
    0x20a3e02: mov    rdi,r15
    0x20a3e05: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20a3e0a: add    r15,0x4
    0x20a3e0e: add    rbx,0xffffffffffffffff
    0x20a3e12: cmp    rbx,0x1
    0x20a3e16: jg     20a3e00
    0x20a3e18: lea    rdi,[r12+0x298]
    0x20a3e20: call   1f87330 <FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic>::edit()@plt>
    0x20a3e25: xor    edx,edx
    0x20a3e27: mov    rdi,rax
    0x20a3e2a: mov    rsi,r14
    0x20a3e2d: call   1f03760 <GameCore::AI::Trade::Player::Initialize(GameCore::Player::Instance*, unsigned int)@plt>
    0x20a3e32: mov    rbx,rsp
    0x20a3e35: xor    esi,esi
    0x20a3e37: mov    rdi,rbx
    0x20a3e3a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3e3f: lea    rdi,[r12+0x118]
    0x20a3e47: mov    rsi,rbx
    0x20a3e4a: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a3e4f: mov    rbx,rsp
    0x20a3e52: xor    esi,esi
    0x20a3e54: mov    rdi,rbx
    0x20a3e57: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3e5c: lea    rdi,[r12+0x130]
    0x20a3e64: mov    rsi,rbx
    0x20a3e67: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a3e6c: mov    rbx,rsp
    0x20a3e6f: xor    esi,esi
    0x20a3e71: mov    rdi,rbx
    0x20a3e74: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3e79: lea    rdi,[r12+0x148]
    0x20a3e81: mov    rsi,rbx
    0x20a3e84: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a3e89: mov    rbx,rsp
    0x20a3e8c: xor    esi,esi
    0x20a3e8e: mov    rdi,rbx
    0x20a3e91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3e96: lea    rdi,[r12+0x160]
    0x20a3e9e: mov    rsi,rbx
    0x20a3ea1: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a3ea6: mov    rbx,rsp
    0x20a3ea9: xor    esi,esi
    0x20a3eab: mov    rdi,rbx
    0x20a3eae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3eb3: lea    rdi,[r12+0x178]
    0x20a3ebb: mov    rsi,rbx
    0x20a3ebe: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a3ec3: mov    rbx,rsp
    0x20a3ec6: xor    esi,esi
    0x20a3ec8: mov    rdi,rbx
    0x20a3ecb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3ed0: lea    rdi,[r12+0x190]
    0x20a3ed8: mov    rsi,rbx
    0x20a3edb: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a3ee0: mov    DWORD PTR [rsp],0x0
    0x20a3ee7: lea    rdi,[r12+0x1a8]
    0x20a3eef: mov    rsi,rsp
    0x20a3ef2: call   1f15f10 <FAutoVariable<int, GameCore::AI::Economic>::operator=(int&&)@plt>
    0x20a3ef7: lea    rdi,[r12+0x200]
    0x20a3eff: call   1f9fbf0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a3f04: mov    rbx,rax
    0x20a3f07: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20a3f0c: mov    rdi,rax
    0x20a3f0f: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x20a3f14: mov    ebp,eax
    0x20a3f16: mov    r14,rsp
    0x20a3f19: xor    esi,esi
    0x20a3f1b: mov    rdi,r14
    0x20a3f1e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a3f23: mov    rdi,rbx
    0x20a3f26: mov    esi,ebp
    0x20a3f28: mov    rdx,r14
    0x20a3f2b: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20a3f30: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a3f38: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20a3f3d: test   al,al
    0x20a3f3f: jne    20a3f49
    0x20a3f41: mov    rdi,r12
    0x20a3f44: call   1f5d560 <GameCore::AI::Economic::InitializeSignals()@plt>
    0x20a3f49: mov    BYTE PTR [r12+0x98],0x1
    0x20a3f52: mov    al,0x1
    0x20a3f54: add    rsp,0x8
    0x20a3f58: pop    rbx
    0x20a3f59: pop    r12
    0x20a3f5b: pop    r13
    0x20a3f5d: pop    r14
    0x20a3f5f: pop    r15
    0x20a3f61: pop    rbp
    0x20a3f62: ret
    */
    xp2::unimplemented(0x20a3c80);
}

// XP2 pending 0x20a3f70
void Economic::InitArchive() {
    /* XP2 assembly
    0x20a3f70: push   r14
    0x20a3f72: push   rbx
    0x20a3f73: push   rax
    0x20a3f74: mov    rbx,rdi
    0x20a3f77: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a3f7e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x20a3f83: test   al,al
    0x20a3f85: je     20a3fc2
    0x20a3f87: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a3f8e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a3f93: mov    r14,rsp
    0x20a3f96: xor    edx,edx
    0x20a3f98: mov    ecx,0x31
    0x20a3f9d: mov    rdi,r14
    0x20a3fa0: mov    esi,eax
    0x20a3fa2: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x20a3fa7: mov    rdi,r14
    0x20a3faa: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x20a3faf: mov    rdi,rbx
    0x20a3fb2: mov    rsi,rax
    0x20a3fb5: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x20a3fba: add    rsp,0x8
    0x20a3fbe: pop    rbx
    0x20a3fbf: pop    r14
    0x20a3fc1: ret
    0x20a3fc2: mov    esi,0xffffffff
    0x20a3fc7: mov    rdi,rbx
    0x20a3fca: add    rsp,0x8
    0x20a3fce: pop    rbx
    0x20a3fcf: pop    r14
    0x20a3fd1: jmp    1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    */
    xp2::unimplemented(0x20a3f70);
}

// XP2 pending 0x20a3fe0
void Economic::InitializeSignals() {
    /* XP2 assembly
    0x20a3fe0: push   r15
    0x20a3fe2: push   r14
    0x20a3fe4: push   rbx
    0x20a3fe5: sub    rsp,0x100
    0x20a3fec: mov    rbx,rdi
    0x20a3fef: mov    BYTE PTR [rbx+0x110],0x0
    0x20a3ff6: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a3ffd: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a4002: lea    r14,[rax+0x1f8]
    0x20a4009: mov    rdx,QWORD PTR [rip+0x1a69c50]        # 3b0dc60 <GameCore::AI::Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1a681d0>
    0x20a4010: lea    r15,[rsp+0xd0]
    0x20a4018: xor    ecx,ecx
    0x20a401a: mov    rdi,r15
    0x20a401d: mov    rsi,rbx
    0x20a4020: call   1f3e950 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Economic*, void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x20a4025: mov    rdi,rsp
    0x20a4028: mov    rsi,r14
    0x20a402b: mov    rdx,r15
    0x20a402e: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x20a4033: lea    rdi,[rbx+0xc0]
    0x20a403a: mov    rsi,rsp
    0x20a403d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20a4042: mov    rdi,rsp
    0x20a4045: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a404a: lea    rdi,[rsp+0xd0]
    0x20a4052: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x20a4057: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a405e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a4063: lea    r14,[rax+0x1e0]
    0x20a406a: lea    r15,[rsp+0xa0]
    0x20a4072: mov    rdi,r15
    0x20a4075: mov    rsi,rbx
    0x20a4078: call   20a74f0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Economic::InitializeSignals()::$_2, void>(GameCore::AI::Economic::InitializeSignals()::$_2)>
    0x20a407d: mov    rdi,rsp
    0x20a4080: mov    rsi,r14
    0x20a4083: mov    rdx,r15
    0x20a4086: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x20a408b: lea    rdi,[rbx+0xd0]
    0x20a4092: mov    rsi,rsp
    0x20a4095: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20a409a: mov    rdi,rsp
    0x20a409d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a40a2: lea    rdi,[rsp+0xa0]
    0x20a40aa: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x20a40af: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a40b6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a40bb: lea    r14,[rax+0x258]
    0x20a40c2: mov    rdx,QWORD PTR [rip+0x1a76b17]        # 3b1abe0 <GameCore::AI::Economic::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x1a737a0>
    0x20a40c9: lea    r15,[rsp+0x70]
    0x20a40ce: xor    ecx,ecx
    0x20a40d0: mov    rdi,r15
    0x20a40d3: mov    rsi,rbx
    0x20a40d6: call   1f91100 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Economic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Economic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Economic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x20a40db: mov    rdi,rsp
    0x20a40de: mov    rsi,r14
    0x20a40e1: mov    rdx,r15
    0x20a40e4: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x20a40e9: lea    rdi,[rbx+0xe0]
    0x20a40f0: mov    rsi,rsp
    0x20a40f3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20a40f8: mov    rdi,rsp
    0x20a40fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a4100: lea    rdi,[rsp+0x70]
    0x20a4105: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x20a410a: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a4111: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a4116: lea    r14,[rax+0x270]
    0x20a411d: mov    rdx,QWORD PTR [rip+0x1a7b75c]        # 3b1f880 <GameCore::AI::Economic::ReceiveContract(GameCore::AI::Control::Handle&)+0x1a78410>
    0x20a4124: lea    r15,[rsp+0x40]
    0x20a4129: xor    ecx,ecx
    0x20a412b: mov    rdi,r15
    0x20a412e: mov    rsi,rbx
    0x20a4131: call   1eb5bd0 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::Economic, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Economic*, bool (GameCore::AI::Economic::*)(GameCore::AI::Control::Handle&))@plt>
    0x20a4136: mov    rdi,rsp
    0x20a4139: mov    rsi,r14
    0x20a413c: mov    rdx,r15
    0x20a413f: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x20a4144: lea    rdi,[rbx+0xf0]
    0x20a414b: mov    rsi,rsp
    0x20a414e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20a4153: mov    rdi,rsp
    0x20a4156: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a415b: lea    rdi,[rsp+0x40]
    0x20a4160: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x20a4165: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a416c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a4171: lea    r14,[rax+0x60]
    0x20a4175: lea    r15,[rsp+0x10]
    0x20a417a: mov    rdi,r15
    0x20a417d: mov    rsi,rbx
    0x20a4180: call   20a7510 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::AI::Economic::InitializeSignals()::$_3, void>(GameCore::AI::Economic::InitializeSignals()::$_3)>
    0x20a4185: mov    rdi,rsp
    0x20a4188: mov    rsi,r14
    0x20a418b: mov    rdx,r15
    0x20a418e: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x20a4193: add    rbx,0x100
    0x20a419a: mov    rsi,rsp
    0x20a419d: mov    rdi,rbx
    0x20a41a0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20a41a5: mov    rdi,rsp
    0x20a41a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a41ad: lea    rdi,[rsp+0x10]
    0x20a41b2: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x20a41b7: add    rsp,0x100
    0x20a41be: pop    rbx
    0x20a41bf: pop    r14
    0x20a41c1: pop    r15
    0x20a41c3: ret
    0x20a41c4: mov    rbx,rax
    0x20a41c7: mov    rdi,rsp
    0x20a41ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a41cf: jmp    20a41d4
    0x20a41d1: mov    rbx,rax
    0x20a41d4: lea    rdi,[rsp+0x10]
    0x20a41d9: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x20a41de: mov    rdi,rbx
    0x20a41e1: call   1f76d40 <_Unwind_Resume@plt>
    0x20a41e6: mov    rbx,rax
    0x20a41e9: mov    rdi,rsp
    0x20a41ec: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a41f1: jmp    20a41f6
    0x20a41f3: mov    rbx,rax
    0x20a41f6: lea    rdi,[rsp+0x40]
    0x20a41fb: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x20a4200: mov    rdi,rbx
    0x20a4203: call   1f76d40 <_Unwind_Resume@plt>
    0x20a4208: mov    rbx,rax
    0x20a420b: mov    rdi,rsp
    0x20a420e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a4213: jmp    20a4218
    0x20a4215: mov    rbx,rax
    0x20a4218: lea    rdi,[rsp+0x70]
    0x20a421d: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x20a4222: mov    rdi,rbx
    0x20a4225: call   1f76d40 <_Unwind_Resume@plt>
    0x20a422a: mov    rbx,rax
    0x20a422d: mov    rdi,rsp
    0x20a4230: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a4235: jmp    20a423a
    0x20a4237: mov    rbx,rax
    0x20a423a: lea    rdi,[rsp+0xa0]
    0x20a4242: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x20a4247: mov    rdi,rbx
    0x20a424a: call   1f76d40 <_Unwind_Resume@plt>
    0x20a424f: mov    rbx,rax
    0x20a4252: mov    rdi,rsp
    0x20a4255: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20a425a: jmp    20a425f
    0x20a425c: mov    rbx,rax
    0x20a425f: lea    rdi,[rsp+0xd0]
    0x20a4267: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x20a426c: mov    rdi,rbx
    0x20a426f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a3fe0);
}

// XP2 pending 0x20a4280
void Economic::InitializePostLoad() {
    /* XP2 assembly
    0x20a4280: push   r14
    0x20a4282: push   rbx
    0x20a4283: push   rax
    0x20a4284: add    rdi,0x270
    0x20a428b: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a4290: mov    r14,rax
    0x20a4293: mov    rdi,r14
    0x20a4296: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20a429b: mov    rbx,rax
    0x20a429e: mov    rdi,r14
    0x20a42a1: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20a42a6: mov    r14,rax
    0x20a42a9: cmp    rbx,r14
    0x20a42ac: je     20a42c1
    0x20a42ae: xchg   ax,ax
    0x20a42b0: mov    rdi,rbx
    0x20a42b3: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x20a42b8: add    rbx,0x10
    0x20a42bc: cmp    r14,rbx
    0x20a42bf: jne    20a42b0
    0x20a42c1: add    rsp,0x8
    0x20a42c5: pop    rbx
    0x20a42c6: pop    r14
    0x20a42c8: ret
    */
    xp2::unimplemented(0x20a4280);
}

// XP2 pending 0x20a42d0
void Economic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x20a42d0: push   rbp
    0x20a42d1: push   r15
    0x20a42d3: push   r14
    0x20a42d5: push   rbx
    0x20a42d6: push   rax
    0x20a42d7: mov    r15d,esi
    0x20a42da: mov    r14,rdi
    0x20a42dd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20a42e2: mov    rdi,rax
    0x20a42e5: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20a42ea: mov    rdi,rax
    0x20a42ed: call   1e58740 <GameCore::AI::GlobalAi::GetSavingsHandler()@plt>
    0x20a42f2: mov    rbx,rax
    0x20a42f5: lea    rdi,[r14+0x1d8]
    0x20a42fc: call   1dff5b0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a4301: mov    rbp,rax
    0x20a4304: mov    rdi,QWORD PTR [r14+0xa0]
    0x20a430b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x20a4310: mov    rdi,rbx
    0x20a4313: mov    rsi,rbp
    0x20a4316: mov    edx,r15d
    0x20a4319: mov    ecx,eax
    0x20a431b: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x20a4320: lea    rbp,[r14+0x1e8]
    0x20a4327: mov    rdi,rbp
    0x20a432a: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20a432f: mov    rbx,rax
    0x20a4332: mov    rdi,rbp
    0x20a4335: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20a433a: xor    ecx,ecx
    0x20a433c: cmp    rbx,rax
    0x20a433f: je     20a435b
    0x20a4341: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20a4350: add    ecx,DWORD PTR [rbx]
    0x20a4352: add    rbx,0x4
    0x20a4356: cmp    rax,rbx
    0x20a4359: jne    20a4350
    0x20a435b: mov    DWORD PTR [rsp+0x4],ecx
    0x20a435f: add    r14,0x1c0
    0x20a4366: lea    rsi,[rsp+0x4]
    0x20a436b: mov    rdi,r14
    0x20a436e: call   1f15f10 <FAutoVariable<int, GameCore::AI::Economic>::operator=(int&&)@plt>
    0x20a4373: add    rsp,0x8
    0x20a4377: pop    rbx
    0x20a4378: pop    r14
    0x20a437a: pop    r15
    0x20a437c: pop    rbp
    0x20a437d: ret
    */
    xp2::unimplemented(0x20a42d0);
}

// XP2 pending 0x20a4380
bool Economic::IsInitialized() const {
    /* XP2 assembly
    0x20a4380: mov    al,BYTE PTR [rdi+0x98]
    0x20a4386: ret
    */
    xp2::unimplemented(0x20a4380);
}

// XP2 pending 0x20a4390
void Economic::Uninitialize() {
    /* XP2 assembly
    0x20a4390: push   rbx
    0x20a4391: mov    rbx,rdi
    0x20a4394: cmp    BYTE PTR [rbx+0x98],0x0
    0x20a439b: je     20a44aa
    0x20a43a1: mov    BYTE PTR [rbx+0x98],0x0
    0x20a43a8: mov    esi,0xffffffff
    0x20a43ad: mov    rdi,rbx
    0x20a43b0: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x20a43b5: lea    rdi,[rbx+0x270]
    0x20a43bc: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a43c1: mov    rdi,rax
    0x20a43c4: call   1f6e790 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20a43c9: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a43d0: test   rdi,rdi
    0x20a43d3: je     20a446a
    0x20a43d9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a43de: lea    rdi,[rax+0x1f8]
    0x20a43e5: lea    rsi,[rbx+0xc0]
    0x20a43ec: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20a43f1: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a43f8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a43fd: lea    rdi,[rax+0x1e0]
    0x20a4404: lea    rsi,[rbx+0xd0]
    0x20a440b: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20a4410: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a4417: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a441c: lea    rdi,[rax+0x258]
    0x20a4423: lea    rsi,[rbx+0xe0]
    0x20a442a: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20a442f: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a4436: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a443b: lea    rdi,[rax+0x270]
    0x20a4442: lea    rsi,[rbx+0xf0]
    0x20a4449: call   1e5c5c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20a444e: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a4455: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20a445a: lea    rdi,[rax+0x60]
    0x20a445e: lea    rsi,[rbx+0x100]
    0x20a4465: call   1e459e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20a446a: lea    rdi,[rbx+0x1d8]
    0x20a4471: call   1dff5b0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a4476: mov    rdi,rax
    0x20a4479: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20a447e: lea    rdi,[rbx+0x200]
    0x20a4485: call   1f9fbf0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a448a: mov    rdi,rax
    0x20a448d: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20a4492: add    rbx,0x298
    0x20a4499: mov    rdi,rbx
    0x20a449c: call   1f87330 <FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic>::edit()@plt>
    0x20a44a1: mov    rdi,rax
    0x20a44a4: pop    rbx
    0x20a44a5: jmp    1f2cc90 <GameCore::AI::Trade::Player::Uninitialize()@plt>
    0x20a44aa: pop    rbx
    0x20a44ab: ret
    */
    xp2::unimplemented(0x20a4390);
}

// XP2 pending 0x20a44b0
void Economic::AnalyzeIncome() {
    /* XP2 assembly
    0x20a44b0: push   rbp
    0x20a44b1: push   r15
    0x20a44b3: push   r14
    0x20a44b5: push   r13
    0x20a44b7: push   r12
    0x20a44b9: push   rbx
    0x20a44ba: sub    rsp,0x68
    0x20a44be: mov    rbx,rdi
    0x20a44c1: lea    rbp,[rsp+0x8]
    0x20a44c6: xor    esi,esi
    0x20a44c8: mov    rdi,rbp
    0x20a44cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a44d0: lea    rdi,[rbx+0x130]
    0x20a44d7: mov    QWORD PTR [rsp+0x40],rdi
    0x20a44dc: mov    rsi,rbp
    0x20a44df: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a44e4: lea    rbp,[rsp+0x8]
    0x20a44e9: xor    esi,esi
    0x20a44eb: mov    rdi,rbp
    0x20a44ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a44f3: lea    rdi,[rbx+0x148]
    0x20a44fa: mov    QWORD PTR [rsp+0x28],rdi
    0x20a44ff: mov    rsi,rbp
    0x20a4502: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a4507: lea    rbp,[rsp+0x8]
    0x20a450c: xor    esi,esi
    0x20a450e: mov    rdi,rbp
    0x20a4511: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a4516: lea    rdi,[rbx+0x160]
    0x20a451d: mov    QWORD PTR [rsp+0x30],rdi
    0x20a4522: mov    rsi,rbp
    0x20a4525: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a452a: lea    rbp,[rsp+0x8]
    0x20a452f: xor    esi,esi
    0x20a4531: mov    rdi,rbp
    0x20a4534: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a4539: lea    rdi,[rbx+0x178]
    0x20a4540: mov    QWORD PTR [rsp+0x38],rdi
    0x20a4545: mov    rsi,rbp
    0x20a4548: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a454d: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a4554: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20a4559: lea    rbp,[rsp+0x8]
    0x20a455e: mov    rdi,rbp
    0x20a4561: mov    rsi,rax
    0x20a4564: call   1fb8cf8 <GameCore::Player::Treasury::GetTotalMaintenance() const@plt>
    0x20a4569: lea    rdi,[rbx+0x190]
    0x20a4570: mov    rsi,rbp
    0x20a4573: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a4578: mov    QWORD PTR [rsp+0x20],rbx
    0x20a457d: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a4584: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20a4589: mov    rbp,rax
    0x20a458c: mov    rdi,rbp
    0x20a458f: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x20a4594: mov    QWORD PTR [rsp+0x8],rax
    0x20a4599: mov    rdi,rbp
    0x20a459c: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20a45a1: mov    QWORD PTR [rsp+0x18],rax
    0x20a45a6: lea    rdi,[rsp+0x8]
    0x20a45ab: lea    rsi,[rsp+0x18]
    0x20a45b0: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20a45b5: test   al,al
    0x20a45b7: je     20a4634
    0x20a45b9: mov    rax,QWORD PTR [rsp+0x20]
    0x20a45be: lea    r14,[rax+0x140]
    0x20a45c5: lea    r15,[rsp+0x8]
    0x20a45ca: mov    rbx,QWORD PTR [rip+0x1a6842f]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20a45d1: lea    r12,[rsp+0x10]
    0x20a45d6: lea    r13,[rsp+0x18]
    0x20a45db: nop    DWORD PTR [rax+rax*1+0x0]
    0x20a45e0: mov    rdi,r15
    0x20a45e3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20a45e8: mov    edx,DWORD PTR [rbx]
    0x20a45ea: mov    rdi,r12
    0x20a45ed: mov    rsi,rax
    0x20a45f0: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20a45f5: mov    rdi,r13
    0x20a45f8: mov    rsi,r14
    0x20a45fb: mov    rdx,r12
    0x20a45fe: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a4603: mov    rdi,QWORD PTR [rsp+0x40]
    0x20a4608: mov    rsi,r13
    0x20a460b: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a4610: mov    rdi,r15
    0x20a4613: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20a4618: mov    rdi,rbp
    0x20a461b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20a4620: mov    QWORD PTR [rsp+0x18],rax
    0x20a4625: mov    rdi,r15
    0x20a4628: mov    rsi,r13
    0x20a462b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20a4630: test   al,al
    0x20a4632: jne    20a45e0
    0x20a4634: mov    rbp,QWORD PTR [rsp+0x20]
    0x20a4639: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20a4640: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x20a4645: mov    r15,QWORD PTR [rip+0x1a683b4]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20a464c: mov    edx,DWORD PTR [r15]
    0x20a464f: lea    rbx,[rsp+0x8]
    0x20a4654: mov    rdi,rbx
    0x20a4657: mov    rsi,rax
    0x20a465a: call   1f9eea0 <GameCore::Player::Religion::GetYieldFromBeliefs(GameCore::YieldTypes) const@plt>
    0x20a465f: mov    rdi,QWORD PTR [rsp+0x28]
    0x20a4664: mov    rsi,rbx
    0x20a4667: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a466c: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20a4673: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20a4678: mov    edx,DWORD PTR [r15]
    0x20a467b: lea    r14,[rsp+0x60]
    0x20a4680: mov    rdi,r14
    0x20a4683: mov    rsi,rax
    0x20a4686: call   1fb4590 <GameCore::Player::Influence::GetYieldFromGivenTokens(GameCore::YieldTypes) const@plt>
    0x20a468b: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20a4692: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20a4697: mov    edx,DWORD PTR [r15]
    0x20a469a: lea    r12,[rsp+0x18]
    0x20a469f: mov    rdi,r12
    0x20a46a2: mov    rsi,rax
    0x20a46a5: call   1f28b60 <GameCore::Player::Influence::GetYieldFromTributaries(GameCore::YieldTypes) const@plt>
    0x20a46aa: lea    rbx,[rsp+0x8]
    0x20a46af: mov    rdi,rbx
    0x20a46b2: mov    rsi,r14
    0x20a46b5: mov    rdx,r12
    0x20a46b8: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a46bd: mov    rdi,QWORD PTR [rsp+0x30]
    0x20a46c2: mov    rsi,rbx
    0x20a46c5: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a46ca: lea    rdx,[rbp+0x158]
    0x20a46d1: lea    rsi,[rbp+0x140]
    0x20a46d8: lea    rbx,[rsp+0x58]
    0x20a46dd: mov    rdi,rbx
    0x20a46e0: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a46e5: lea    rdx,[rbp+0x170]
    0x20a46ec: lea    r14,[rsp+0x8]
    0x20a46f1: mov    rdi,r14
    0x20a46f4: mov    rsi,rbx
    0x20a46f7: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a46fc: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20a4703: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20a4708: mov    edx,DWORD PTR [r15]
    0x20a470b: lea    r12,[rsp+0x18]
    0x20a4710: mov    rdi,r12
    0x20a4713: mov    rsi,rax
    0x20a4716: call   1e88810 <GameCore::Player::Influence::GetYieldModifierFromTributaries(GameCore::YieldTypes) const@plt>
    0x20a471b: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20a4722: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x20a4727: mov    edx,DWORD PTR [r15]
    0x20a472a: lea    rbx,[rsp+0x10]
    0x20a472f: mov    rdi,rbx
    0x20a4732: mov    rsi,rax
    0x20a4735: call   1e6e270 <GameCore::Player::GreatPeoplePoints::GetYieldModifierFromEarnedGreatPeople(GameCore::YieldTypes) const@plt>
    0x20a473a: mov    rdi,r12
    0x20a473d: mov    rsi,rbx
    0x20a4740: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20a4745: lea    r15,[rsp+0x50]
    0x20a474a: mov    rdi,r15
    0x20a474d: mov    rsi,r14
    0x20a4750: mov    rdx,r12
    0x20a4753: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a4758: lea    rbp,[rsp+0x48]
    0x20a475d: mov    esi,0x64
    0x20a4762: mov    rdi,rbp
    0x20a4765: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a476a: lea    rbx,[rsp+0x10]
    0x20a476f: mov    rdi,rbx
    0x20a4772: mov    rsi,r15
    0x20a4775: mov    rdx,rbp
    0x20a4778: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20a477d: mov    rdi,QWORD PTR [rsp+0x38]
    0x20a4782: mov    rsi,rbx
    0x20a4785: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a478a: add    rsp,0x68
    0x20a478e: pop    rbx
    0x20a478f: pop    r12
    0x20a4791: pop    r13
    0x20a4793: pop    r14
    0x20a4795: pop    r15
    0x20a4797: pop    rbp
    0x20a4798: ret
    */
    xp2::unimplemented(0x20a44b0);
}

// XP2 pending 0x20a47a0
bool Economic::TryPurchasePlot(const GameCore::PlotCoord & location) {
    /* XP2 assembly
    0x20a47a0: push   rbp
    0x20a47a1: push   r15
    0x20a47a3: push   r14
    0x20a47a5: push   r13
    0x20a47a7: push   r12
    0x20a47a9: push   rbx
    0x20a47aa: sub    rsp,0x88
    0x20a47b1: mov    QWORD PTR [rsp+0x40],rsi
    0x20a47b6: mov    r14,rdi
    0x20a47b9: lea    rbp,[r14+0x228]
    0x20a47c0: mov    rdi,rbp
    0x20a47c3: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a47c8: mov    esi,0x2
    0x20a47cd: mov    rdi,rax
    0x20a47d0: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a47d5: mov    r15,rax
    0x20a47d8: mov    rdi,rbp
    0x20a47db: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a47e0: xor    esi,esi
    0x20a47e2: mov    rdi,rax
    0x20a47e5: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a47ea: mov    r12,rax
    0x20a47ed: lea    rdi,[rsp+0x38]
    0x20a47f2: movss  xmm0,DWORD PTR [rip+0xd5646a]        # 2dfac64 <_fini+0xc90>
    0x20a47fa: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20a47ff: mov    rdi,QWORD PTR [r14+0xa0]
    0x20a4806: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x20a480b: mov    rbp,rax
    0x20a480e: mov    rdi,rbp
    0x20a4811: call   1f11760 <GameCore::Player::Cities::begin()@plt>
    0x20a4816: mov    QWORD PTR [rsp+0x48],rax
    0x20a481b: mov    rdi,rbp
    0x20a481e: call   1e8e6c0 <GameCore::Player::Cities::end()@plt>
    0x20a4823: mov    QWORD PTR [rsp+0x10],rax
    0x20a4828: lea    rdi,[rsp+0x48]
    0x20a482d: lea    rsi,[rsp+0x10]
    0x20a4832: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x20a4837: test   al,al
    0x20a4839: je     20a4a09
    0x20a483f: mov    QWORD PTR [rsp+0x70],r12
    0x20a4844: mov    QWORD PTR [rsp+0x78],r15
    0x20a4849: mov    QWORD PTR [rsp+0x68],r14
    0x20a484e: mov    ebx,0xffffffff
    0x20a4853: xor    eax,eax
    0x20a4855: mov    QWORD PTR [rsp+0x20],rax
    0x20a485a: lea    r15,[rsp+0x48]
    0x20a485f: lea    r14,[rsp+0x80]
    0x20a4867: lea    r12,[rsp+0x10]
    0x20a486c: nop    DWORD PTR [rax+0x0]
    0x20a4870: mov    rdi,r15
    0x20a4873: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x20a4878: mov    r13,rax
    0x20a487b: mov    rdi,r13
    0x20a487e: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x20a4883: mov    rbp,rax
    0x20a4886: mov    rdi,r14
    0x20a4889: mov    rsi,QWORD PTR [rsp+0x40]
    0x20a488e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20a4893: xor    edx,edx
    0x20a4895: mov    rdi,rbp
    0x20a4898: mov    rsi,r14
    0x20a489b: call   1fb1780 <GameCore::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord, bool) const@plt>
    0x20a48a0: test   eax,eax
    0x20a48a2: jle    20a48bd
    0x20a48a4: cmp    QWORD PTR [rsp+0x20],0x0
    0x20a48aa: sete   cl
    0x20a48ad: cmp    eax,ebx
    0x20a48af: setl   dl
    0x20a48b2: or     dl,cl
    0x20a48b4: je     20a48bd
    0x20a48b6: mov    ebx,eax
    0x20a48b8: mov    QWORD PTR [rsp+0x20],r13
    0x20a48bd: mov    rdi,r15
    0x20a48c0: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x20a48c5: mov    rdi,r15
    0x20a48c8: mov    rsi,r12
    0x20a48cb: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x20a48d0: test   al,al
    0x20a48d2: jne    20a4870
    0x20a48d4: cmp    QWORD PTR [rsp+0x20],0x0
    0x20a48da: je     20a4a09
    0x20a48e0: lea    r14,[rsp+0x10]
    0x20a48e5: mov    rdi,r14
    0x20a48e8: mov    r12d,ebx
    0x20a48eb: mov    esi,r12d
    0x20a48ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a48f3: lea    rbp,[rsp+0x48]
    0x20a48f8: lea    rsi,[rsp+0x38]
    0x20a48fd: mov    rdi,rbp
    0x20a4900: mov    rdx,r14
    0x20a4903: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a4908: mov    r14,QWORD PTR [rsp+0x78]
    0x20a490d: mov    rdi,r14
    0x20a4910: mov    rsi,rbp
    0x20a4913: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20a4918: test   al,al
    0x20a491a: je     20a4a09
    0x20a4920: lea    rbp,[rsp+0x8]
    0x20a4925: mov    rdi,rbp
    0x20a4928: mov    rsi,r14
    0x20a492b: mov    r15,QWORD PTR [rsp+0x70]
    0x20a4930: mov    rdx,r15
    0x20a4933: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a4938: mov    rdi,rbp
    0x20a493b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20a4940: cmp    eax,r12d
    0x20a4943: jl     20a4a09
    0x20a4949: lea    rbp,[rsp+0x48]
    0x20a494e: mov    rdi,rbp
    0x20a4951: call   1eeea20 <GameCore::City::Commands::Request::Request()@plt>
    0x20a4956: mov    rdi,QWORD PTR [rsp+0x40]
    0x20a495b: mov    rsi,rbp
    0x20a495e: call   1e405c0 <GameCore::City::Commands::Purchase::MakeRequest(GameCore::PlotCoord const&, GameCore::City::Commands::Request*)@plt>
    0x20a4963: mov    r12,QWORD PTR [rsp+0x68]
    0x20a4968: test   al,al
    0x20a496a: je     20a49ff
    0x20a4970: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x20a4975: mov    rbp,QWORD PTR [rax]
    0x20a4978: lea    rcx,[rsp+0x48]
    0x20a497d: xor    edx,edx
    0x20a497f: xor    r8d,r8d
    0x20a4982: xor    r9d,r9d
    0x20a4985: mov    rdi,rax
    0x20a4988: mov    rsi,QWORD PTR [rsp+0x20]
    0x20a498d: call   QWORD PTR [rbp+0x50]
    0x20a4990: test   al,al
    0x20a4992: je     20a49ff
    0x20a4994: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x20a4999: mov    rbp,QWORD PTR [rax]
    0x20a499c: lea    rcx,[rsp+0x48]
    0x20a49a1: xor    edx,edx
    0x20a49a3: mov    rdi,rax
    0x20a49a6: mov    rsi,QWORD PTR [rsp+0x20]
    0x20a49ab: call   QWORD PTR [rbp+0x58]
    0x20a49ae: lea    rdi,[rsp+0x8]
    0x20a49b3: mov    esi,ebx
    0x20a49b5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a49ba: lea    rdi,[rsp+0x30]
    0x20a49bf: lea    rsi,[rsp+0x8]
    0x20a49c4: mov    rdx,r14
    0x20a49c7: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a49cc: lea    rdi,[rsp+0x18]
    0x20a49d1: xor    esi,esi
    0x20a49d3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a49d8: lea    rdi,[rsp+0x30]
    0x20a49dd: lea    rsi,[rsp+0x18]
    0x20a49e2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a49e7: test   al,al
    0x20a49e9: je     20a4a1d
    0x20a49eb: lea    rdi,[rsp+0x10]
    0x20a49f0: lea    rsi,[rsp+0x8]
    0x20a49f5: mov    rdx,r14
    0x20a49f8: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a49fd: jmp    20a4a29
    0x20a49ff: lea    rdi,[rsp+0x48]
    0x20a4a04: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x20a4a09: xor    eax,eax
    0x20a4a0b: add    rsp,0x88
    0x20a4a12: pop    rbx
    0x20a4a13: pop    r12
    0x20a4a15: pop    r13
    0x20a4a17: pop    r14
    0x20a4a19: pop    r15
    0x20a4a1b: pop    rbp
    0x20a4a1c: ret
    0x20a4a1d: lea    rdi,[rsp+0x10]
    0x20a4a22: xor    esi,esi
    0x20a4a24: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a4a29: lea    rsi,[rsp+0x10]
    0x20a4a2e: mov    rdi,r15
    0x20a4a31: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a4a36: lea    rdi,[rsp+0x28]
    0x20a4a3b: lea    rdx,[rsp+0x8]
    0x20a4a40: mov    rsi,r14
    0x20a4a43: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a4a48: lea    rdi,[rsp+0x18]
    0x20a4a4d: xor    esi,esi
    0x20a4a4f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a4a54: lea    rdi,[rsp+0x28]
    0x20a4a59: lea    rsi,[rsp+0x18]
    0x20a4a5e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a4a63: test   al,al
    0x20a4a65: je     20a4a7b
    0x20a4a67: lea    rdi,[rsp+0x10]
    0x20a4a6c: lea    rdx,[rsp+0x8]
    0x20a4a71: mov    rsi,r14
    0x20a4a74: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a4a79: jmp    20a4a87
    0x20a4a7b: lea    rdi,[rsp+0x10]
    0x20a4a80: xor    esi,esi
    0x20a4a82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a4a87: lea    rsi,[rsp+0x10]
    0x20a4a8c: mov    rdi,r14
    0x20a4a8f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a4a94: lea    rsi,[r12+0x128]
    0x20a4a9c: lea    rdi,[rsp+0x10]
    0x20a4aa1: lea    rdx,[rsp+0x8]
    0x20a4aa6: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a4aab: add    r12,0x118
    0x20a4ab2: lea    rsi,[rsp+0x10]
    0x20a4ab7: mov    rdi,r12
    0x20a4aba: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a4abf: lea    rdi,[rsp+0x48]
    0x20a4ac4: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x20a4ac9: mov    al,0x1
    0x20a4acb: jmp    20a4a0b
    0x20a4ad0: jmp    20a4ada
    0x20a4ad2: jmp    20a4ada
    0x20a4ad4: jmp    20a4ada
    0x20a4ad6: jmp    20a4ada
    0x20a4ad8: jmp    20a4ada
    0x20a4ada: mov    rbx,rax
    0x20a4add: lea    rdi,[rsp+0x48]
    0x20a4ae2: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x20a4ae7: mov    rdi,rbx
    0x20a4aea: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a47a0);
}

// XP2 pending 0x20a5050
bool Economic::TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building) {
    /* XP2 assembly
    0x20a5050: push   rbp
    0x20a5051: push   r15
    0x20a5053: push   r14
    0x20a5055: push   r13
    0x20a5057: push   r12
    0x20a5059: push   rbx
    0x20a505a: sub    rsp,0x98
    0x20a5061: mov    ebp,edx
    0x20a5063: mov    r13,rsi
    0x20a5066: mov    r12,rdi
    0x20a5069: xor    ebx,ebx
    0x20a506b: test   r13,r13
    0x20a506e: je     20a5418
    0x20a5074: cmp    ebp,0xffffffff
    0x20a5077: je     20a5418
    0x20a507d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20a5082: mov    rdi,rax
    0x20a5085: mov    esi,ebp
    0x20a5087: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x20a508c: mov    rdi,rax
    0x20a508f: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x20a5094: test   al,al
    0x20a5096: je     20a509f
    0x20a5098: xor    ebx,ebx
    0x20a509a: jmp    20a5418
    0x20a509f: lea    rbx,[r12+0x228]
    0x20a50a7: mov    rdi,rbx
    0x20a50aa: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a50af: mov    esi,0x1
    0x20a50b4: mov    rdi,rax
    0x20a50b7: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a50bc: mov    QWORD PTR [rsp+0x20],rax
    0x20a50c1: mov    rdi,rbx
    0x20a50c4: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a50c9: xor    ebx,ebx
    0x20a50cb: xor    esi,esi
    0x20a50cd: mov    rdi,rax
    0x20a50d0: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a50d5: mov    QWORD PTR [rsp+0x28],rax
    0x20a50da: lea    rdi,[rsp+0x48]
    0x20a50df: movss  xmm0,DWORD PTR [rip+0xd5726d]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20a50e7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20a50ec: mov    rdi,r13
    0x20a50ef: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20a50f4: mov    r14,rax
    0x20a50f7: lea    r15,[rsp+0x58]
    0x20a50fc: mov    rdi,r15
    0x20a50ff: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x20a5104: xor    edx,edx
    0x20a5106: xor    r8d,r8d
    0x20a5109: xor    r9d,r9d
    0x20a510c: mov    rdi,r14
    0x20a510f: mov    esi,ebp
    0x20a5111: mov    rcx,r15
    0x20a5114: push   0x0
    0x20a5116: push   0x0
    0x20a5118: push   0x0
    0x20a511a: push   0x0
    0x20a511c: call   1e6fea0 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*, bool, bool, bool, bool, bool) const@plt>
    0x20a5121: add    rsp,0x20
    0x20a5125: test   al,al
    0x20a5127: je     20a5418
    0x20a512d: mov    rdi,r13
    0x20a5130: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x20a5135: mov    r14,QWORD PTR [rip+0x1a678c4]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20a513c: mov    esi,DWORD PTR [r14]
    0x20a513f: mov    rdi,rax
    0x20a5142: mov    edx,ebp
    0x20a5144: call   1ebc680 <GameCore::City::Gold::GetBuildingPurchaseCost(GameCore::YieldTypes, GameCore::BuildingTypes) const@plt>
    0x20a5149: lea    r15,[rsp+0x8]
    0x20a514e: mov    rdi,r15
    0x20a5151: mov    esi,eax
    0x20a5153: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5158: mov    rdi,r13
    0x20a515b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20a5160: lea    rdi,[rsp+0x40]
    0x20a5165: xor    ecx,ecx
    0x20a5167: mov    rsi,rax
    0x20a516a: mov    edx,ebp
    0x20a516c: call   1e52ca0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::BuildingTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x20a5171: lea    rbx,[rsp+0x90]
    0x20a5179: mov    rdi,rbx
    0x20a517c: mov    rsi,r15
    0x20a517f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20a5184: mov    edx,DWORD PTR [r14]
    0x20a5187: mov    QWORD PTR [rsp+0x50],r12
    0x20a518c: mov    rcx,QWORD PTR [r12+0xa0]
    0x20a5194: lea    r15,[rsp+0x88]
    0x20a519c: mov    rdi,r15
    0x20a519f: mov    rsi,rbx
    0x20a51a2: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20a51a7: lea    rbx,[rsp+0x10]
    0x20a51ac: movss  xmm0,DWORD PTR [rip+0xd55ab0]        # 2dfac64 <_fini+0xc90>
    0x20a51b4: mov    rdi,rbx
    0x20a51b7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20a51bc: lea    r12,[rsp+0x58]
    0x20a51c1: mov    rdi,r12
    0x20a51c4: mov    rsi,r15
    0x20a51c7: mov    rdx,rbx
    0x20a51ca: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a51cf: lea    rdi,[rsp+0x40]
    0x20a51d4: mov    rsi,r12
    0x20a51d7: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a51dc: test   al,al
    0x20a51de: jne    20a5098
    0x20a51e4: lea    rbx,[rsp+0x58]
    0x20a51e9: xor    esi,esi
    0x20a51eb: mov    rdi,rbx
    0x20a51ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a51f3: lea    rdi,[rsp+0x8]
    0x20a51f8: mov    rsi,rbx
    0x20a51fb: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20a5200: test   al,al
    0x20a5202: je     20a5098
    0x20a5208: lea    rbx,[rsp+0x80]
    0x20a5210: mov    rdi,rbx
    0x20a5213: mov    rsi,QWORD PTR [rsp+0x20]
    0x20a5218: mov    rdx,QWORD PTR [rsp+0x28]
    0x20a521d: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a5222: lea    rsi,[rsp+0x8]
    0x20a5227: mov    rdi,rbx
    0x20a522a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a522f: test   al,al
    0x20a5231: je     20a5098
    0x20a5237: lea    rbx,[rsp+0x10]
    0x20a523c: lea    rsi,[rsp+0x48]
    0x20a5241: lea    rdx,[rsp+0x8]
    0x20a5246: mov    rdi,rbx
    0x20a5249: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a524e: mov    rdi,QWORD PTR [rsp+0x20]
    0x20a5253: mov    rsi,rbx
    0x20a5256: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a525b: test   al,al
    0x20a525d: je     20a5266
    0x20a525f: mov    rbx,QWORD PTR [rsp+0x50]
    0x20a5264: jmp    20a52a7
    0x20a5266: lea    r14,[rsp+0x78]
    0x20a526b: mov    esi,0x2
    0x20a5270: mov    rdi,r14
    0x20a5273: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5278: lea    rbx,[rsp+0x18]
    0x20a527d: lea    rsi,[rsp+0x8]
    0x20a5282: mov    rdi,rbx
    0x20a5285: mov    rdx,r14
    0x20a5288: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a528d: mov    rdi,QWORD PTR [rsp+0x28]
    0x20a5292: mov    rsi,rbx
    0x20a5295: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a529a: test   al,al
    0x20a529c: mov    rbx,QWORD PTR [rsp+0x50]
    0x20a52a1: je     20a5098
    0x20a52a7: lea    rdi,[rsp+0x58]
    0x20a52ac: call   1eeea20 <GameCore::City::Commands::Request::Request()@plt>
    0x20a52b1: mov    rdi,r13
    0x20a52b4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20a52b9: mov    rcx,QWORD PTR [rip+0x1a67740]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20a52c0: mov    edx,DWORD PTR [rcx]
    0x20a52c2: lea    rcx,[rsp+0x58]
    0x20a52c7: mov    edi,ebp
    0x20a52c9: mov    rsi,rax
    0x20a52cc: call   1e9d8a0 <GameCore::City::Commands::Purchase::MakeRequest(GameCore::BuildingTypes, GameCore::PlotCoord const&, GameCore::YieldTypes, GameCore::City::Commands::Request*)@plt>
    0x20a52d1: test   al,al
    0x20a52d3: je     20a535c
    0x20a52d9: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x20a52de: mov    rbp,QWORD PTR [rax]
    0x20a52e1: lea    rcx,[rsp+0x58]
    0x20a52e6: xor    edx,edx
    0x20a52e8: xor    r8d,r8d
    0x20a52eb: xor    r9d,r9d
    0x20a52ee: mov    rdi,rax
    0x20a52f1: mov    rsi,r13
    0x20a52f4: call   QWORD PTR [rbp+0x50]
    0x20a52f7: test   al,al
    0x20a52f9: je     20a535c
    0x20a52fb: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x20a5300: mov    rbp,QWORD PTR [rax]
    0x20a5303: lea    rcx,[rsp+0x58]
    0x20a5308: xor    edx,edx
    0x20a530a: mov    rdi,rax
    0x20a530d: mov    rsi,r13
    0x20a5310: call   QWORD PTR [rbp+0x58]
    0x20a5313: lea    rdi,[rsp+0x38]
    0x20a5318: lea    rsi,[rsp+0x8]
    0x20a531d: mov    rdx,QWORD PTR [rsp+0x20]
    0x20a5322: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a5327: lea    rdi,[rsp+0x18]
    0x20a532c: xor    esi,esi
    0x20a532e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5333: lea    rdi,[rsp+0x38]
    0x20a5338: lea    rsi,[rsp+0x18]
    0x20a533d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a5342: test   al,al
    0x20a5344: je     20a5363
    0x20a5346: lea    rdi,[rsp+0x10]
    0x20a534b: lea    rsi,[rsp+0x8]
    0x20a5350: mov    rdx,QWORD PTR [rsp+0x20]
    0x20a5355: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a535a: jmp    20a536f
    0x20a535c: xor    ebx,ebx
    0x20a535e: jmp    20a540e
    0x20a5363: lea    rdi,[rsp+0x10]
    0x20a5368: xor    esi,esi
    0x20a536a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a536f: lea    rsi,[rsp+0x10]
    0x20a5374: mov    rdi,QWORD PTR [rsp+0x28]
    0x20a5379: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a537e: lea    rdi,[rsp+0x30]
    0x20a5383: lea    rdx,[rsp+0x8]
    0x20a5388: mov    rsi,QWORD PTR [rsp+0x20]
    0x20a538d: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a5392: lea    rdi,[rsp+0x18]
    0x20a5397: xor    esi,esi
    0x20a5399: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a539e: lea    rdi,[rsp+0x30]
    0x20a53a3: lea    rsi,[rsp+0x18]
    0x20a53a8: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a53ad: test   al,al
    0x20a53af: je     20a53c7
    0x20a53b1: lea    rdi,[rsp+0x10]
    0x20a53b6: lea    rdx,[rsp+0x8]
    0x20a53bb: mov    rsi,QWORD PTR [rsp+0x20]
    0x20a53c0: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a53c5: jmp    20a53d3
    0x20a53c7: lea    rdi,[rsp+0x10]
    0x20a53cc: xor    esi,esi
    0x20a53ce: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a53d3: lea    rsi,[rsp+0x10]
    0x20a53d8: mov    rdi,QWORD PTR [rsp+0x20]
    0x20a53dd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a53e2: lea    rsi,[rbx+0x128]
    0x20a53e9: lea    rdi,[rsp+0x10]
    0x20a53ee: lea    rdx,[rsp+0x8]
    0x20a53f3: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a53f8: add    rbx,0x118
    0x20a53ff: lea    rsi,[rsp+0x10]
    0x20a5404: mov    rdi,rbx
    0x20a5407: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a540c: mov    bl,0x1
    0x20a540e: lea    rdi,[rsp+0x58]
    0x20a5413: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x20a5418: mov    eax,ebx
    0x20a541a: add    rsp,0x98
    0x20a5421: pop    rbx
    0x20a5422: pop    r12
    0x20a5424: pop    r13
    0x20a5426: pop    r14
    0x20a5428: pop    r15
    0x20a542a: pop    rbp
    0x20a542b: ret
    0x20a542c: jmp    20a5434
    0x20a542e: jmp    20a5434
    0x20a5430: jmp    20a5434
    0x20a5432: jmp    20a5434
    0x20a5434: mov    rbx,rax
    0x20a5437: lea    rdi,[rsp+0x58]
    0x20a543c: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x20a5441: mov    rdi,rbx
    0x20a5444: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a5050);
}

// XP2 pending 0x20a5450
bool Economic::TryUpgradeUnit(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x20a5450: push   rbp
    0x20a5451: push   r15
    0x20a5453: push   r14
    0x20a5455: push   r13
    0x20a5457: push   r12
    0x20a5459: push   rbx
    0x20a545a: sub    rsp,0x68
    0x20a545e: mov    r14,rsi
    0x20a5461: mov    r15,rdi
    0x20a5464: lea    rbx,[r15+0x228]
    0x20a546b: mov    rdi,rbx
    0x20a546e: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5473: mov    esi,0x1
    0x20a5478: mov    rdi,rax
    0x20a547b: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5480: mov    r13,rax
    0x20a5483: mov    rdi,rbx
    0x20a5486: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a548b: xor    esi,esi
    0x20a548d: mov    rdi,rax
    0x20a5490: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5495: mov    r12,rax
    0x20a5498: lea    rdi,[rsp+0x48]
    0x20a549d: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x20a54a2: call   1eb4bf0 <GameCore::Unit::Commands::Upgrade::GetCommandType()@plt>
    0x20a54a7: mov    DWORD PTR [rsp+0x48],eax
    0x20a54ab: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x20a54b0: mov    rdi,rax
    0x20a54b3: mov    rsi,r14
    0x20a54b6: call   1ea9580 <GameCore::Unit::Upgrade::Manager::GetUpgradeCost(GameCore::Unit::Instance const*) const@plt>
    0x20a54bb: lea    rdi,[rsp+0x10]
    0x20a54c0: mov    esi,eax
    0x20a54c2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a54c7: lea    rdi,[rsp+0x30]
    0x20a54cc: mov    rsi,r12
    0x20a54cf: mov    rdx,r13
    0x20a54d2: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a54d7: lea    rdi,[rsp+0x30]
    0x20a54dc: lea    rsi,[rsp+0x10]
    0x20a54e1: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20a54e6: test   al,al
    0x20a54e8: je     20a5536
    0x20a54ea: lea    rdi,[rsp+0x28]
    0x20a54ef: lea    rsi,[rsp+0x10]
    0x20a54f4: mov    rdx,r13
    0x20a54f7: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a54fc: lea    rdi,[rsp+0x18]
    0x20a5501: xor    esi,esi
    0x20a5503: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5508: lea    rdi,[rsp+0x28]
    0x20a550d: lea    rsi,[rsp+0x18]
    0x20a5512: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a5517: test   al,al
    0x20a5519: je     20a5654
    0x20a551f: lea    rdi,[rsp+0x8]
    0x20a5524: lea    rsi,[rsp+0x10]
    0x20a5529: mov    rdx,r13
    0x20a552c: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a5531: jmp    20a5660
    0x20a5536: lea    rdi,[r15+0x128]
    0x20a553d: lea    r13,[rsp+0x10]
    0x20a5542: mov    QWORD PTR [rsp+0x40],rdi
    0x20a5547: mov    rsi,r13
    0x20a554a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a554f: test   al,al
    0x20a5551: je     20a572e
    0x20a5557: mov    QWORD PTR [rsp+0x38],r14
    0x20a555c: mov    rdi,rbx
    0x20a555f: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5564: mov    rbp,rax
    0x20a5567: mov    rdi,rbp
    0x20a556a: call   1dfffa0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::begin()@plt>
    0x20a556f: mov    rbx,rax
    0x20a5572: mov    rdi,rbp
    0x20a5575: call   1ef83b0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::end()@plt>
    0x20a557a: mov    rbp,rax
    0x20a557d: cmp    rbx,rbp
    0x20a5580: je     20a560f
    0x20a5586: add    r15,0x118
    0x20a558d: add    rbp,0xfffffffffffffffc
    0x20a5591: lea    r14,[rsp+0x18]
    0x20a5596: lea    r12,[rsp+0x8]
    0x20a559b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20a55a0: mov    rdi,r13
    0x20a55a3: mov    rsi,rbx
    0x20a55a6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a55ab: test   al,al
    0x20a55ad: mov    rsi,rbx
    0x20a55b0: cmovne rsi,r13
    0x20a55b4: mov    rdi,r14
    0x20a55b7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20a55bc: mov    rdi,r13
    0x20a55bf: mov    rsi,r14
    0x20a55c2: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a55c7: mov    rdi,rbx
    0x20a55ca: mov    rsi,r14
    0x20a55cd: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a55d2: mov    rdi,r12
    0x20a55d5: mov    rsi,QWORD PTR [rsp+0x40]
    0x20a55da: mov    rdx,r14
    0x20a55dd: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a55e2: mov    rdi,r15
    0x20a55e5: mov    rsi,r12
    0x20a55e8: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a55ed: xor    esi,esi
    0x20a55ef: mov    rdi,r12
    0x20a55f2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a55f7: mov    rdi,r13
    0x20a55fa: mov    rsi,r12
    0x20a55fd: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x20a5602: test   al,al
    0x20a5604: jne    20a560f
    0x20a5606: cmp    rbp,rbx
    0x20a5609: lea    rbx,[rbx+0x4]
    0x20a560d: jne    20a55a0
    0x20a560f: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x20a5614: mov    r14,QWORD PTR [rsp+0x38]
    0x20a5619: mov    rbp,QWORD PTR [rax]
    0x20a561c: lea    rdx,[rsp+0x48]
    0x20a5621: xor    ecx,ecx
    0x20a5623: xor    r8d,r8d
    0x20a5626: mov    rdi,rax
    0x20a5629: mov    rsi,r14
    0x20a562c: call   QWORD PTR [rbp+0x50]
    0x20a562f: test   al,al
    0x20a5631: je     20a572e
    0x20a5637: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x20a563c: mov    rcx,QWORD PTR [rax]
    0x20a563f: mov    bl,0x1
    0x20a5641: lea    rdx,[rsp+0x48]
    0x20a5646: mov    rdi,rax
    0x20a5649: mov    rsi,r14
    0x20a564c: call   QWORD PTR [rcx+0x60]
    0x20a564f: jmp    20a5730
    0x20a5654: lea    rdi,[rsp+0x8]
    0x20a5659: xor    esi,esi
    0x20a565b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5660: lea    rsi,[rsp+0x8]
    0x20a5665: mov    rdi,r12
    0x20a5668: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a566d: lea    rdi,[rsp+0x20]
    0x20a5672: lea    rdx,[rsp+0x10]
    0x20a5677: mov    rsi,r13
    0x20a567a: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a567f: lea    rdi,[rsp+0x18]
    0x20a5684: xor    esi,esi
    0x20a5686: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a568b: lea    rdi,[rsp+0x20]
    0x20a5690: lea    rsi,[rsp+0x18]
    0x20a5695: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a569a: test   al,al
    0x20a569c: je     20a56b2
    0x20a569e: lea    rdi,[rsp+0x8]
    0x20a56a3: lea    rdx,[rsp+0x10]
    0x20a56a8: mov    rsi,r13
    0x20a56ab: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a56b0: jmp    20a56be
    0x20a56b2: lea    rdi,[rsp+0x8]
    0x20a56b7: xor    esi,esi
    0x20a56b9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a56be: lea    rsi,[rsp+0x8]
    0x20a56c3: mov    rdi,r13
    0x20a56c6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a56cb: lea    rsi,[r15+0x128]
    0x20a56d2: lea    rdi,[rsp+0x8]
    0x20a56d7: lea    rdx,[rsp+0x10]
    0x20a56dc: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a56e1: add    r15,0x118
    0x20a56e8: lea    rsi,[rsp+0x8]
    0x20a56ed: mov    rdi,r15
    0x20a56f0: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a56f5: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x20a56fa: mov    rbp,QWORD PTR [rax]
    0x20a56fd: lea    rdx,[rsp+0x48]
    0x20a5702: xor    ecx,ecx
    0x20a5704: xor    r8d,r8d
    0x20a5707: mov    rdi,rax
    0x20a570a: mov    rsi,r14
    0x20a570d: call   QWORD PTR [rbp+0x50]
    0x20a5710: test   al,al
    0x20a5712: je     20a572e
    0x20a5714: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x20a5719: mov    rcx,QWORD PTR [rax]
    0x20a571c: mov    bl,0x1
    0x20a571e: lea    rdx,[rsp+0x48]
    0x20a5723: mov    rdi,rax
    0x20a5726: mov    rsi,r14
    0x20a5729: call   QWORD PTR [rcx+0x60]
    0x20a572c: jmp    20a5730
    0x20a572e: xor    ebx,ebx
    0x20a5730: lea    rdi,[rsp+0x48]
    0x20a5735: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x20a573a: mov    eax,ebx
    0x20a573c: add    rsp,0x68
    0x20a5740: pop    rbx
    0x20a5741: pop    r12
    0x20a5743: pop    r13
    0x20a5745: pop    r14
    0x20a5747: pop    r15
    0x20a5749: pop    rbp
    0x20a574a: ret
    0x20a574b: jmp    20a575b
    0x20a574d: jmp    20a575b
    0x20a574f: jmp    20a575b
    0x20a5751: jmp    20a575b
    0x20a5753: jmp    20a575b
    0x20a5755: jmp    20a575b
    0x20a5757: jmp    20a575b
    0x20a5759: jmp    20a575b
    0x20a575b: mov    rbx,rax
    0x20a575e: lea    rdi,[rsp+0x48]
    0x20a5763: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x20a5768: mov    rdi,rbx
    0x20a576b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a5450);
}

// XP2 pending 0x20a5770
bool Economic::CanPurchasePlot(const GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x20a5770: push   r15
    0x20a5772: push   r14
    0x20a5774: push   r13
    0x20a5776: push   r12
    0x20a5778: push   rbx
    0x20a5779: sub    rsp,0x20
    0x20a577d: mov    r14,rsi
    0x20a5780: mov    rbx,rdi
    0x20a5783: mov    rdi,r14
    0x20a5786: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x20a578b: test   al,al
    0x20a578d: je     20a5836
    0x20a5793: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a579a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20a579f: mov    rdi,rax
    0x20a57a2: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20a57a7: mov    rbx,rax
    0x20a57aa: mov    rdi,rbx
    0x20a57ad: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x20a57b2: mov    QWORD PTR [rsp+0x10],rax
    0x20a57b7: mov    rdi,rbx
    0x20a57ba: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x20a57bf: mov    QWORD PTR [rsp+0x8],rax
    0x20a57c4: lea    rdi,[rsp+0x10]
    0x20a57c9: lea    rsi,[rsp+0x8]
    0x20a57ce: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20a57d3: test   al,al
    0x20a57d5: je     20a5836
    0x20a57d7: lea    r13,[rsp+0x10]
    0x20a57dc: lea    r15,[rsp+0x18]
    0x20a57e1: lea    r12,[rsp+0x8]
    0x20a57e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20a57f0: mov    rdi,r13
    0x20a57f3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20a57f8: mov    rdi,rax
    0x20a57fb: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x20a5800: mov    rbx,rax
    0x20a5803: mov    rdi,r15
    0x20a5806: mov    rsi,r14
    0x20a5809: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20a580e: xor    edx,edx
    0x20a5810: mov    rdi,rbx
    0x20a5813: mov    rsi,r15
    0x20a5816: call   1fb1780 <GameCore::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord, bool) const@plt>
    0x20a581b: test   eax,eax
    0x20a581d: jg     20a5846
    0x20a581f: mov    rdi,r13
    0x20a5822: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20a5827: mov    rdi,r13
    0x20a582a: mov    rsi,r12
    0x20a582d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20a5832: test   al,al
    0x20a5834: jne    20a57f0
    0x20a5836: xor    eax,eax
    0x20a5838: add    rsp,0x20
    0x20a583c: pop    rbx
    0x20a583d: pop    r12
    0x20a583f: pop    r13
    0x20a5841: pop    r14
    0x20a5843: pop    r15
    0x20a5845: ret
    0x20a5846: mov    al,0x1
    0x20a5848: jmp    20a5838
    */
    xp2::unimplemented(0x20a5770);
}

// XP2 pending 0x20a5850
bool Economic::CanAfford(GameCore::FixedPoint cost, xp2::Type<"GameCore::AI::Economic::SAVINGS_TYPE"> savings, GameCore::FixedPoint maxSlushFundPercentage) const {
    /* XP2 assembly
    0x20a5850: push   rbp
    0x20a5851: push   r15
    0x20a5853: push   r14
    0x20a5855: push   r13
    0x20a5857: push   r12
    0x20a5859: push   rbx
    0x20a585a: sub    rsp,0x28
    0x20a585e: mov    r12,rcx
    0x20a5861: mov    QWORD PTR [rsp],rsi
    0x20a5865: mov    rbx,rdi
    0x20a5868: add    rbx,0x238
    0x20a586f: movsxd r15,edx
    0x20a5872: mov    rdi,rbx
    0x20a5875: mov    rsi,r15
    0x20a5878: call   1f0e830 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a587d: mov    r13,rax
    0x20a5880: lea    rbp,[rsp+0x18]
    0x20a5885: mov    esi,0x1
    0x20a588a: mov    rdi,rbp
    0x20a588d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5892: lea    r14,[rsp+0x10]
    0x20a5897: mov    rdi,r14
    0x20a589a: mov    rsi,rbp
    0x20a589d: mov    rdx,r12
    0x20a58a0: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a58a5: lea    rbp,[rsp+0x20]
    0x20a58aa: mov    rdi,rbp
    0x20a58ad: mov    rsi,r14
    0x20a58b0: mov    r14,QWORD PTR [rsp]
    0x20a58b4: mov    rdx,r14
    0x20a58b7: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a58bc: mov    rdi,r13
    0x20a58bf: mov    rsi,rbp
    0x20a58c2: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20a58c7: test   al,al
    0x20a58c9: je     20a5903
    0x20a58cb: mov    rdi,rbx
    0x20a58ce: mov    rsi,r15
    0x20a58d1: call   1f0e830 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a58d6: mov    rbp,rax
    0x20a58d9: xor    esi,esi
    0x20a58db: mov    rdi,rbx
    0x20a58de: call   1f0e830 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a58e3: lea    rbx,[rsp+0x8]
    0x20a58e8: mov    rdi,rbx
    0x20a58eb: mov    rsi,rbp
    0x20a58ee: mov    rdx,rax
    0x20a58f1: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a58f6: mov    rdi,rbx
    0x20a58f9: mov    rsi,r14
    0x20a58fc: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20a5901: jmp    20a5905
    0x20a5903: xor    eax,eax
    0x20a5905: add    rsp,0x28
    0x20a5909: pop    rbx
    0x20a590a: pop    r12
    0x20a590c: pop    r13
    0x20a590e: pop    r14
    0x20a5910: pop    r15
    0x20a5912: pop    rbp
    0x20a5913: ret
    */
    xp2::unimplemented(0x20a5850);
}

// XP2 pending 0x20a5920
void Economic::Spend(GameCore::FixedPoint cost, xp2::Type<"GameCore::AI::Economic::SAVINGS_TYPE"> savings) {
    /* XP2 assembly
    0x20a5920: push   rbp
    0x20a5921: push   r15
    0x20a5923: push   r14
    0x20a5925: push   r13
    0x20a5927: push   r12
    0x20a5929: push   rbx
    0x20a592a: sub    rsp,0x28
    0x20a592e: mov    ebp,edx
    0x20a5930: mov    r14,rsi
    0x20a5933: mov    r13,rdi
    0x20a5936: lea    rbx,[r13+0x228]
    0x20a593d: mov    rdi,rbx
    0x20a5940: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5945: movsxd rsi,ebp
    0x20a5948: mov    rdi,rax
    0x20a594b: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5950: mov    r15,rax
    0x20a5953: mov    rdi,rbx
    0x20a5956: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a595b: xor    esi,esi
    0x20a595d: mov    rdi,rax
    0x20a5960: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5965: mov    r12,rax
    0x20a5968: lea    rbx,[rsp+0x20]
    0x20a596d: mov    rdi,rbx
    0x20a5970: mov    rsi,r14
    0x20a5973: mov    rdx,r15
    0x20a5976: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a597b: lea    rbp,[rsp+0x10]
    0x20a5980: xor    esi,esi
    0x20a5982: mov    rdi,rbp
    0x20a5985: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a598a: mov    rdi,rbx
    0x20a598d: mov    rsi,rbp
    0x20a5990: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a5995: lea    rdi,[rsp+0x8]
    0x20a599a: test   al,al
    0x20a599c: je     20a59ab
    0x20a599e: mov    rsi,r14
    0x20a59a1: mov    rdx,r15
    0x20a59a4: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a59a9: jmp    20a59b2
    0x20a59ab: xor    esi,esi
    0x20a59ad: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a59b2: lea    rsi,[rsp+0x8]
    0x20a59b7: mov    rdi,r12
    0x20a59ba: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a59bf: lea    rbx,[rsp+0x18]
    0x20a59c4: mov    rdi,rbx
    0x20a59c7: mov    rsi,r15
    0x20a59ca: mov    rdx,r14
    0x20a59cd: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a59d2: lea    rbp,[rsp+0x10]
    0x20a59d7: xor    esi,esi
    0x20a59d9: mov    rdi,rbp
    0x20a59dc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a59e1: mov    rdi,rbx
    0x20a59e4: mov    rsi,rbp
    0x20a59e7: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a59ec: lea    rdi,[rsp+0x8]
    0x20a59f1: test   al,al
    0x20a59f3: je     20a5a02
    0x20a59f5: mov    rsi,r15
    0x20a59f8: mov    rdx,r14
    0x20a59fb: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a5a00: jmp    20a5a09
    0x20a5a02: xor    esi,esi
    0x20a5a04: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5a09: lea    rsi,[rsp+0x8]
    0x20a5a0e: mov    rdi,r15
    0x20a5a11: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a5a16: lea    rbx,[r13+0x118]
    0x20a5a1d: add    r13,0x128
    0x20a5a24: lea    rbp,[rsp+0x8]
    0x20a5a29: mov    rdi,rbp
    0x20a5a2c: mov    rsi,r13
    0x20a5a2f: mov    rdx,r14
    0x20a5a32: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a5a37: mov    rdi,rbx
    0x20a5a3a: mov    rsi,rbp
    0x20a5a3d: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a5a42: add    rsp,0x28
    0x20a5a46: pop    rbx
    0x20a5a47: pop    r12
    0x20a5a49: pop    r13
    0x20a5a4b: pop    r14
    0x20a5a4d: pop    r15
    0x20a5a4f: pop    rbp
    0x20a5a50: ret
    */
    xp2::unimplemented(0x20a5920);
}

// XP2 pending 0x20a5a60
GameCore::PlayerTypes Economic::GetOwner() const {
    /* XP2 assembly
    0x20a5a60: mov    rdi,QWORD PTR [rdi+0xa0]
    0x20a5a67: jmp    1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    */
    xp2::unimplemented(0x20a5a60);
}

// XP2 pending 0x20a5a70
void Economic::UnlockNewTradeRoute(GameCore::RouteTypes route) {
    /* XP2 assembly
    0x20a5a70: push   rbx
    0x20a5a71: mov    ebx,esi
    0x20a5a73: add    rdi,0x298
    0x20a5a7a: call   1f87330 <FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic>::edit()@plt>
    0x20a5a7f: mov    rdi,rax
    0x20a5a82: mov    esi,ebx
    0x20a5a84: pop    rbx
    0x20a5a85: jmp    1faf6a0 <GameCore::AI::Trade::Player::UnlockNewRoute(GameCore::RouteTypes)@plt>
    */
    xp2::unimplemented(0x20a5a70);
}

// XP2 pending 0x20a5a90
void Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x20a5a90: push   rbp
    0x20a5a91: push   r15
    0x20a5a93: push   r14
    0x20a5a95: push   r13
    0x20a5a97: push   r12
    0x20a5a99: push   rbx
    0x20a5a9a: sub    rsp,0x88
    0x20a5aa1: mov    ebx,edx
    0x20a5aa3: mov    r13,rdi
    0x20a5aa6: cmp    DWORD PTR [r13+0xb8],esi
    0x20a5aad: jne    20a63a9
    0x20a5ab3: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a5aba: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20a5abf: test   al,al
    0x20a5ac1: jne    20a63a9
    0x20a5ac7: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a5ace: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x20a5ad3: test   al,al
    0x20a5ad5: jne    20a63a9
    0x20a5adb: test   bl,bl
    0x20a5add: je     20a63a9
    0x20a5ae3: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a5aea: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20a5aef: lea    rbp,[rsp+0x80]
    0x20a5af7: mov    rdi,rbp
    0x20a5afa: mov    rsi,rax
    0x20a5afd: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x20a5b02: lea    rdx,[r13+0x128]
    0x20a5b09: lea    rdi,[rsp+0x18]
    0x20a5b0e: mov    rsi,rbp
    0x20a5b11: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a5b16: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a5b1d: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20a5b22: lea    rdi,[rsp+0x30]
    0x20a5b27: mov    rsi,rax
    0x20a5b2a: call   1ecc5e0 <GameCore::Player::Treasury::GetLastIncome() const@plt>
    0x20a5b2f: test   bl,bl
    0x20a5b31: je     20a60b9
    0x20a5b37: lea    rbx,[rsp+0x8]
    0x20a5b3c: xor    esi,esi
    0x20a5b3e: mov    rdi,rbx
    0x20a5b41: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5b46: lea    rdi,[rsp+0x18]
    0x20a5b4b: mov    rsi,rbx
    0x20a5b4e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a5b53: test   al,al
    0x20a5b55: je     20a5b6e
    0x20a5b57: lea    rdi,[r13+0x1a8]
    0x20a5b5e: mov    eax,DWORD PTR [r13+0x1b8]
    0x20a5b65: add    eax,0x1
    0x20a5b68: mov    DWORD PTR [rsp+0x10],eax
    0x20a5b6c: jmp    20a5b7d
    0x20a5b6e: mov    DWORD PTR [rsp+0x10],0x0
    0x20a5b76: lea    rdi,[r13+0x1a8]
    0x20a5b7d: lea    rsi,[rsp+0x10]
    0x20a5b82: call   1f15f10 <FAutoVariable<int, GameCore::AI::Economic>::operator=(int&&)@plt>
    0x20a5b87: lea    rax,[r13+0x118]
    0x20a5b8e: mov    QWORD PTR [rsp+0x40],rax
    0x20a5b93: lea    rdi,[rsp+0x10]
    0x20a5b98: xor    ebp,ebp
    0x20a5b9a: xor    esi,esi
    0x20a5b9c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5ba1: lea    rax,[r13+0x1e8]
    0x20a5ba8: mov    QWORD PTR [rsp+0x48],rax
    0x20a5bad: lea    rax,[r13+0x228]
    0x20a5bb4: mov    QWORD PTR [rsp+0x28],rax
    0x20a5bb9: mov    rax,r13
    0x20a5bbc: lea    rax,[rax+0x238]
    0x20a5bc3: mov    QWORD PTR [rsp+0x38],rax
    0x20a5bc8: lea    r12,[rsp+0x8]
    0x20a5bcd: lea    r15,[rsp+0x20]
    0x20a5bd2: lea    r14,[rsp+0x18]
    0x20a5bd7: nop    WORD PTR [rax+rax*1+0x0]
    0x20a5be0: mov    rdi,QWORD PTR [rsp+0x48]
    0x20a5be5: mov    rsi,rbp
    0x20a5be8: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a5bed: xorps  xmm0,xmm0
    0x20a5bf0: cvtsi2ss xmm0,DWORD PTR [rax]
    0x20a5bf4: xorps  xmm1,xmm1
    0x20a5bf7: cvtsi2ss xmm1,DWORD PTR [r13+0x1d0]
    0x20a5c00: divss  xmm0,xmm1
    0x20a5c04: mov    rdi,r12
    0x20a5c07: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20a5c0c: mov    rdi,r15
    0x20a5c0f: mov    rsi,r12
    0x20a5c12: mov    rdx,r14
    0x20a5c15: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a5c1a: mov    rdi,QWORD PTR [rsp+0x28]
    0x20a5c1f: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5c24: mov    rdi,rax
    0x20a5c27: mov    rsi,rbp
    0x20a5c2a: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5c2f: mov    rdi,rax
    0x20a5c32: mov    rsi,r15
    0x20a5c35: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20a5c3a: mov    rdi,r15
    0x20a5c3d: mov    rsi,r12
    0x20a5c40: mov    rdx,r14
    0x20a5c43: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a5c48: lea    rdi,[rsp+0x10]
    0x20a5c4d: mov    rsi,r15
    0x20a5c50: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20a5c55: mov    rdi,QWORD PTR [rsp+0x38]
    0x20a5c5a: mov    rsi,rbp
    0x20a5c5d: call   1f0e830 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a5c62: mov    rbx,rax
    0x20a5c65: xor    esi,esi
    0x20a5c67: mov    rdi,r15
    0x20a5c6a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5c6f: mov    rdi,rbx
    0x20a5c72: mov    rsi,r15
    0x20a5c75: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a5c7a: test   al,al
    0x20a5c7c: je     20a5cb7
    0x20a5c7e: mov    rdi,QWORD PTR [rsp+0x38]
    0x20a5c83: mov    rsi,rbp
    0x20a5c86: call   1f0e830 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a5c8b: lea    rdi,[rsp+0x10]
    0x20a5c90: mov    rsi,rax
    0x20a5c93: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a5c98: mov    rdi,QWORD PTR [rsp+0x28]
    0x20a5c9d: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5ca2: mov    rdi,rax
    0x20a5ca5: mov    rsi,rbp
    0x20a5ca8: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5cad: xor    esi,esi
    0x20a5caf: mov    rdi,rax
    0x20a5cb2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20a5cb7: add    rbp,0x1
    0x20a5cbb: cmp    rbp,0x4
    0x20a5cbf: jne    20a5be0
    0x20a5cc5: lea    rbx,[r13+0x200]
    0x20a5ccc: mov    rdi,rbx
    0x20a5ccf: call   1f9fbf0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5cd4: mov    r15,QWORD PTR [rip+0x1a66d25]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20a5cdb: movsxd rsi,DWORD PTR [r15]
    0x20a5cde: mov    rdi,rax
    0x20a5ce1: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5ce6: xor    esi,esi
    0x20a5ce8: mov    rdi,rax
    0x20a5ceb: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20a5cf0: lea    rbp,[rsp+0x8]
    0x20a5cf5: xor    esi,esi
    0x20a5cf7: mov    rdi,rbp
    0x20a5cfa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5cff: lea    rdi,[rsp+0x30]
    0x20a5d04: mov    rsi,rbp
    0x20a5d07: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a5d0c: test   al,al
    0x20a5d0e: je     20a5d58
    0x20a5d10: lea    rbp,[rsp+0x20]
    0x20a5d15: movss  xmm0,DWORD PTR [rip+0xd63017]        # 2e08d34 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0xa4>
    0x20a5d1d: mov    rdi,rbp
    0x20a5d20: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20a5d25: lea    r14,[rsp+0x8]
    0x20a5d2a: lea    rsi,[rsp+0x30]
    0x20a5d2f: mov    rdi,r14
    0x20a5d32: mov    rdx,rbp
    0x20a5d35: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a5d3a: mov    rdi,rbx
    0x20a5d3d: call   1f9fbf0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5d42: movsxd rsi,DWORD PTR [r15]
    0x20a5d45: mov    rdi,rax
    0x20a5d48: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5d4d: mov    rdi,rax
    0x20a5d50: mov    rsi,r14
    0x20a5d53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a5d58: mov    esi,0x2
    0x20a5d5d: mov    r12,QWORD PTR [rsp+0x38]
    0x20a5d62: mov    rdi,r12
    0x20a5d65: call   1fa8670 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::at(unsigned long) const@plt>
    0x20a5d6a: mov    rbx,rax
    0x20a5d6d: lea    rbp,[rsp+0x8]
    0x20a5d72: mov    esi,0x96
    0x20a5d77: mov    rdi,rbp
    0x20a5d7a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5d7f: mov    rdi,rbx
    0x20a5d82: mov    rsi,rbp
    0x20a5d85: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a5d8a: test   al,al
    0x20a5d8c: je     20a5e07
    0x20a5d8e: mov    esi,0x2
    0x20a5d93: mov    rdi,r12
    0x20a5d96: call   1fa8670 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::at(unsigned long) const@plt>
    0x20a5d9b: mov    rbx,rax
    0x20a5d9e: lea    rbp,[rsp+0x20]
    0x20a5da3: mov    esi,0x96
    0x20a5da8: mov    rdi,rbp
    0x20a5dab: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5db0: lea    r14,[rsp+0x8]
    0x20a5db5: mov    rdi,r14
    0x20a5db8: mov    rsi,rbx
    0x20a5dbb: mov    rdx,rbp
    0x20a5dbe: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a5dc3: mov    rbx,QWORD PTR [rsp+0x28]
    0x20a5dc8: mov    rdi,rbx
    0x20a5dcb: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5dd0: xor    esi,esi
    0x20a5dd2: mov    rdi,rax
    0x20a5dd5: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5dda: mov    rdi,rax
    0x20a5ddd: mov    rsi,r14
    0x20a5de0: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20a5de5: mov    rdi,rbx
    0x20a5de8: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5ded: mov    esi,0x2
    0x20a5df2: mov    rdi,rax
    0x20a5df5: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5dfa: mov    esi,0x96
    0x20a5dff: mov    rdi,rax
    0x20a5e02: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20a5e07: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x20a5e0c: mov    r14,rax
    0x20a5e0f: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20a5e14: mov    rbx,rax
    0x20a5e17: mov    rdi,rbx
    0x20a5e1a: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x20a5e1f: mov    rbp,rax
    0x20a5e22: mov    rdi,rbx
    0x20a5e25: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x20a5e2a: mov    r15,rax
    0x20a5e2d: cmp    rbp,r15
    0x20a5e30: je     20a5e70
    0x20a5e32: add    rbp,0x8
    0x20a5e36: xor    ebx,ebx
    0x20a5e38: nop    DWORD PTR [rax+rax*1+0x0]
    0x20a5e40: mov    rdi,QWORD PTR [rbp-0x8]
    0x20a5e44: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x20a5e49: mov    rdi,r14
    0x20a5e4c: mov    esi,eax
    0x20a5e4e: call   1fb9128 <GameCore::Game::GreatPeople::IsClassAvailable(GameCore::GreatPersonClassTypes) const@plt>
    0x20a5e53: lea    rdx,[rbp+0x8]
    0x20a5e57: mov    cl,0x1
    0x20a5e59: test   al,al
    0x20a5e5b: jne    20a5e5f
    0x20a5e5d: mov    ecx,ebx
    0x20a5e5f: jne    20a5e6b
    0x20a5e61: cmp    r15,rbp
    0x20a5e64: mov    rbp,rdx
    0x20a5e67: mov    ebx,ecx
    0x20a5e69: jne    20a5e40
    0x20a5e6b: test   cl,0x1
    0x20a5e6e: jne    20a5ec1
    0x20a5e70: mov    esi,0x3
    0x20a5e75: mov    rdi,r12
    0x20a5e78: call   1fa8670 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::at(unsigned long) const@plt>
    0x20a5e7d: mov    rbx,rax
    0x20a5e80: mov    rbp,QWORD PTR [rsp+0x28]
    0x20a5e85: mov    rdi,rbp
    0x20a5e88: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5e8d: xor    esi,esi
    0x20a5e8f: mov    rdi,rax
    0x20a5e92: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5e97: mov    rdi,rax
    0x20a5e9a: mov    rsi,rbx
    0x20a5e9d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20a5ea2: mov    rdi,rbp
    0x20a5ea5: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5eaa: mov    esi,0x3
    0x20a5eaf: mov    rdi,rax
    0x20a5eb2: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5eb7: xor    esi,esi
    0x20a5eb9: mov    rdi,rax
    0x20a5ebc: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20a5ec1: lea    rbx,[rsp+0x8]
    0x20a5ec6: lea    r14,[rsp+0x18]
    0x20a5ecb: lea    rbp,[rsp+0x10]
    0x20a5ed0: mov    rdi,rbx
    0x20a5ed3: mov    rsi,r14
    0x20a5ed6: mov    rdx,rbp
    0x20a5ed9: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a5ede: mov    rdi,QWORD PTR [rsp+0x28]
    0x20a5ee3: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5ee8: xor    esi,esi
    0x20a5eea: mov    rdi,rax
    0x20a5eed: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5ef2: mov    rdi,rax
    0x20a5ef5: mov    rsi,rbx
    0x20a5ef8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20a5efd: mov    rdi,rbp
    0x20a5f00: mov    rsi,r14
    0x20a5f03: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a5f08: xor    esi,esi
    0x20a5f0a: mov    rdi,r12
    0x20a5f0d: call   1f0e830 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a5f12: mov    rbx,rax
    0x20a5f15: lea    rbp,[rsp+0x8]
    0x20a5f1a: xor    esi,esi
    0x20a5f1c: mov    rdi,rbp
    0x20a5f1f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5f24: mov    rdi,rbx
    0x20a5f27: mov    rsi,rbp
    0x20a5f2a: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a5f2f: test   al,al
    0x20a5f31: je     20a605b
    0x20a5f37: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a5f3e: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20a5f43: lea    rbx,[rsp+0x78]
    0x20a5f48: mov    rdi,rbx
    0x20a5f4b: mov    rsi,rax
    0x20a5f4e: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x20a5f53: lea    rbp,[rsp+0x8]
    0x20a5f58: xor    esi,esi
    0x20a5f5a: mov    rdi,rbp
    0x20a5f5d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a5f62: mov    rdi,rbx
    0x20a5f65: mov    rsi,rbp
    0x20a5f68: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x20a5f6d: test   al,al
    0x20a5f6f: je     20a5fb8
    0x20a5f71: mov    rdi,QWORD PTR [rsp+0x28]
    0x20a5f76: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5f7b: mov    rbp,rax
    0x20a5f7e: mov    rdi,rbp
    0x20a5f81: call   1dfffa0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::begin()@plt>
    0x20a5f86: mov    rbx,rax
    0x20a5f89: mov    rdi,rbp
    0x20a5f8c: call   1ef83b0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::end()@plt>
    0x20a5f91: mov    rbp,rax
    0x20a5f94: cmp    rbx,rbp
    0x20a5f97: je     20a605b
    0x20a5f9d: nop    DWORD PTR [rax]
    0x20a5fa0: xor    esi,esi
    0x20a5fa2: mov    rdi,rbx
    0x20a5fa5: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20a5faa: add    rbx,0x4
    0x20a5fae: cmp    rbp,rbx
    0x20a5fb1: jne    20a5fa0
    0x20a5fb3: jmp    20a605b
    0x20a5fb8: xor    esi,esi
    0x20a5fba: mov    rdi,r12
    0x20a5fbd: call   1f0e830 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a5fc2: lea    r14,[rsp+0x8]
    0x20a5fc7: mov    rdi,r14
    0x20a5fca: mov    rsi,rax
    0x20a5fcd: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x20a5fd2: mov    rbx,QWORD PTR [rsp+0x28]
    0x20a5fd7: mov    rdi,rbx
    0x20a5fda: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5fdf: xor    esi,esi
    0x20a5fe1: mov    rdi,rax
    0x20a5fe4: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a5fe9: xor    esi,esi
    0x20a5feb: mov    rdi,rax
    0x20a5fee: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20a5ff3: mov    rdi,rbx
    0x20a5ff6: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a5ffb: mov    rbx,rax
    0x20a5ffe: mov    rdi,rbx
    0x20a6001: call   1dfffa0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::begin()@plt>
    0x20a6006: mov    rbp,rax
    0x20a6009: mov    rdi,rbx
    0x20a600c: call   1ef83b0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::end()@plt>
    0x20a6011: mov    r15,rax
    0x20a6014: cmp    rbp,r15
    0x20a6017: je     20a605b
    0x20a6019: lea    rbx,[rsp+0x20]
    0x20a601e: xchg   ax,ax
    0x20a6020: mov    rdi,r14
    0x20a6023: mov    rsi,rbp
    0x20a6026: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a602b: test   al,al
    0x20a602d: mov    rsi,rbp
    0x20a6030: cmovne rsi,r14
    0x20a6034: mov    rdi,rbx
    0x20a6037: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20a603c: mov    rdi,rbp
    0x20a603f: mov    rsi,rbx
    0x20a6042: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a6047: mov    rdi,r14
    0x20a604a: mov    rsi,rbx
    0x20a604d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a6052: add    rbp,0x4
    0x20a6056: cmp    r15,rbp
    0x20a6059: jne    20a6020
    0x20a605b: lea    rbx,[rsp+0x8]
    0x20a6060: xor    ebp,ebp
    0x20a6062: xor    esi,esi
    0x20a6064: mov    rdi,rbx
    0x20a6067: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a606c: nop    DWORD PTR [rax+0x0]
    0x20a6070: mov    rdi,r12
    0x20a6073: mov    rsi,rbp
    0x20a6076: call   1f0e830 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a607b: mov    rdi,rbx
    0x20a607e: mov    rsi,rax
    0x20a6081: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20a6086: add    rbp,0x1
    0x20a608a: cmp    rbp,0x4
    0x20a608e: jne    20a6070
    0x20a6090: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a6097: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20a609c: lea    rbx,[rsp+0x20]
    0x20a60a1: mov    rdi,rbx
    0x20a60a4: mov    rsi,rax
    0x20a60a7: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x20a60ac: mov    rdi,QWORD PTR [rsp+0x40]
    0x20a60b1: mov    rsi,rbx
    0x20a60b4: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a60b9: lea    r15,[r13+0x270]
    0x20a60c0: mov    rdi,r15
    0x20a60c3: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a60c8: mov    rbp,rax
    0x20a60cb: mov    rdi,r15
    0x20a60ce: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a60d3: mov    rdi,rax
    0x20a60d6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20a60db: mov    rbx,rax
    0x20a60de: mov    rdi,r15
    0x20a60e1: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a60e6: mov    rdi,rax
    0x20a60e9: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20a60ee: mov    rdi,rbx
    0x20a60f1: mov    rsi,rax
    0x20a60f4: mov    rdx,r13
    0x20a60f7: call   20a63e0 <GameCore::AI::Control::Handle* std::__1::remove_if<GameCore::AI::Control::Handle*, GameCore::AI::Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, GameCore::AI::Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0)>
    0x20a60fc: mov    rbx,rax
    0x20a60ff: mov    rdi,r15
    0x20a6102: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a6107: mov    rdi,rax
    0x20a610a: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20a610f: mov    rdi,rbp
    0x20a6112: mov    rsi,rbx
    0x20a6115: mov    rdx,rax
    0x20a6118: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x20a611d: mov    rdi,r15
    0x20a6120: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a6125: mov    rdi,rax
    0x20a6128: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20a612d: mov    r14,rax
    0x20a6130: mov    rdi,r15
    0x20a6133: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a6138: mov    rdi,rax
    0x20a613b: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20a6140: mov    r12,rax
    0x20a6143: sub    rax,r14
    0x20a6146: mov    rbx,rax
    0x20a6149: sar    rbx,0x4
    0x20a614d: test   rax,rax
    0x20a6150: jle    20a6162
    0x20a6152: mov    rdi,rbx
    0x20a6155: call   1ee4920 <std::__1::pair<GameCore::AI::Control::Handle*, long> std::__1::get_temporary_buffer<GameCore::AI::Control::Handle>(long)@plt>
    0x20a615a: mov    rbp,rax
    0x20a615d: mov    r9,rdx
    0x20a6160: jmp    20a6167
    0x20a6162: xor    ebp,ebp
    0x20a6164: xor    r9d,r9d
    0x20a6167: lea    rdx,[rsp+0x10]
    0x20a616c: mov    rdi,r14
    0x20a616f: mov    rsi,r12
    0x20a6172: mov    rcx,rbx
    0x20a6175: mov    r8,rbp
    0x20a6178: call   20a7590 <void std::__1::__stable_sort<GameCore::AI::Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_1&, GameCore::AI::Control::Handle*>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, GameCore::AI::Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_1&, std::__1::iterator_traits<GameCore::AI::Control::Handle*>::difference_type, std::__1::iterator_traits<GameCore::AI::Control::Handle*>::value_type*, long)>
    0x20a617d: test   rbp,rbp
    0x20a6180: je     20a618a
    0x20a6182: mov    rdi,rbp
    0x20a6185: call   1e79f60 <operator delete(void*)@plt>
    0x20a618a: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a6191: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20a6196: test   al,al
    0x20a6198: jne    20a6392
    0x20a619e: mov    rdi,r15
    0x20a61a1: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a61a6: mov    rbp,rax
    0x20a61a9: mov    rdi,rbp
    0x20a61ac: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20a61b1: mov    rbx,rax
    0x20a61b4: mov    rdi,rbp
    0x20a61b7: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20a61bc: mov    rbp,rax
    0x20a61bf: cmp    rbx,rbp
    0x20a61c2: je     20a6213
    0x20a61c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20a61d0: xor    esi,esi
    0x20a61d2: mov    rdi,rbx
    0x20a61d5: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x20a61da: test   al,al
    0x20a61dc: je     20a620a
    0x20a61de: mov    rdi,rbx
    0x20a61e1: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x20a61e6: mov    rcx,QWORD PTR [rax]
    0x20a61e9: mov    rdi,rax
    0x20a61ec: mov    rsi,r13
    0x20a61ef: call   QWORD PTR [rcx+0x60]
    0x20a61f2: test   al,al
    0x20a61f4: je     20a620a
    0x20a61f6: mov    rdi,rbx
    0x20a61f9: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x20a61fe: mov    rcx,QWORD PTR [rax]
    0x20a6201: mov    rdi,rax
    0x20a6204: mov    rsi,r13
    0x20a6207: call   QWORD PTR [rcx+0x30]
    0x20a620a: add    rbx,0x10
    0x20a620e: cmp    rbp,rbx
    0x20a6211: jne    20a61d0
    0x20a6213: mov    rdi,r13
    0x20a6216: call   1e85310 <GameCore::AI::Economic::PurchaseGreatPeople()@plt>
    0x20a621b: mov    rdi,r13
    0x20a621e: call   1ee1b00 <GameCore::AI::Economic::PurchasePlots()@plt>
    0x20a6223: mov    rdi,r13
    0x20a6226: call   1ea58c0 <GameCore::AI::Economic::PayOffTribes()@plt>
    0x20a622b: lea    rbx,[rsp+0x10]
    0x20a6230: xor    esi,esi
    0x20a6232: mov    rdi,rbx
    0x20a6235: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a623a: lea    rdi,[rsp+0x18]
    0x20a623f: mov    rsi,rbx
    0x20a6242: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a6247: test   al,al
    0x20a6249: je     20a6392
    0x20a624f: lea    rdi,[rsp+0x10]
    0x20a6254: xor    esi,esi
    0x20a6256: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a625b: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a6262: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20a6267: lea    rbx,[rsp+0x70]
    0x20a626c: mov    rdi,rbx
    0x20a626f: mov    rsi,rax
    0x20a6272: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x20a6277: lea    r14,[rsp+0x20]
    0x20a627c: mov    esi,0xfffffffd
    0x20a6281: mov    rdi,r14
    0x20a6284: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6289: lea    rbp,[rsp+0x8]
    0x20a628e: lea    rsi,[rsp+0x18]
    0x20a6293: mov    rdi,rbp
    0x20a6296: mov    rdx,r14
    0x20a6299: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a629e: mov    rdi,rbx
    0x20a62a1: mov    rsi,rbp
    0x20a62a4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a62a9: test   al,al
    0x20a62ab: je     20a62d6
    0x20a62ad: lea    rbx,[rsp+0x20]
    0x20a62b2: mov    esi,0xffffffff
    0x20a62b7: mov    rdi,rbx
    0x20a62ba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a62bf: lea    rbp,[rsp+0x8]
    0x20a62c4: lea    rsi,[rsp+0x18]
    0x20a62c9: mov    rdi,rbp
    0x20a62cc: mov    rdx,rbx
    0x20a62cf: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a62d4: jmp    20a634f
    0x20a62d6: cmp    DWORD PTR [r13+0x1b8],0xb
    0x20a62de: jl     20a635c
    0x20a62e0: mov    esi,0x1
    0x20a62e5: mov    rdi,rbp
    0x20a62e8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a62ed: lea    rbx,[rsp+0x68]
    0x20a62f2: mov    esi,0xffffffec
    0x20a62f7: mov    rdi,rbx
    0x20a62fa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a62ff: lea    r15,[rsp+0x60]
    0x20a6304: lea    rsi,[rsp+0x18]
    0x20a6309: mov    rdi,r15
    0x20a630c: mov    rdx,rbx
    0x20a630f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a6314: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a631b: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20a6320: lea    rbx,[rsp+0x58]
    0x20a6325: mov    rdi,rbx
    0x20a6328: mov    rsi,rax
    0x20a632b: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x20a6330: mov    rdi,r14
    0x20a6333: mov    rsi,r15
    0x20a6336: mov    rdx,rbx
    0x20a6339: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20a633e: mov    rdi,rbp
    0x20a6341: mov    rsi,r14
    0x20a6344: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a6349: test   al,al
    0x20a634b: cmovne rbp,r14
    0x20a634f: lea    rdi,[rsp+0x10]
    0x20a6354: mov    rsi,rbp
    0x20a6357: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a635c: lea    rbx,[rsp+0x50]
    0x20a6361: lea    rsi,[rsp+0x10]
    0x20a6366: mov    rdi,rbx
    0x20a6369: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20a636e: mov    rdi,r13
    0x20a6371: mov    rsi,rbx
    0x20a6374: call   1ec1a90 <GameCore::AI::Economic::DestroyUnitsForMaintenance(FixedPointT<8u>)@plt>
    0x20a6379: mov    DWORD PTR [rsp+0x8],0x0
    0x20a6381: lea    rdi,[r13+0x1a8]
    0x20a6388: lea    rsi,[rsp+0x8]
    0x20a638d: call   1f15f10 <FAutoVariable<int, GameCore::AI::Economic>::operator=(int&&)@plt>
    0x20a6392: lea    rdi,[r13+0x298]
    0x20a6399: call   1f87330 <FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic>::edit()@plt>
    0x20a639e: mov    rdi,rax
    0x20a63a1: mov    rsi,r13
    0x20a63a4: call   1f1cff0 <GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)@plt>
    0x20a63a9: add    rsp,0x88
    0x20a63b0: pop    rbx
    0x20a63b1: pop    r12
    0x20a63b3: pop    r13
    0x20a63b5: pop    r14
    0x20a63b7: pop    r15
    0x20a63b9: pop    rbp
    0x20a63ba: ret
    0x20a63bb: mov    rbx,rax
    0x20a63be: test   rbp,rbp
    0x20a63c1: je     20a63cb
    0x20a63c3: mov    rdi,rbp
    0x20a63c6: call   1e79f60 <operator delete(void*)@plt>
    0x20a63cb: mov    rdi,rbx
    0x20a63ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a5a90);
}

// XP2 pending 0x20a6470
void Economic::PurchaseGreatPeople() {
    /* XP2 assembly
    0x20a6470: push   rbp
    0x20a6471: push   r15
    0x20a6473: push   r14
    0x20a6475: push   r13
    0x20a6477: push   r12
    0x20a6479: push   rbx
    0x20a647a: sub    rsp,0x178
    0x20a6481: mov    r13,rdi
    0x20a6484: lea    rbx,[r13+0x228]
    0x20a648b: mov    rdi,rbx
    0x20a648e: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a6493: mov    esi,0x3
    0x20a6498: mov    rdi,rax
    0x20a649b: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a64a0: mov    QWORD PTR [rsp+0x18],rax
    0x20a64a5: mov    rdi,rbx
    0x20a64a8: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a64ad: xor    esi,esi
    0x20a64af: mov    rdi,rax
    0x20a64b2: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a64b7: mov    QWORD PTR [rsp+0x50],rax
    0x20a64bc: lea    rdi,[rsp+0x48]
    0x20a64c1: movss  xmm0,DWORD PTR [rip+0xd55e8b]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20a64c9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20a64ce: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20a64d3: mov    rbp,rax
    0x20a64d6: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x20a64db: mov    r14,rax
    0x20a64de: lea    rdi,[rsp+0x8]
    0x20a64e3: mov    esi,0xffffffff
    0x20a64e8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a64ed: lea    rdi,[rsp+0x58]
    0x20a64f2: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20a64f7: mov    rdi,rbp
    0x20a64fa: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x20a64ff: mov    r15,rax
    0x20a6502: mov    rdi,rbp
    0x20a6505: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x20a650a: mov    rbx,rax
    0x20a650d: cmp    r15,rbx
    0x20a6510: je     20a6961
    0x20a6516: mov    DWORD PTR [rsp+0x24],0xffffffff
    0x20a651e: lea    rbp,[rsp+0xb8]
    0x20a6526: mov    QWORD PTR [rsp+0x28],rbx
    0x20a652b: mov    rdi,QWORD PTR [r15]
    0x20a652e: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x20a6533: mov    rdi,r14
    0x20a6536: mov    esi,eax
    0x20a6538: call   1ed34d0 <GameCore::Game::GreatPeople::GetAvailablePersonByClass(GameCore::GreatPersonClassTypes) const@plt>
    0x20a653d: mov    r12d,eax
    0x20a6540: cmp    r12d,0xffffffff
    0x20a6544: je     20a6740
    0x20a654a: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a6551: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6556: mov    rdi,r14
    0x20a6559: mov    esi,eax
    0x20a655b: mov    edx,r12d
    0x20a655e: call   1fb8a70 <GameCore::Game::GreatPeople::CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    0x20a6563: test   al,al
    0x20a6565: je     20a65ef
    0x20a656b: mov    rdi,rbp
    0x20a656e: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x20a6573: mov    rbx,rbp
    0x20a6576: lea    rbp,[rsp+0x70]
    0x20a657b: mov    rdi,rbp
    0x20a657e: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x20a6583: mov    esi,0x385fc342
    0x20a6588: mov    rdi,rbp
    0x20a658b: mov    edx,r12d
    0x20a658e: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x20a6593: mov    rbp,rbx
    0x20a6596: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a659d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a65a2: mov    esi,0xe8e854ba
    0x20a65a7: mov    edi,eax
    0x20a65a9: lea    rdx,[rsp+0x70]
    0x20a65ae: mov    rcx,rbp
    0x20a65b1: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x20a65b6: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a65bd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a65c2: xor    edx,edx
    0x20a65c4: xor    ecx,ecx
    0x20a65c6: mov    edi,eax
    0x20a65c8: mov    rsi,rbp
    0x20a65cb: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x20a65d0: test   al,al
    0x20a65d2: jne    20a685f
    0x20a65d8: lea    rdi,[rsp+0x70]
    0x20a65dd: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x20a65e2: mov    rdi,rbp
    0x20a65e5: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x20a65ea: mov    rbx,QWORD PTR [rsp+0x28]
    0x20a65ef: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a65f6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a65fb: mov    rcx,QWORD PTR [rip+0x1a663fe]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20a6602: mov    ecx,DWORD PTR [rcx]
    0x20a6604: mov    rdi,r14
    0x20a6607: mov    esi,eax
    0x20a6609: mov    edx,r12d
    0x20a660c: call   1fb96a8 <GameCore::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    0x20a6611: test   al,al
    0x20a6613: je     20a6740
    0x20a6619: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a6620: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6625: mov    rcx,QWORD PTR [rip+0x1a663d4]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20a662c: mov    ecx,DWORD PTR [rcx]
    0x20a662e: mov    rdi,r14
    0x20a6631: mov    esi,eax
    0x20a6633: mov    edx,r12d
    0x20a6636: call   1fb8ac0 <GameCore::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    0x20a663b: lea    rdi,[rsp+0x108]
    0x20a6643: mov    esi,eax
    0x20a6645: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a664a: xor    esi,esi
    0x20a664c: mov    rdi,rbp
    0x20a664f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6654: lea    rdi,[rsp+0x8]
    0x20a6659: mov    rsi,rbp
    0x20a665c: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a6661: test   al,al
    0x20a6663: jne    20a667f
    0x20a6665: lea    rdi,[rsp+0x108]
    0x20a666d: lea    rsi,[rsp+0x8]
    0x20a6672: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20a6677: test   al,al
    0x20a6679: je     20a6740
    0x20a667f: lea    rdi,[rsp+0x40]
    0x20a6684: mov    rsi,QWORD PTR [rsp+0x18]
    0x20a6689: mov    rdx,QWORD PTR [rsp+0x50]
    0x20a668e: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a6693: lea    rdi,[rsp+0x40]
    0x20a6698: lea    rsi,[rsp+0x108]
    0x20a66a0: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a66a5: test   al,al
    0x20a66a7: je     20a6740
    0x20a66ad: mov    rbx,r13
    0x20a66b0: mov    r13,rbp
    0x20a66b3: lea    rbp,[rsp+0x70]
    0x20a66b8: mov    rdi,rbp
    0x20a66bb: lea    rsi,[rsp+0x48]
    0x20a66c0: lea    rdx,[rsp+0x108]
    0x20a66c8: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a66cd: mov    rdi,QWORD PTR [rsp+0x18]
    0x20a66d2: mov    rsi,rbp
    0x20a66d5: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a66da: test   al,al
    0x20a66dc: je     20a6735
    0x20a66de: lea    rdi,[rsp+0x58]
    0x20a66e3: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20a66e8: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20a66ef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a66f4: mov    rbp,r13
    0x20a66f7: mov    r13,rbx
    0x20a66fa: mov    rbx,QWORD PTR [rsp+0x28]
    0x20a66ff: mov    edi,r12d
    0x20a6702: mov    esi,eax
    0x20a6704: lea    rdx,[rsp+0x58]
    0x20a6709: call   1e5a7f0 <GameCore::Unit::GreatPerson::GetActivationPlots(GameCore::GreatPersonIndividualTypes, GameCore::PlayerTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x20a670e: lea    rdi,[rsp+0x58]
    0x20a6713: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a6718: test   eax,eax
    0x20a671a: je     20a6740
    0x20a671c: lea    rdi,[rsp+0x8]
    0x20a6721: lea    rsi,[rsp+0x108]
    0x20a6729: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a672e: mov    DWORD PTR [rsp+0x24],r12d
    0x20a6733: jmp    20a6740
    0x20a6735: mov    rbp,r13
    0x20a6738: mov    r13,rbx
    0x20a673b: mov    rbx,QWORD PTR [rsp+0x28]
    0x20a6740: add    r15,0x8
    0x20a6744: cmp    rbx,r15
    0x20a6747: jne    20a652b
    0x20a674d: mov    ebx,DWORD PTR [rsp+0x24]
    0x20a6751: cmp    ebx,0xffffffff
    0x20a6754: je     20a6961
    0x20a675a: lea    rdi,[rsp+0xb8]
    0x20a6762: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x20a6767: lea    rdi,[rsp+0x70]
    0x20a676c: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x20a6771: lea    rdi,[rsp+0x70]
    0x20a6776: mov    esi,0x385fc342
    0x20a677b: mov    edx,ebx
    0x20a677d: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x20a6782: mov    rax,QWORD PTR [rip+0x1a66277]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20a6789: mov    edx,DWORD PTR [rax]
    0x20a678b: lea    rdi,[rsp+0x70]
    0x20a6790: mov    esi,0x2b8aba02
    0x20a6795: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x20a679a: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a67a1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a67a6: lea    rdx,[rsp+0x70]
    0x20a67ab: lea    rcx,[rsp+0xb8]
    0x20a67b3: mov    esi,0xebdeb9f6
    0x20a67b8: mov    edi,eax
    0x20a67ba: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x20a67bf: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a67c6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a67cb: lea    rsi,[rsp+0xb8]
    0x20a67d3: xor    edx,edx
    0x20a67d5: xor    ecx,ecx
    0x20a67d7: mov    edi,eax
    0x20a67d9: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x20a67de: test   al,al
    0x20a67e0: je     20a694a
    0x20a67e6: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a67ed: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a67f2: lea    rdi,[rsp+0x108]
    0x20a67fa: lea    rdx,[rsp+0xb8]
    0x20a6802: mov    esi,eax
    0x20a6804: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x20a6809: lea    rdi,[rsp+0x108]
    0x20a6811: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x20a6816: lea    rdi,[rsp+0x38]
    0x20a681b: lea    rsi,[rsp+0x8]
    0x20a6820: mov    rdx,QWORD PTR [rsp+0x18]
    0x20a6825: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a682a: lea    rdi,[rsp+0x20]
    0x20a682f: xor    esi,esi
    0x20a6831: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6836: lea    rdi,[rsp+0x38]
    0x20a683b: lea    rsi,[rsp+0x20]
    0x20a6840: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a6845: test   al,al
    0x20a6847: je     20a6894
    0x20a6849: lea    rdi,[rsp+0x10]
    0x20a684e: lea    rsi,[rsp+0x8]
    0x20a6853: mov    rdx,QWORD PTR [rsp+0x18]
    0x20a6858: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a685d: jmp    20a68a0
    0x20a685f: mov    rdi,QWORD PTR [r13+0xa0]
    0x20a6866: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a686b: lea    rdi,[rsp+0x108]
    0x20a6873: lea    rdx,[rsp+0xb8]
    0x20a687b: mov    esi,eax
    0x20a687d: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x20a6882: lea    rdi,[rsp+0x108]
    0x20a688a: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x20a688f: jmp    20a693d
    0x20a6894: lea    rdi,[rsp+0x10]
    0x20a6899: xor    esi,esi
    0x20a689b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a68a0: lea    rsi,[rsp+0x10]
    0x20a68a5: mov    rdi,QWORD PTR [rsp+0x50]
    0x20a68aa: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a68af: lea    rdi,[rsp+0x30]
    0x20a68b4: lea    rdx,[rsp+0x8]
    0x20a68b9: mov    rsi,QWORD PTR [rsp+0x18]
    0x20a68be: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a68c3: lea    rdi,[rsp+0x20]
    0x20a68c8: xor    esi,esi
    0x20a68ca: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a68cf: lea    rdi,[rsp+0x30]
    0x20a68d4: lea    rsi,[rsp+0x20]
    0x20a68d9: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a68de: test   al,al
    0x20a68e0: je     20a68f8
    0x20a68e2: lea    rdi,[rsp+0x10]
    0x20a68e7: lea    rdx,[rsp+0x8]
    0x20a68ec: mov    rsi,QWORD PTR [rsp+0x18]
    0x20a68f1: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a68f6: jmp    20a6904
    0x20a68f8: lea    rdi,[rsp+0x10]
    0x20a68fd: xor    esi,esi
    0x20a68ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6904: lea    rsi,[rsp+0x10]
    0x20a6909: mov    rdi,QWORD PTR [rsp+0x18]
    0x20a690e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a6913: lea    rsi,[r13+0x128]
    0x20a691a: lea    rdi,[rsp+0x10]
    0x20a691f: lea    rdx,[rsp+0x8]
    0x20a6924: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a6929: add    r13,0x118
    0x20a6930: lea    rsi,[rsp+0x10]
    0x20a6935: mov    rdi,r13
    0x20a6938: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a693d: lea    rdi,[rsp+0x108]
    0x20a6945: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x20a694a: lea    rdi,[rsp+0x70]
    0x20a694f: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x20a6954: lea    rdi,[rsp+0xb8]
    0x20a695c: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x20a6961: lea    rdi,[rsp+0x58]
    0x20a6966: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20a696b: add    rsp,0x178
    0x20a6972: pop    rbx
    0x20a6973: pop    r12
    0x20a6975: pop    r13
    0x20a6977: pop    r14
    0x20a6979: pop    r15
    0x20a697b: pop    rbp
    0x20a697c: ret
    0x20a697d: jmp    20a6992
    0x20a697f: jmp    20a6992
    0x20a6981: jmp    20a6992
    0x20a6983: jmp    20a69b3
    0x20a6985: jmp    20a6992
    0x20a6987: jmp    20a6992
    0x20a6989: jmp    20a69b3
    0x20a698b: mov    rbx,rax
    0x20a698e: jmp    20a69c0
    0x20a6990: jmp    20a69cf
    0x20a6992: mov    rbx,rax
    0x20a6995: lea    rdi,[rsp+0x108]
    0x20a699d: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x20a69a2: jmp    20a69b6
    0x20a69a4: jmp    20a69b3
    0x20a69a6: jmp    20a69cf
    0x20a69a8: mov    rbx,rax
    0x20a69ab: jmp    20a69c0
    0x20a69ad: jmp    20a69cf
    0x20a69af: jmp    20a69cf
    0x20a69b1: jmp    20a69cf
    0x20a69b3: mov    rbx,rax
    0x20a69b6: lea    rdi,[rsp+0x70]
    0x20a69bb: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x20a69c0: lea    rdi,[rsp+0xb8]
    0x20a69c8: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x20a69cd: jmp    20a69d2
    0x20a69cf: mov    rbx,rax
    0x20a69d2: lea    rdi,[rsp+0x58]
    0x20a69d7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20a69dc: mov    rdi,rbx
    0x20a69df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a6470);
}

// XP2 pending 0x20a69f0
void Economic::PurchasePlots() {
    /* XP2 assembly
    0x20a69f0: push   rbp
    0x20a69f1: push   r15
    0x20a69f3: push   r14
    0x20a69f5: push   r13
    0x20a69f7: push   r12
    0x20a69f9: push   rbx
    0x20a69fa: sub    rsp,0x88
    0x20a6a01: mov    rbp,rdi
    0x20a6a04: lea    rbx,[rbp+0x228]
    0x20a6a0b: mov    rdi,rbx
    0x20a6a0e: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a6a13: mov    esi,0x2
    0x20a6a18: mov    rdi,rax
    0x20a6a1b: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a6a20: mov    QWORD PTR [rsp+0x8],rax
    0x20a6a25: mov    rdi,rbx
    0x20a6a28: call   1f2a010 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a6a2d: xor    esi,esi
    0x20a6a2f: mov    rdi,rax
    0x20a6a32: call   1f8ecd0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 4u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x20a6a37: mov    QWORD PTR [rsp+0x20],rax
    0x20a6a3c: lea    rdi,[rsp+0x18]
    0x20a6a41: movss  xmm0,DWORD PTR [rip+0xd5590b]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20a6a49: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20a6a4e: mov    rbx,rbp
    0x20a6a51: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20a6a58: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x20a6a5d: mov    r15,rax
    0x20a6a60: mov    rdi,r15
    0x20a6a63: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x20a6a68: mov    QWORD PTR [rsp+0x28],rax
    0x20a6a6d: mov    rdi,r15
    0x20a6a70: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x20a6a75: mov    QWORD PTR [rsp+0x30],rax
    0x20a6a7a: lea    rdi,[rsp+0x28]
    0x20a6a7f: lea    rsi,[rsp+0x30]
    0x20a6a84: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x20a6a89: test   al,al
    0x20a6a8b: je     20a6d4b
    0x20a6a91: lea    rax,[rbx+0x128]
    0x20a6a98: mov    QWORD PTR [rsp+0x58],rax
    0x20a6a9d: add    rbx,0x118
    0x20a6aa4: mov    QWORD PTR [rsp+0x50],rbx
    0x20a6aa9: lea    rbp,[rsp+0x28]
    0x20a6aae: lea    r14,[rsp+0x78]
    0x20a6ab3: lea    rbx,[rsp+0x30]
    0x20a6ab8: jmp    20a6b70
    0x20a6abd: xor    esi,esi
    0x20a6abf: mov    rdi,rsp
    0x20a6ac2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6ac7: mov    rdi,QWORD PTR [rsp+0x20]
    0x20a6acc: mov    rsi,rsp
    0x20a6acf: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a6ad4: lea    rbx,[rsp+0x60]
    0x20a6ad9: mov    rdi,rbx
    0x20a6adc: mov    rsi,QWORD PTR [rsp+0x8]
    0x20a6ae1: mov    rdx,r14
    0x20a6ae4: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a6ae9: xor    esi,esi
    0x20a6aeb: lea    rdi,[rsp+0x10]
    0x20a6af0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6af5: mov    rdi,rbx
    0x20a6af8: lea    rsi,[rsp+0x10]
    0x20a6afd: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a6b02: test   al,al
    0x20a6b04: je     20a6b18
    0x20a6b06: mov    rdi,rsp
    0x20a6b09: mov    rsi,QWORD PTR [rsp+0x8]
    0x20a6b0e: mov    rdx,r14
    0x20a6b11: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a6b16: jmp    20a6b22
    0x20a6b18: xor    esi,esi
    0x20a6b1a: mov    rdi,rsp
    0x20a6b1d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6b22: mov    rdi,QWORD PTR [rsp+0x8]
    0x20a6b27: mov    rbx,rsp
    0x20a6b2a: mov    rsi,rbx
    0x20a6b2d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20a6b32: mov    rdi,rbx
    0x20a6b35: mov    rsi,QWORD PTR [rsp+0x58]
    0x20a6b3a: mov    rdx,r14
    0x20a6b3d: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a6b42: mov    rdi,QWORD PTR [rsp+0x50]
    0x20a6b47: mov    rsi,rsp
    0x20a6b4a: call   1f23f60 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Economic>::operator=(FixedPointT<8u>&&)@plt>
    0x20a6b4f: lea    rbx,[rsp+0x30]
    0x20a6b54: mov    rdi,rbx
    0x20a6b57: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x20a6b5c: jmp    20a6d23
    0x20a6b61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20a6b70: mov    rdi,rbp
    0x20a6b73: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x20a6b78: mov    rdi,rax
    0x20a6b7b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20a6b80: mov    rdi,rax
    0x20a6b83: call   1f1e560 <GameCore::AI::CityBuild::GetBestPlotToBuy() const@plt>
    0x20a6b88: mov    r12,rax
    0x20a6b8b: mov    rdi,r12
    0x20a6b8e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x20a6b93: test   al,al
    0x20a6b95: je     20a6d23
    0x20a6b9b: mov    r13,rbp
    0x20a6b9e: mov    rdi,rbp
    0x20a6ba1: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x20a6ba6: mov    rdi,rax
    0x20a6ba9: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x20a6bae: mov    rbx,rax
    0x20a6bb1: mov    rbp,r14
    0x20a6bb4: lea    r14,[rsp+0x80]
    0x20a6bbc: mov    rdi,r14
    0x20a6bbf: mov    rsi,r12
    0x20a6bc2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20a6bc7: xor    edx,edx
    0x20a6bc9: mov    rdi,rbx
    0x20a6bcc: lea    rbx,[rsp+0x30]
    0x20a6bd1: mov    rsi,r14
    0x20a6bd4: mov    r14,rbp
    0x20a6bd7: call   1fb1780 <GameCore::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord, bool) const@plt>
    0x20a6bdc: mov    rdi,r14
    0x20a6bdf: mov    esi,eax
    0x20a6be1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6be6: xor    esi,esi
    0x20a6be8: mov    rdi,rbx
    0x20a6beb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6bf0: mov    rdi,r14
    0x20a6bf3: mov    rsi,rbx
    0x20a6bf6: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20a6bfb: test   al,al
    0x20a6bfd: je     20a6d20
    0x20a6c03: lea    rbp,[rsp+0x70]
    0x20a6c08: mov    rdi,rbp
    0x20a6c0b: mov    rsi,QWORD PTR [rsp+0x8]
    0x20a6c10: mov    rdx,QWORD PTR [rsp+0x20]
    0x20a6c15: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20a6c1a: mov    rdi,rbp
    0x20a6c1d: mov    rsi,r14
    0x20a6c20: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a6c25: test   al,al
    0x20a6c27: je     20a6d20
    0x20a6c2d: mov    rbp,rsp
    0x20a6c30: mov    rdi,rbp
    0x20a6c33: lea    rsi,[rsp+0x18]
    0x20a6c38: mov    rdx,r14
    0x20a6c3b: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20a6c40: mov    rdi,QWORD PTR [rsp+0x8]
    0x20a6c45: mov    rsi,rbp
    0x20a6c48: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a6c4d: test   al,al
    0x20a6c4f: mov    rbp,r13
    0x20a6c52: je     20a6d23
    0x20a6c58: mov    rdi,rbx
    0x20a6c5b: call   1eeea20 <GameCore::City::Commands::Request::Request()@plt>
    0x20a6c60: mov    rdi,r12
    0x20a6c63: mov    rsi,rbx
    0x20a6c66: call   1e405c0 <GameCore::City::Commands::Purchase::MakeRequest(GameCore::PlotCoord const&, GameCore::City::Commands::Request*)@plt>
    0x20a6c6b: test   al,al
    0x20a6c6d: je     20a6b4f
    0x20a6c73: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x20a6c78: mov    rbx,rax
    0x20a6c7b: mov    rax,QWORD PTR [rbx]
    0x20a6c7e: mov    r12,QWORD PTR [rax+0x50]
    0x20a6c82: mov    rdi,rbp
    0x20a6c85: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x20a6c8a: xor    edx,edx
    0x20a6c8c: xor    r8d,r8d
    0x20a6c8f: xor    r9d,r9d
    0x20a6c92: mov    rdi,rbx
    0x20a6c95: mov    rsi,rax
    0x20a6c98: lea    rcx,[rsp+0x30]
    0x20a6c9d: call   r12
    0x20a6ca0: test   al,al
    0x20a6ca2: je     20a6b4f
    0x20a6ca8: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x20a6cad: mov    rbx,rax
    0x20a6cb0: mov    rax,QWORD PTR [rbx]
    0x20a6cb3: mov    r12,QWORD PTR [rax+0x58]
    0x20a6cb7: mov    rdi,rbp
    0x20a6cba: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x20a6cbf: xor    edx,edx
    0x20a6cc1: mov    rdi,rbx
    0x20a6cc4: mov    rsi,rax
    0x20a6cc7: lea    rcx,[rsp+0x30]
    0x20a6ccc: call   r12
    0x20a6ccf: lea    rbx,[rsp+0x68]
    0x20a6cd4: mov    rdi,rbx
    0x20a6cd7: mov    rsi,r14
    0x20a6cda: mov    rdx,QWORD PTR [rsp+0x8]
    0x20a6cdf: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a6ce4: xor    esi,esi
    0x20a6ce6: lea    rdi,[rsp+0x10]
    0x20a6ceb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a6cf0: mov    rdi,rbx
    0x20a6cf3: lea    rsi,[rsp+0x10]
    0x20a6cf8: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a6cfd: test   al,al
    0x20a6cff: je     20a6abd
    0x20a6d05: mov    rdi,rsp
    0x20a6d08: mov    rsi,r14
    0x20a6d0b: mov    rdx,QWORD PTR [rsp+0x8]
    0x20a6d10: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20a6d15: jmp    20a6ac7
    0x20a6d1a: nop    WORD PTR [rax+rax*1+0x0]
    0x20a6d20: mov    rbp,r13
    0x20a6d23: mov    rdi,rbp
    0x20a6d26: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x20a6d2b: mov    rdi,r15
    0x20a6d2e: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x20a6d33: mov    QWORD PTR [rsp+0x30],rax
    0x20a6d38: mov    rdi,rbp
    0x20a6d3b: mov    rsi,rbx
    0x20a6d3e: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x20a6d43: test   al,al
    0x20a6d45: jne    20a6b70
    0x20a6d4b: add    rsp,0x88
    0x20a6d52: pop    rbx
    0x20a6d53: pop    r12
    0x20a6d55: pop    r13
    0x20a6d57: pop    r14
    0x20a6d59: pop    r15
    0x20a6d5b: pop    rbp
    0x20a6d5c: ret
    0x20a6d5d: jmp    20a6d65
    0x20a6d5f: jmp    20a6d65
    0x20a6d61: jmp    20a6d65
    0x20a6d63: jmp    20a6d65
    0x20a6d65: mov    rbx,rax
    0x20a6d68: lea    rdi,[rsp+0x30]
    0x20a6d6d: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x20a6d72: mov    rdi,rbx
    0x20a6d75: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a69f0);
}

// XP2 pending 0x20a6d80
void Economic::PayOffTribes() {
    /* XP2 assembly
    0x20a6d80: push   r15
    0x20a6d82: push   r14
    0x20a6d84: push   r12
    0x20a6d86: push   rbx
    0x20a6d87: sub    rsp,0x108
    0x20a6d8e: mov    r12,rdi
    0x20a6d91: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6d99: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20a6d9e: mov    rbx,rax
    0x20a6da1: mov    rdi,rbx
    0x20a6da4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20a6da9: mov    QWORD PTR [rsp+0x98],rax
    0x20a6db1: mov    rdi,rbx
    0x20a6db4: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20a6db9: mov    QWORD PTR [rsp],rax
    0x20a6dbd: lea    rdi,[rsp+0x98]
    0x20a6dc5: mov    rsi,rsp
    0x20a6dc8: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20a6dcd: test   al,al
    0x20a6dcf: je     20a6ffc
    0x20a6dd5: lea    rbx,[rsp+0x98]
    0x20a6ddd: mov    r14,rsp
    0x20a6de0: mov    rdi,rbx
    0x20a6de3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20a6de8: mov    rdi,rax
    0x20a6deb: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20a6df0: mov    rdi,rax
    0x20a6df3: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x20a6df8: test   al,al
    0x20a6dfa: jne    20a6e18
    0x20a6dfc: mov    rdi,rbx
    0x20a6dff: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20a6e04: mov    rdi,rbx
    0x20a6e07: mov    rsi,r14
    0x20a6e0a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20a6e0f: test   al,al
    0x20a6e11: jne    20a6de0
    0x20a6e13: jmp    20a6ffc
    0x20a6e18: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20a6e1d: mov    r14,rax
    0x20a6e20: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x20a6e25: mov    r15,rax
    0x20a6e28: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6e30: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6e35: mov    rdi,r15
    0x20a6e38: mov    esi,eax
    0x20a6e3a: call   1f8b320 <GameCore::Barbarian::Manager::GetAttackingTribe(GameCore::PlayerTypes) const@plt>
    0x20a6e3f: test   rax,rax
    0x20a6e42: je     20a6f0e
    0x20a6e48: lea    rbx,[rsp+0x98]
    0x20a6e50: mov    rdi,rbx
    0x20a6e53: mov    rsi,rax
    0x20a6e56: call   1e37ae0 <GameCore::Barbarian::Instance::GetCampLocation() const@plt>
    0x20a6e5b: mov    rdi,r14
    0x20a6e5e: mov    rsi,rbx
    0x20a6e61: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x20a6e66: mov    ebx,eax
    0x20a6e68: mov    rdi,rsp
    0x20a6e6b: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x20a6e70: lea    rdi,[rsp+0x50]
    0x20a6e75: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x20a6e7a: lea    rdi,[rsp+0x50]
    0x20a6e7f: mov    esi,0xd893a64
    0x20a6e84: mov    edx,ebx
    0x20a6e86: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x20a6e8b: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6e93: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6e98: lea    rdx,[rsp+0x50]
    0x20a6e9d: mov    rcx,rsp
    0x20a6ea0: mov    esi,0x5229c613
    0x20a6ea5: mov    edi,eax
    0x20a6ea7: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x20a6eac: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6eb4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6eb9: mov    rsi,rsp
    0x20a6ebc: xor    edx,edx
    0x20a6ebe: xor    ecx,ecx
    0x20a6ec0: mov    edi,eax
    0x20a6ec2: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x20a6ec7: test   al,al
    0x20a6ec9: je     20a6efc
    0x20a6ecb: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6ed3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6ed8: lea    rdi,[rsp+0x98]
    0x20a6ee0: mov    rdx,rsp
    0x20a6ee3: mov    esi,eax
    0x20a6ee5: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x20a6eea: lea    rdi,[rsp+0x98]
    0x20a6ef2: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x20a6ef7: jmp    20a6fdd
    0x20a6efc: lea    rdi,[rsp+0x50]
    0x20a6f01: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x20a6f06: mov    rdi,rsp
    0x20a6f09: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x20a6f0e: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6f16: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6f1b: mov    rdi,r15
    0x20a6f1e: mov    esi,eax
    0x20a6f20: call   1ee8030 <GameCore::Barbarian::Manager::GetRaidingTribe(GameCore::PlayerTypes) const@plt>
    0x20a6f25: test   rax,rax
    0x20a6f28: je     20a6ffc
    0x20a6f2e: lea    rbx,[rsp+0x98]
    0x20a6f36: mov    rdi,rbx
    0x20a6f39: mov    rsi,rax
    0x20a6f3c: call   1e37ae0 <GameCore::Barbarian::Instance::GetCampLocation() const@plt>
    0x20a6f41: mov    rdi,r14
    0x20a6f44: mov    rsi,rbx
    0x20a6f47: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x20a6f4c: mov    ebx,eax
    0x20a6f4e: mov    rdi,rsp
    0x20a6f51: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x20a6f56: lea    rdi,[rsp+0x50]
    0x20a6f5b: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x20a6f60: lea    rdi,[rsp+0x50]
    0x20a6f65: mov    esi,0xd893a64
    0x20a6f6a: mov    edx,ebx
    0x20a6f6c: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x20a6f71: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6f79: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6f7e: lea    rdx,[rsp+0x50]
    0x20a6f83: mov    rcx,rsp
    0x20a6f86: mov    esi,0x5229c613
    0x20a6f8b: mov    edi,eax
    0x20a6f8d: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x20a6f92: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6f9a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6f9f: mov    rsi,rsp
    0x20a6fa2: xor    edx,edx
    0x20a6fa4: xor    ecx,ecx
    0x20a6fa6: mov    edi,eax
    0x20a6fa8: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x20a6fad: test   al,al
    0x20a6faf: je     20a6fea
    0x20a6fb1: mov    rdi,QWORD PTR [r12+0xa0]
    0x20a6fb9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a6fbe: lea    rdi,[rsp+0x98]
    0x20a6fc6: mov    rdx,rsp
    0x20a6fc9: mov    esi,eax
    0x20a6fcb: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x20a6fd0: lea    rdi,[rsp+0x98]
    0x20a6fd8: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x20a6fdd: lea    rdi,[rsp+0x98]
    0x20a6fe5: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x20a6fea: lea    rdi,[rsp+0x50]
    0x20a6fef: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x20a6ff4: mov    rdi,rsp
    0x20a6ff7: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x20a6ffc: add    rsp,0x108
    0x20a7003: pop    rbx
    0x20a7004: pop    r12
    0x20a7006: pop    r14
    0x20a7008: pop    r15
    0x20a700a: ret
    0x20a700b: jmp    20a700d
    0x20a700d: mov    rbx,rax
    0x20a7010: lea    rdi,[rsp+0x98]
    0x20a7018: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x20a701d: jmp    20a7032
    0x20a701f: jmp    20a702f
    0x20a7021: mov    rbx,rax
    0x20a7024: jmp    20a703c
    0x20a7026: jmp    20a702f
    0x20a7028: mov    rbx,rax
    0x20a702b: jmp    20a703c
    0x20a702d: jmp    20a702f
    0x20a702f: mov    rbx,rax
    0x20a7032: lea    rdi,[rsp+0x50]
    0x20a7037: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x20a703c: mov    rdi,rsp
    0x20a703f: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x20a7044: mov    rdi,rbx
    0x20a7047: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a6d80);
}

// XP2 pending 0x20a7050
void Economic::DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded) {
    /* XP2 assembly
    0x20a7050: push   rbp
    0x20a7051: push   r15
    0x20a7053: push   r14
    0x20a7055: push   r13
    0x20a7057: push   r12
    0x20a7059: push   rbx
    0x20a705a: sub    rsp,0x78
    0x20a705e: mov    r14,rsi
    0x20a7061: mov    QWORD PTR [rsp+0x40],rdi
    0x20a7066: mov    rdi,QWORD PTR [rdi+0xa0]
    0x20a706d: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20a7072: mov    rdi,rax
    0x20a7075: call   1f9a7d0 <GameCore::Player::Treasury::GetMaintDiscountPerUnit() const@plt>
    0x20a707a: mov    DWORD PTR [rsp+0x30],eax
    0x20a707e: lea    rbx,[rsp+0x48]
    0x20a7083: xor    esi,esi
    0x20a7085: mov    rdi,rbx
    0x20a7088: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a708d: mov    rdi,r14
    0x20a7090: mov    rsi,rbx
    0x20a7093: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a7098: test   al,al
    0x20a709a: je     20a741a
    0x20a70a0: lea    r12,[rsp+0x70]
    0x20a70a5: lea    rbp,[rsp+0x28]
    0x20a70aa: mov    QWORD PTR [rsp+0x68],r14
    0x20a70af: nop
    0x20a70b0: mov    rax,QWORD PTR [rsp+0x40]
    0x20a70b5: mov    rdi,QWORD PTR [rax+0xa0]
    0x20a70bc: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x20a70c1: mov    rbx,rax
    0x20a70c4: mov    rdi,rbx
    0x20a70c7: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x20a70cc: mov    QWORD PTR [rsp+0x70],rax
    0x20a70d1: mov    rdi,rbx
    0x20a70d4: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x20a70d9: mov    QWORD PTR [rsp+0x28],rax
    0x20a70de: mov    rdi,r12
    0x20a70e1: mov    rsi,rbp
    0x20a70e4: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x20a70e9: test   al,al
    0x20a70eb: je     20a73e0
    0x20a70f1: xor    eax,eax
    0x20a70f3: mov    QWORD PTR [rsp+0x38],rax
    0x20a70f8: xor    eax,eax
    0x20a70fa: mov    QWORD PTR [rsp+0x18],rax
    0x20a70ff: xor    eax,eax
    0x20a7101: mov    QWORD PTR [rsp+0x20],rax
    0x20a7106: mov    DWORD PTR [rsp+0x10],0x0
    0x20a710e: mov    DWORD PTR [rsp+0x14],0x0
    0x20a7116: xor    r15d,r15d
    0x20a7119: jmp    20a7260
    0x20a711e: xor    ebx,ebx
    0x20a7120: xor    esi,esi
    0x20a7122: mov    rdi,r14
    0x20a7125: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x20a712a: mov    ebp,eax
    0x20a712c: cmp    r13d,0xffffffff
    0x20a7130: jne    20a71b8
    0x20a7136: mov    rdi,r14
    0x20a7139: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x20a713e: mov    rdi,rax
    0x20a7141: call   1f56ce0 <GameCore::Definition::Unit::GetMaintenance() const@plt>
    0x20a7146: cmp    eax,DWORD PTR [rsp+0x30]
    0x20a714a: jle    20a71b8
    0x20a714c: mov    al,0x1
    0x20a714e: mov    QWORD PTR [rsp+0x38],rax
    0x20a7153: cmp    QWORD PTR [rsp+0x18],0x0
    0x20a7159: je     20a71c5
    0x20a715b: mov    rax,QWORD PTR [rsp+0x20]
    0x20a7160: and    al,0x1
    0x20a7162: mov    esi,DWORD PTR [rsp+0x34]
    0x20a7166: je     20a71cf
    0x20a7168: mov    edx,DWORD PTR [rsp+0x14]
    0x20a716c: cmp    edx,esi
    0x20a716e: jne    20a71e5
    0x20a7170: mov    eax,r15d
    0x20a7173: and    al,0x1
    0x20a7175: movzx  eax,al
    0x20a7178: movzx  ecx,bl
    0x20a717b: cmp    eax,ecx
    0x20a717d: jne    20a7217
    0x20a7183: mov    eax,DWORD PTR [rsp+0x10]
    0x20a7187: cmp    ebp,eax
    0x20a7189: jl     20a718e
    0x20a718b: mov    ebx,r15d
    0x20a718e: cmovl  edx,esi
    0x20a7191: mov    DWORD PTR [rsp+0x14],edx
    0x20a7195: cmovle eax,ebp
    0x20a7198: mov    DWORD PTR [rsp+0x10],eax
    0x20a719c: movzx  ecx,BYTE PTR [rsp+0xf]
    0x20a71a1: jl     20a71aa
    0x20a71a3: mov    rax,QWORD PTR [rsp+0x20]
    0x20a71a8: mov    ecx,eax
    0x20a71aa: mov    rax,QWORD PTR [rsp+0x18]
    0x20a71af: cmovl  rax,r14
    0x20a71b3: jmp    20a7247
    0x20a71b8: mov    ebx,r15d
    0x20a71bb: lea    rbp,[rsp+0x28]
    0x20a71c0: jmp    20a7333
    0x20a71c5: mov    eax,DWORD PTR [rsp+0x34]
    0x20a71c9: mov    DWORD PTR [rsp+0x14],eax
    0x20a71cd: jmp    20a71d3
    0x20a71cf: mov    DWORD PTR [rsp+0x14],esi
    0x20a71d3: mov    DWORD PTR [rsp+0x10],ebp
    0x20a71d7: mov    al,0x1
    0x20a71d9: mov    QWORD PTR [rsp+0x20],rax
    0x20a71de: mov    QWORD PTR [rsp+0x18],r14
    0x20a71e3: jmp    20a71bb
    0x20a71e5: cmp    esi,edx
    0x20a71e7: mov    eax,DWORD PTR [rsp+0x10]
    0x20a71eb: jb     20a71f0
    0x20a71ed: mov    ebx,r15d
    0x20a71f0: cmovb  edx,esi
    0x20a71f3: mov    DWORD PTR [rsp+0x14],edx
    0x20a71f7: cmovb  eax,ebp
    0x20a71fa: mov    DWORD PTR [rsp+0x10],eax
    0x20a71fe: movzx  ecx,BYTE PTR [rsp+0xf]
    0x20a7203: jb     20a720c
    0x20a7205: mov    rax,QWORD PTR [rsp+0x20]
    0x20a720a: mov    ecx,eax
    0x20a720c: mov    rax,QWORD PTR [rsp+0x18]
    0x20a7211: cmovb  rax,r14
    0x20a7215: jmp    20a7247
    0x20a7217: test   bl,bl
    0x20a7219: jne    20a721e
    0x20a721b: mov    ebx,r15d
    0x20a721e: cmovne edx,esi
    0x20a7221: mov    DWORD PTR [rsp+0x14],edx
    0x20a7225: mov    eax,DWORD PTR [rsp+0x10]
    0x20a7229: cmovne eax,ebp
    0x20a722c: mov    DWORD PTR [rsp+0x10],eax
    0x20a7230: movzx  ecx,BYTE PTR [rsp+0xf]
    0x20a7235: jne    20a723e
    0x20a7237: mov    rax,QWORD PTR [rsp+0x20]
    0x20a723c: mov    ecx,eax
    0x20a723e: mov    rax,QWORD PTR [rsp+0x18]
    0x20a7243: cmovne rax,r14
    0x20a7247: mov    QWORD PTR [rsp+0x18],rax
    0x20a724c: mov    eax,ecx
    0x20a724e: mov    QWORD PTR [rsp+0x20],rax
    0x20a7253: jmp    20a71bb
    0x20a7258: nop    DWORD PTR [rax+rax*1+0x0]
    0x20a7260: mov    rdi,r12
    0x20a7263: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x20a7268: mov    r14,rax
    0x20a726b: mov    rdi,r14
    0x20a726e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x20a7273: test   al,al
    0x20a7275: jne    20a7330
    0x20a727b: mov    rdi,r14
    0x20a727e: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x20a7283: test   al,al
    0x20a7285: jne    20a7330
    0x20a728b: mov    rdi,r14
    0x20a728e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x20a7293: mov    rdi,rax
    0x20a7296: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x20a729b: test   al,al
    0x20a729d: je     20a7330
    0x20a72a3: mov    rdi,r14
    0x20a72a6: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20a72ab: mov    r13d,eax
    0x20a72ae: cmp    r13d,0xffffffff
    0x20a72b2: sete   bpl
    0x20a72b6: mov    rdi,r14
    0x20a72b9: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x20a72be: lea    rbx,[rsp+0x48]
    0x20a72c3: mov    rdi,rbx
    0x20a72c6: mov    rsi,rax
    0x20a72c9: call   1e6a980 <GameCore::Unit::Experience::GetPromotions() const@plt>
    0x20a72ce: mov    rdi,rbx
    0x20a72d1: call   1e67270 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a72d6: mov    DWORD PTR [rsp+0x34],eax
    0x20a72da: mov    rdi,rbx
    0x20a72dd: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20a72e2: mov    rdi,r14
    0x20a72e5: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20a72ea: test   rax,rax
    0x20a72ed: mov    BYTE PTR [rsp+0xf],bpl
    0x20a72f2: je     20a711e
    0x20a72f8: mov    rdi,r14
    0x20a72fb: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20a7300: mov    rdi,rax
    0x20a7303: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x20a7308: mov    ebx,eax
    0x20a730a: mov    rax,QWORD PTR [rsp+0x40]
    0x20a730f: mov    rdi,QWORD PTR [rax+0xa0]
    0x20a7316: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20a731b: cmp    ebx,eax
    0x20a731d: sete   bl
    0x20a7320: jmp    20a7120
    0x20a7325: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20a7330: mov    ebx,r15d
    0x20a7333: mov    rdi,r12
    0x20a7336: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x20a733b: mov    rdi,r12
    0x20a733e: mov    rsi,rbp
    0x20a7341: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x20a7346: mov    r15d,ebx
    0x20a7349: test   al,al
    0x20a734b: jne    20a7260
    0x20a7351: mov    r15,QWORD PTR [rsp+0x38]
    0x20a7356: test   r15b,0x1
    0x20a735a: mov    r14,QWORD PTR [rsp+0x68]
    0x20a735f: je     20a73f2
    0x20a7365: lea    rdi,[rsp+0x48]
    0x20a736a: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x20a736f: call   1ecaff0 <GameCore::Unit::Commands::Delete::GetCommandType()@plt>
    0x20a7374: mov    DWORD PTR [rsp+0x48],eax
    0x20a7378: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x20a737d: mov    rbx,QWORD PTR [rax]
    0x20a7380: xor    ecx,ecx
    0x20a7382: xor    r8d,r8d
    0x20a7385: mov    rdi,rax
    0x20a7388: mov    rsi,QWORD PTR [rsp+0x18]
    0x20a738d: lea    rdx,[rsp+0x48]
    0x20a7392: call   QWORD PTR [rbx+0x50]
    0x20a7395: test   al,al
    0x20a7397: je     20a73e5
    0x20a7399: mov    rdi,QWORD PTR [rsp+0x18]
    0x20a739e: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x20a73a3: mov    rdi,rax
    0x20a73a6: call   1f56ce0 <GameCore::Definition::Unit::GetMaintenance() const@plt>
    0x20a73ab: sub    eax,DWORD PTR [rsp+0x30]
    0x20a73af: mov    rdi,r12
    0x20a73b2: mov    esi,eax
    0x20a73b4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a73b9: mov    rdi,r14
    0x20a73bc: mov    rsi,r12
    0x20a73bf: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20a73c4: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x20a73c9: mov    rcx,QWORD PTR [rax]
    0x20a73cc: mov    rdi,rax
    0x20a73cf: mov    rsi,QWORD PTR [rsp+0x18]
    0x20a73d4: lea    rdx,[rsp+0x48]
    0x20a73d9: call   QWORD PTR [rcx+0x60]
    0x20a73dc: jmp    20a73e8
    0x20a73de: xchg   ax,ax
    0x20a73e0: xor    r15d,r15d
    0x20a73e3: jmp    20a73f2
    0x20a73e5: xor    r15d,r15d
    0x20a73e8: lea    rdi,[rsp+0x48]
    0x20a73ed: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x20a73f2: xor    esi,esi
    0x20a73f4: lea    rbx,[rsp+0x48]
    0x20a73f9: mov    rdi,rbx
    0x20a73fc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20a7401: mov    rdi,r14
    0x20a7404: mov    rsi,rbx
    0x20a7407: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20a740c: test   r15b,0x1
    0x20a7410: je     20a741a
    0x20a7412: test   al,al
    0x20a7414: jne    20a70b0
    0x20a741a: add    rsp,0x78
    0x20a741e: pop    rbx
    0x20a741f: pop    r12
    0x20a7421: pop    r13
    0x20a7423: pop    r14
    0x20a7425: pop    r15
    0x20a7427: pop    rbp
    0x20a7428: ret
    0x20a7429: jmp    20a742b
    0x20a742b: mov    rbx,rax
    0x20a742e: lea    rdi,[rsp+0x48]
    0x20a7433: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x20a7438: mov    rdi,rbx
    0x20a743b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a7050);
}

// XP2 pending 0x20a7440
GameCore::AI::OffTurnProcessingStatus Economic::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x20a7440: push   rbx
    0x20a7441: mov    rbx,rsi
    0x20a7444: cmp    BYTE PTR [rdi+0x110],0x0
    0x20a744b: je     20a7451
    0x20a744d: xor    eax,eax
    0x20a744f: pop    rbx
    0x20a7450: ret
    0x20a7451: mov    BYTE PTR [rdi+0x110],0x1
    0x20a7458: call   1f35950 <GameCore::AI::Economic::AnalyzeIncome()@plt>
    0x20a745d: mov    rdi,rbx
    0x20a7460: pop    rbx
    0x20a7461: jmp    1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    */
    xp2::unimplemented(0x20a7440);
}

// XP2 pending 0x20a7470
bool Economic::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x20a7470: push   r14
    0x20a7472: push   rbx
    0x20a7473: push   rax
    0x20a7474: mov    rbx,rsi
    0x20a7477: mov    r14,rdi
    0x20a747a: mov    rdi,rbx
    0x20a747d: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x20a7482: mov    rcx,QWORD PTR [rax]
    0x20a7485: mov    rdi,rax
    0x20a7488: mov    rsi,r14
    0x20a748b: call   QWORD PTR [rcx+0x90]
    0x20a7491: test   al,al
    0x20a7493: je     20a74dc
    0x20a7495: lea    rdi,[r14+0x270]
    0x20a749c: call   1ebc1f0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Economic>::edit()@plt>
    0x20a74a1: mov    rdi,rax
    0x20a74a4: mov    rsi,rbx
    0x20a74a7: call   1e06740 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Handle const&)@plt>
    0x20a74ac: mov    rdi,rbx
    0x20a74af: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x20a74b4: mov    rbx,rax
    0x20a74b7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20a74bc: mov    rcx,QWORD PTR [rax]
    0x20a74bf: mov    esi,0xcbf885ac
    0x20a74c4: mov    rdi,rax
    0x20a74c7: call   QWORD PTR [rcx+0x48]
    0x20a74ca: mov    rdi,rbx
    0x20a74cd: mov    rsi,rax
    0x20a74d0: mov    rdx,r14
    0x20a74d3: call   1ece770 <void GameCore::AI::Control::Contract::LogContract<GameCore::AI::Economic>(GameCore::Interfaces::ILogFile1*, GameCore::AI::Economic const&) const@plt>
    0x20a74d8: mov    al,0x1
    0x20a74da: jmp    20a74de
    0x20a74dc: xor    eax,eax
    0x20a74de: add    rsp,0x8
    0x20a74e2: pop    rbx
    0x20a74e3: pop    r14
    0x20a74e5: ret
    */
    xp2::unimplemented(0x20a7470);
}

// XP2 pending 0x2127f70
GameCore::FixedPoint Economic::YieldBonus(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x2127f70: push   rbx
    0x2127f71: mov    rbx,rdi
    0x2127f74: lea    rdi,[rsi+0x210]
    0x2127f7b: movsxd rsi,edx
    0x2127f7e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2127f83: mov    rdi,rbx
    0x2127f86: mov    rsi,rax
    0x2127f89: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2127f8e: mov    rax,rbx
    0x2127f91: pop    rbx
    0x2127f92: ret
    */
    xp2::unimplemented(0x2127f70);
}

} // namespace xp2::GameCore::AI

#include "xp2/GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "xp2/GameCore/AI/Control/Handle.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x200cf40
DiplomaticActionContract::DiplomaticActionContract() {
    /* XP2 assembly
    0x200cf40: push   r15
    0x200cf42: push   r14
    0x200cf44: push   rbx
    0x200cf45: sub    rsp,0x30
    0x200cf49: mov    rbx,rdi
    0x200cf4c: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x200cf51: mov    rax,QWORD PTR [rip+0x1b0ef70]        # 3b1bec8 <vtable for GameCore::AI::Control::DiplomaticActionContract+0x116d28>
    0x200cf58: add    rax,0x10
    0x200cf5c: mov    QWORD PTR [rbx],rax
    0x200cf5f: lea    rsi,[rip+0xdf113a]        # 2dfe0a0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x570>
    0x200cf66: lea    rdi,[rsp+0x10]
    0x200cf6b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200cf70: lea    r14,[rbx+0x170]
    0x200cf77: lea    r15,[rbx+0x8]
    0x200cf7b: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200cf83: lea    rsi,[rsp+0x10]
    0x200cf88: lea    rcx,[rsp+0xc]
    0x200cf8d: xor    r8d,r8d
    0x200cf90: mov    rdi,r14
    0x200cf93: mov    rdx,r15
    0x200cf96: call   1e396b0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::PlayerTypes&&, bool)@plt>
    0x200cf9b: lea    rdi,[rsp+0x10]
    0x200cfa0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cfa5: lea    rsi,[rip+0xdf10fc]        # 2dfe0a8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x578>
    0x200cfac: lea    rdi,[rsp+0x10]
    0x200cfb1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200cfb6: lea    rdi,[rbx+0x188]
    0x200cfbd: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200cfc5: lea    rsi,[rsp+0x10]
    0x200cfca: lea    rcx,[rsp+0xc]
    0x200cfcf: xor    r8d,r8d
    0x200cfd2: mov    rdx,r15
    0x200cfd5: call   1f400c0 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::DiplomaticActions&&, bool)@plt>
    0x200cfda: lea    rdi,[rsp+0x10]
    0x200cfdf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cfe4: add    rsp,0x30
    0x200cfe8: pop    rbx
    0x200cfe9: pop    r14
    0x200cfeb: pop    r15
    0x200cfed: ret
    0x200cfee: mov    r15,rax
    0x200cff1: lea    rdi,[rsp+0x10]
    0x200cff6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cffb: jmp    200d000
    0x200cffd: mov    r15,rax
    0x200d000: mov    rdi,r14
    0x200d003: call   1fb80d0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::~FAutoVariable()@plt>
    0x200d008: jmp    200d01c
    0x200d00a: mov    r15,rax
    0x200d00d: lea    rdi,[rsp+0x10]
    0x200d012: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200d017: jmp    200d01c
    0x200d019: mov    r15,rax
    0x200d01c: mov    rdi,rbx
    0x200d01f: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x200d024: mov    rdi,r15
    0x200d027: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x200cf40);
}

// XP2 pending 0x200d030
GameCore::AI::Control::Handle DiplomaticActionContract::Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority) {
    /* XP2 assembly
    0x200d030: push   rbp
    0x200d031: push   r15
    0x200d033: push   r14
    0x200d035: push   r12
    0x200d037: push   rbx
    0x200d038: sub    rsp,0x10
    0x200d03c: mov    r14d,r9d
    0x200d03f: mov    r15d,edx
    0x200d042: mov    rbx,rsi
    0x200d045: mov    rbp,rdi
    0x200d048: mov    DWORD PTR [rsp+0xc],ecx
    0x200d04c: mov    r12d,DWORD PTR [rsp+0x40]
    0x200d051: mov    DWORD PTR [rsp+0x8],r8d
    0x200d056: lea    rdi,[rbx+0x170]
    0x200d05d: lea    rsi,[rsp+0xc]
    0x200d062: call   1ef7d40 <void CopyAssignment<GameCore::PlayerTypes, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> >(FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>&, GameCore::PlayerTypes const&)@plt>
    0x200d067: lea    rdi,[rbx+0x188]
    0x200d06e: lea    rsi,[rsp+0x8]
    0x200d073: call   1eb25f0 <void CopyAssignment<GameCore::AI::DiplomaticActions, FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract> >(FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>&, GameCore::AI::DiplomaticActions const&)@plt>
    0x200d078: mov    rdi,rbp
    0x200d07b: mov    rsi,rbx
    0x200d07e: mov    edx,r15d
    0x200d081: mov    ecx,r14d
    0x200d084: mov    r8d,r12d
    0x200d087: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200d08c: mov    rax,rbp
    0x200d08f: add    rsp,0x10
    0x200d093: pop    rbx
    0x200d094: pop    r12
    0x200d096: pop    r14
    0x200d098: pop    r15
    0x200d09a: pop    rbp
    0x200d09b: ret
    */
    xp2::unimplemented(0x200d030);
}

// XP2 pending 0x200d0a0
bool DiplomaticActionContract::Execute(GameCore::AI::Diplomatic & controller) {
    /* XP2 assembly
    0x200d0a0: push   rbp
    0x200d0a1: push   r15
    0x200d0a3: push   r14
    0x200d0a5: push   rbx
    0x200d0a6: push   rax
    0x200d0a7: mov    r14,rsi
    0x200d0aa: mov    rax,rdi
    0x200d0ad: mov    ebp,DWORD PTR [rax+0x180]
    0x200d0b3: mov    ebx,DWORD PTR [rax+0x198]
    0x200d0b9: mov    r15,rsp
    0x200d0bc: mov    rdi,r15
    0x200d0bf: mov    rsi,rax
    0x200d0c2: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200d0c7: mov    rdi,r14
    0x200d0ca: mov    esi,ebx
    0x200d0cc: mov    edx,ebp
    0x200d0ce: mov    rcx,r15
    0x200d0d1: call   1ecbfb0 <GameCore::AI::Diplomatic::ChangeDealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x200d0d6: mov    al,0x1
    0x200d0d8: add    rsp,0x8
    0x200d0dc: pop    rbx
    0x200d0dd: pop    r14
    0x200d0df: pop    r15
    0x200d0e1: pop    rbp
    0x200d0e2: ret
    */
    xp2::unimplemented(0x200d0a0);
}

// XP2 pending 0x200d0f0
bool DiplomaticActionContract::Update(const GameCore::AI::Diplomatic & controller) {
    /* XP2 assembly
    0x200d0f0: push   rbp
    0x200d0f1: push   r15
    0x200d0f3: push   r14
    0x200d0f5: push   rbx
    0x200d0f6: sub    rsp,0x18
    0x200d0fa: mov    r14,rsi
    0x200d0fd: mov    rbx,rdi
    0x200d100: lea    rdi,[rbx+0x170]
    0x200d107: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x200d10f: lea    rsi,[rsp+0x14]
    0x200d114: call   1e24640 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::PlayerTypes const&) const@plt>
    0x200d119: test   al,al
    0x200d11b: je     200d124
    0x200d11d: xor    ebp,ebp
    0x200d11f: jmp    200d237
    0x200d124: mov    rdi,r14
    0x200d127: call   1f48050 <GameCore::AI::Diplomatic::GetPlayerId() const@plt>
    0x200d12c: mov    edi,eax
    0x200d12e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200d133: mov    r15,rax
    0x200d136: lea    rbp,[rbx+0x188]
    0x200d13d: mov    rsi,QWORD PTR [rip+0x1b047d4]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x200d144: mov    rdi,rbp
    0x200d147: call   1f5d180 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::AI::DiplomaticActions const&) const@plt>
    0x200d14c: test   al,al
    0x200d14e: je     200d194
    0x200d150: mov    rdi,r15
    0x200d153: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x200d158: mov    esi,DWORD PTR [rbx+0x180]
    0x200d15e: mov    rdi,rax
    0x200d161: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x200d166: test   al,al
    0x200d168: jne    200d184
    0x200d16a: mov    rdi,r15
    0x200d16d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x200d172: mov    esi,DWORD PTR [rbx+0x180]
    0x200d178: mov    rdi,rax
    0x200d17b: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x200d180: test   al,al
    0x200d182: je     200d1d2
    0x200d184: mov    rdi,rbx
    0x200d187: call   1f27dc0 <GameCore::AI::Control::Contract::CompleteContract()@plt>
    0x200d18c: mov    bpl,0x1
    0x200d18f: jmp    200d237
    0x200d194: mov    rsi,QWORD PTR [rip+0x1aff145]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x200d19b: mov    rdi,rbp
    0x200d19e: call   1f5d180 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::AI::DiplomaticActions const&) const@plt>
    0x200d1a3: mov    bpl,0x1
    0x200d1a6: test   al,al
    0x200d1a8: je     200d237
    0x200d1ae: mov    rdi,r15
    0x200d1b1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x200d1b6: mov    esi,DWORD PTR [rbx+0x180]
    0x200d1bc: mov    rdi,rax
    0x200d1bf: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x200d1c4: test   al,al
    0x200d1c6: je     200d1ea
    0x200d1c8: mov    rdi,rbx
    0x200d1cb: call   1f27dc0 <GameCore::AI::Control::Contract::CompleteContract()@plt>
    0x200d1d0: jmp    200d237
    0x200d1d2: mov    rax,QWORD PTR [r14]
    0x200d1d5: mov    esi,DWORD PTR [rbx+0x180]
    0x200d1db: mov    rdi,r14
    0x200d1de: call   QWORD PTR [rax+0x38]
    0x200d1e1: mov    bpl,0x1
    0x200d1e4: test   al,al
    0x200d1e6: jne    200d22f
    0x200d1e8: jmp    200d237
    0x200d1ea: mov    rdi,r15
    0x200d1ed: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x200d1f2: mov    esi,DWORD PTR [rbx+0x180]
    0x200d1f8: mov    QWORD PTR [rsp],0x0
    0x200d200: mov    edx,0x4396d725
    0x200d205: xor    ecx,ecx
    0x200d207: xor    r8d,r8d
    0x200d20a: mov    r9d,0xffffffff
    0x200d210: mov    rdi,rax
    0x200d213: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x200d218: test   al,al
    0x200d21a: je     200d22f
    0x200d21c: mov    rax,QWORD PTR [r14]
    0x200d21f: mov    esi,DWORD PTR [rbx+0x180]
    0x200d225: mov    rdi,r14
    0x200d228: call   QWORD PTR [rax+0x38]
    0x200d22b: test   al,al
    0x200d22d: je     200d237
    0x200d22f: mov    rdi,rbx
    0x200d232: call   1e22d20 <GameCore::AI::Control::Contract::FailContract()@plt>
    0x200d237: mov    eax,ebp
    0x200d239: add    rsp,0x18
    0x200d23d: pop    rbx
    0x200d23e: pop    r14
    0x200d240: pop    r15
    0x200d242: pop    rbp
    0x200d243: ret
    */
    xp2::unimplemented(0x200d0f0);
}

// XP2 pending 0x200d250
bool DiplomaticActionContract::Validate(const GameCore::AI::Diplomatic & controller) const {
    /* XP2 assembly
    0x200d250: push   rbx
    0x200d251: sub    rsp,0x10
    0x200d255: lea    rbx,[rdi+0x170]
    0x200d25c: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x200d261: mov    DWORD PTR [rsp+0xc],eax
    0x200d265: lea    rsi,[rsp+0xc]
    0x200d26a: mov    rdi,rbx
    0x200d26d: call   1e24640 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::PlayerTypes const&) const@plt>
    0x200d272: test   al,al
    0x200d274: jne    200d293
    0x200d276: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200d27e: lea    rsi,[rsp+0x8]
    0x200d283: mov    rdi,rbx
    0x200d286: call   1e24640 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::PlayerTypes const&) const@plt>
    0x200d28b: mov    ecx,eax
    0x200d28d: mov    al,0x1
    0x200d28f: test   cl,cl
    0x200d291: je     200d295
    0x200d293: xor    eax,eax
    0x200d295: add    rsp,0x10
    0x200d299: pop    rbx
    0x200d29a: ret
    */
    xp2::unimplemented(0x200d250);
}

// XP2 pending 0x200d2a0
void DiplomaticActionContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200d2a0: push   r14
    0x200d2a2: push   rbx
    0x200d2a3: sub    rsp,0x18
    0x200d2a7: mov    r14,rsi
    0x200d2aa: mov    rbx,rdi
    0x200d2ad: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200d2b2: lea    rsi,[rsp+0x8]
    0x200d2b7: mov    rdi,r14
    0x200d2ba: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200d2bf: lea    rsi,[rbx+0x170]
    0x200d2c6: mov    rdi,r14
    0x200d2c9: call   1fb1750 <Serialization::IStream& operator>><GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>(Serialization::IStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>&)@plt>
    0x200d2ce: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x200d2d3: mov    edx,DWORD PTR [rsp+0x8]
    0x200d2d7: mov    DWORD PTR [rsp+0x10],0x2
    0x200d2df: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200d2e7: lea    rcx,[rsp+0x10]
    0x200d2ec: lea    r8,[rsp+0xc]
    0x200d2f1: mov    rdi,r14
    0x200d2f4: mov    rsi,rax
    0x200d2f7: call   1e9f410 <int Serialization::ReadHashToIndexVersioned<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&, int, int&&, int&&)@plt>
    0x200d2fc: mov    DWORD PTR [rsp+0x14],eax
    0x200d300: add    rbx,0x188
    0x200d307: lea    rsi,[rsp+0x14]
    0x200d30c: mov    rdi,rbx
    0x200d30f: call   1e4d4e0 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::operator=(GameCore::AI::DiplomaticActions&&)@plt>
    0x200d314: cmp    DWORD PTR [rsp+0x8],0x1
    0x200d319: ja     200d326
    0x200d31b: mov    rdi,r14
    0x200d31e: mov    rsi,rbx
    0x200d321: call   1e7bdb0 <Serialization::IStream& operator>><GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>(Serialization::IStream&, FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>&)@plt>
    0x200d326: add    rsp,0x18
    0x200d32a: pop    rbx
    0x200d32b: pop    r14
    0x200d32d: ret
    */
    xp2::unimplemented(0x200d2a0);
}

// XP2 pending 0x200d330
void DiplomaticActionContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200d330: push   rbp
    0x200d331: push   r14
    0x200d333: push   rbx
    0x200d334: sub    rsp,0x10
    0x200d338: mov    rbx,rsi
    0x200d33b: mov    r14,rdi
    0x200d33e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200d343: mov    DWORD PTR [rsp+0xc],0x2
    0x200d34b: lea    rsi,[rsp+0xc]
    0x200d350: mov    rdi,rbx
    0x200d353: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200d358: lea    rsi,[r14+0x170]
    0x200d35f: mov    rdi,rbx
    0x200d362: call   1f35540 <Serialization::OStream& operator<< <GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>(Serialization::OStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> const&)@plt>
    0x200d367: mov    ebp,DWORD PTR [r14+0x198]
    0x200d36e: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x200d373: mov    rdi,rbx
    0x200d376: mov    esi,ebp
    0x200d378: mov    rdx,rax
    0x200d37b: call   1e25d30 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&)@plt>
    0x200d380: add    rsp,0x10
    0x200d384: pop    rbx
    0x200d385: pop    r14
    0x200d387: pop    rbp
    0x200d388: ret
    */
    xp2::unimplemented(0x200d330);
}

// XP2 pending 0x200e810
// XP2 pending 0x200e850
DiplomaticActionContract::~DiplomaticActionContract() {
    /* XP2 assembly
    0x200e810: push   rbx
    0x200e811: mov    rbx,rdi
    0x200e814: mov    rax,QWORD PTR [rip+0x1b0d6ad]        # 3b1bec8 <vtable for GameCore::AI::Control::DiplomaticActionContract+0x116d28>
    0x200e81b: add    rax,0x10
    0x200e81f: mov    QWORD PTR [rbx],rax
    0x200e822: lea    rdi,[rbx+0x188]
    0x200e829: call   1e41310 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::~FAutoVariable()@plt>
    0x200e82e: lea    rdi,[rbx+0x170]
    0x200e835: call   1fb80d0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::~FAutoVariable()@plt>
    0x200e83a: mov    rdi,rbx
    0x200e83d: pop    rbx
    0x200e83e: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    */
    /* XP2 assembly
    0x200e850: push   rbx
    0x200e851: mov    rbx,rdi
    0x200e854: call   1fb3100 <GameCore::AI::Control::DiplomaticActionContract::~DiplomaticActionContract()@plt>
    0x200e859: mov    rdi,rbx
    0x200e85c: pop    rbx
    0x200e85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x200e810);
}

} // namespace xp2::GameCore::AI::Control

#include "xp2/GameCore/AI/Control/CivicResearchContract.hpp"
#include "xp2/GameCore/AI/Control/Handle.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x200c9d0
CivicResearchContract::CivicResearchContract() {
    /* XP2 assembly
    0x200c9d0: push   r15
    0x200c9d2: push   r14
    0x200c9d4: push   rbx
    0x200c9d5: sub    rsp,0x30
    0x200c9d9: mov    rbx,rdi
    0x200c9dc: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x200c9e1: mov    rax,QWORD PTR [rip+0x1afad50]        # 3b07738 <vtable for GameCore::AI::Control::CivicResearchContract+0x102748>
    0x200c9e8: add    rax,0x10
    0x200c9ec: mov    QWORD PTR [rbx],rax
    0x200c9ef: lea    rsi,[rip+0xdf1683]        # 2dfe079 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x549>
    0x200c9f6: lea    rdi,[rsp+0x10]
    0x200c9fb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200ca00: lea    r14,[rbx+0x170]
    0x200ca07: lea    r15,[rbx+0x8]
    0x200ca0b: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200ca13: lea    rsi,[rsp+0x10]
    0x200ca18: lea    rcx,[rsp+0xc]
    0x200ca1d: xor    r8d,r8d
    0x200ca20: mov    rdi,r14
    0x200ca23: mov    rdx,r15
    0x200ca26: call   1f3d590 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::CivicTypes&&, bool)@plt>
    0x200ca2b: lea    rdi,[rsp+0x10]
    0x200ca30: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200ca35: lea    rsi,[rip+0xdf1649]        # 2dfe085 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x555>
    0x200ca3c: lea    rdi,[rsp+0x10]
    0x200ca41: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200ca46: lea    rdi,[rbx+0x188]
    0x200ca4d: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200ca55: lea    rsi,[rsp+0x10]
    0x200ca5a: lea    rcx,[rsp+0xc]
    0x200ca5f: xor    r8d,r8d
    0x200ca62: mov    rdx,r15
    0x200ca65: call   1f3d590 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::CivicTypes&&, bool)@plt>
    0x200ca6a: lea    rdi,[rsp+0x10]
    0x200ca6f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200ca74: add    rsp,0x30
    0x200ca78: pop    rbx
    0x200ca79: pop    r14
    0x200ca7b: pop    r15
    0x200ca7d: ret
    0x200ca7e: mov    r15,rax
    0x200ca81: lea    rdi,[rsp+0x10]
    0x200ca86: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200ca8b: jmp    200ca90
    0x200ca8d: mov    r15,rax
    0x200ca90: mov    rdi,r14
    0x200ca93: call   1f656e0 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::~FAutoVariable()@plt>
    0x200ca98: jmp    200caac
    0x200ca9a: mov    r15,rax
    0x200ca9d: lea    rdi,[rsp+0x10]
    0x200caa2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200caa7: jmp    200caac
    0x200caa9: mov    r15,rax
    0x200caac: mov    rdi,rbx
    0x200caaf: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x200cab4: mov    rdi,r15
    0x200cab7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x200c9d0);
}

// XP2 pending 0x200cac0
GameCore::AI::Control::Handle CivicResearchContract::Initialize(GameCore::CivicTypes goalCivic, int priority, int presentValue, GameCore::PlayerTypes owner) {
    /* XP2 assembly
    0x200cac0: push   rbp
    0x200cac1: push   r15
    0x200cac3: push   r14
    0x200cac5: push   r13
    0x200cac7: push   r12
    0x200cac9: push   rbx
    0x200caca: sub    rsp,0x18
    0x200cace: mov    r14d,r9d
    0x200cad1: mov    r12d,r8d
    0x200cad4: mov    r15d,ecx
    0x200cad7: mov    rbp,rsi
    0x200cada: mov    r13,rdi
    0x200cadd: mov    DWORD PTR [rsp+0xc],edx
    0x200cae1: cmp    edx,0xffffffff
    0x200cae4: jne    200caf0
    0x200cae6: xor    esi,esi
    0x200cae8: mov    rdi,rbp
    0x200caeb: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200caf0: lea    rdi,[rbp+0x170]
    0x200caf7: lea    rsi,[rsp+0xc]
    0x200cafc: call   1e05150 <void CopyAssignment<GameCore::CivicTypes, FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> >(FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>&, GameCore::CivicTypes const&)@plt>
    0x200cb01: lea    rbx,[rsp+0x10]
    0x200cb06: mov    rdi,rbx
    0x200cb09: mov    esi,r12d
    0x200cb0c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200cb11: mov    rdi,rbp
    0x200cb14: mov    rsi,rbx
    0x200cb17: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200cb1c: mov    ecx,0xffffffff
    0x200cb21: mov    rdi,r13
    0x200cb24: mov    rsi,rbp
    0x200cb27: mov    edx,r14d
    0x200cb2a: mov    r8d,r15d
    0x200cb2d: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200cb32: mov    rax,r13
    0x200cb35: add    rsp,0x18
    0x200cb39: pop    rbx
    0x200cb3a: pop    r12
    0x200cb3c: pop    r13
    0x200cb3e: pop    r14
    0x200cb40: pop    r15
    0x200cb42: pop    rbp
    0x200cb43: ret
    */
    xp2::unimplemented(0x200cac0);
}

// XP2 pending 0x200cb50
bool CivicResearchContract::Execute(GameCore::AI::CultureAi & controller) {
    /* XP2 assembly
    0x200cb50: push   rbp
    0x200cb51: push   r14
    0x200cb53: push   rbx
    0x200cb54: sub    rsp,0x10
    0x200cb58: mov    rbx,rsi
    0x200cb5b: mov    rax,rdi
    0x200cb5e: mov    ebp,DWORD PTR [rax+0x180]
    0x200cb64: lea    r14,[rsp+0x8]
    0x200cb69: mov    rdi,r14
    0x200cb6c: mov    rsi,rax
    0x200cb6f: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200cb74: mov    rdi,rbx
    0x200cb77: mov    esi,ebp
    0x200cb79: mov    rdx,r14
    0x200cb7c: call   1f20540 <GameCore::AI::CultureAi::IncreasePriority(GameCore::CivicTypes, FixedPointT<8u>)@plt>
    0x200cb81: mov    al,0x1
    0x200cb83: add    rsp,0x10
    0x200cb87: pop    rbx
    0x200cb88: pop    r14
    0x200cb8a: pop    rbp
    0x200cb8b: ret
    */
    xp2::unimplemented(0x200cb50);
}

// XP2 pending 0x200cb90
bool CivicResearchContract::Update(const GameCore::AI::CultureAi & controller) {
    /* XP2 assembly
    0x200cb90: push   rbp
    0x200cb91: push   r14
    0x200cb93: push   rbx
    0x200cb94: sub    rsp,0x10
    0x200cb98: mov    rbx,rdi
    0x200cb9b: mov    rdi,rsi
    0x200cb9e: call   1ee9060 <GameCore::AI::CultureAi::GetCulture() const@plt>
    0x200cba3: mov    rbp,rax
    0x200cba6: lea    rdi,[rbx+0x170]
    0x200cbad: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200cbb5: lea    rsi,[rsp+0xc]
    0x200cbba: call   1f7ae30 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator==(GameCore::CivicTypes const&) const@plt>
    0x200cbbf: test   al,al
    0x200cbc1: je     200cbc7
    0x200cbc3: xor    ebp,ebp
    0x200cbc5: jmp    200cc20
    0x200cbc7: mov    esi,DWORD PTR [rbx+0x180]
    0x200cbcd: mov    rdi,rbp
    0x200cbd0: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x200cbd5: test   al,al
    0x200cbd7: je     200cbeb
    0x200cbd9: mov    esi,0x7
    0x200cbde: mov    rdi,rbx
    0x200cbe1: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200cbe6: mov    bpl,0x1
    0x200cbe9: jmp    200cc20
    0x200cbeb: lea    r14,[rbx+0x180]
    0x200cbf2: mov    esi,DWORD PTR [r14]
    0x200cbf5: mov    rdi,rbp
    0x200cbf8: call   1fad5a0 <GameCore::Player::Culture::IsProgressingCivic(GameCore::CivicTypes) const@plt>
    0x200cbfd: mov    bpl,0x1
    0x200cc00: test   al,al
    0x200cc02: je     200cc20
    0x200cc04: lea    rdi,[rbx+0x188]
    0x200cc0b: mov    rsi,r14
    0x200cc0e: call   1e05150 <void CopyAssignment<GameCore::CivicTypes, FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> >(FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>&, GameCore::CivicTypes const&)@plt>
    0x200cc13: mov    esi,0x5
    0x200cc18: mov    rdi,rbx
    0x200cc1b: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200cc20: mov    eax,ebp
    0x200cc22: add    rsp,0x10
    0x200cc26: pop    rbx
    0x200cc27: pop    r14
    0x200cc29: pop    rbp
    0x200cc2a: ret
    */
    xp2::unimplemented(0x200cb90);
}

// XP2 pending 0x200cc30
bool CivicResearchContract::Validate(const GameCore::AI::CultureAi & controller) const {
    /* XP2 assembly
    0x200cc30: push   r14
    0x200cc32: push   rbx
    0x200cc33: push   rax
    0x200cc34: mov    r14,rsi
    0x200cc37: mov    rbx,rdi
    0x200cc3a: lea    rdi,[rbx+0x170]
    0x200cc41: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200cc49: lea    rsi,[rsp+0x4]
    0x200cc4e: call   1fb8340 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator!=(GameCore::CivicTypes const&) const@plt>
    0x200cc53: test   al,al
    0x200cc55: je     200cc71
    0x200cc57: mov    rdi,r14
    0x200cc5a: call   1ee9060 <GameCore::AI::CultureAi::GetCulture() const@plt>
    0x200cc5f: mov    esi,DWORD PTR [rbx+0x180]
    0x200cc65: mov    rdi,rax
    0x200cc68: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x200cc6d: test   al,al
    0x200cc6f: je     200cc75
    0x200cc71: xor    eax,eax
    0x200cc73: jmp    200cc83
    0x200cc75: mov    rdi,rbx
    0x200cc78: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200cc7d: cmp    eax,0x7
    0x200cc80: setne  al
    0x200cc83: add    rsp,0x8
    0x200cc87: pop    rbx
    0x200cc88: pop    r14
    0x200cc8a: ret
    */
    xp2::unimplemented(0x200cc30);
}

// XP2 pending 0x200cc90
void CivicResearchContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200cc90: push   r14
    0x200cc92: push   rbx
    0x200cc93: sub    rsp,0x18
    0x200cc97: mov    r14,rsi
    0x200cc9a: mov    rbx,rdi
    0x200cc9d: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200cca2: lea    rsi,[rsp+0x14]
    0x200cca7: mov    rdi,r14
    0x200ccaa: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200ccaf: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200ccb4: mov    rdi,r14
    0x200ccb7: mov    rsi,rax
    0x200ccba: call   1eff870 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200ccbf: mov    DWORD PTR [rsp+0x10],eax
    0x200ccc3: lea    rdi,[rbx+0x170]
    0x200ccca: lea    rsi,[rsp+0x10]
    0x200cccf: call   1fb3e90 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator=(GameCore::CivicTypes&&)@plt>
    0x200ccd4: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200ccd9: mov    rdi,r14
    0x200ccdc: mov    rsi,rax
    0x200ccdf: call   1eff870 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cce4: mov    DWORD PTR [rsp+0xc],eax
    0x200cce8: add    rbx,0x188
    0x200ccef: lea    rsi,[rsp+0xc]
    0x200ccf4: mov    rdi,rbx
    0x200ccf7: call   1fb3e90 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator=(GameCore::CivicTypes&&)@plt>
    0x200ccfc: add    rsp,0x18
    0x200cd00: pop    rbx
    0x200cd01: pop    r14
    0x200cd03: ret
    */
    xp2::unimplemented(0x200cc90);
}

// XP2 pending 0x200cd10
void CivicResearchContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200cd10: push   rbp
    0x200cd11: push   r14
    0x200cd13: push   rbx
    0x200cd14: sub    rsp,0x10
    0x200cd18: mov    rbx,rsi
    0x200cd1b: mov    r14,rdi
    0x200cd1e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200cd23: mov    DWORD PTR [rsp+0xc],0x1
    0x200cd2b: lea    rsi,[rsp+0xc]
    0x200cd30: mov    rdi,rbx
    0x200cd33: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200cd38: mov    ebp,DWORD PTR [r14+0x180]
    0x200cd3f: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200cd44: mov    rdi,rbx
    0x200cd47: mov    esi,ebp
    0x200cd49: mov    rdx,rax
    0x200cd4c: call   1eff2d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cd51: mov    ebp,DWORD PTR [r14+0x198]
    0x200cd58: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200cd5d: mov    rdi,rbx
    0x200cd60: mov    esi,ebp
    0x200cd62: mov    rdx,rax
    0x200cd65: call   1eff2d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cd6a: add    rsp,0x10
    0x200cd6e: pop    rbx
    0x200cd6f: pop    r14
    0x200cd71: pop    rbp
    0x200cd72: ret
    */
    xp2::unimplemented(0x200cd10);
}

// XP2 pending 0x200e760
// XP2 pending 0x200e7a0
CivicResearchContract::~CivicResearchContract() {
    /* XP2 assembly
    0x200e760: push   rbx
    0x200e761: mov    rbx,rdi
    0x200e764: mov    rax,QWORD PTR [rip+0x1af8fcd]        # 3b07738 <vtable for GameCore::AI::Control::CivicResearchContract+0x102748>
    0x200e76b: add    rax,0x10
    0x200e76f: mov    QWORD PTR [rbx],rax
    0x200e772: lea    rdi,[rbx+0x188]
    0x200e779: call   1f656e0 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::~FAutoVariable()@plt>
    0x200e77e: lea    rdi,[rbx+0x170]
    0x200e785: call   1f656e0 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::~FAutoVariable()@plt>
    0x200e78a: mov    rdi,rbx
    0x200e78d: pop    rbx
    0x200e78e: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    */
    /* XP2 assembly
    0x200e7a0: push   rbx
    0x200e7a1: mov    rbx,rdi
    0x200e7a4: call   1eb3460 <GameCore::AI::Control::CivicResearchContract::~CivicResearchContract()@plt>
    0x200e7a9: mov    rdi,rbx
    0x200e7ac: pop    rbx
    0x200e7ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x200e760);
}

// XP2 pending 0x26d16a0
GameCore::CivicTypes CivicResearchContract::GetCivic() const {
    /* XP2 assembly
    0x26d16a0: mov    eax,DWORD PTR [rdi+0x180]
    0x26d16a6: ret
    */
    xp2::unimplemented(0x26d16a0);
}

} // namespace xp2::GameCore::AI::Control

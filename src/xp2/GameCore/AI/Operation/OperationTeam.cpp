#include "xp2/GameCore/AI/Operation/OperationTeam.hpp"

namespace xp2::GameCore::AI::Operation {

// XP2 pending 0x214f360
const GameCore::PlotCoord & OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const {
    /* XP2 assembly
    0x214f360: movsxd rax,esi
    0x214f363: lea    rax,[rdi+rax*8]
    0x214f367: add    rax,0xe8
    0x214f36d: ret
    */
    xp2::unimplemented(0x214f360);
}

// XP2 pending 0x214f370
xp2::Type<"GameCore::AI::Operation::OperationTeam::const_iterator"> OperationTeam::begin() const {
    /* XP2 assembly
    0x214f370: add    rdi,0x18
    0x214f374: jmp    1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x214f370);
}

// XP2 pending 0x214f380
xp2::Type<"GameCore::AI::Operation::OperationTeam::const_iterator"> OperationTeam::end() const {
    /* XP2 assembly
    0x214f380: add    rdi,0x18
    0x214f384: jmp    1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x214f380);
}

// XP2 pending 0x215c8b0
void OperationTeam::Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def) {
    /* XP2 assembly
    0x215c8b0: mov    QWORD PTR [rdi],rsi
    0x215c8b3: mov    QWORD PTR [rdi+0x8],rdx
    0x215c8b7: ret
    */
    xp2::unimplemented(0x215c8b0);
}

// XP2 pending 0x215cd50
xp2::Type<"AutoVariableString"> OperationTeam::toString() const {
    /* XP2 assembly
    0x215cd50: push   r15
    0x215cd52: push   r14
    0x215cd54: push   r12
    0x215cd56: push   rbx
    0x215cd57: push   rax
    0x215cd58: mov    r12,rsi
    0x215cd5b: mov    r14,rdi
    0x215cd5e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215cd63: mov    esi,0x40
    0x215cd68: mov    rdi,r14
    0x215cd6b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215cd70: cmp    BYTE PTR [r12+0x11],0x0
    0x215cd76: lea    rax,[rip+0xca0e69]        # 2dfdbe6 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb6>
    0x215cd7d: lea    rcx,[rip+0xcb9f5d]        # 2e16ce1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x271>
    0x215cd84: mov    rdx,rcx
    0x215cd87: cmove  rdx,rax
    0x215cd8b: cmp    BYTE PTR [r12+0x10],0x0
    0x215cd91: cmove  rcx,rax
    0x215cd95: cmp    BYTE PTR [r12+0x90],0x0
    0x215cd9e: lea    rax,[rip+0xe3fa23]        # 2f9c7c8 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x478>
    0x215cda5: lea    r9,[rip+0xccf95a]        # 2e2c706 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a6>
    0x215cdac: cmove  r9,rax
    0x215cdb0: mov    r8d,DWORD PTR [r12+0x14]
    0x215cdb5: mov    r10d,DWORD PTR [r12+0x94]
    0x215cdbd: mov    ebx,DWORD PTR [r12+0x98]
    0x215cdc5: lea    rsi,[rip+0xccf8ef]        # 2e2c6bb <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x25b>
    0x215cdcc: mov    eax,0x0
    0x215cdd1: mov    rdi,r14
    0x215cdd4: push   rbx
    0x215cdd5: push   r10
    0x215cdd7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215cddc: add    rsp,0x10
    0x215cde0: lea    r15,[rip+0xccf923]        # 2e2c70a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2aa>
    0x215cde7: xor    ebx,ebx
    0x215cde9: nop    DWORD PTR [rax+0x0]
    0x215cdf0: mov    ecx,DWORD PTR [r12+rbx*8+0xe8]
    0x215cdf8: mov    r8d,DWORD PTR [r12+rbx*8+0xec]
    0x215ce00: xor    eax,eax
    0x215ce02: mov    rdi,r14
    0x215ce05: mov    rsi,r15
    0x215ce08: mov    edx,ebx
    0x215ce0a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce0f: add    rbx,0x1
    0x215ce13: cmp    rbx,0x6
    0x215ce17: jb     215cdf0
    0x215ce19: lea    rbx,[r12+0x18]
    0x215ce1e: mov    rdi,rbx
    0x215ce21: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ce26: mov    ecx,eax
    0x215ce28: lea    rsi,[rip+0xccf8ea]        # 2e2c719 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2b9>
    0x215ce2f: xor    eax,eax
    0x215ce31: mov    rdi,r14
    0x215ce34: mov    edx,ecx
    0x215ce36: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce3b: mov    rdi,r14
    0x215ce3e: mov    rsi,rbx
    0x215ce41: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ce46: lea    rsi,[rip+0xccf8de]        # 2e2c72b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2cb>
    0x215ce4d: xor    eax,eax
    0x215ce4f: mov    rdi,r14
    0x215ce52: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce57: add    r12,0xa0
    0x215ce5e: mov    rdi,r14
    0x215ce61: mov    rsi,r12
    0x215ce64: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ce69: mov    rax,r14
    0x215ce6c: add    rsp,0x8
    0x215ce70: pop    rbx
    0x215ce71: pop    r12
    0x215ce73: pop    r14
    0x215ce75: pop    r15
    0x215ce77: ret
    0x215ce78: jmp    215ce7a
    0x215ce7a: mov    rbx,rax
    0x215ce7d: mov    rdi,r14
    0x215ce80: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215ce85: mov    rdi,rbx
    0x215ce88: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215cd50);
}

// XP2 pending 0x215d610
GameCore::UnitTypes OperationTeam::GetNeededUnit() const {
    /* XP2 assembly
    0x215d610: mov    eax,DWORD PTR [rdi+0x14]
    0x215d613: ret
    */
    xp2::unimplemented(0x215d610);
}

// XP2 pending 0x215d910
bool OperationTeam::MatchUnitsForFormation(GameCore::UnitAITypes combatTag, GameCore::UnitAITypes civilianTag, GameCore::UnitAITypes supportTag, GameCore::UnitAITypes navalTag) {
    /* XP2 assembly
    0x215d910: push   rbp
    0x215d911: push   r15
    0x215d913: push   r14
    0x215d915: push   r13
    0x215d917: push   r12
    0x215d919: push   rbx
    0x215d91a: sub    rsp,0xb8
    0x215d921: mov    DWORD PTR [rsp+0x10],ecx
    0x215d925: mov    DWORD PTR [rsp+0x14],edx
    0x215d929: mov    r14d,esi
    0x215d92c: mov    r12,rdi
    0x215d92f: lea    r15,[r12+0xd0]
    0x215d937: mov    rdi,r15
    0x215d93a: call   1f58850 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215d93f: lea    rbp,[rsp+0x50]
    0x215d944: xor    ebx,ebx
    0x215d946: cs nop WORD PTR [rax+rax*1+0x0]
    0x215d950: mov    rdi,rbp
    0x215d953: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215d958: add    rbx,0xffffffffffffffe8
    0x215d95c: add    rbp,0x18
    0x215d960: cmp    rbx,0xffffffffffffffa0
    0x215d964: jne    215d950
    0x215d966: mov    QWORD PTR [rsp+0x40],r15
    0x215d96b: mov    DWORD PTR [rsp+0x34],r14d
    0x215d970: cmp    r14d,0xffffffff
    0x215d974: je     215da5e
    0x215d97a: lea    rbp,[r12+0x18]
    0x215d97f: mov    rdi,rbp
    0x215d982: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215d987: mov    rbx,rax
    0x215d98a: mov    rdi,rbp
    0x215d98d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215d992: mov    rbp,rax
    0x215d995: cmp    rbx,rbp
    0x215d998: je     215da5e
    0x215d99e: mov    r13d,DWORD PTR [rsp+0x10]
    0x215d9a3: and    r13d,DWORD PTR [rsp+0x14]
    0x215d9a8: lea    r15,[rsp+0x20]
    0x215d9ad: nop    DWORD PTR [rax]
    0x215d9b0: mov    rdi,QWORD PTR [r12]
    0x215d9b4: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215d9b9: mov    esi,DWORD PTR [rbx]
    0x215d9bb: mov    rdi,rax
    0x215d9be: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215d9c3: mov    r14,rax
    0x215d9c6: test   r14,r14
    0x215d9c9: je     215d9f0
    0x215d9cb: mov    rdi,r14
    0x215d9ce: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215d9d3: test   al,al
    0x215d9d5: jne    215d9f0
    0x215d9d7: mov    rdi,r14
    0x215d9da: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x215d9df: test   eax,eax
    0x215d9e1: je     215d9fb
    0x215d9e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215d9f0: add    rbx,0x4
    0x215d9f4: cmp    rbp,rbx
    0x215d9f7: jne    215d9b0
    0x215d9f9: jmp    215da5e
    0x215d9fb: mov    rdi,r14
    0x215d9fe: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215da03: mov    edi,eax
    0x215da05: mov    esi,DWORD PTR [rsp+0x34]
    0x215da09: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x215da0e: cmp    r13d,0xffffffff
    0x215da12: je     215d9f0
    0x215da14: xor    al,0x1
    0x215da16: jne    215d9f0
    0x215da18: mov    rdi,r14
    0x215da1b: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x215da20: mov    esi,0x2
    0x215da25: mov    rdi,rax
    0x215da28: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x215da2d: test   al,al
    0x215da2f: jne    215d9f0
    0x215da31: mov    rdi,r14
    0x215da34: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x215da39: mov    esi,0x1
    0x215da3e: mov    rdi,rax
    0x215da41: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x215da46: test   al,al
    0x215da48: jne    215d9f0
    0x215da4a: mov    QWORD PTR [rsp+0x20],r14
    0x215da4f: lea    rdi,[rsp+0x50]
    0x215da54: mov    rsi,r15
    0x215da57: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x215da5c: jmp    215d9f0
    0x215da5e: mov    eax,DWORD PTR [rsp+0x10]
    0x215da62: and    eax,DWORD PTR [rsp+0x14]
    0x215da66: mov    r13b,0x1
    0x215da69: cmp    eax,0xffffffff
    0x215da6c: je     215dccd
    0x215da72: lea    rbx,[r12+0x18]
    0x215da77: mov    rdi,rbx
    0x215da7a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215da7f: mov    r14,rax
    0x215da82: mov    rdi,rbx
    0x215da85: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215da8a: mov    rbx,rax
    0x215da8d: cmp    r14,rbx
    0x215da90: je     215dccd
    0x215da96: mov    r13b,0x1
    0x215da99: mov    QWORD PTR [rsp+0x18],rbx
    0x215da9e: xchg   ax,ax
    0x215daa0: mov    rdi,QWORD PTR [r12]
    0x215daa4: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215daa9: mov    esi,DWORD PTR [r14]
    0x215daac: mov    rdi,rax
    0x215daaf: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215dab4: mov    r15,rax
    0x215dab7: test   r15,r15
    0x215daba: je     215dcc0
    0x215dac0: mov    rdi,r15
    0x215dac3: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215dac8: test   al,al
    0x215daca: jne    215dcc0
    0x215dad0: mov    rdi,r15
    0x215dad3: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215dad8: mov    edi,eax
    0x215dada: mov    esi,DWORD PTR [rsp+0x14]
    0x215dade: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x215dae3: mov    bpl,0x1
    0x215dae6: test   al,al
    0x215dae8: jne    215daff
    0x215daea: mov    rdi,r15
    0x215daed: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215daf2: mov    edi,eax
    0x215daf4: mov    esi,DWORD PTR [rsp+0x10]
    0x215daf8: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x215dafd: mov    ebp,eax
    0x215daff: mov    rdi,r15
    0x215db02: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x215db07: mov    bl,0x1
    0x215db09: cmp    eax,0x2
    0x215db0c: je     215db1c
    0x215db0e: mov    rdi,r15
    0x215db11: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x215db16: cmp    eax,0x1
    0x215db19: sete   bl
    0x215db1c: mov    rdi,r15
    0x215db1f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215db24: cmp    DWORD PTR [rsp+0x34],0xffffffff
    0x215db29: setne  cl
    0x215db2c: and    cl,bpl
    0x215db2f: cmp    cl,0x1
    0x215db32: jne    215dcb9
    0x215db38: xor    al,0x1
    0x215db3a: and    bl,al
    0x215db3c: mov    rbx,QWORD PTR [rsp+0x18]
    0x215db41: je     215dcc0
    0x215db47: mov    rdi,r15
    0x215db4a: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x215db4f: xor    esi,esi
    0x215db51: mov    rdi,rax
    0x215db54: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x215db59: test   al,al
    0x215db5b: mov    rbx,QWORD PTR [rsp+0x18]
    0x215db60: jne    215dcc0
    0x215db66: xor    esi,esi
    0x215db68: lea    rdi,[rsp+0x30]
    0x215db6d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215db72: lea    rbx,[rsp+0x50]
    0x215db77: mov    rdi,rbx
    0x215db7a: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215db7f: mov    rbp,rax
    0x215db82: mov    rdi,rbx
    0x215db85: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215db8a: mov    QWORD PTR [rsp+0x48],rax
    0x215db8f: cmp    rbp,rax
    0x215db92: je     215dca5
    0x215db98: mov    DWORD PTR [rsp+0xc],0x4
    0x215dba0: xor    eax,eax
    0x215dba2: mov    QWORD PTR [rsp+0x38],rax
    0x215dba7: nop    WORD PTR [rax+rax*1+0x0]
    0x215dbb0: lea    rdi,[rsp+0x8]
    0x215dbb5: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x215dbba: mov    rdi,QWORD PTR [rbp+0x0]
    0x215dbbe: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x215dbc3: test   rax,rax
    0x215dbc6: je     215dc3f
    0x215dbc8: mov    ebx,r13d
    0x215dbcb: mov    rdi,QWORD PTR [rbp+0x0]
    0x215dbcf: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x215dbd4: mov    r13,rax
    0x215dbd7: mov    rdi,r15
    0x215dbda: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215dbdf: mov    rdi,r13
    0x215dbe2: mov    rsi,rax
    0x215dbe5: lea    rdx,[rsp+0x20]
    0x215dbea: lea    rcx,[rsp+0x8]
    0x215dbef: call   1f45c30 <GameCore::AI::Planning::Instance::TurnsTo(GameCore::PlotCoord const&, unsigned int&, FixedPointT<8u>&) const@plt>
    0x215dbf4: test   al,al
    0x215dbf6: je     215dc3c
    0x215dbf8: mov    eax,DWORD PTR [rsp+0xc]
    0x215dbfc: cmp    DWORD PTR [rsp+0x20],eax
    0x215dc00: mov    r13d,ebx
    0x215dc03: jb     215dc1a
    0x215dc05: jne    215dc3f
    0x215dc07: lea    rdi,[rsp+0x8]
    0x215dc0c: lea    rsi,[rsp+0x30]
    0x215dc11: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x215dc16: test   al,al
    0x215dc18: je     215dc3f
    0x215dc1a: mov    eax,DWORD PTR [rsp+0x20]
    0x215dc1e: mov    DWORD PTR [rsp+0xc],eax
    0x215dc22: lea    rdi,[rsp+0x30]
    0x215dc27: lea    rsi,[rsp+0x8]
    0x215dc2c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x215dc31: mov    rax,QWORD PTR [rbp+0x0]
    0x215dc35: mov    QWORD PTR [rsp+0x38],rax
    0x215dc3a: jmp    215dc3f
    0x215dc3c: mov    r13d,ebx
    0x215dc3f: add    rbp,0x8
    0x215dc43: cmp    QWORD PTR [rsp+0x48],rbp
    0x215dc48: jne    215dbb0
    0x215dc4e: mov    rbx,QWORD PTR [rsp+0x38]
    0x215dc53: test   rbx,rbx
    0x215dc56: je     215dca5
    0x215dc58: lea    rdi,[rsp+0x20]
    0x215dc5d: call   1ef15b0 <GameCore::AI::Operation::OperationTeam::FormationPairs::FormationPairs()@plt>
    0x215dc62: mov    rdi,r15
    0x215dc65: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x215dc6a: mov    DWORD PTR [rsp+0x20],eax
    0x215dc6e: mov    rdi,rbx
    0x215dc71: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x215dc76: mov    DWORD PTR [rsp+0x24],eax
    0x215dc7a: mov    rdi,r15
    0x215dc7d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215dc82: mov    rax,QWORD PTR [rax]
    0x215dc85: mov    QWORD PTR [rsp+0x28],rax
    0x215dc8a: mov    rdi,QWORD PTR [rsp+0x40]
    0x215dc8f: lea    rsi,[rsp+0x20]
    0x215dc94: call   1e85320 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Operation::OperationTeam::FormationPairs const&)@plt>
    0x215dc99: cmp    DWORD PTR [rsp+0xc],0x1
    0x215dc9e: jbe    215dcb9
    0x215dca0: xor    r13d,r13d
    0x215dca3: jmp    215dcb9
    0x215dca5: mov    QWORD PTR [rsp+0x20],r15
    0x215dcaa: lea    rdi,[rsp+0x68]
    0x215dcaf: lea    rsi,[rsp+0x20]
    0x215dcb4: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x215dcb9: mov    rbx,QWORD PTR [rsp+0x18]
    0x215dcbe: xchg   ax,ax
    0x215dcc0: add    r14,0x4
    0x215dcc4: cmp    r14,rbx
    0x215dcc7: jne    215daa0
    0x215dccd: lea    rbx,[rsp+0x98]
    0x215dcd5: mov    rbp,0xffffffffffffffa0
    0x215dcdc: nop    DWORD PTR [rax+0x0]
    0x215dce0: mov    rdi,rbx
    0x215dce3: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215dce8: add    rbx,0xffffffffffffffe8
    0x215dcec: add    rbp,0x18
    0x215dcf0: jne    215dce0
    0x215dcf2: and    r13b,0x1
    0x215dcf6: mov    eax,r13d
    0x215dcf9: add    rsp,0xb8
    0x215dd00: pop    rbx
    0x215dd01: pop    r12
    0x215dd03: pop    r13
    0x215dd05: pop    r14
    0x215dd07: pop    r15
    0x215dd09: pop    rbp
    0x215dd0a: ret
    0x215dd0b: jmp    215dd1b
    0x215dd0d: jmp    215dd1b
    0x215dd0f: jmp    215dd1b
    0x215dd11: jmp    215dd1b
    0x215dd13: jmp    215dd1b
    0x215dd15: jmp    215dd1b
    0x215dd17: jmp    215dd1b
    0x215dd19: jmp    215dd1b
    0x215dd1b: mov    r14,rax
    0x215dd1e: lea    rbp,[rsp+0x98]
    0x215dd26: mov    rbx,0xffffffffffffffa0
    0x215dd2d: nop    DWORD PTR [rax]
    0x215dd30: mov    rdi,rbp
    0x215dd33: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215dd38: add    rbp,0xffffffffffffffe8
    0x215dd3c: add    rbx,0x18
    0x215dd40: jne    215dd30
    0x215dd42: jmp    215dd62
    0x215dd44: mov    r14,rax
    0x215dd47: test   rbx,rbx
    0x215dd4a: je     215dd62
    0x215dd4c: add    rbp,0xffffffffffffffe8
    0x215dd50: mov    rdi,rbp
    0x215dd53: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215dd58: add    rbp,0xffffffffffffffe8
    0x215dd5c: add    rbx,0x18
    0x215dd60: jne    215dd50
    0x215dd62: mov    rdi,r14
    0x215dd65: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215d910);
}

// XP2 pending 0x215dde0
bool OperationTeam::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x215dde0: push   rbp
    0x215dde1: push   r15
    0x215dde3: push   r14
    0x215dde5: push   r12
    0x215dde7: push   rbx
    0x215dde8: mov    r14,rcx
    0x215ddeb: mov    r15,rdx
    0x215ddee: mov    ebp,esi
    0x215ddf0: mov    r12,rdi
    0x215ddf3: add    r12,0xd0
    0x215ddfa: mov    rdi,r12
    0x215ddfd: call   1f42080 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215de02: mov    rbx,rax
    0x215de05: mov    rdi,r12
    0x215de08: call   1ebac40 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215de0d: cmp    rbx,rax
    0x215de10: je     215de3f
    0x215de12: add    rbx,0x8
    0x215de16: cs nop WORD PTR [rax+rax*1+0x0]
    0x215de20: mov    ecx,DWORD PTR [rbx-0x8]
    0x215de23: mov    edx,DWORD PTR [rbx-0x4]
    0x215de26: cmp    ecx,ebp
    0x215de28: je     215de43
    0x215de2a: cmp    edx,ebp
    0x215de2c: je     215de48
    0x215de2e: lea    rcx,[rbx-0x8]
    0x215de32: add    rbx,0x10
    0x215de36: add    rcx,0x10
    0x215de3a: cmp    rcx,rax
    0x215de3d: jne    215de20
    0x215de3f: xor    eax,eax
    0x215de41: jmp    215de53
    0x215de43: mov    DWORD PTR [r15],edx
    0x215de46: jmp    215de4b
    0x215de48: mov    DWORD PTR [r15],ecx
    0x215de4b: mov    rax,QWORD PTR [rbx]
    0x215de4e: mov    QWORD PTR [r14],rax
    0x215de51: mov    al,0x1
    0x215de53: pop    rbx
    0x215de54: pop    r12
    0x215de56: pop    r14
    0x215de58: pop    r15
    0x215de5a: pop    rbp
    0x215de5b: ret
    */
    xp2::unimplemented(0x215dde0);
}

// XP2 pending 0x215e180
OperationTeam::OperationTeam() {
    /* XP2 assembly
    0x215e180: push   rbp
    0x215e181: push   r15
    0x215e183: push   r14
    0x215e185: push   r13
    0x215e187: push   r12
    0x215e189: push   rbx
    0x215e18a: sub    rsp,0x28
    0x215e18e: mov    rbp,rdi
    0x215e191: xorps  xmm0,xmm0
    0x215e194: movups XMMWORD PTR [rbp+0x0],xmm0
    0x215e198: mov    BYTE PTR [rbp+0x12],0x0
    0x215e19c: mov    WORD PTR [rbp+0x10],0x0
    0x215e1a2: mov    DWORD PTR [rbp+0x14],0xffffffff
    0x215e1a9: lea    r12,[rbp+0x18]
    0x215e1ad: mov    rdi,r12
    0x215e1b0: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1b5: lea    r13,[rbp+0x30]
    0x215e1b9: mov    rdi,r13
    0x215e1bc: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1c1: lea    r14,[rbp+0x48]
    0x215e1c5: mov    rdi,r14
    0x215e1c8: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1cd: lea    r15,[rbp+0x60]
    0x215e1d1: mov    rdi,r15
    0x215e1d4: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1d9: lea    rbx,[rbp+0x78]
    0x215e1dd: mov    rdi,rbx
    0x215e1e0: call   1e53940 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1e5: mov    QWORD PTR [rsp+0x8],rbx
    0x215e1ea: mov    QWORD PTR [rsp+0x10],r15
    0x215e1ef: mov    BYTE PTR [rbp+0x90],0x0
    0x215e1f6: lea    rbx,[rbp+0xa0]
    0x215e1fd: mov    rdi,rbx
    0x215e200: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e205: lea    r15,[rbp+0xb8]
    0x215e20c: mov    rdi,r15
    0x215e20f: call   1edc4f0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e214: mov    QWORD PTR [rsp+0x18],r14
    0x215e219: mov    QWORD PTR [rsp+0x20],r13
    0x215e21e: mov    r14,r12
    0x215e221: lea    r12,[rbp+0xd0]
    0x215e228: mov    rdi,r12
    0x215e22b: call   1e4a3f0 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e230: add    rbp,0xe8
    0x215e237: mov    r13d,0x30
    0x215e23d: nop    DWORD PTR [rax]
    0x215e240: mov    rdi,rbp
    0x215e243: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x215e248: add    rbp,0x8
    0x215e24c: add    r13,0xfffffffffffffff8
    0x215e250: jne    215e240
    0x215e252: add    rsp,0x28
    0x215e256: pop    rbx
    0x215e257: pop    r12
    0x215e259: pop    r13
    0x215e25b: pop    r14
    0x215e25d: pop    r15
    0x215e25f: pop    rbp
    0x215e260: ret
    0x215e261: mov    rbp,rax
    0x215e264: jmp    215e28f
    0x215e266: mov    rbp,rax
    0x215e269: jmp    215e2a4
    0x215e26b: mov    rbp,rax
    0x215e26e: jmp    215e2ac
    0x215e270: mov    rbp,rax
    0x215e273: jmp    215e2bb
    0x215e275: mov    rbp,rax
    0x215e278: jmp    215e2c3
    0x215e27a: mov    rbp,rax
    0x215e27d: jmp    215e2cb
    0x215e27f: mov    rbp,rax
    0x215e282: jmp    215e2d3
    0x215e284: mov    rbp,rax
    0x215e287: mov    rdi,r12
    0x215e28a: call   1ee9a20 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e28f: mov    rdi,r15
    0x215e292: call   1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e297: mov    r12,r14
    0x215e29a: mov    r13,QWORD PTR [rsp+0x20]
    0x215e29f: mov    r14,QWORD PTR [rsp+0x18]
    0x215e2a4: mov    rdi,rbx
    0x215e2a7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2ac: mov    r15,QWORD PTR [rsp+0x10]
    0x215e2b1: mov    rdi,QWORD PTR [rsp+0x8]
    0x215e2b6: call   1e67340 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2bb: mov    rdi,r15
    0x215e2be: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2c3: mov    rdi,r14
    0x215e2c6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2cb: mov    rdi,r13
    0x215e2ce: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2d3: mov    rdi,r12
    0x215e2d6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2db: mov    rdi,rbp
    0x215e2de: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215e180);
}

// XP2 pending 0x215e2f0
OperationTeam::~OperationTeam() {
    /* XP2 assembly
    0x215e2f0: push   rbx
    0x215e2f1: mov    rbx,rdi
    0x215e2f4: lea    rdi,[rbx+0xd0]
    0x215e2fb: call   1ee9a20 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e300: lea    rdi,[rbx+0xb8]
    0x215e307: call   1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e30c: lea    rdi,[rbx+0xa0]
    0x215e313: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e318: lea    rdi,[rbx+0x78]
    0x215e31c: call   1e67340 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e321: lea    rdi,[rbx+0x60]
    0x215e325: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e32a: lea    rdi,[rbx+0x48]
    0x215e32e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e333: lea    rdi,[rbx+0x30]
    0x215e337: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e33c: add    rbx,0x18
    0x215e340: mov    rdi,rbx
    0x215e343: pop    rbx
    0x215e344: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x215e2f0);
}

// XP2 pending 0x215e350
bool OperationTeam::IsReady(const GameCore::Player::Instance * player, bool isEmergency) const {
    /* XP2 assembly
    0x215e350: push   rbp
    0x215e351: push   r15
    0x215e353: push   r14
    0x215e355: push   r13
    0x215e357: push   r12
    0x215e359: push   rbx
    0x215e35a: push   rax
    0x215e35b: mov    rbx,rsi
    0x215e35e: mov    r14,rdi
    0x215e361: test   edx,edx
    0x215e363: je     215e36c
    0x215e365: cmp    BYTE PTR [r14+0x11],0x0
    0x215e36a: je     215e383
    0x215e36c: cmp    BYTE PTR [r14+0x11],0x0
    0x215e371: setne  al
    0x215e374: add    rsp,0x8
    0x215e378: pop    rbx
    0x215e379: pop    r12
    0x215e37b: pop    r13
    0x215e37d: pop    r14
    0x215e37f: pop    r15
    0x215e381: pop    rbp
    0x215e382: ret
    0x215e383: lea    rsi,[r14+0xf0]
    0x215e38a: mov    rdi,rsp
    0x215e38d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215e392: mov    rdi,rbx
    0x215e395: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215e39a: mov    r12,rax
    0x215e39d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215e3a2: mov    r15,rax
    0x215e3a5: lea    rbp,[r14+0x18]
    0x215e3a9: mov    rdi,rbp
    0x215e3ac: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215e3b1: mov    rbx,rax
    0x215e3b4: mov    rdi,rbp
    0x215e3b7: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215e3bc: mov    r13,rax
    0x215e3bf: cmp    rbx,r13
    0x215e3c2: je     215e36c
    0x215e3c4: mov    rbp,rsp
    0x215e3c7: nop    WORD PTR [rax+rax*1+0x0]
    0x215e3d0: mov    esi,DWORD PTR [rbx]
    0x215e3d2: mov    rdi,r12
    0x215e3d5: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215e3da: test   rax,rax
    0x215e3dd: je     215e3fa
    0x215e3df: mov    rdi,rax
    0x215e3e2: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215e3e7: mov    rdi,r15
    0x215e3ea: mov    rsi,rbp
    0x215e3ed: mov    rdx,rax
    0x215e3f0: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x215e3f5: cmp    eax,0x4
    0x215e3f8: jl     215e408
    0x215e3fa: add    rbx,0x4
    0x215e3fe: cmp    r13,rbx
    0x215e401: jne    215e3d0
    0x215e403: jmp    215e36c
    0x215e408: mov    al,0x1
    0x215e40a: jmp    215e374
    */
    xp2::unimplemented(0x215e350);
}

// XP2 pending 0x215e410
bool OperationTeam::IsFullStrengfth(const GameCore::Player::Instance * player, bool isEmergency) const {
    /* XP2 assembly
    0x215e410: mov    al,BYTE PTR [rdi+0x12]
    0x215e413: ret
    */
    xp2::unimplemented(0x215e410);
}

// XP2 pending 0x215e420
int OperationTeam::UpdateUnits(GameCore::IDType controllingTree, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool lockTeams, bool clearNewUnits) {
    /* XP2 assembly
    0x215e420: push   rbp
    0x215e421: push   r15
    0x215e423: push   r14
    0x215e425: push   r13
    0x215e427: push   r12
    0x215e429: push   rbx
    0x215e42a: sub    rsp,0x178
    0x215e431: mov    r14d,r9d
    0x215e434: mov    r13d,r8d
    0x215e437: mov    r15,rcx
    0x215e43a: mov    r12,rdi
    0x215e43d: mov    DWORD PTR [rsp+0x84],esi
    0x215e444: cmp    QWORD PTR [r12],0x0
    0x215e449: je     215e88c
    0x215e44f: mov    QWORD PTR [rsp+0x38],rdx
    0x215e454: cmp    esi,0xffffffff
    0x215e457: je     215e4b2
    0x215e459: lea    rbx,[r12+0x18]
    0x215e45e: mov    rdi,rbx
    0x215e461: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215e466: mov    rbp,rax
    0x215e469: mov    rdi,rbx
    0x215e46c: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215e471: lea    rcx,[rsp+0x84]
    0x215e479: mov    rdi,rbp
    0x215e47c: mov    rsi,rax
    0x215e47f: mov    rdx,r12
    0x215e482: call   215eec0 <unsigned int* std::__1::remove_if<unsigned int*, GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)::$_4>(unsigned int*, unsigned int*, GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)::$_4)>
    0x215e487: mov    rbp,rax
    0x215e48a: mov    rdi,rbx
    0x215e48d: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215e492: sub    rbp,rax
    0x215e495: shr    rbp,0x2
    0x215e499: mov    esi,ebp
    0x215e49b: mov    rdi,rbx
    0x215e49e: call   1fb54d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x215e4a3: test   r14b,r14b
    0x215e4a6: je     215e4b2
    0x215e4a8: lea    rdi,[r12+0x48]
    0x215e4ad: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215e4b2: lea    rbx,[r12+0x30]
    0x215e4b7: mov    rdi,QWORD PTR [r12+0x8]
    0x215e4bc: add    rdi,0x18
    0x215e4c0: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e4c5: mov    DWORD PTR [rsp+0xb8],0x0
    0x215e4d0: lea    rdx,[rsp+0xb8]
    0x215e4d8: mov    QWORD PTR [rsp+0xb0],rbx
    0x215e4e0: mov    rdi,rbx
    0x215e4e3: mov    esi,eax
    0x215e4e5: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x215e4ea: lea    rbx,[rsp+0xb8]
    0x215e4f2: mov    rdi,rbx
    0x215e4f5: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e4fa: mov    rdi,QWORD PTR [r12+0x8]
    0x215e4ff: add    rdi,0x18
    0x215e503: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e508: mov    BYTE PTR [rsp+0x88],0x1
    0x215e510: lea    rdx,[rsp+0x88]
    0x215e518: mov    rdi,rbx
    0x215e51b: mov    esi,eax
    0x215e51d: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x215e522: mov    QWORD PTR [rsp+0xa0],r15
    0x215e52a: mov    al,BYTE PTR [r12+0x11]
    0x215e52f: mov    BYTE PTR [rsp+0xf],al
    0x215e533: mov    BYTE PTR [r12+0x11],0x0
    0x215e539: mov    BYTE PTR [r12+0x10],0x1
    0x215e53f: lea    rbx,[r12+0x18]
    0x215e544: mov    rdi,rbx
    0x215e547: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215e54c: mov    rbp,rax
    0x215e54f: mov    QWORD PTR [rsp+0xa8],rbx
    0x215e557: mov    rdi,rbx
    0x215e55a: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215e55f: mov    QWORD PTR [rsp+0x100],rax
    0x215e567: cmp    rbp,rax
    0x215e56a: mov    QWORD PTR [rsp+0x28],r12
    0x215e56f: je     215e893
    0x215e575: xor    eax,eax
    0x215e577: mov    QWORD PTR [rsp+0x20],rax
    0x215e57c: lea    r15,[rsp+0x88]
    0x215e584: mov    QWORD PTR [rsp+0x108],rbp
    0x215e58c: mov    ebx,DWORD PTR [rbp+0x0]
    0x215e58f: mov    rdi,QWORD PTR [r12]
    0x215e593: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215e598: mov    rdi,rax
    0x215e59b: mov    esi,ebx
    0x215e59d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215e5a2: test   rax,rax
    0x215e5a5: je     215e870
    0x215e5ab: xor    esi,esi
    0x215e5ad: mov    QWORD PTR [rsp+0x10],rax
    0x215e5b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5b7: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215e5bc: mov    ebx,eax
    0x215e5be: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5c3: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215e5c8: cmp    ebx,eax
    0x215e5ca: jle    215e5e0
    0x215e5cc: xor    esi,esi
    0x215e5ce: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5d3: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215e5d8: mov    r14d,eax
    0x215e5db: jmp    215e5ed
    0x215e5dd: nop    DWORD PTR [rax]
    0x215e5e0: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5e5: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215e5ea: mov    r14d,eax
    0x215e5ed: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5f2: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x215e5f7: mov    ebp,eax
    0x215e5f9: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215e5fe: mov    rbx,rax
    0x215e601: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e606: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215e60b: mov    rdx,QWORD PTR [rsp+0x20]
    0x215e610: add    edx,r14d
    0x215e613: cvtsi2ss xmm0,ebp
    0x215e617: mulss  xmm0,DWORD PTR [rip+0xcac7b1]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x215e61f: cvttss2si ecx,xmm0
    0x215e623: sub    edx,ecx
    0x215e625: mov    QWORD PTR [rsp+0x20],rdx
    0x215e62a: mov    rdi,rbx
    0x215e62d: mov    esi,eax
    0x215e62f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215e634: mov    rdi,rax
    0x215e637: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215e63c: mov    QWORD PTR [rsp+0x110],rax
    0x215e644: mov    rdi,QWORD PTR [r12+0x8]
    0x215e649: add    rdi,0x18
    0x215e64d: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e652: test   eax,eax
    0x215e654: je     215e870
    0x215e65a: mov    DWORD PTR [rsp+0x34],r13d
    0x215e65f: xor    r14d,r14d
    0x215e662: mov    rdi,QWORD PTR [r12+0x8]
    0x215e667: add    rdi,0x18
    0x215e66b: mov    rsi,r14
    0x215e66e: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215e673: mov    r13,rax
    0x215e676: mov    rbp,QWORD PTR [rsp+0x110]
    0x215e67e: mov    rdi,rbp
    0x215e681: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215e686: mov    rbx,rax
    0x215e689: mov    rdi,rbp
    0x215e68c: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215e691: mov    r12,rax
    0x215e694: mov    QWORD PTR [rsp+0x88],r13
    0x215e69c: cmp    rbx,r12
    0x215e69f: je     215e723
    0x215e6a5: xor    ebp,ebp
    0x215e6a7: nop    WORD PTR [rax+rax*1+0x0]
    0x215e6b0: mov    rdi,r15
    0x215e6b3: mov    rsi,rbx
    0x215e6b6: call   2164320 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)::$_5::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215e6bb: movzx  eax,al
    0x215e6be: add    rbp,rax
    0x215e6c1: add    rbx,0x8
    0x215e6c5: cmp    r12,rbx
    0x215e6c8: jne    215e6b0
    0x215e6ca: test   rbp,rbp
    0x215e6cd: je     215e723
    0x215e6cf: cmp    BYTE PTR [r13+0x18],0x0
    0x215e6d4: je     215e710
    0x215e6d6: cmp    BYTE PTR [rsp+0x34],0x0
    0x215e6db: jne    215e710
    0x215e6dd: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e6e2: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x215e6e7: mov    rdi,rax
    0x215e6ea: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x215e6ef: cmp    eax,0x1
    0x215e6f2: jne    215e710
    0x215e6f4: mov    esi,0xffffffff
    0x215e6f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e6fe: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x215e703: jmp    215e723
    0x215e705: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215e710: mov    rdi,QWORD PTR [rsp+0xb0]
    0x215e718: mov    rsi,r14
    0x215e71b: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e720: add    DWORD PTR [rax],0x1
    0x215e723: cmp    DWORD PTR [r13+0x4],0xffffffff
    0x215e728: je     215e840
    0x215e72e: lea    rdi,[rsp+0xb8]
    0x215e736: mov    rsi,r14
    0x215e739: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e73e: mov    BYTE PTR [rax],0x0
    0x215e741: mov    rbx,QWORD PTR [rsp+0xa8]
    0x215e749: mov    rdi,rbx
    0x215e74c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215e751: mov    r12,rax
    0x215e754: mov    rdi,rbx
    0x215e757: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215e75c: mov    QWORD PTR [rsp+0x60],rax
    0x215e761: cmp    r12,rax
    0x215e764: je     215e840
    0x215e76a: mov    QWORD PTR [rsp+0x40],r13
    0x215e76f: nop
    0x215e770: mov    ebx,DWORD PTR [r12]
    0x215e774: mov    rax,QWORD PTR [rsp+0x28]
    0x215e779: mov    rdi,QWORD PTR [rax]
    0x215e77c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215e781: mov    rdi,rax
    0x215e784: mov    esi,ebx
    0x215e786: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215e78b: mov    rbx,rax
    0x215e78e: test   rbx,rbx
    0x215e791: je     215e817
    0x215e797: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215e79c: mov    rbp,rax
    0x215e79f: mov    rdi,rbx
    0x215e7a2: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215e7a7: mov    rdi,rbp
    0x215e7aa: mov    esi,eax
    0x215e7ac: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215e7b1: mov    rdi,rax
    0x215e7b4: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215e7b9: mov    rbp,rax
    0x215e7bc: mov    rdi,rbp
    0x215e7bf: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215e7c4: mov    rbx,rax
    0x215e7c7: mov    rdi,rbp
    0x215e7ca: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215e7cf: mov    rbp,rax
    0x215e7d2: mov    QWORD PTR [rsp+0x88],r13
    0x215e7da: cmp    rbx,rbp
    0x215e7dd: je     215e817
    0x215e7df: mov    r13,r14
    0x215e7e2: xor    r14d,r14d
    0x215e7e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215e7f0: mov    rdi,r15
    0x215e7f3: mov    rsi,rbx
    0x215e7f6: call   2164340 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)::$_6::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215e7fb: movzx  eax,al
    0x215e7fe: add    r14,rax
    0x215e801: add    rbx,0x8
    0x215e805: cmp    rbp,rbx
    0x215e808: jne    215e7f0
    0x215e80a: test   r14,r14
    0x215e80d: mov    r14,r13
    0x215e810: mov    r13,QWORD PTR [rsp+0x40]
    0x215e815: jne    215e828
    0x215e817: add    r12,0x4
    0x215e81b: cmp    r12,QWORD PTR [rsp+0x60]
    0x215e820: jne    215e770
    0x215e826: jmp    215e840
    0x215e828: lea    rdi,[rsp+0xb8]
    0x215e830: mov    rsi,r14
    0x215e833: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e838: mov    BYTE PTR [rax],0x1
    0x215e83b: nop    DWORD PTR [rax+rax*1+0x0]
    0x215e840: add    r14,0x1
    0x215e844: mov    r12,QWORD PTR [rsp+0x28]
    0x215e849: mov    rdi,QWORD PTR [r12+0x8]
    0x215e84e: add    rdi,0x18
    0x215e852: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e857: mov    eax,eax
    0x215e859: cmp    r14,rax
    0x215e85c: jb     215e662
    0x215e862: mov    r13d,DWORD PTR [rsp+0x34]
    0x215e867: nop    WORD PTR [rax+rax*1+0x0]
    0x215e870: mov    rbp,QWORD PTR [rsp+0x108]
    0x215e878: add    rbp,0x4
    0x215e87c: cmp    rbp,QWORD PTR [rsp+0x100]
    0x215e884: jne    215e584
    0x215e88a: jmp    215e89a
    0x215e88c: xor    ebx,ebx
    0x215e88e: jmp    215edd6
    0x215e893: xor    eax,eax
    0x215e895: mov    QWORD PTR [rsp+0x20],rax
    0x215e89a: mov    ebx,DWORD PTR [r12+0x14]
    0x215e89f: mov    DWORD PTR [r12+0x14],0xffffffff
    0x215e8a8: mov    rdi,QWORD PTR [rsp+0xa8]
    0x215e8b0: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e8b5: mov    ebp,eax
    0x215e8b7: lea    rdi,[rsp+0x88]
    0x215e8bf: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e8c4: lea    rdi,[rsp+0xe8]
    0x215e8cc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e8d1: mov    DWORD PTR [rsp+0x40],ebx
    0x215e8d5: lea    rdi,[rsp+0xd0]
    0x215e8dd: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e8e2: mov    rdi,QWORD PTR [r12+0x8]
    0x215e8e7: add    rdi,0x18
    0x215e8eb: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e8f0: test   eax,eax
    0x215e8f2: je     215eac2
    0x215e8f8: mov    eax,ebp
    0x215e8fa: xorps  xmm0,xmm0
    0x215e8fd: cvtsi2ss xmm0,rax
    0x215e902: movss  DWORD PTR [rsp+0x60],xmm0
    0x215e908: add    ebp,0x1
    0x215e90b: xorps  xmm0,xmm0
    0x215e90e: cvtsi2ss xmm0,rbp
    0x215e913: movss  DWORD PTR [rsp+0x10],xmm0
    0x215e919: xor    ebp,ebp
    0x215e91b: lea    r15,[rsp+0xb8]
    0x215e923: lea    r13,[rsp+0x48]
    0x215e928: lea    r14,[rsp+0x88]
    0x215e930: mov    rdi,QWORD PTR [r12+0x8]
    0x215e935: add    rdi,0x18
    0x215e939: mov    rsi,rbp
    0x215e93c: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215e941: mov    r12,rax
    0x215e944: mov    rdi,r15
    0x215e947: mov    rsi,rbp
    0x215e94a: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e94f: cmp    BYTE PTR [rax],0x0
    0x215e952: je     215eaa0
    0x215e958: mov    rdi,QWORD PTR [rsp+0xb0]
    0x215e960: mov    rsi,rbp
    0x215e963: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e968: mov    ebx,DWORD PTR [rax]
    0x215e96a: mov    eax,DWORD PTR [r12+0x8]
    0x215e96f: test   eax,eax
    0x215e971: js     215e9b0
    0x215e973: cmp    ebx,eax
    0x215e975: setge  al
    0x215e978: mov    rcx,QWORD PTR [rsp+0x28]
    0x215e97d: and    BYTE PTR [rcx+0x10],al
    0x215e980: cmp    ebx,DWORD PTR [r12+0x8]
    0x215e985: jge    215ea03
    0x215e987: mov    eax,DWORD PTR [r12]
    0x215e98b: mov    DWORD PTR [rsp+0x48],eax
    0x215e98f: lea    rdi,[rsp+0xe8]
    0x215e997: mov    rsi,r13
    0x215e99a: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215e99f: jmp    215ea30
    0x215e9a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215e9b0: movss  xmm0,DWORD PTR [r12+0x10]
    0x215e9b7: movss  xmm2,DWORD PTR [rsp+0x60]
    0x215e9bd: mulss  xmm0,xmm2
    0x215e9c1: cvttss2si eax,xmm0
    0x215e9c5: cmp    ebx,eax
    0x215e9c7: setge  al
    0x215e9ca: mov    rcx,QWORD PTR [rsp+0x28]
    0x215e9cf: and    BYTE PTR [rcx+0x10],al
    0x215e9d2: xorps  xmm0,xmm0
    0x215e9d5: cvtsi2ss xmm0,ebx
    0x215e9d9: movss  xmm1,DWORD PTR [r12+0x10]
    0x215e9e0: mulss  xmm1,xmm2
    0x215e9e4: ucomiss xmm1,xmm0
    0x215e9e7: jbe    215ea18
    0x215e9e9: mov    eax,DWORD PTR [r12]
    0x215e9ed: mov    DWORD PTR [rsp+0x48],eax
    0x215e9f1: lea    rdi,[rsp+0xe8]
    0x215e9f9: mov    rsi,r13
    0x215e9fc: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea01: jmp    215ea30
    0x215ea03: mov    eax,DWORD PTR [r12]
    0x215ea07: mov    DWORD PTR [rsp+0x48],eax
    0x215ea0b: mov    rdi,r14
    0x215ea0e: mov    rsi,r13
    0x215ea11: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea16: jmp    215ea30
    0x215ea18: mov    eax,DWORD PTR [r12]
    0x215ea1c: mov    DWORD PTR [rsp+0x48],eax
    0x215ea20: mov    rdi,r14
    0x215ea23: mov    rsi,r13
    0x215ea26: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x215ea30: mov    eax,DWORD PTR [r12+0xc]
    0x215ea35: test   eax,eax
    0x215ea37: js     215ea60
    0x215ea39: cmp    ebx,eax
    0x215ea3b: jl     215eaa0
    0x215ea3d: mov    eax,DWORD PTR [r12]
    0x215ea41: mov    DWORD PTR [rsp+0x48],eax
    0x215ea45: lea    rdi,[rsp+0xd0]
    0x215ea4d: mov    rsi,r13
    0x215ea50: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea55: jmp    215eaa0
    0x215ea57: nop    WORD PTR [rax+rax*1+0x0]
    0x215ea60: add    ebx,0x1
    0x215ea63: xorps  xmm0,xmm0
    0x215ea66: cvtsi2ss xmm0,ebx
    0x215ea6a: movss  xmm1,DWORD PTR [r12+0x14]
    0x215ea71: mulss  xmm1,DWORD PTR [rsp+0x10]
    0x215ea77: ucomiss xmm0,xmm1
    0x215ea7a: jbe    215eaa0
    0x215ea7c: mov    eax,DWORD PTR [r12]
    0x215ea80: mov    DWORD PTR [rsp+0x48],eax
    0x215ea84: lea    rdi,[rsp+0xd0]
    0x215ea8c: mov    rsi,r13
    0x215ea8f: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215eaa0: add    rbp,0x1
    0x215eaa4: mov    r12,QWORD PTR [rsp+0x28]
    0x215eaa9: mov    rdi,QWORD PTR [r12+0x8]
    0x215eaae: add    rdi,0x18
    0x215eab2: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215eab7: mov    eax,eax
    0x215eab9: cmp    rbp,rax
    0x215eabc: jb     215e930
    0x215eac2: mov    al,BYTE PTR [r12+0x10]
    0x215eac7: test   al,al
    0x215eac9: je     215eb7c
    0x215eacf: mov    rcx,QWORD PTR [r12+0x8]
    0x215ead4: movss  xmm0,DWORD PTR [rcx+0x8]
    0x215ead9: xorps  xmm1,xmm1
    0x215eadc: ucomiss xmm0,xmm1
    0x215eadf: jne    215eae7
    0x215eae1: jnp    215eb7c
    0x215eae7: mov    rdi,QWORD PTR [r12]
    0x215eaeb: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215eaf0: mov    rbp,rax
    0x215eaf3: mov    rax,QWORD PTR [r12+0x8]
    0x215eaf8: movss  xmm0,DWORD PTR [rax+0x8]
    0x215eafd: lea    rdi,[rsp+0x80]
    0x215eb05: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215eb0a: mov    r14,QWORD PTR [rsp+0xa0]
    0x215eb12: mov    rbx,QWORD PTR [rsp+0x20]
    0x215eb17: mov    r15b,BYTE PTR [rsp+0xf]
    0x215eb1c: mov    r13d,DWORD PTR [rsp+0x40]
    0x215eb21: lea    rdi,[rsp+0x78]
    0x215eb26: mov    rsi,QWORD PTR [rsp+0x38]
    0x215eb2b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215eb30: lea    rdi,[rsp+0x48]
    0x215eb35: lea    rdx,[rsp+0x80]
    0x215eb3d: lea    r8,[rsp+0x78]
    0x215eb42: mov    rsi,rbp
    0x215eb45: mov    rcx,r14
    0x215eb48: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x215eb4d: lea    rdi,[rsp+0x18]
    0x215eb52: lea    rsi,[rsp+0x48]
    0x215eb57: mov    rdx,QWORD PTR [rsp+0x38]
    0x215eb5c: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215eb61: lea    rdi,[rsp+0x18]
    0x215eb66: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215eb6b: cmp    ebx,eax
    0x215eb6d: jl     215eb75
    0x215eb6f: mov    BYTE PTR [r12+0x11],0x1
    0x215eb75: mov    al,BYTE PTR [r12+0x11]
    0x215eb7a: jmp    215eb98
    0x215eb7c: mov    BYTE PTR [r12+0x11],al
    0x215eb81: mov    r14,QWORD PTR [rsp+0xa0]
    0x215eb89: mov    rbx,QWORD PTR [rsp+0x20]
    0x215eb8e: mov    r15b,BYTE PTR [rsp+0xf]
    0x215eb93: mov    r13d,DWORD PTR [rsp+0x40]
    0x215eb98: mov    BYTE PTR [r12+0x12],al
    0x215eb9d: test   al,al
    0x215eb9f: je     215ec28
    0x215eba5: mov    rax,QWORD PTR [r12+0x8]
    0x215ebaa: movss  xmm0,DWORD PTR [rax+0xc]
    0x215ebaf: xorps  xmm1,xmm1
    0x215ebb2: ucomiss xmm0,xmm1
    0x215ebb5: jne    215ebb9
    0x215ebb7: jnp    215ec28
    0x215ebb9: mov    rdi,QWORD PTR [r12]
    0x215ebbd: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215ebc2: mov    rbp,rax
    0x215ebc5: mov    rax,QWORD PTR [r12+0x8]
    0x215ebca: movss  xmm0,DWORD PTR [rax+0xc]
    0x215ebcf: lea    rdi,[rsp+0x70]
    0x215ebd4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215ebd9: lea    rdi,[rsp+0x68]
    0x215ebde: mov    rsi,QWORD PTR [rsp+0x38]
    0x215ebe3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215ebe8: lea    rdi,[rsp+0x48]
    0x215ebed: lea    rdx,[rsp+0x70]
    0x215ebf2: lea    r8,[rsp+0x68]
    0x215ebf7: mov    rsi,rbp
    0x215ebfa: mov    rcx,r14
    0x215ebfd: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x215ec02: lea    rdi,[rsp+0x18]
    0x215ec07: lea    rsi,[rsp+0x48]
    0x215ec0c: mov    rdx,QWORD PTR [rsp+0x38]
    0x215ec11: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215ec16: lea    rdi,[rsp+0x18]
    0x215ec1b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215ec20: cmp    ebx,eax
    0x215ec22: setge  BYTE PTR [r12+0x12]
    0x215ec28: cmp    r13d,0xffffffff
    0x215ec2c: je     215ecee
    0x215ec32: cmp    r15b,BYTE PTR [r12+0x11]
    0x215ec37: jne    215ecee
    0x215ec3d: lea    rbp,[rsp+0xe8]
    0x215ec45: mov    rdi,rbp
    0x215ec48: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ec4d: test   eax,eax
    0x215ec4f: lea    rax,[rsp+0x88]
    0x215ec57: cmove  rbp,rax
    0x215ec5b: lea    rdi,[rsp+0x48]
    0x215ec60: mov    rsi,rbp
    0x215ec63: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ec68: mov    rdi,QWORD PTR [r12]
    0x215ec6c: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x215ec71: mov    rdi,rax
    0x215ec74: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x215ec79: mov    rbp,rax
    0x215ec7c: lea    rdi,[rsp+0x160]
    0x215ec84: lea    rsi,[rsp+0x48]
    0x215ec89: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ec8e: lea    rdi,[rsp+0x148]
    0x215ec96: lea    rsi,[rsp+0xd0]
    0x215ec9e: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215eca3: lea    rdx,[rsp+0x160]
    0x215ecab: lea    rcx,[rsp+0x148]
    0x215ecb3: mov    rdi,rbp
    0x215ecb6: mov    esi,r13d
    0x215ecb9: call   1e7a520 <GameCore::AI::UnitProduction::HasUnitTagHashes(GameCore::UnitTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >)@plt>
    0x215ecbe: mov    ebp,eax
    0x215ecc0: lea    rdi,[rsp+0x148]
    0x215ecc8: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215eccd: lea    rdi,[rsp+0x160]
    0x215ecd5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ecda: test   bpl,bpl
    0x215ecdd: je     215ece4
    0x215ecdf: mov    DWORD PTR [r12+0x14],r13d
    0x215ece4: lea    rdi,[rsp+0x48]
    0x215ece9: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ecee: cmp    DWORD PTR [r12+0x14],0xffffffff
    0x215ecf4: je     215ed01
    0x215ecf6: cmp    r15b,BYTE PTR [r12+0x11]
    0x215ecfb: je     215eda2
    0x215ed01: mov    rdi,QWORD PTR [r12]
    0x215ed05: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x215ed0a: mov    rdi,rax
    0x215ed0d: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x215ed12: mov    r15,rax
    0x215ed15: lea    rbp,[rsp+0xe8]
    0x215ed1d: mov    rdi,rbp
    0x215ed20: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ed25: test   eax,eax
    0x215ed27: lea    rsi,[rsp+0x88]
    0x215ed2f: cmovne rsi,rbp
    0x215ed33: lea    rdi,[rsp+0x130]
    0x215ed3b: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ed40: lea    rdi,[rsp+0x118]
    0x215ed48: lea    rsi,[rsp+0xd0]
    0x215ed50: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ed55: test   r14,r14
    0x215ed58: je     215ed66
    0x215ed5a: mov    rdi,r14
    0x215ed5d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215ed62: mov    ecx,eax
    0x215ed64: jmp    215ed6b
    0x215ed66: mov    ecx,0xffffffff
    0x215ed6b: lea    rsi,[rsp+0x130]
    0x215ed73: lea    rdx,[rsp+0x118]
    0x215ed7b: mov    rdi,r15
    0x215ed7e: call   1f73e40 <GameCore::AI::UnitProduction::GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::PlayerTypes) const@plt>
    0x215ed83: mov    DWORD PTR [r12+0x14],eax
    0x215ed88: lea    rdi,[rsp+0x118]
    0x215ed90: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ed95: lea    rdi,[rsp+0x130]
    0x215ed9d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215eda2: lea    rdi,[rsp+0xd0]
    0x215edaa: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edaf: lea    rdi,[rsp+0xe8]
    0x215edb7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edbc: lea    rdi,[rsp+0x88]
    0x215edc4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edc9: lea    rdi,[rsp+0xb8]
    0x215edd1: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edd6: mov    eax,ebx
    0x215edd8: add    rsp,0x178
    0x215eddf: pop    rbx
    0x215ede0: pop    r12
    0x215ede2: pop    r13
    0x215ede4: pop    r14
    0x215ede6: pop    r15
    0x215ede8: pop    rbp
    0x215ede9: ret
    0x215edea: mov    rbx,rax
    0x215eded: lea    rdi,[rsp+0x148]
    0x215edf5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edfa: jmp    215edff
    0x215edfc: mov    rbx,rax
    0x215edff: lea    rdi,[rsp+0x160]
    0x215ee07: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee0c: jmp    215ee11
    0x215ee0e: mov    rbx,rax
    0x215ee11: lea    rdi,[rsp+0x48]
    0x215ee16: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee1b: jmp    215ee70
    0x215ee1d: jmp    215ee6d
    0x215ee1f: jmp    215ee6d
    0x215ee21: jmp    215ee6d
    0x215ee23: mov    rbx,rax
    0x215ee26: jmp    215ee3a
    0x215ee28: jmp    215ee6d
    0x215ee2a: mov    rbx,rax
    0x215ee2d: lea    rdi,[rsp+0x118]
    0x215ee35: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee3a: lea    rdi,[rsp+0x130]
    0x215ee42: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee47: jmp    215ee70
    0x215ee49: jmp    215ee6d
    0x215ee4b: jmp    215ee6d
    0x215ee4d: mov    rbx,rax
    0x215ee50: jmp    215ee7d
    0x215ee52: mov    rbx,rax
    0x215ee55: jmp    215ee8a
    0x215ee57: jmp    215ee9d
    0x215ee59: jmp    215ee9d
    0x215ee5b: jmp    215ee9d
    0x215ee5d: jmp    215ee6d
    0x215ee5f: jmp    215ee6d
    0x215ee61: jmp    215ee6d
    0x215ee63: jmp    215ee6d
    0x215ee65: jmp    215ee6d
    0x215ee67: jmp    215ee6d
    0x215ee69: jmp    215ee9d
    0x215ee6b: jmp    215ee9d
    0x215ee6d: mov    rbx,rax
    0x215ee70: lea    rdi,[rsp+0xd0]
    0x215ee78: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee7d: lea    rdi,[rsp+0xe8]
    0x215ee85: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee8a: lea    rdi,[rsp+0x88]
    0x215ee92: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee97: jmp    215eea0
    0x215ee99: jmp    215ee9d
    0x215ee9b: jmp    215ee9d
    0x215ee9d: mov    rbx,rax
    0x215eea0: lea    rdi,[rsp+0xb8]
    0x215eea8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215eead: mov    rdi,rbx
    0x215eeb0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215e420);
}

// XP2 pending 0x215ef50
bool OperationTeam::ChooseForRecruiting(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & possibleUnits, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool ongoingRecruitment, int range, const String::Basic & opName) {
    /* XP2 assembly
    0x215ef50: push   rbp
    0x215ef51: push   r15
    0x215ef53: push   r14
    0x215ef55: push   r13
    0x215ef57: push   r12
    0x215ef59: push   rbx
    0x215ef5a: sub    rsp,0x78
    0x215ef5e: mov    ebp,r9d
    0x215ef61: mov    DWORD PTR [rsp+0x4],r8d
    0x215ef66: mov    r15,rcx
    0x215ef69: mov    r13,rdx
    0x215ef6c: mov    r12,rsi
    0x215ef6f: mov    r14,rdi
    0x215ef72: cmp    QWORD PTR [r14+0x8],0x0
    0x215ef77: je     215f1ea
    0x215ef7d: lea    rdi,[r14+0x18]
    0x215ef81: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ef86: lea    rbx,[rsp+0x30]
    0x215ef8b: mov    rdi,rbx
    0x215ef8e: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215ef93: mov    rdi,r12
    0x215ef96: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ef9b: mov    esi,eax
    0x215ef9d: mov    rdi,rbx
    0x215efa0: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215efa5: test   ebp,ebp
    0x215efa7: jle    215f049
    0x215efad: mov    QWORD PTR [rsp+0x48],r13
    0x215efb2: mov    QWORD PTR [rsp+0x50],r15
    0x215efb7: lea    rax,[r14+0xf0]
    0x215efbe: lea    rsi,[r14+0xe8]
    0x215efc5: cmp    BYTE PTR [rsp+0x4],0x0
    0x215efca: cmovne rsi,rax
    0x215efce: lea    rdi,[rsp+0x28]
    0x215efd3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215efd8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215efdd: mov    QWORD PTR [rsp+0x58],rax
    0x215efe2: mov    rdi,r12
    0x215efe5: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215efea: mov    rbx,rax
    0x215efed: mov    rdi,r12
    0x215eff0: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215eff5: mov    r15,rax
    0x215eff8: lea    r13,[rsp+0x60]
    0x215effd: lea    rsi,[rsp+0x28]
    0x215f002: mov    rdi,r13
    0x215f005: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215f00a: lea    rax,[rsp+0x58]
    0x215f00f: mov    QWORD PTR [rsp+0x68],rax
    0x215f014: mov    DWORD PTR [rsp+0x70],ebp
    0x215f018: mov    rdi,rbx
    0x215f01b: mov    rsi,r15
    0x215f01e: mov    rdx,r13
    0x215f021: call   215f220 <GameCore::Unit::Instance** std::__1::remove_if<GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_7>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_7)>
    0x215f026: mov    rbx,rax
    0x215f029: mov    rdi,r12
    0x215f02c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f031: mov    rdi,r12
    0x215f034: mov    rsi,rbx
    0x215f037: mov    rdx,rax
    0x215f03a: call   1ed1ff0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**, GameCore::Unit::Instance**)@plt>
    0x215f03f: mov    r15,QWORD PTR [rsp+0x50]
    0x215f044: mov    r13,QWORD PTR [rsp+0x48]
    0x215f049: mov    rbx,QWORD PTR [r14]
    0x215f04c: test   rbx,rbx
    0x215f04f: je     215f149
    0x215f055: mov    rdi,r12
    0x215f058: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f05d: mov    rbp,rax
    0x215f060: mov    rdi,r12
    0x215f063: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f068: mov    rdi,rbp
    0x215f06b: mov    rsi,rax
    0x215f06e: mov    rdx,rbx
    0x215f071: call   215f2b0 <GameCore::Unit::Instance** std::__1::remove_if<GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_8>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_8)>
    0x215f076: mov    rbx,rax
    0x215f079: mov    rdi,r12
    0x215f07c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f081: mov    rdi,r12
    0x215f084: mov    rsi,rbx
    0x215f087: mov    rdx,rax
    0x215f08a: call   1ed1ff0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**, GameCore::Unit::Instance**)@plt>
    0x215f08f: cmp    QWORD PTR [r14],0x0
    0x215f093: je     215f149
    0x215f099: mov    rcx,QWORD PTR [rsp+0xb0]
    0x215f0a1: lea    rdx,[rsp+0x30]
    0x215f0a6: mov    rdi,r14
    0x215f0a9: mov    rsi,r12
    0x215f0ac: call   1f9d1a0 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215f0b1: or     al,BYTE PTR [rsp+0x4]
    0x215f0b5: cmp    al,0x1
    0x215f0b7: jne    215f149
    0x215f0bd: mov    rdi,QWORD PTR [r14]
    0x215f0c0: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215f0c5: mov    rbp,rax
    0x215f0c8: mov    rax,QWORD PTR [r14+0x8]
    0x215f0cc: lea    rcx,[rax+0xc]
    0x215f0d0: add    rax,0x8
    0x215f0d4: cmp    BYTE PTR [rsp+0x4],0x0
    0x215f0d9: cmovne rax,rcx
    0x215f0dd: movss  xmm0,DWORD PTR [rax]
    0x215f0e1: lea    rdi,[rsp+0x20]
    0x215f0e6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215f0eb: lea    rdi,[rsp+0x18]
    0x215f0f0: xor    esi,esi
    0x215f0f2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215f0f7: lea    rdi,[rsp+0x28]
    0x215f0fc: lea    rdx,[rsp+0x20]
    0x215f101: lea    r8,[rsp+0x18]
    0x215f106: mov    rsi,rbp
    0x215f109: mov    rcx,r15
    0x215f10c: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x215f111: mov    rdi,r13
    0x215f114: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215f119: mov    ebx,eax
    0x215f11b: lea    rdi,[rsp+0x10]
    0x215f120: lea    rsi,[rsp+0x28]
    0x215f125: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215f12a: lea    rdx,[rsp+0x30]
    0x215f12f: lea    r8,[rsp+0x10]
    0x215f134: mov    rdi,r14
    0x215f137: mov    rsi,r12
    0x215f13a: mov    ecx,ebx
    0x215f13c: mov    r9,QWORD PTR [rsp+0xb0]
    0x215f144: call   1ee36a0 <GameCore::AI::Operation::OperationTeam::RecruitToStrength(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, int, FixedPointT<8u>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215f149: lea    rsi,[rsp+0x30]
    0x215f14e: mov    rdi,r12
    0x215f151: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215f156: lea    rbx,[rsp+0x30]
    0x215f15b: mov    rdi,rbx
    0x215f15e: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f163: mov    rbp,rax
    0x215f166: mov    rdi,rbx
    0x215f169: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f16e: mov    rbx,rax
    0x215f171: cmp    rbp,rbx
    0x215f174: je     215f195
    0x215f176: cs nop WORD PTR [rax+rax*1+0x0]
    0x215f180: mov    rsi,QWORD PTR [rbp+0x0]
    0x215f184: mov    rdi,r14
    0x215f187: call   1f65f40 <GameCore::AI::Operation::OperationTeam::AssignToTeam(GameCore::Unit::Instance*)@plt>
    0x215f18c: add    rbp,0x8
    0x215f190: cmp    rbx,rbp
    0x215f193: jne    215f180
    0x215f195: lea    rdi,[rsp+0x30]
    0x215f19a: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f19f: test   eax,eax
    0x215f1a1: je     215f1ce
    0x215f1a3: lea    rdi,[rsp+0x8]
    0x215f1a8: mov    rsi,r13
    0x215f1ab: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215f1b0: lea    rdx,[rsp+0x8]
    0x215f1b5: mov    esi,0xffffffff
    0x215f1ba: mov    r8d,0x1
    0x215f1c0: xor    r9d,r9d
    0x215f1c3: mov    rdi,r14
    0x215f1c6: mov    rcx,r15
    0x215f1c9: call   1f765b0 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)@plt>
    0x215f1ce: lea    rbp,[rsp+0x30]
    0x215f1d3: mov    rdi,rbp
    0x215f1d6: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f1db: test   eax,eax
    0x215f1dd: setne  bl
    0x215f1e0: mov    rdi,rbp
    0x215f1e3: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f1e8: jmp    215f1ec
    0x215f1ea: xor    ebx,ebx
    0x215f1ec: mov    eax,ebx
    0x215f1ee: add    rsp,0x78
    0x215f1f2: pop    rbx
    0x215f1f3: pop    r12
    0x215f1f5: pop    r13
    0x215f1f7: pop    r14
    0x215f1f9: pop    r15
    0x215f1fb: pop    rbp
    0x215f1fc: ret
    0x215f1fd: jmp    215f207
    0x215f1ff: jmp    215f207
    0x215f201: jmp    215f207
    0x215f203: jmp    215f207
    0x215f205: jmp    215f207
    0x215f207: mov    rbx,rax
    0x215f20a: lea    rdi,[rsp+0x30]
    0x215f20f: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f214: mov    rdi,rbx
    0x215f217: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215ef50);
}

// XP2 pending 0x215f340
bool OperationTeam::RecruitToMinimums(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & recruitFrom, xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & desiredUnits, const String::Basic & opName) {
    /* XP2 assembly
    0x215f340: push   rbp
    0x215f341: push   r15
    0x215f343: push   r14
    0x215f345: push   r13
    0x215f347: push   r12
    0x215f349: push   rbx
    0x215f34a: sub    rsp,0xa8
    0x215f351: mov    QWORD PTR [rsp+0x58],rcx
    0x215f356: mov    r15,rdx
    0x215f359: mov    rbp,rsi
    0x215f35c: mov    r13,rdi
    0x215f35f: mov    rdi,rbp
    0x215f362: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f367: test   eax,eax
    0x215f369: je     215f888
    0x215f36f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x215f374: mov    rcx,QWORD PTR [rax]
    0x215f377: mov    esi,0x52137a3f
    0x215f37c: mov    rdi,rax
    0x215f37f: call   QWORD PTR [rcx+0x48]
    0x215f382: mov    r14,rax
    0x215f385: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215f38a: mov    QWORD PTR [rsp+0x98],rax
    0x215f392: lea    rdi,[r13+0x18]
    0x215f396: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f39b: mov    QWORD PTR [rsp+0x38],rax
    0x215f3a0: mov    rdi,r15
    0x215f3a3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3a8: mov    ebx,eax
    0x215f3aa: mov    rdi,rbp
    0x215f3ad: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3b2: lea    esi,[rax+rbx*1]
    0x215f3b5: mov    rdi,r15
    0x215f3b8: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215f3bd: lea    rdi,[r13+0x30]
    0x215f3c1: mov    QWORD PTR [rsp+0x30],rdi
    0x215f3c6: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3cb: mov    ebx,eax
    0x215f3cd: mov    rdi,QWORD PTR [r13+0x8]
    0x215f3d1: add    rdi,0x18
    0x215f3d5: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3da: cmp    ebx,eax
    0x215f3dc: je     215f404
    0x215f3de: mov    rdi,QWORD PTR [r13+0x8]
    0x215f3e2: add    rdi,0x18
    0x215f3e6: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3eb: mov    DWORD PTR [rsp+0x70],0x0
    0x215f3f3: lea    rdx,[rsp+0x70]
    0x215f3f8: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f3fd: mov    esi,eax
    0x215f3ff: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x215f404: mov    QWORD PTR [rsp+0x28],r15
    0x215f409: mov    QWORD PTR [rsp+0x40],rbp
    0x215f40e: mov    rdi,QWORD PTR [r13+0x8]
    0x215f412: add    rdi,0x18
    0x215f416: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f41b: test   eax,eax
    0x215f41d: mov    QWORD PTR [rsp+0x48],r13
    0x215f422: mov    QWORD PTR [rsp+0x18],r14
    0x215f427: je     215f891
    0x215f42d: mov    rax,QWORD PTR [rsp+0x38]
    0x215f432: cvtsi2ss xmm0,eax
    0x215f436: movss  DWORD PTR [rsp+0x50],xmm0
    0x215f43c: lea    rax,[r13+0xe8]
    0x215f443: mov    QWORD PTR [rsp+0x90],rax
    0x215f44b: mov    al,0x1
    0x215f44d: mov    DWORD PTR [rsp+0xc],eax
    0x215f451: xor    ebp,ebp
    0x215f453: lea    r12,[rsp+0x88]
    0x215f45b: mov    rdi,QWORD PTR [r13+0x8]
    0x215f45f: add    rdi,0x18
    0x215f463: mov    rsi,rbp
    0x215f466: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215f46b: mov    rbx,rax
    0x215f46e: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f473: mov    rsi,rbp
    0x215f476: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f47b: mov    r15d,DWORD PTR [rax]
    0x215f47e: mov    QWORD PTR [rsp+0x60],rbx
    0x215f483: mov    eax,DWORD PTR [rbx+0x8]
    0x215f486: cmp    eax,r15d
    0x215f489: jg     215f4d0
    0x215f48b: xorps  xmm0,xmm0
    0x215f48e: cvtsi2ss xmm0,r15d
    0x215f493: movss  DWORD PTR [rsp],xmm0
    0x215f498: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f49d: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f4a2: add    eax,DWORD PTR [rsp+0x38]
    0x215f4a6: xorps  xmm1,xmm1
    0x215f4a9: cvtsi2ss xmm1,rax
    0x215f4ae: mov    rax,QWORD PTR [rsp+0x60]
    0x215f4b3: movss  xmm0,DWORD PTR [rax+0x10]
    0x215f4b8: mulss  xmm1,xmm0
    0x215f4bc: ucomiss xmm1,DWORD PTR [rsp]
    0x215f4c0: jbe    215f86a
    0x215f4c6: mulss  xmm0,DWORD PTR [rsp+0x50]
    0x215f4cc: cvttss2si eax,xmm0
    0x215f4d0: mov    DWORD PTR [rsp],r15d
    0x215f4d4: mov    QWORD PTR [rsp+0x10],rax
    0x215f4d9: mov    QWORD PTR [rsp+0x20],rbp
    0x215f4de: lea    rbx,[rsp+0x70]
    0x215f4e3: mov    rdi,rbx
    0x215f4e6: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215f4eb: mov    r15,QWORD PTR [rsp+0x40]
    0x215f4f0: mov    rdi,r15
    0x215f4f3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f4f8: mov    esi,eax
    0x215f4fa: mov    rdi,rbx
    0x215f4fd: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215f502: mov    rax,QWORD PTR [rsp+0x10]
    0x215f507: sub    eax,DWORD PTR [rsp]
    0x215f50a: mov    QWORD PTR [rsp+0x10],rax
    0x215f50f: mov    rdi,r15
    0x215f512: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f517: mov    rbp,rax
    0x215f51a: mov    rdi,r15
    0x215f51d: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f522: mov    QWORD PTR [rsp+0xa0],rax
    0x215f52a: cmp    rbp,rax
    0x215f52d: je     215f737
    0x215f533: mov    rax,QWORD PTR [rsp+0x38]
    0x215f538: mov    rcx,QWORD PTR [rsp+0x10]
    0x215f53d: lea    eax,[rcx+rax*1]
    0x215f540: xorps  xmm0,xmm0
    0x215f543: cvtsi2ss xmm0,rax
    0x215f548: movss  DWORD PTR [rsp+0x54],xmm0
    0x215f54e: xchg   ax,ax
    0x215f550: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215f555: mov    rbx,rax
    0x215f558: mov    rdi,QWORD PTR [rbp+0x0]
    0x215f55c: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215f561: mov    rdi,rbx
    0x215f564: mov    esi,eax
    0x215f566: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215f56b: mov    rdi,rax
    0x215f56e: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215f573: mov    r14,rax
    0x215f576: mov    rdi,r14
    0x215f579: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215f57e: mov    rbx,rax
    0x215f581: mov    QWORD PTR [rsp],r14
    0x215f585: mov    rdi,r14
    0x215f588: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215f58d: mov    r14,rax
    0x215f590: mov    rax,QWORD PTR [rsp+0x60]
    0x215f595: mov    QWORD PTR [rsp+0x88],rax
    0x215f59d: cmp    rbx,r14
    0x215f5a0: mov    QWORD PTR [rsp+0x68],rbp
    0x215f5a5: je     215f71b
    0x215f5ab: xor    ebp,ebp
    0x215f5ad: nop    DWORD PTR [rax]
    0x215f5b0: mov    rdi,r12
    0x215f5b3: mov    rsi,rbx
    0x215f5b6: call   2164570 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_11::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215f5bb: movzx  eax,al
    0x215f5be: add    rbp,rax
    0x215f5c1: add    rbx,0x8
    0x215f5c5: cmp    r14,rbx
    0x215f5c8: jne    215f5b0
    0x215f5ca: test   rbp,rbp
    0x215f5cd: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f5d2: je     215f71b
    0x215f5d8: mov    rdi,QWORD PTR [r13+0x8]
    0x215f5dc: add    rdi,0x18
    0x215f5e0: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f5e5: test   eax,eax
    0x215f5e7: je     215f70c
    0x215f5ed: xor    r14d,r14d
    0x215f5f0: cmp    rbx,r14
    0x215f5f3: je     215f6f0
    0x215f5f9: mov    rdi,QWORD PTR [r13+0x8]
    0x215f5fd: add    rdi,0x18
    0x215f601: mov    rsi,r14
    0x215f604: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215f609: mov    r15,rax
    0x215f60c: mov    rbp,QWORD PTR [rsp]
    0x215f610: mov    rdi,rbp
    0x215f613: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215f618: mov    rbx,rax
    0x215f61b: mov    rdi,rbp
    0x215f61e: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215f623: mov    rbp,rax
    0x215f626: mov    QWORD PTR [rsp+0x88],r15
    0x215f62e: cmp    rbx,rbp
    0x215f631: je     215f6d0
    0x215f637: xor    r13d,r13d
    0x215f63a: nop    WORD PTR [rax+rax*1+0x0]
    0x215f640: mov    rdi,r12
    0x215f643: mov    rsi,rbx
    0x215f646: call   2164590 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_12::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215f64b: movzx  eax,al
    0x215f64e: add    r13,rax
    0x215f651: add    rbx,0x8
    0x215f655: cmp    rbp,rbx
    0x215f658: jne    215f640
    0x215f65a: test   r13,r13
    0x215f65d: mov    r13,QWORD PTR [rsp+0x48]
    0x215f662: je     215f6d0
    0x215f664: cmp    DWORD PTR [r15+0xc],0x0
    0x215f669: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f66e: js     215f689
    0x215f670: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f675: mov    rsi,r14
    0x215f678: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f67d: mov    eax,DWORD PTR [rax]
    0x215f67f: cmp    eax,DWORD PTR [r15+0xc]
    0x215f683: jge    215f71b
    0x215f689: movss  xmm0,DWORD PTR [r15+0x14]
    0x215f68f: ucomiss xmm0,DWORD PTR [rip+0xc9e4ea]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215f696: jb     215f6f0
    0x215f698: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f69d: mov    rsi,r14
    0x215f6a0: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f6a5: mov    eax,DWORD PTR [rax]
    0x215f6a7: add    eax,DWORD PTR [rsp+0x10]
    0x215f6ab: xorps  xmm0,xmm0
    0x215f6ae: cvtsi2ss xmm0,rax
    0x215f6b3: movss  xmm1,DWORD PTR [r15+0x14]
    0x215f6b9: mulss  xmm1,DWORD PTR [rsp+0x54]
    0x215f6bf: ucomiss xmm0,xmm1
    0x215f6c2: jbe    215f6f0
    0x215f6c4: jmp    215f71b
    0x215f6c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x215f6d0: movss  xmm0,DWORD PTR [r15+0x10]
    0x215f6d6: ucomiss xmm0,DWORD PTR [rip+0xc9e4a3]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215f6dd: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f6e2: jbe    215f6f0
    0x215f6e4: ucomiss xmm0,DWORD PTR [rip+0xc9b581]        # 2dfac6c <_fini+0xc98>
    0x215f6eb: jne    215f6f0
    0x215f6ed: jnp    215f71b
    0x215f6ef: nop
    0x215f6f0: add    r14,0x1
    0x215f6f4: mov    rdi,QWORD PTR [r13+0x8]
    0x215f6f8: add    rdi,0x18
    0x215f6fc: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f701: mov    eax,eax
    0x215f703: cmp    r14,rax
    0x215f706: jb     215f5f0
    0x215f70c: lea    rdi,[rsp+0x70]
    0x215f711: mov    rsi,QWORD PTR [rsp+0x68]
    0x215f716: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215f71b: mov    rbp,QWORD PTR [rsp+0x68]
    0x215f720: add    rbp,0x8
    0x215f724: cmp    rbp,QWORD PTR [rsp+0xa0]
    0x215f72c: mov    r14,QWORD PTR [rsp+0x18]
    0x215f731: jne    215f550
    0x215f737: lea    rbx,[rsp+0x70]
    0x215f73c: mov    rdi,rbx
    0x215f73f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f744: mov    rcx,QWORD PTR [rsp+0x10]
    0x215f749: cmp    eax,ecx
    0x215f74b: mov    rax,rcx
    0x215f74e: jbe    215f822
    0x215f754: test   eax,eax
    0x215f756: je     215f85b
    0x215f75c: xor    ebp,ebp
    0x215f75e: mov    rdi,rbx
    0x215f761: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f766: mov    r14,rax
    0x215f769: mov    rdi,rbx
    0x215f76c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f771: mov    rdi,rbx
    0x215f774: mov    rbx,rax
    0x215f777: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f77c: cmp    rbx,rax
    0x215f77f: mov    DWORD PTR [rsp],ebp
    0x215f782: je     215f7e6
    0x215f784: mov    r13d,0xffffffff
    0x215f78a: nop    WORD PTR [rax+rax*1+0x0]
    0x215f790: mov    rdi,QWORD PTR [rbx]
    0x215f793: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215f798: mov    rdi,QWORD PTR [rsp+0x98]
    0x215f7a0: mov    rsi,rax
    0x215f7a3: mov    rdx,QWORD PTR [rsp+0x90]
    0x215f7ab: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x215f7b0: mov    ebp,eax
    0x215f7b2: test   r13d,r13d
    0x215f7b5: sets   al
    0x215f7b8: cmp    ebp,r13d
    0x215f7bb: setl   cl
    0x215f7be: or     cl,al
    0x215f7c0: mov    r15,rbx
    0x215f7c3: jne    215f7cb
    0x215f7c5: mov    ebp,r13d
    0x215f7c8: mov    r15,r14
    0x215f7cb: add    rbx,0x8
    0x215f7cf: lea    rdi,[rsp+0x70]
    0x215f7d4: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f7d9: mov    r14,r15
    0x215f7dc: mov    r13d,ebp
    0x215f7df: cmp    rbx,rax
    0x215f7e2: jne    215f790
    0x215f7e4: jmp    215f7e9
    0x215f7e6: mov    r15,r14
    0x215f7e9: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f7ee: mov    rsi,r15
    0x215f7f1: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215f7f6: mov    r13,QWORD PTR [rsp+0x48]
    0x215f7fb: lea    rbx,[rsp+0x70]
    0x215f800: mov    rdi,rbx
    0x215f803: mov    rsi,r15
    0x215f806: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215f80b: mov    ebp,DWORD PTR [rsp]
    0x215f80e: add    ebp,0x1
    0x215f811: cmp    ebp,DWORD PTR [rsp+0x10]
    0x215f815: jb     215f75e
    0x215f81b: mov    r14,QWORD PTR [rsp+0x18]
    0x215f820: jmp    215f85b
    0x215f822: mov    rdi,rbx
    0x215f825: mov    rbp,rax
    0x215f828: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f82d: cmp    eax,ebp
    0x215f82f: jae    215f839
    0x215f831: mov    DWORD PTR [rsp+0xc],0x0
    0x215f839: mov    rdi,rbx
    0x215f83c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f841: mov    rdi,rbx
    0x215f844: mov    rbx,rax
    0x215f847: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f84c: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f851: mov    rsi,rbx
    0x215f854: mov    edx,eax
    0x215f856: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x215f85b: lea    rdi,[rsp+0x70]
    0x215f860: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f865: mov    rbp,QWORD PTR [rsp+0x20]
    0x215f86a: add    rbp,0x1
    0x215f86e: mov    rdi,QWORD PTR [r13+0x8]
    0x215f872: add    rdi,0x18
    0x215f876: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f87b: mov    eax,eax
    0x215f87d: cmp    rbp,rax
    0x215f880: jb     215f45b
    0x215f886: jmp    215f897
    0x215f888: mov    al,BYTE PTR [r13+0x10]
    0x215f88c: jmp    215fa09
    0x215f891: mov    al,0x1
    0x215f893: mov    DWORD PTR [rsp+0xc],eax
    0x215f897: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f89c: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f8a1: test   r14,r14
    0x215f8a4: mov    r12,QWORD PTR [rsp+0x40]
    0x215f8a9: je     215f8fc
    0x215f8ab: test   eax,eax
    0x215f8ad: jne    215f8fc
    0x215f8af: mov    rax,QWORD PTR [r14]
    0x215f8b2: mov    r15,QWORD PTR [rax+0x10]
    0x215f8b6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215f8bb: mov    rdi,rax
    0x215f8be: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215f8c3: mov    r14d,eax
    0x215f8c6: mov    rdi,QWORD PTR [r13+0x0]
    0x215f8ca: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215f8cf: mov    ebp,eax
    0x215f8d1: mov    rdi,QWORD PTR [rsp+0x58]
    0x215f8d6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215f8db: mov    rbx,rax
    0x215f8de: lea    rsi,[rip+0xccce53]        # 2e2c738 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2d8>
    0x215f8e5: xor    eax,eax
    0x215f8e7: mov    rdi,QWORD PTR [rsp+0x18]
    0x215f8ec: mov    edx,r14d
    0x215f8ef: mov    r14,QWORD PTR [rsp+0x18]
    0x215f8f4: mov    ecx,ebp
    0x215f8f6: mov    r8,rbx
    0x215f8f9: call   r15
    0x215f8fc: mov    rbx,QWORD PTR [rsp+0x28]
    0x215f901: mov    rdi,rbx
    0x215f904: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f909: mov    rbp,rax
    0x215f90c: mov    rdi,rbx
    0x215f90f: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f914: mov    QWORD PTR [rsp+0x20],rax
    0x215f919: cmp    rbp,rax
    0x215f91c: je     215fa03
    0x215f922: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215f930: mov    rdi,r12
    0x215f933: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f938: mov    rbx,rax
    0x215f93b: jmp    215f944
    0x215f93d: nop    DWORD PTR [rax]
    0x215f940: add    rbx,0x8
    0x215f944: mov    rdi,r12
    0x215f947: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f94c: cmp    rbx,rax
    0x215f94f: je     215f965
    0x215f951: mov    rax,QWORD PTR [rbx]
    0x215f954: cmp    rax,QWORD PTR [rbp+0x0]
    0x215f958: jne    215f940
    0x215f95a: mov    rdi,r12
    0x215f95d: mov    rsi,rbx
    0x215f960: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215f965: test   r14,r14
    0x215f968: je     215f9f4
    0x215f96e: mov    rax,QWORD PTR [r14]
    0x215f971: mov    rax,QWORD PTR [rax+0x10]
    0x215f975: mov    QWORD PTR [rsp],rax
    0x215f979: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215f97e: mov    rdi,rax
    0x215f981: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215f986: mov    r15d,eax
    0x215f989: mov    rdi,QWORD PTR [r13+0x0]
    0x215f98d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215f992: mov    r13d,eax
    0x215f995: mov    rdi,QWORD PTR [rsp+0x58]
    0x215f99a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215f99f: mov    r14,rax
    0x215f9a2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215f9a7: mov    r12,rax
    0x215f9aa: mov    rdi,QWORD PTR [rbp+0x0]
    0x215f9ae: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215f9b3: mov    rdi,r12
    0x215f9b6: mov    r12,QWORD PTR [rsp+0x40]
    0x215f9bb: mov    esi,eax
    0x215f9bd: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215f9c2: mov    rdi,rax
    0x215f9c5: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x215f9ca: mov    rbx,rax
    0x215f9cd: xor    eax,eax
    0x215f9cf: mov    rdi,QWORD PTR [rsp+0x18]
    0x215f9d4: lea    rsi,[rip+0xcccd8c]        # 2e2c767 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x307>
    0x215f9db: mov    edx,r15d
    0x215f9de: mov    ecx,r13d
    0x215f9e1: mov    r13,QWORD PTR [rsp+0x48]
    0x215f9e6: mov    r8,r14
    0x215f9e9: mov    r14,QWORD PTR [rsp+0x18]
    0x215f9ee: mov    r9,rbx
    0x215f9f1: call   QWORD PTR [rsp]
    0x215f9f4: add    rbp,0x8
    0x215f9f8: cmp    rbp,QWORD PTR [rsp+0x20]
    0x215f9fd: jne    215f930
    0x215fa03: mov    eax,DWORD PTR [rsp+0xc]
    0x215fa07: and    al,0x1
    0x215fa09: add    rsp,0xa8
    0x215fa10: pop    rbx
    0x215fa11: pop    r12
    0x215fa13: pop    r13
    0x215fa15: pop    r14
    0x215fa17: pop    r15
    0x215fa19: pop    rbp
    0x215fa1a: ret
    0x215fa1b: jmp    215fa23
    0x215fa1d: jmp    215fa23
    0x215fa1f: jmp    215fa23
    0x215fa21: jmp    215fa23
    0x215fa23: mov    rbx,rax
    0x215fa26: lea    rdi,[rsp+0x70]
    0x215fa2b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215fa30: mov    rdi,rbx
    0x215fa33: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215f340);
}

// XP2 pending 0x215fa40
bool OperationTeam::RecruitToStrength(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & recruitFrom, xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & desiredUnits, int enemyStrength, GameCore::FixedPoint advantageNeeded, const String::Basic & opName) {
    /* XP2 assembly
    0x215fa40: push   rbp
    0x215fa41: push   r15
    0x215fa43: push   r14
    0x215fa45: push   r13
    0x215fa47: push   r12
    0x215fa49: push   rbx
    0x215fa4a: sub    rsp,0xa8
    0x215fa51: mov    QWORD PTR [rsp+0x60],r9
    0x215fa56: mov    r14,r8
    0x215fa59: mov    r15d,ecx
    0x215fa5c: mov    QWORD PTR [rsp+0x40],rdx
    0x215fa61: mov    r12,rsi
    0x215fa64: mov    QWORD PTR [rsp+0x10],rdi
    0x215fa69: lea    rbx,[rsp+0x88]
    0x215fa71: mov    rdi,rbx
    0x215fa74: mov    esi,r15d
    0x215fa77: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215fa7c: lea    rbp,[rsp+0xa0]
    0x215fa84: mov    rdi,rbp
    0x215fa87: mov    rsi,r14
    0x215fa8a: mov    rdx,rbx
    0x215fa8d: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215fa92: lea    rbx,[rsp+0x38]
    0x215fa97: xorps  xmm0,xmm0
    0x215fa9a: mov    rdi,rbx
    0x215fa9d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215faa2: mov    rdi,rbp
    0x215faa5: mov    rsi,rbx
    0x215faa8: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x215faad: test   al,al
    0x215faaf: jne    215fe5b
    0x215fab5: mov    QWORD PTR [rsp+0x58],r12
    0x215faba: mov    rdi,r12
    0x215fabd: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fac2: test   eax,eax
    0x215fac4: je     215fe5b
    0x215faca: mov    DWORD PTR [rsp+0x18],r15d
    0x215facf: mov    QWORD PTR [rsp+0x48],r14
    0x215fad4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x215fad9: mov    rcx,QWORD PTR [rax]
    0x215fadc: mov    esi,0x52137a3f
    0x215fae1: mov    rdi,rax
    0x215fae4: call   QWORD PTR [rcx+0x48]
    0x215fae7: mov    QWORD PTR [rsp+0x30],rax
    0x215faec: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215faf1: mov    QWORD PTR [rsp+0x78],rax
    0x215faf6: mov    rax,QWORD PTR [rsp+0x10]
    0x215fafb: lea    rbp,[rax+0x18]
    0x215faff: mov    rdi,rbp
    0x215fb02: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fb07: mov    QWORD PTR [rsp+0x20],rax
    0x215fb0c: mov    rdi,QWORD PTR [rsp+0x40]
    0x215fb11: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fb16: mov    r15d,eax
    0x215fb19: mov    rdi,rbp
    0x215fb1c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fb21: mov    rbx,rax
    0x215fb24: mov    rdi,rbp
    0x215fb27: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fb2c: mov    r14,rax
    0x215fb2f: xor    r12d,r12d
    0x215fb32: cmp    rbx,r14
    0x215fb35: je     215fb9c
    0x215fb37: nop    WORD PTR [rax+rax*1+0x0]
    0x215fb40: mov    r13d,r12d
    0x215fb43: mov    ebp,DWORD PTR [rbx]
    0x215fb45: mov    rax,QWORD PTR [rsp+0x10]
    0x215fb4a: mov    rdi,QWORD PTR [rax]
    0x215fb4d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215fb52: mov    rdi,rax
    0x215fb55: mov    esi,ebp
    0x215fb57: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215fb5c: mov    r12,rax
    0x215fb5f: test   r12,r12
    0x215fb62: je     215fb90
    0x215fb64: xor    esi,esi
    0x215fb66: mov    rdi,r12
    0x215fb69: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215fb6e: mov    ebp,eax
    0x215fb70: mov    rdi,r12
    0x215fb73: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215fb78: cmp    ebp,eax
    0x215fb7a: cmovl  ebp,eax
    0x215fb7d: mov    r12d,r13d
    0x215fb80: add    r12d,ebp
    0x215fb83: jmp    215fb93
    0x215fb85: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fb90: mov    r12d,r13d
    0x215fb93: add    rbx,0x4
    0x215fb97: cmp    r14,rbx
    0x215fb9a: jne    215fb40
    0x215fb9c: mov    rbp,QWORD PTR [rsp+0x40]
    0x215fba1: mov    rdi,rbp
    0x215fba4: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fba9: mov    rbx,rax
    0x215fbac: mov    rdi,rbp
    0x215fbaf: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fbb4: mov    r14,rax
    0x215fbb7: cmp    rbx,r14
    0x215fbba: je     215fbe5
    0x215fbbc: nop    DWORD PTR [rax+0x0]
    0x215fbc0: mov    rdi,QWORD PTR [rbx]
    0x215fbc3: xor    esi,esi
    0x215fbc5: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215fbca: mov    ebp,eax
    0x215fbcc: mov    rdi,QWORD PTR [rbx]
    0x215fbcf: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215fbd4: cmp    ebp,eax
    0x215fbd6: cmovl  ebp,eax
    0x215fbd9: add    r12d,ebp
    0x215fbdc: add    rbx,0x8
    0x215fbe0: cmp    r14,rbx
    0x215fbe3: jne    215fbc0
    0x215fbe5: lea    rbx,[rsp+0x88]
    0x215fbed: mov    rdi,rbx
    0x215fbf0: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215fbf5: mov    rbp,QWORD PTR [rsp+0x58]
    0x215fbfa: mov    rdi,rbp
    0x215fbfd: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fc02: mov    esi,eax
    0x215fc04: mov    rdi,rbx
    0x215fc07: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215fc0c: mov    rdi,rbp
    0x215fc0f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fc14: mov    rbx,rax
    0x215fc17: mov    rdi,rbp
    0x215fc1a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fc1f: mov    QWORD PTR [rsp+0x8],rbx
    0x215fc24: mov    QWORD PTR [rsp+0x80],rax
    0x215fc2c: cmp    rbx,rax
    0x215fc2f: mov    rax,QWORD PTR [rsp+0x10]
    0x215fc34: je     215fe31
    0x215fc3a: lea    rax,[rax+0x30]
    0x215fc3e: mov    QWORD PTR [rsp+0x68],rax
    0x215fc43: mov    rax,QWORD PTR [rsp+0x20]
    0x215fc48: lea    eax,[rax+r15*1]
    0x215fc4c: add    eax,0x1
    0x215fc4f: cvtsi2ss xmm0,rax
    0x215fc54: movss  DWORD PTR [rsp+0x54],xmm0
    0x215fc5a: lea    r13,[rsp+0x38]
    0x215fc5f: mov    DWORD PTR [rsp+0x1c],r12d
    0x215fc64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fc70: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215fc75: mov    rbx,rax
    0x215fc78: mov    rbp,QWORD PTR [rsp+0x8]
    0x215fc7d: mov    rdi,QWORD PTR [rbp+0x0]
    0x215fc81: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215fc86: mov    rdi,rbx
    0x215fc89: mov    esi,eax
    0x215fc8b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215fc90: mov    rdi,rax
    0x215fc93: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215fc98: mov    QWORD PTR [rsp+0x20],rax
    0x215fc9d: mov    rdi,QWORD PTR [rbp+0x0]
    0x215fca1: test   rdi,rdi
    0x215fca4: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fca9: je     215fe10
    0x215fcaf: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215fcb4: test   al,al
    0x215fcb6: jne    215fe10
    0x215fcbc: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fcc0: add    rdi,0x18
    0x215fcc4: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fcc9: test   eax,eax
    0x215fccb: je     215fe10
    0x215fcd1: xor    r15d,r15d
    0x215fcd4: xor    eax,eax
    0x215fcd6: mov    QWORD PTR [rsp+0x70],rax
    0x215fcdb: nop    DWORD PTR [rax+rax*1+0x0]
    0x215fce0: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fce4: add    rdi,0x18
    0x215fce8: mov    rsi,r15
    0x215fceb: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215fcf0: mov    r12,rax
    0x215fcf3: mov    rbx,QWORD PTR [rsp+0x20]
    0x215fcf8: mov    rdi,rbx
    0x215fcfb: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215fd00: mov    rbp,rax
    0x215fd03: mov    rdi,rbx
    0x215fd06: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215fd0b: mov    r14,rax
    0x215fd0e: mov    QWORD PTR [rsp+0x38],r12
    0x215fd13: cmp    rbp,r14
    0x215fd16: je     215fdb0
    0x215fd1c: xor    ebx,ebx
    0x215fd1e: xchg   ax,ax
    0x215fd20: mov    rdi,r13
    0x215fd23: mov    rsi,rbp
    0x215fd26: call   21645b0 <GameCore::AI::Operation::OperationTeam::RecruitToStrength(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, int, FixedPointT<8u>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_13::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215fd2b: movzx  eax,al
    0x215fd2e: add    rbx,rax
    0x215fd31: add    rbp,0x8
    0x215fd35: cmp    r14,rbp
    0x215fd38: jne    215fd20
    0x215fd3a: test   rbx,rbx
    0x215fd3d: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fd42: je     215fdb5
    0x215fd44: cmp    DWORD PTR [r12+0xc],0x0
    0x215fd4a: js     215fd66
    0x215fd4c: mov    rdi,QWORD PTR [rsp+0x68]
    0x215fd51: mov    rsi,r15
    0x215fd54: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215fd59: mov    eax,DWORD PTR [rax]
    0x215fd5b: cmp    eax,DWORD PTR [r12+0xc]
    0x215fd60: jge    215fe10
    0x215fd66: movss  xmm0,DWORD PTR [r12+0x14]
    0x215fd6d: mov    al,0x1
    0x215fd6f: mov    QWORD PTR [rsp+0x70],rax
    0x215fd74: ucomiss xmm0,DWORD PTR [rip+0xc9de05]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215fd7b: jb     215fdd0
    0x215fd7d: mov    rdi,QWORD PTR [rsp+0x68]
    0x215fd82: mov    rsi,r15
    0x215fd85: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215fd8a: mov    eax,DWORD PTR [rax]
    0x215fd8c: add    eax,0x1
    0x215fd8f: xorps  xmm0,xmm0
    0x215fd92: cvtsi2ss xmm0,eax
    0x215fd96: movss  xmm1,DWORD PTR [r12+0x14]
    0x215fd9d: mulss  xmm1,DWORD PTR [rsp+0x54]
    0x215fda3: ucomiss xmm0,xmm1
    0x215fda6: jbe    215fdd0
    0x215fda8: jmp    215fe10
    0x215fdaa: nop    WORD PTR [rax+rax*1+0x0]
    0x215fdb0: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fdb5: movss  xmm0,DWORD PTR [r12+0x10]
    0x215fdbc: ucomiss xmm0,DWORD PTR [rip+0xc9ddbd]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215fdc3: jbe    215fdd0
    0x215fdc5: ucomiss xmm0,DWORD PTR [rip+0xc9aea0]        # 2dfac6c <_fini+0xc98>
    0x215fdcc: jne    215fdd0
    0x215fdce: jnp    215fe10
    0x215fdd0: add    r15,0x1
    0x215fdd4: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fdd8: add    rdi,0x18
    0x215fddc: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fde1: mov    eax,eax
    0x215fde3: cmp    r15,rax
    0x215fde6: jb     215fce0
    0x215fdec: test   BYTE PTR [rsp+0x70],0x1
    0x215fdf1: je     215fe10
    0x215fdf3: lea    rdi,[rsp+0x88]
    0x215fdfb: mov    rsi,QWORD PTR [rsp+0x8]
    0x215fe00: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215fe05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fe10: mov    rax,QWORD PTR [rsp+0x8]
    0x215fe15: add    rax,0x8
    0x215fe19: mov    QWORD PTR [rsp+0x8],rax
    0x215fe1e: cmp    rax,QWORD PTR [rsp+0x80]
    0x215fe26: mov    r12d,DWORD PTR [rsp+0x1c]
    0x215fe2b: jne    215fc70
    0x215fe31: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x215fe36: mov    rax,QWORD PTR [rsp+0x10]
    0x215fe3b: lea    rax,[rax+0xe8]
    0x215fe42: mov    QWORD PTR [rsp+0x20],rax
    0x215fe47: lea    rbx,[rsp+0x28]
    0x215fe4c: lea    rbp,[rsp+0x38]
    0x215fe51: lea    r13,[rsp+0x88]
    0x215fe59: jmp    215fe8e
    0x215fe5b: mov    bl,0x1
    0x215fe5d: mov    eax,ebx
    0x215fe5f: add    rsp,0xa8
    0x215fe66: pop    rbx
    0x215fe67: pop    r12
    0x215fe69: pop    r13
    0x215fe6b: pop    r14
    0x215fe6d: pop    r15
    0x215fe6f: pop    rbp
    0x215fe70: ret
    0x215fe71: cmp    ebp,ebx
    0x215fe73: cmovl  ebp,ebx
    0x215fe76: add    r12d,ebp
    0x215fe79: mov    rdi,r13
    0x215fe7c: mov    rsi,r14
    0x215fe7f: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215fe84: lea    rbx,[rsp+0x28]
    0x215fe89: lea    rbp,[rsp+0x38]
    0x215fe8e: mov    rdi,rbx
    0x215fe91: mov    esi,DWORD PTR [rsp+0x18]
    0x215fe95: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215fe9a: mov    rsi,QWORD PTR [rsp+0x48]
    0x215fe9f: mov    rdi,rbp
    0x215fea2: mov    rdx,rbx
    0x215fea5: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215feaa: mov    rdi,rbp
    0x215fead: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215feb2: cmp    r12d,eax
    0x215feb5: mov    DWORD PTR [rsp+0x1c],r12d
    0x215feba: jge    215ffb6
    0x215fec0: mov    rdi,r13
    0x215fec3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fec8: test   eax,eax
    0x215feca: je     215ffb6
    0x215fed0: mov    rdi,r13
    0x215fed3: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fed8: mov    QWORD PTR [rsp+0x8],rax
    0x215fedd: mov    rdi,r13
    0x215fee0: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fee5: mov    r15,rax
    0x215fee8: mov    rdi,r13
    0x215feeb: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fef0: cmp    r15,rax
    0x215fef3: je     215ff84
    0x215fef9: mov    ebx,0xffffffff
    0x215fefe: xor    r12d,r12d
    0x215ff01: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215ff10: mov    rdi,QWORD PTR [r15]
    0x215ff13: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215ff18: mov    edi,eax
    0x215ff1a: call   1e253f0 <GameCore::Game::HeroesManager::GetUnitHeroClassType(GameCore::UnitTypes)@plt>
    0x215ff1f: mov    ebp,eax
    0x215ff21: mov    r14,r13
    0x215ff24: cmp    ebp,0xffffffff
    0x215ff27: setne  r13b
    0x215ff2b: mov    rdi,QWORD PTR [r15]
    0x215ff2e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215ff33: mov    rdi,QWORD PTR [rsp+0x78]
    0x215ff38: mov    rsi,rax
    0x215ff3b: mov    rdx,QWORD PTR [rsp+0x20]
    0x215ff40: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x215ff45: cmp    ebp,0xffffffff
    0x215ff48: je     215ff60
    0x215ff4a: mov    ebx,eax
    0x215ff4c: mov    r12d,r13d
    0x215ff4f: mov    QWORD PTR [rsp+0x8],r15
    0x215ff54: jmp    215ff70
    0x215ff56: cs nop WORD PTR [rax+rax*1+0x0]
    0x215ff60: test   r12b,0x1
    0x215ff64: jne    215ff70
    0x215ff66: test   ebx,ebx
    0x215ff68: js     215ff4a
    0x215ff6a: cmp    eax,ebx
    0x215ff6c: jl     215ff4a
    0x215ff6e: xchg   ax,ax
    0x215ff70: add    r15,0x8
    0x215ff74: mov    r13,r14
    0x215ff77: mov    rdi,r13
    0x215ff7a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215ff7f: cmp    r15,rax
    0x215ff82: jne    215ff10
    0x215ff84: mov    r14,QWORD PTR [rsp+0x8]
    0x215ff89: mov    rdi,QWORD PTR [r14]
    0x215ff8c: xor    esi,esi
    0x215ff8e: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215ff93: mov    ebp,eax
    0x215ff95: mov    r12d,DWORD PTR [rsp+0x1c]
    0x215ff9a: mov    rdi,QWORD PTR [r14]
    0x215ff9d: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215ffa2: mov    ebx,eax
    0x215ffa4: mov    rdi,QWORD PTR [rsp+0x40]
    0x215ffa9: mov    rsi,r14
    0x215ffac: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215ffb1: jmp    215fe71
    0x215ffb6: mov    rdi,QWORD PTR [rsp+0x40]
    0x215ffbb: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ffc0: cmp    QWORD PTR [rsp+0x30],0x0
    0x215ffc6: je     2160030
    0x215ffc8: test   eax,eax
    0x215ffca: jne    2160030
    0x215ffcc: mov    rax,QWORD PTR [rsp+0x30]
    0x215ffd1: mov    rax,QWORD PTR [rax]
    0x215ffd4: mov    r15,QWORD PTR [rax+0x10]
    0x215ffd8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215ffdd: mov    rdi,rax
    0x215ffe0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215ffe5: mov    r14d,eax
    0x215ffe8: mov    rax,QWORD PTR [rsp+0x10]
    0x215ffed: mov    rdi,QWORD PTR [rax]
    0x215fff0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215fff5: mov    ebp,eax
    0x215fff7: mov    rdi,QWORD PTR [rsp+0x60]
    0x215fffc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2160001: mov    rbx,rax
    0x2160004: mov    rdi,QWORD PTR [rsp+0x48]
    0x2160009: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x216000e: cvtss2sd xmm0,xmm0
    0x2160012: lea    rsi,[rip+0xccc776]        # 2e2c78f <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32f>
    0x2160019: mov    al,0x1
    0x216001b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2160020: mov    edx,r14d
    0x2160023: mov    ecx,ebp
    0x2160025: mov    r8,rbx
    0x2160028: mov    r9d,DWORD PTR [rsp+0x18]
    0x216002d: call   r15
    0x2160030: mov    rbx,QWORD PTR [rsp+0x40]
    0x2160035: mov    rdi,rbx
    0x2160038: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216003d: mov    r14,rax
    0x2160040: mov    rdi,rbx
    0x2160043: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160048: mov    QWORD PTR [rsp+0x20],rax
    0x216004d: cmp    r14,rax
    0x2160050: je     216014c
    0x2160056: mov    rbx,QWORD PTR [rsp+0x58]
    0x216005b: mov    rdi,rbx
    0x216005e: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160063: mov    rbp,rax
    0x2160066: jmp    2160074
    0x2160068: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160070: add    rbp,0x8
    0x2160074: mov    rdi,rbx
    0x2160077: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x216007c: cmp    rbp,rax
    0x216007f: je     2160095
    0x2160081: mov    rax,QWORD PTR [rbp+0x0]
    0x2160085: cmp    rax,QWORD PTR [r14]
    0x2160088: jne    2160070
    0x216008a: mov    rdi,rbx
    0x216008d: mov    rsi,rbp
    0x2160090: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x2160095: cmp    QWORD PTR [rsp+0x30],0x0
    0x216009b: je     2160138
    0x21600a1: mov    rax,QWORD PTR [rsp+0x30]
    0x21600a6: mov    rax,QWORD PTR [rax]
    0x21600a9: mov    rbx,QWORD PTR [rax+0x10]
    0x21600ad: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21600b2: mov    rdi,rax
    0x21600b5: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21600ba: mov    r12d,eax
    0x21600bd: mov    rax,QWORD PTR [rsp+0x10]
    0x21600c2: mov    rdi,QWORD PTR [rax]
    0x21600c5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21600ca: mov    r13d,eax
    0x21600cd: mov    rdi,QWORD PTR [rsp+0x60]
    0x21600d2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21600d7: mov    r15,rax
    0x21600da: mov    rdi,QWORD PTR [rsp+0x48]
    0x21600df: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21600e4: movss  DWORD PTR [rsp+0x8],xmm0
    0x21600ea: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21600ef: mov    rbp,rax
    0x21600f2: mov    rdi,QWORD PTR [r14]
    0x21600f5: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21600fa: mov    rdi,rbp
    0x21600fd: mov    esi,eax
    0x21600ff: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2160104: mov    rdi,rax
    0x2160107: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x216010c: movss  xmm0,DWORD PTR [rsp+0x8]
    0x2160112: cvtss2sd xmm0,xmm0
    0x2160116: mov    QWORD PTR [rsp],rax
    0x216011a: mov    al,0x1
    0x216011c: mov    rdi,QWORD PTR [rsp+0x30]
    0x2160121: lea    rsi,[rip+0xccc6ac]        # 2e2c7d4 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x374>
    0x2160128: mov    edx,r12d
    0x216012b: mov    ecx,r13d
    0x216012e: mov    r8,r15
    0x2160131: mov    r9d,DWORD PTR [rsp+0x18]
    0x2160136: call   rbx
    0x2160138: add    r14,0x8
    0x216013c: cmp    r14,QWORD PTR [rsp+0x20]
    0x2160141: mov    r12d,DWORD PTR [rsp+0x1c]
    0x2160146: jne    2160056
    0x216014c: lea    rdi,[rsp+0x28]
    0x2160151: mov    esi,DWORD PTR [rsp+0x18]
    0x2160155: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x216015a: mov    rsi,QWORD PTR [rsp+0x48]
    0x216015f: lea    rdi,[rsp+0x38]
    0x2160164: lea    rdx,[rsp+0x28]
    0x2160169: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x216016e: lea    rdi,[rsp+0x38]
    0x2160173: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2160178: cmp    r12d,eax
    0x216017b: setge  bl
    0x216017e: lea    rdi,[rsp+0x88]
    0x2160186: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216018b: jmp    215fe5d
    0x2160190: jmp    21601a6
    0x2160192: jmp    21601a6
    0x2160194: jmp    21601a6
    0x2160196: jmp    21601a6
    0x2160198: jmp    21601a6
    0x216019a: jmp    21601a6
    0x216019c: jmp    21601a6
    0x216019e: jmp    21601a6
    0x21601a0: jmp    21601a6
    0x21601a2: jmp    21601a6
    0x21601a4: jmp    21601a6
    0x21601a6: mov    rbx,rax
    0x21601a9: lea    rdi,[rsp+0x88]
    0x21601b1: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21601b6: mov    rdi,rbx
    0x21601b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215fa40);
}

// XP2 pending 0x21601c0
void OperationTeam::AssignToTeam(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x21601c0: push   r15
    0x21601c2: push   r14
    0x21601c4: push   r13
    0x21601c6: push   r12
    0x21601c8: push   rbx
    0x21601c9: sub    rsp,0x10
    0x21601cd: mov    r14,rsi
    0x21601d0: mov    r15,rdi
    0x21601d3: lea    r12,[r15+0x18]
    0x21601d7: mov    rdi,r12
    0x21601da: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21601df: mov    rbx,rax
    0x21601e2: mov    rdi,r12
    0x21601e5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21601ea: mov    r13,rax
    0x21601ed: mov    rdi,r14
    0x21601f0: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21601f5: cmp    rbx,r13
    0x21601f8: je     216020d
    0x21601fa: nop    WORD PTR [rax+rax*1+0x0]
    0x2160200: cmp    DWORD PTR [rbx],eax
    0x2160202: je     216020d
    0x2160204: add    rbx,0x4
    0x2160208: cmp    r13,rbx
    0x216020b: jne    2160200
    0x216020d: mov    rdi,r12
    0x2160210: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160215: cmp    rbx,rax
    0x2160218: jne    2160250
    0x216021a: mov    rdi,r14
    0x216021d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2160222: mov    DWORD PTR [rsp+0xc],eax
    0x2160226: lea    rsi,[rsp+0xc]
    0x216022b: mov    rdi,r12
    0x216022e: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2160233: add    r15,0x48
    0x2160237: mov    rdi,r14
    0x216023a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x216023f: mov    DWORD PTR [rsp+0x8],eax
    0x2160243: lea    rsi,[rsp+0x8]
    0x2160248: mov    rdi,r15
    0x216024b: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2160250: add    rsp,0x10
    0x2160254: pop    rbx
    0x2160255: pop    r12
    0x2160257: pop    r13
    0x2160259: pop    r14
    0x216025b: pop    r15
    0x216025d: ret
    */
    xp2::unimplemented(0x21601c0);
}

// XP2 pending 0x2160260
bool OperationTeam::HasUnit(const GameCore::Unit::Instance * unit) const {
    /* XP2 assembly
    0x2160260: push   r15
    0x2160262: push   r14
    0x2160264: push   r12
    0x2160266: push   rbx
    0x2160267: push   rax
    0x2160268: mov    r12,rsi
    0x216026b: mov    r14,rdi
    0x216026e: add    r14,0x18
    0x2160272: mov    rdi,r14
    0x2160275: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x216027a: mov    rbx,rax
    0x216027d: mov    rdi,r14
    0x2160280: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2160285: mov    r15,rax
    0x2160288: mov    rdi,r12
    0x216028b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2160290: cmp    rbx,r15
    0x2160293: je     21602ad
    0x2160295: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21602a0: cmp    DWORD PTR [rbx],eax
    0x21602a2: je     21602ad
    0x21602a4: add    rbx,0x4
    0x21602a8: cmp    r15,rbx
    0x21602ab: jne    21602a0
    0x21602ad: mov    rdi,r14
    0x21602b0: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21602b5: cmp    rbx,rax
    0x21602b8: setne  al
    0x21602bb: add    rsp,0x8
    0x21602bf: pop    rbx
    0x21602c0: pop    r12
    0x21602c2: pop    r14
    0x21602c4: pop    r15
    0x21602c6: ret
    */
    xp2::unimplemented(0x2160260);
}

// XP2 pending 0x21602d0
void OperationTeam::RemoveUnit(GameCore::IDType unitId) {
    /* XP2 assembly
    0x21602d0: push   r14
    0x21602d2: push   rbx
    0x21602d3: push   rax
    0x21602d4: mov    rbx,rdi
    0x21602d7: mov    DWORD PTR [rsp+0x4],esi
    0x21602db: add    rbx,0x18
    0x21602df: mov    rdi,rbx
    0x21602e2: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21602e7: mov    r14,rax
    0x21602ea: mov    rdi,rbx
    0x21602ed: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21602f2: lea    rdx,[rsp+0x4]
    0x21602f7: mov    rdi,r14
    0x21602fa: mov    rsi,rax
    0x21602fd: call   1fa6f40 <unsigned int* std::__1::remove<unsigned int*, unsigned int>(unsigned int*, unsigned int*, unsigned int const&)@plt>
    0x2160302: mov    r14,rax
    0x2160305: mov    rdi,rbx
    0x2160308: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x216030d: mov    rdi,rbx
    0x2160310: mov    rsi,r14
    0x2160313: mov    rdx,rax
    0x2160316: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x216031b: add    rsp,0x8
    0x216031f: pop    rbx
    0x2160320: pop    r14
    0x2160322: ret
    */
    xp2::unimplemented(0x21602d0);
}

// XP2 pending 0x2160330
void OperationTeam::LogStatus(int gameTurn, GameCore::PlayerTypes playerId, const char * opName, unsigned int teamNumber) const {
    /* XP2 assembly
    0x2160330: push   rbp
    0x2160331: push   r15
    0x2160333: push   r14
    0x2160335: push   r13
    0x2160337: push   r12
    0x2160339: push   rbx
    0x216033a: sub    rsp,0x28
    0x216033e: mov    r12d,r8d
    0x2160341: mov    r15,rcx
    0x2160344: mov    ebx,edx
    0x2160346: mov    r13d,esi
    0x2160349: mov    rbp,rdi
    0x216034c: mov    edi,ebx
    0x216034e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2160353: mov    r14,rax
    0x2160356: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x216035b: mov    rcx,QWORD PTR [rax]
    0x216035e: mov    esi,0x52137a3f
    0x2160363: mov    rdi,rax
    0x2160366: call   QWORD PTR [rcx+0x48]
    0x2160369: test   rax,rax
    0x216036c: je     2160487
    0x2160372: mov    DWORD PTR [rsp+0x14],r12d
    0x2160377: mov    QWORD PTR [rsp+0x20],rax
    0x216037c: mov    DWORD PTR [rsp+0xc],r13d
    0x2160381: mov    DWORD PTR [rsp+0x10],ebx
    0x2160385: mov    QWORD PTR [rsp+0x18],r15
    0x216038a: lea    rsi,[rip+0xc9c9c1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2160391: mov    rdi,rsp
    0x2160394: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2160399: mov    rbx,rbp
    0x216039c: lea    rbp,[rbp+0x18]
    0x21603a0: mov    rdi,rbp
    0x21603a3: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21603a8: mov    r15,rax
    0x21603ab: mov    rdi,rbp
    0x21603ae: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21603b3: mov    r12,rax
    0x21603b6: cmp    r15,r12
    0x21603b9: je     2160422
    0x21603bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21603c0: mov    ebp,DWORD PTR [r15]
    0x21603c3: mov    rdi,r14
    0x21603c6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21603cb: mov    rdi,rax
    0x21603ce: mov    esi,ebp
    0x21603d0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21603d5: mov    rbp,rax
    0x21603d8: test   rbp,rbp
    0x21603db: je     2160419
    0x21603dd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21603e2: mov    r13,rax
    0x21603e5: mov    rdi,rbp
    0x21603e8: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21603ed: mov    rdi,r13
    0x21603f0: mov    esi,eax
    0x21603f2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21603f7: mov    rdi,rax
    0x21603fa: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21603ff: mov    rdi,rsp
    0x2160402: mov    rsi,rax
    0x2160405: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x216040a: mov    rdi,rsp
    0x216040d: lea    rsi,[rip+0xdd7f0d]        # 2f38321 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x781>
    0x2160414: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2160419: add    r15,0x4
    0x216041d: cmp    r12,r15
    0x2160420: jne    21603c0
    0x2160422: mov    r15d,DWORD PTR [rsp+0x14]
    0x2160427: mov    rbp,QWORD PTR [rsp+0x20]
    0x216042c: mov    rax,QWORD PTR [rbp+0x0]
    0x2160430: mov    r14,QWORD PTR [rax+0x10]
    0x2160434: mov    bl,BYTE PTR [rbx+0x11]
    0x2160437: mov    rdi,rsp
    0x216043a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x216043f: mov    r10,rax
    0x2160442: test   bl,bl
    0x2160444: lea    rax,[rip+0xccc236]        # 2e2c681 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x221>
    0x216044b: lea    rbx,[rip+0xda438c]        # 2f047de <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x29e>
    0x2160452: cmove  rbx,rax
    0x2160456: lea    rsi,[rip+0xccc20c]        # 2e2c669 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x209>
    0x216045d: mov    eax,0x0
    0x2160462: mov    rdi,rbp
    0x2160465: mov    edx,DWORD PTR [rsp+0xc]
    0x2160469: mov    ecx,DWORD PTR [rsp+0x10]
    0x216046d: mov    r8,QWORD PTR [rsp+0x18]
    0x2160472: mov    r9d,r15d
    0x2160475: push   r10
    0x2160477: push   rbx
    0x2160478: call   r14
    0x216047b: add    rsp,0x10
    0x216047f: mov    rdi,rsp
    0x2160482: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2160487: add    rsp,0x28
    0x216048b: pop    rbx
    0x216048c: pop    r12
    0x216048e: pop    r13
    0x2160490: pop    r14
    0x2160492: pop    r15
    0x2160494: pop    rbp
    0x2160495: ret
    0x2160496: jmp    2160498
    0x2160498: mov    rbx,rax
    0x216049b: mov    rdi,rsp
    0x216049e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21604a3: mov    rdi,rbx
    0x21604a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2160330);
}

// XP2 pending 0x21604b0
int OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes enemyPlayer, const char * operationName) {
    /* XP2 assembly
    0x21604b0: push   rbp
    0x21604b1: push   r15
    0x21604b3: push   r14
    0x21604b5: push   r13
    0x21604b7: push   r12
    0x21604b9: push   rbx
    0x21604ba: sub    rsp,0x1b8
    0x21604c1: mov    rbp,rdx
    0x21604c4: mov    r12d,esi
    0x21604c7: mov    r13,rdi
    0x21604ca: cmp    QWORD PTR [r13+0x0],0x0
    0x21604cf: je     2160e18
    0x21604d5: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21604da: mov    rcx,QWORD PTR [rax]
    0x21604dd: mov    esi,0x52137a3f
    0x21604e2: mov    rdi,rax
    0x21604e5: call   QWORD PTR [rcx+0x48]
    0x21604e8: mov    r15,rax
    0x21604eb: mov    BYTE PTR [r13+0x90],0x0
    0x21604f3: lea    rdi,[r13+0xb8]
    0x21604fa: mov    QWORD PTR [rsp+0x90],rdi
    0x2160502: call   1f92260 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2160507: lea    rdi,[r13+0xa0]
    0x216050e: mov    QWORD PTR [rsp+0x50],rdi
    0x2160513: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2160518: lea    rdi,[rsp+0x168]
    0x2160520: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2160525: mov    rdi,QWORD PTR [r13+0x0]
    0x2160529: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x216052e: mov    edi,eax
    0x2160530: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2160535: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x216053a: mov    QWORD PTR [rsp+0x38],rax
    0x216053f: mov    rdi,QWORD PTR [r13+0x0]
    0x2160543: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x2160548: mov    QWORD PTR [rsp+0x128],rax
    0x2160550: mov    rdi,QWORD PTR [r13+0x0]
    0x2160554: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2160559: mov    rbx,rax
    0x216055c: lea    rdi,[rsp+0x100]
    0x2160564: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2160569: mov    QWORD PTR [rsp+0x138],rbx
    0x2160571: lea    rbx,[r13+0x18]
    0x2160575: mov    rdi,rbx
    0x2160578: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216057d: mov    esi,eax
    0x216057f: lea    rdi,[rsp+0x100]
    0x2160587: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x216058c: mov    QWORD PTR [r13+0x94],0x0
    0x2160597: mov    rdi,rbx
    0x216059a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216059f: mov    r14,rax
    0x21605a2: mov    rdi,rbx
    0x21605a5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21605aa: mov    QWORD PTR [rsp+0x140],rax
    0x21605b2: cmp    r14,rax
    0x21605b5: je     2160e1c
    0x21605bb: mov    QWORD PTR [rsp+0x120],r15
    0x21605c3: mov    QWORD PTR [rsp+0x118],rbp
    0x21605cb: xor    eax,eax
    0x21605cd: mov    QWORD PTR [rsp+0x98],rax
    0x21605d5: mov    DWORD PTR [rsp+0x44],0x0
    0x21605dd: mov    DWORD PTR [rsp+0x7c],0x0
    0x21605e5: mov    DWORD PTR [rsp+0x74],r12d
    0x21605ea: mov    ebx,DWORD PTR [r14]
    0x21605ed: mov    rdi,QWORD PTR [r13+0x0]
    0x21605f1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21605f6: mov    rdi,rax
    0x21605f9: mov    esi,ebx
    0x21605fb: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2160600: mov    r15,rax
    0x2160603: test   r15,r15
    0x2160606: je     2160d10
    0x216060c: mov    rdi,r15
    0x216060f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2160614: test   al,al
    0x2160616: jne    2160d10
    0x216061c: mov    rdi,r15
    0x216061f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160624: mov    rdi,rax
    0x2160627: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x216062c: mov    ebx,eax
    0x216062e: mov    rdi,r15
    0x2160631: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160636: mov    ecx,DWORD PTR [rsp+0x44]
    0x216063a: add    ecx,DWORD PTR [rax+0x4]
    0x216063d: mov    DWORD PTR [rsp+0x44],ecx
    0x2160641: mov    rdi,r15
    0x2160644: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160649: mov    rbp,QWORD PTR [rsp+0x138]
    0x2160651: mov    rdi,rbp
    0x2160654: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2160659: mov    r12,rax
    0x216065c: mov    rdi,rbp
    0x216065f: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2160664: mov    rcx,rax
    0x2160667: add    DWORD PTR [rsp+0x7c],0x1
    0x216066c: mov    rax,QWORD PTR [rsp+0x98]
    0x2160674: add    eax,ebx
    0x2160676: mov    QWORD PTR [rsp+0x98],rax
    0x216067e: cmp    r12,rcx
    0x2160681: je     2160d05
    0x2160687: mov    DWORD PTR [rsp+0x78],0x0
    0x216068f: mov    DWORD PTR [rsp+0x40],0x0
    0x2160697: mov    QWORD PTR [rsp+0x130],rcx
    0x216069f: mov    QWORD PTR [rsp+0x48],r13
    0x21606a4: jmp    2160810
    0x21606a9: nop    DWORD PTR [rax+0x0]
    0x21606b0: cmp    DWORD PTR [rsp+0x40],0x0
    0x21606b5: jle    21606c3
    0x21606b7: mov    rdi,r15
    0x21606ba: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x21606bf: test   al,al
    0x21606c1: je     2160701
    0x21606c3: mov    rdi,r15
    0x21606c6: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21606cb: mov    ebx,eax
    0x21606cd: mov    rdi,r15
    0x21606d0: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x21606d5: add    ebx,DWORD PTR [rsp+0x40]
    0x21606d9: cmp    ebx,eax
    0x21606db: jle    2160cf8
    0x21606e1: mov    rdi,r15
    0x21606e4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21606e9: mov    DWORD PTR [rsp+0x20],eax
    0x21606ed: mov    rdi,QWORD PTR [rsp+0x50]
    0x21606f2: lea    rsi,[rsp+0x20]
    0x21606f7: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x21606fc: jmp    2160cf8
    0x2160701: mov    rdi,r15
    0x2160704: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2160709: mov    rdi,rax
    0x216070c: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x2160711: cmp    eax,0x1
    0x2160714: jne    2160cf8
    0x216071a: mov    rdi,r15
    0x216071d: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2160722: mov    rdi,rax
    0x2160725: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x216072a: cmp    eax,0x1
    0x216072d: jne    2160cf8
    0x2160733: mov    rdi,r15
    0x2160736: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x216073b: mov    DWORD PTR [rsp+0x20],eax
    0x216073f: mov    rdi,QWORD PTR [rsp+0x50]
    0x2160744: lea    rsi,[rsp+0x20]
    0x2160749: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x216074e: jmp    2160cf8
    0x2160753: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2160758: mov    r13,rax
    0x216075b: xor    esi,esi
    0x216075d: mov    rdi,r15
    0x2160760: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2160765: lea    rdi,[rsp+0xd8]
    0x216076d: mov    esi,eax
    0x216076f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2160774: xor    esi,esi
    0x2160776: lea    rdi,[rsp+0xd0]
    0x216077e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2160783: xor    esi,esi
    0x2160785: mov    rdi,rbp
    0x2160788: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x216078d: mov    ebx,eax
    0x216078f: mov    rdi,rbp
    0x2160792: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2160797: cmp    ebx,eax
    0x2160799: jle    21607a7
    0x216079b: xor    esi,esi
    0x216079d: mov    rdi,rbp
    0x21607a0: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21607a5: jmp    21607af
    0x21607a7: mov    rdi,rbp
    0x21607aa: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x21607af: lea    rdi,[rsp+0xc8]
    0x21607b7: mov    esi,eax
    0x21607b9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21607be: xor    esi,esi
    0x21607c0: lea    rdi,[rsp+0xc0]
    0x21607c8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21607cd: mov    r9d,0x1
    0x21607d3: mov    rdi,r13
    0x21607d6: lea    rsi,[rsp+0xd8]
    0x21607de: lea    rdx,[rsp+0xd0]
    0x21607e6: lea    rcx,[rsp+0xc8]
    0x21607ee: lea    r8,[rsp+0xc0]
    0x21607f6: call   1e0c410 <GameCore::Rules::Combat::Instance::CalculateUnitVsUnitDamage(FixedPointT<8u>, FixedPointT<8u>, FixedPointT<8u>, FixedPointT<8u>, bool)@plt>
    0x21607fb: mov    QWORD PTR [rsp+0x30],rbp
    0x2160800: add    DWORD PTR [rsp+0x40],eax
    0x2160804: xor    ebp,ebp
    0x2160806: jmp    2160b85
    0x216080b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160810: mov    eax,DWORD PTR [r12]
    0x2160814: mov    rcx,QWORD PTR [rip+0x19bb3e5]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x216081b: cmp    eax,DWORD PTR [rcx]
    0x216081d: jl     21608f0
    0x2160823: mov    rcx,QWORD PTR [rip+0x19a5b1e]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x216082a: cmp    eax,DWORD PTR [rcx]
    0x216082c: jg     21608f0
    0x2160832: mov    rdi,r15
    0x2160835: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x216083a: lea    rbp,[r12+0x4]
    0x216083f: mov    rdi,QWORD PTR [rsp+0x38]
    0x2160844: mov    rsi,rax
    0x2160847: mov    rdx,rbp
    0x216084a: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x216084f: mov    ebx,eax
    0x2160851: mov    esi,0xffffffff
    0x2160856: mov    rdi,r15
    0x2160859: call   1fb9338 <GameCore::Unit::Instance::GetBaseMoves(GameCore::DomainTypes) const@plt>
    0x216085e: add    eax,eax
    0x2160860: cmp    ebx,eax
    0x2160862: jg     2160ca0
    0x2160868: test   BYTE PTR [rsp+0x78],0x1
    0x216086d: mov    QWORD PTR [rsp+0xe8],rbp
    0x2160875: jne    2160930
    0x216087b: mov    rdi,r15
    0x216087e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2160883: mov    rbx,rax
    0x2160886: test   rbx,rbx
    0x2160889: je     2160930
    0x216088f: mov    rdi,r15
    0x2160892: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2160897: mov    ebp,eax
    0x2160899: mov    rdi,r15
    0x216089c: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21608a1: xor    ecx,ecx
    0x21608a3: test   ebp,ebp
    0x21608a5: setg   cl
    0x21608a8: mov    edx,0x1
    0x21608ad: xor    r9d,r9d
    0x21608b0: mov    rdi,rbx
    0x21608b3: mov    rsi,QWORD PTR [rsp+0xe8]
    0x21608bb: mov    r8d,eax
    0x21608be: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x21608c3: test   al,al
    0x21608c5: je     2160930
    0x21608c7: xor    esi,esi
    0x21608c9: mov    rdi,r15
    0x21608cc: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21608d1: mov    ebx,eax
    0x21608d3: mov    rdi,r15
    0x21608d6: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x21608db: cmp    ebx,eax
    0x21608dd: jle    2160913
    0x21608df: xor    esi,esi
    0x21608e1: mov    rdi,r15
    0x21608e4: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21608e9: jmp    216091b
    0x21608eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21608f0: mov    rcx,QWORD PTR [rip+0x19b3821]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21608f7: cmp    eax,DWORD PTR [rcx]
    0x21608f9: je     2160832
    0x21608ff: mov    rcx,QWORD PTR [rip+0x19aa462]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2160906: cmp    eax,DWORD PTR [rcx]
    0x2160908: jne    2160ca0
    0x216090e: jmp    2160832
    0x2160913: mov    rdi,r15
    0x2160916: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x216091b: add    DWORD PTR [r13+0x98],eax
    0x2160922: mov    al,0x1
    0x2160924: mov    DWORD PTR [rsp+0x78],eax
    0x2160928: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160930: mov    rdi,r15
    0x2160933: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2160938: mov    ebp,eax
    0x216093a: mov    BYTE PTR [rsp+0x80],0x0
    0x2160942: mov    rdi,r15
    0x2160945: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x216094a: mov    r13d,eax
    0x216094d: mov    rdi,r15
    0x2160950: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2160955: mov    rbx,rax
    0x2160958: mov    DWORD PTR [rsp+0x148],ebp
    0x216095f: lea    rax,[rsp+0x80]
    0x2160967: mov    QWORD PTR [rsp+0x150],rax
    0x216096f: mov    rax,QWORD PTR [rsp+0x38]
    0x2160974: mov    QWORD PTR [rsp+0x158],rax
    0x216097c: mov    DWORD PTR [rsp+0x160],r13d
    0x2160984: movups xmm0,XMMWORD PTR [rsp+0x148]
    0x216098c: movups xmm1,XMMWORD PTR [rsp+0x158]
    0x2160994: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2160999: movups XMMWORD PTR [rsp],xmm0
    0x216099d: lea    rdi,[rsp+0x180]
    0x21609a5: call   21612d0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes, char const*)::$_9, void>(GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes, char const*)::$_9)>
    0x21609aa: mov    edx,0x1
    0x21609af: mov    rdi,QWORD PTR [rsp+0x38]
    0x21609b4: mov    rsi,rbx
    0x21609b7: lea    rbx,[rsp+0x180]
    0x21609bf: mov    rcx,rbx
    0x21609c2: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x21609c7: mov    rdi,rbx
    0x21609ca: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21609cf: lea    rbx,[r12+0x10]
    0x21609d4: mov    rdi,rbx
    0x21609d7: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x21609dc: cmp    eax,0x1
    0x21609df: jne    2160a8e
    0x21609e5: mov    rdi,rbx
    0x21609e8: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21609ed: mov    rbp,rax
    0x21609f0: test   rbp,rbp
    0x21609f3: je     2160b7c
    0x21609f9: mov    rdi,rbp
    0x21609fc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160a01: mov    rbx,rax
    0x2160a04: mov    rdi,r15
    0x2160a07: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160a0c: mov    rdi,QWORD PTR [rsp+0x38]
    0x2160a11: mov    rsi,rbx
    0x2160a14: mov    rdx,rax
    0x2160a17: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2160a1c: mov    ebx,eax
    0x2160a1e: mov    rdi,rbp
    0x2160a21: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2160a26: cmp    BYTE PTR [rsp+0x80],0x0
    0x2160a2e: sete   cl
    0x2160a31: and    al,cl
    0x2160a33: cmp    al,0x1
    0x2160a35: jne    2160a82
    0x2160a37: mov    rdi,r15
    0x2160a3a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160a3f: mov    rdi,QWORD PTR [rsp+0x128]
    0x2160a47: mov    rsi,rax
    0x2160a4a: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x2160a4f: test   eax,eax
    0x2160a51: jg     2160a62
    0x2160a53: mov    eax,DWORD PTR [r12]
    0x2160a57: mov    rcx,QWORD PTR [rip+0x19a58ea]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x2160a5e: cmp    eax,DWORD PTR [rcx]
    0x2160a60: jne    2160a82
    0x2160a62: mov    rdi,rbp
    0x2160a65: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x2160a6a: cmp    ebx,eax
    0x2160a6c: jle    2160753
    0x2160a72: mov    rdi,rbp
    0x2160a75: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2160a7a: cmp    ebx,eax
    0x2160a7c: jle    2160753
    0x2160a82: mov    QWORD PTR [rsp+0x30],rbp
    0x2160a87: xor    ebp,ebp
    0x2160a89: jmp    2160b85
    0x2160a8e: mov    rdi,rbx
    0x2160a91: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2160a96: cmp    eax,0x3
    0x2160a99: jne    2160b7c
    0x2160a9f: mov    rdi,rbx
    0x2160aa2: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2160aa7: mov    edi,eax
    0x2160aa9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2160aae: mov    rdi,rax
    0x2160ab1: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2160ab6: mov    rbp,rax
    0x2160ab9: mov    rdi,rbx
    0x2160abc: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2160ac1: mov    rdi,rbp
    0x2160ac4: mov    esi,eax
    0x2160ac6: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2160acb: mov    rbp,rax
    0x2160ace: test   rbp,rbp
    0x2160ad1: je     2160b7c
    0x2160ad7: mov    rdi,rbp
    0x2160ada: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x2160adf: test   al,al
    0x2160ae1: je     2160b7e
    0x2160ae7: mov    rdi,r15
    0x2160aea: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160aef: mov    rbx,rax
    0x2160af2: mov    rdi,rbp
    0x2160af5: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2160afa: mov    rdi,QWORD PTR [rsp+0x38]
    0x2160aff: mov    rsi,rbx
    0x2160b02: mov    rdx,rax
    0x2160b05: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2160b0a: mov    ebx,eax
    0x2160b0c: mov    rdi,rbp
    0x2160b0f: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x2160b14: cmp    ebx,eax
    0x2160b16: jg     2160b7e
    0x2160b18: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2160b1d: mov    rbx,rax
    0x2160b20: xor    edx,edx
    0x2160b22: lea    rdi,[rsp+0xb8]
    0x2160b2a: mov    rsi,rbp
    0x2160b2d: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x2160b32: xor    esi,esi
    0x2160b34: mov    rdi,r15
    0x2160b37: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2160b3c: lea    rdi,[rsp+0xb0]
    0x2160b44: mov    esi,eax
    0x2160b46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2160b4b: mov    DWORD PTR [rsp],0x1
    0x2160b52: mov    r9d,0x2ec4ce4d
    0x2160b58: mov    rdi,rbx
    0x2160b5b: mov    rsi,rbp
    0x2160b5e: lea    rdx,[rsp+0xb8]
    0x2160b66: mov    rcx,r15
    0x2160b69: lea    r8,[rsp+0xb0]
    0x2160b71: call   1e00410 <GameCore::Rules::Combat::Instance::CalculateDamage(GameCore::District::Instance const*, FixedPointT<8u>, GameCore::Unit::Instance const*, FixedPointT<8u>, GameCore::CombatTypes, bool)@plt>
    0x2160b76: add    DWORD PTR [rsp+0x40],eax
    0x2160b7a: jmp    2160b7e
    0x2160b7c: xor    ebp,ebp
    0x2160b7e: xor    eax,eax
    0x2160b80: mov    QWORD PTR [rsp+0x30],rax
    0x2160b85: mov    QWORD PTR [rsp+0xe0],rbp
    0x2160b8d: mov    rbp,QWORD PTR [rsp+0x90]
    0x2160b95: mov    rdi,rbp
    0x2160b98: call   1ed6a60 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160b9d: mov    rbx,rax
    0x2160ba0: mov    rdi,rbp
    0x2160ba3: call   1e0f700 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160ba8: mov    rbp,rax
    0x2160bab: mov    QWORD PTR [rsp+0x20],r12
    0x2160bb0: cmp    rbx,rbp
    0x2160bb3: je     2160bdc
    0x2160bb5: mov    r13,QWORD PTR [rsp+0x48]
    0x2160bba: nop    WORD PTR [rax+rax*1+0x0]
    0x2160bc0: lea    rdi,[rsp+0x20]
    0x2160bc5: mov    rsi,rbx
    0x2160bc8: call   2164550 <GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes, char const*)::$_10::operator()(GameCore::AI::AiTarget const&) const>
    0x2160bcd: test   al,al
    0x2160bcf: jne    2160be1
    0x2160bd1: add    rbx,0x28
    0x2160bd5: cmp    rbp,rbx
    0x2160bd8: jne    2160bc0
    0x2160bda: jmp    2160be1
    0x2160bdc: mov    r13,QWORD PTR [rsp+0x48]
    0x2160be1: mov    rdi,QWORD PTR [rsp+0x90]
    0x2160be9: call   1e0f700 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160bee: cmp    rbx,rax
    0x2160bf1: jne    2160ca0
    0x2160bf7: mov    rdi,QWORD PTR [rsp+0x90]
    0x2160bff: mov    rsi,r12
    0x2160c02: call   1fb1ab0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::AiTarget const&)@plt>
    0x2160c07: mov    rbp,QWORD PTR [rsp+0x30]
    0x2160c0c: mov    rbx,QWORD PTR [rsp+0xe0]
    0x2160c14: lea    rdi,[rsp+0x100]
    0x2160c1c: mov    rsi,QWORD PTR [rsp+0xe8]
    0x2160c24: call   1e8bc10 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord const&)@plt>
    0x2160c29: test   rbp,rbp
    0x2160c2c: je     2160c52
    0x2160c2e: xor    esi,esi
    0x2160c30: mov    rdi,rbp
    0x2160c33: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2160c38: mov    ebx,eax
    0x2160c3a: mov    rdi,rbp
    0x2160c3d: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2160c42: cmp    ebx,eax
    0x2160c44: jle    2160c7d
    0x2160c46: xor    esi,esi
    0x2160c48: mov    rdi,rbp
    0x2160c4b: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2160c50: jmp    2160c85
    0x2160c52: test   rbx,rbx
    0x2160c55: mov    r13,QWORD PTR [rsp+0x48]
    0x2160c5a: je     2160ca0
    0x2160c5c: xor    edx,edx
    0x2160c5e: lea    rbx,[rsp+0x20]
    0x2160c63: mov    rdi,rbx
    0x2160c66: mov    rsi,QWORD PTR [rsp+0xe0]
    0x2160c6e: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x2160c73: mov    rdi,rbx
    0x2160c76: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2160c7b: jmp    2160c8a
    0x2160c7d: mov    rdi,rbp
    0x2160c80: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2160c85: mov    r13,QWORD PTR [rsp+0x48]
    0x2160c8a: add    DWORD PTR [r13+0x94],eax
    0x2160c91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2160ca0: mov    rbp,QWORD PTR [rsp+0x50]
    0x2160ca5: mov    rdi,rbp
    0x2160ca8: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160cad: mov    rbx,rax
    0x2160cb0: mov    rdi,rbp
    0x2160cb3: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160cb8: mov    rbp,rax
    0x2160cbb: mov    rdi,r15
    0x2160cbe: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2160cc3: cmp    rbx,rbp
    0x2160cc6: je     2160cdd
    0x2160cc8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160cd0: cmp    DWORD PTR [rbx],eax
    0x2160cd2: je     2160cdd
    0x2160cd4: add    rbx,0x4
    0x2160cd8: cmp    rbp,rbx
    0x2160cdb: jne    2160cd0
    0x2160cdd: mov    rdi,QWORD PTR [rsp+0x50]
    0x2160ce2: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160ce7: cmp    rbx,rax
    0x2160cea: mov    rbp,QWORD PTR [rsp+0x130]
    0x2160cf2: je     21606b0
    0x2160cf8: add    r12,0x28
    0x2160cfc: cmp    r12,rbp
    0x2160cff: jne    2160810
    0x2160d05: mov    r12d,DWORD PTR [rsp+0x74]
    0x2160d0a: nop    WORD PTR [rax+rax*1+0x0]
    0x2160d10: add    r14,0x4
    0x2160d14: cmp    r14,QWORD PTR [rsp+0x140]
    0x2160d1c: jne    21605ea
    0x2160d22: mov    esi,DWORD PTR [rsp+0x7c]
    0x2160d26: test   esi,esi
    0x2160d28: je     2160e1c
    0x2160d2e: mov    rax,QWORD PTR [rsp+0x98]
    0x2160d36: cdq
    0x2160d37: idiv   esi
    0x2160d39: mov    ecx,eax
    0x2160d3b: mov    eax,DWORD PTR [rsp+0x44]
    0x2160d3f: cdq
    0x2160d40: idiv   esi
    0x2160d42: lea    rdi,[rsp+0x68]
    0x2160d47: mov    esi,ecx
    0x2160d49: mov    edx,eax
    0x2160d4b: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2160d50: mov    edi,DWORD PTR [rsp+0x68]
    0x2160d54: mov    esi,DWORD PTR [rsp+0x6c]
    0x2160d58: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2160d5d: mov    edx,DWORD PTR [rsp+0x6c]
    0x2160d61: lea    rdi,[rsp+0x20]
    0x2160d66: mov    esi,eax
    0x2160d68: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2160d6d: mov    rax,QWORD PTR [rsp+0x20]
    0x2160d72: mov    QWORD PTR [r13+0x100],rax
    0x2160d79: cmp    r12d,0xffffffff
    0x2160d7d: je     2160d93
    0x2160d7f: mov    rdi,QWORD PTR [r13+0x0]
    0x2160d83: mov    esi,r12d
    0x2160d86: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2160d8b: test   al,al
    0x2160d8d: je     2160e4c
    0x2160d93: mov    rax,QWORD PTR [r13+0xf0]
    0x2160d9a: mov    QWORD PTR [r13+0x110],rax
    0x2160da1: lea    rdi,[rsp+0x100]
    0x2160da9: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2160dae: test   eax,eax
    0x2160db0: je     2160e1c
    0x2160db2: mov    BYTE PTR [r13+0x90],0x1
    0x2160dba: lea    rbx,[rsp+0x100]
    0x2160dc2: mov    rdi,rbx
    0x2160dc5: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160dca: mov    rbp,rax
    0x2160dcd: mov    rdi,rbx
    0x2160dd0: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160dd5: mov    r15,rax
    0x2160dd8: cmp    rbp,r15
    0x2160ddb: je     2161128
    0x2160de1: xor    ebx,ebx
    0x2160de3: lea    r12,[rsp+0x20]
    0x2160de8: xor    r14d,r14d
    0x2160deb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160df0: mov    rdi,r12
    0x2160df3: mov    rsi,rbp
    0x2160df6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2160dfb: mov    rdi,r12
    0x2160dfe: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x2160e03: add    ebx,eax
    0x2160e05: add    r14d,DWORD PTR [rsp+0x24]
    0x2160e0a: add    rbp,0x8
    0x2160e0e: cmp    r15,rbp
    0x2160e11: jne    2160df0
    0x2160e13: jmp    216112d
    0x2160e18: xor    ebx,ebx
    0x2160e1a: jmp    2160e38
    0x2160e1c: xor    ebx,ebx
    0x2160e1e: lea    rdi,[rsp+0x100]
    0x2160e26: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2160e2b: lea    rdi,[rsp+0x168]
    0x2160e33: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2160e38: mov    eax,ebx
    0x2160e3a: add    rsp,0x1b8
    0x2160e41: pop    rbx
    0x2160e42: pop    r12
    0x2160e44: pop    r13
    0x2160e46: pop    r14
    0x2160e48: pop    r15
    0x2160e4a: pop    rbp
    0x2160e4b: ret
    0x2160e4c: lea    rbx,[r13+0xe8]
    0x2160e53: lea    rdi,[r13+0xf0]
    0x2160e5a: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x2160e5f: cvtsi2ss xmm0,eax
    0x2160e63: cvtsi2ss xmm1,DWORD PTR [r13+0xf4]
    0x2160e6c: lea    r14,[rsp+0x20]
    0x2160e71: mov    rdi,r14
    0x2160e74: call   1f83fc0 <HEXVec::HEXVec(float, float)@plt>
    0x2160e79: mov    rdi,rbx
    0x2160e7c: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x2160e81: xorps  xmm0,xmm0
    0x2160e84: cvtsi2ss xmm0,eax
    0x2160e88: xorps  xmm1,xmm1
    0x2160e8b: cvtsi2ss xmm1,DWORD PTR [r13+0xec]
    0x2160e94: lea    rdi,[rsp+0x80]
    0x2160e9c: call   1f83fc0 <HEXVec::HEXVec(float, float)@plt>
    0x2160ea1: movss  xmm0,DWORD PTR [rsp+0x20]
    0x2160ea7: movss  xmm1,DWORD PTR [rsp+0x24]
    0x2160ead: subss  xmm0,DWORD PTR [rsp+0x80]
    0x2160eb6: subss  xmm1,DWORD PTR [rsp+0x84]
    0x2160ebf: lea    rbp,[rsp+0xa0]
    0x2160ec7: mov    rdi,rbp
    0x2160eca: call   1f83fc0 <HEXVec::HEXVec(float, float)@plt>
    0x2160ecf: movss  xmm0,DWORD PTR [rsp+0xa0]
    0x2160ed8: movss  xmm1,DWORD PTR [rsp+0xa4]
    0x2160ee1: movaps xmm2,XMMWORD PTR [rip+0xccb388]        # 2e2c270 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0x90>
    0x2160ee8: movaps xmm5,xmm0
    0x2160eeb: andps  xmm5,xmm2
    0x2160eee: movaps xmm6,xmm1
    0x2160ef1: andps  xmm6,xmm2
    0x2160ef4: movaps xmm3,xmm0
    0x2160ef7: addss  xmm3,xmm1
    0x2160efb: andps  xmm3,xmm2
    0x2160efe: movaps xmm2,xmm3
    0x2160f01: cmpltss xmm2,xmm6
    0x2160f06: movaps xmm4,xmm6
    0x2160f09: maxss  xmm4,xmm3
    0x2160f0d: ucomiss xmm5,xmm4
    0x2160f10: cmpltss xmm4,xmm5
    0x2160f15: movaps xmm7,xmm4
    0x2160f18: andps  xmm7,xmm5
    0x2160f1b: andnps xmm4,xmm6
    0x2160f1e: orps   xmm4,xmm7
    0x2160f21: movaps xmm5,xmm2
    0x2160f24: andps  xmm5,xmm4
    0x2160f27: ja     2160f2c
    0x2160f29: movaps xmm4,xmm3
    0x2160f2c: andnps xmm2,xmm4
    0x2160f2f: orps   xmm2,xmm5
    0x2160f32: cvttss2si eax,xmm2
    0x2160f36: xorps  xmm2,xmm2
    0x2160f39: cvtsi2ss xmm2,eax
    0x2160f3d: divss  xmm0,xmm2
    0x2160f41: movss  DWORD PTR [rsp+0xa0],xmm0
    0x2160f4a: divss  xmm1,xmm2
    0x2160f4e: movss  DWORD PTR [rsp+0xa4],xmm1
    0x2160f57: xorps  xmm0,XMMWORD PTR [rip+0xccb322]        # 2e2c280 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xa0>
    0x2160f5e: subss  xmm0,xmm1
    0x2160f62: movss  DWORD PTR [rsp+0xa8],xmm0
    0x2160f6b: lea    rdi,[rsp+0xf0]
    0x2160f73: mov    rsi,rbp
    0x2160f76: call   1f7dba0 <HEXVec::HEXVec(HEXVec const&)@plt>
    0x2160f7b: lea    rdi,[rsp+0x58]
    0x2160f80: mov    rsi,r14
    0x2160f83: call   1f8ab70 <Hex::RoundToInt(HEXVec const&)@plt>
    0x2160f88: mov    rbp,QWORD PTR [rsp+0x38]
    0x2160f8d: mov    rax,QWORD PTR [rbp+0x0]
    0x2160f91: mov    rbx,QWORD PTR [rax+0x68]
    0x2160f95: mov    edi,DWORD PTR [rsp+0x58]
    0x2160f99: mov    esi,DWORD PTR [rsp+0x5c]
    0x2160f9d: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2160fa2: mov    edx,DWORD PTR [rsp+0x5c]
    0x2160fa6: mov    rdi,rbp
    0x2160fa9: mov    esi,eax
    0x2160fab: call   rbx
    0x2160fad: mov    rbp,rax
    0x2160fb0: mov    rax,QWORD PTR [r13+0xe8]
    0x2160fb7: mov    QWORD PTR [r13+0x110],rax
    0x2160fbe: lea    r14,[rsp+0xf0]
    0x2160fc6: lea    r15,[rsp+0x20]
    0x2160fcb: movss  xmm0,DWORD PTR [rsp+0x20]
    0x2160fd1: mov    al,0x1
    0x2160fd3: ucomiss xmm0,DWORD PTR [rsp+0x80]
    0x2160fdb: jne    2161008
    0x2160fdd: jp     2161008
    0x2160fdf: movss  xmm0,DWORD PTR [rsp+0x24]
    0x2160fe5: ucomiss xmm0,DWORD PTR [rsp+0x84]
    0x2160fed: jne    2161008
    0x2160fef: jp     2161008
    0x2160ff1: movss  xmm0,DWORD PTR [rsp+0x88]
    0x2160ffa: cmpneqss xmm0,DWORD PTR [rsp+0x28]
    0x2161001: movd   eax,xmm0
    0x2161005: and    eax,0x1
    0x2161008: test   rbp,rbp
    0x216100b: je     2160da1
    0x2161011: test   al,al
    0x2161013: je     2160da1
    0x2161019: mov    rdi,rbp
    0x216101c: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2161021: mov    ebx,eax
    0x2161023: mov    rdi,QWORD PTR [r13+0x0]
    0x2161027: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x216102c: cmp    ebx,eax
    0x216102e: je     216123f
    0x2161034: mov    rdi,rbp
    0x2161037: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x216103c: cmp    eax,0xffffffff
    0x216103f: je     216123f
    0x2161045: mov    rdi,QWORD PTR [r13+0x0]
    0x2161049: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x216104e: mov    rbx,rax
    0x2161051: mov    rdi,rbp
    0x2161054: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2161059: mov    rdi,rbx
    0x216105c: mov    esi,eax
    0x216105e: call   1f39730 <GameCore::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const@plt>
    0x2161063: test   al,al
    0x2161065: jne    216123f
    0x216106b: mov    rdi,rbp
    0x216106e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2161073: mov    edi,eax
    0x2161075: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x216107a: mov    rdi,rax
    0x216107d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2161082: mov    rdi,rax
    0x2161085: call   1fa3460 <GameCore::Player::Diplomacy::CanEnforceBorders() const@plt>
    0x216108a: test   al,al
    0x216108c: je     216123f
    0x2161092: movss  xmm0,DWORD PTR [rsp+0x20]
    0x2161098: movss  xmm1,DWORD PTR [rsp+0x24]
    0x216109e: subss  xmm0,DWORD PTR [rsp+0xa0]
    0x21610a7: movss  DWORD PTR [rsp+0x20],xmm0
    0x21610ad: subss  xmm1,DWORD PTR [rsp+0xa4]
    0x21610b6: movss  DWORD PTR [rsp+0x24],xmm1
    0x21610bc: xorps  xmm0,XMMWORD PTR [rip+0xccb1bd]        # 2e2c280 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xa0>
    0x21610c3: subss  xmm0,xmm1
    0x21610c7: movss  DWORD PTR [rsp+0x28],xmm0
    0x21610cd: mov    rdi,r14
    0x21610d0: mov    rsi,r15
    0x21610d3: call   1f7dba0 <HEXVec::HEXVec(HEXVec const&)@plt>
    0x21610d8: mov    rdi,r14
    0x21610db: mov    rsi,r15
    0x21610de: call   1f8ab70 <Hex::RoundToInt(HEXVec const&)@plt>
    0x21610e3: mov    eax,DWORD PTR [rsp+0xf8]
    0x21610ea: mov    DWORD PTR [rsp+0x60],eax
    0x21610ee: mov    rax,QWORD PTR [rsp+0xf0]
    0x21610f6: mov    QWORD PTR [rsp+0x58],rax
    0x21610fb: mov    rbp,QWORD PTR [rsp+0x38]
    0x2161100: mov    rax,QWORD PTR [rbp+0x0]
    0x2161104: mov    rbx,QWORD PTR [rax+0x68]
    0x2161108: mov    edi,DWORD PTR [rsp+0x58]
    0x216110c: mov    esi,DWORD PTR [rsp+0x5c]
    0x2161110: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2161115: mov    edx,DWORD PTR [rsp+0x5c]
    0x2161119: mov    rdi,rbp
    0x216111c: mov    esi,eax
    0x216111e: call   rbx
    0x2161120: mov    rbp,rax
    0x2161123: jmp    2160fcb
    0x2161128: xor    r14d,r14d
    0x216112b: xor    ebx,ebx
    0x216112d: lea    rbp,[rsp+0x100]
    0x2161135: mov    rdi,rbp
    0x2161138: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216113d: mov    ecx,eax
    0x216113f: xor    edx,edx
    0x2161141: mov    eax,ebx
    0x2161143: div    ecx
    0x2161145: mov    ebx,eax
    0x2161147: mov    rdi,rbp
    0x216114a: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216114f: mov    ecx,eax
    0x2161151: xor    edx,edx
    0x2161153: mov    eax,r14d
    0x2161156: div    ecx
    0x2161158: lea    rdi,[rsp+0x20]
    0x216115d: mov    esi,ebx
    0x216115f: mov    edx,eax
    0x2161161: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2161166: mov    eax,DWORD PTR [rsp+0x20]
    0x216116a: mov    ecx,DWORD PTR [rsp+0x24]
    0x216116e: add    eax,DWORD PTR [rsp+0x68]
    0x2161172: mov    esi,eax
    0x2161174: shr    esi,0x1f
    0x2161177: add    esi,eax
    0x2161179: add    ecx,DWORD PTR [rsp+0x6c]
    0x216117d: sar    esi,1
    0x216117f: mov    edx,ecx
    0x2161181: shr    edx,0x1f
    0x2161184: add    edx,ecx
    0x2161186: sar    edx,1
    0x2161188: lea    rdi,[rsp+0x80]
    0x2161190: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2161195: mov    rax,QWORD PTR [rsp+0x80]
    0x216119d: mov    QWORD PTR [r13+0x108],rax
    0x21611a4: mov    edi,DWORD PTR [r13+0x108]
    0x21611ab: mov    esi,DWORD PTR [r13+0x10c]
    0x21611b2: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x21611b7: mov    DWORD PTR [r13+0x108],eax
    0x21611be: mov    r15,QWORD PTR [rsp+0x120]
    0x21611c6: test   r15,r15
    0x21611c9: je     2161233
    0x21611cb: mov    rax,QWORD PTR [r15]
    0x21611ce: mov    rax,QWORD PTR [rax+0x10]
    0x21611d2: mov    QWORD PTR [rsp+0x38],rax
    0x21611d7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21611dc: mov    rdi,rax
    0x21611df: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21611e4: mov    r14d,eax
    0x21611e7: mov    rdi,QWORD PTR [r13+0x0]
    0x21611eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21611f0: mov    r12d,eax
    0x21611f3: mov    ebx,DWORD PTR [r13+0x108]
    0x21611fa: mov    ebp,DWORD PTR [r13+0x10c]
    0x2161201: mov    rdi,QWORD PTR [rsp+0x50]
    0x2161206: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216120b: mov    DWORD PTR [rsp+0x8],eax
    0x216120f: mov    DWORD PTR [rsp],ebp
    0x2161212: lea    rsi,[rip+0xccb472]        # 2e2c68b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x22b>
    0x2161219: xor    eax,eax
    0x216121b: mov    rdi,r15
    0x216121e: mov    edx,r14d
    0x2161221: mov    rcx,QWORD PTR [rsp+0x118]
    0x2161229: mov    r8d,r12d
    0x216122c: mov    r9d,ebx
    0x216122f: call   QWORD PTR [rsp+0x38]
    0x2161233: mov    ebx,DWORD PTR [r13+0x94]
    0x216123a: jmp    2160e1e
    0x216123f: lea    rdi,[rsp+0xf0]
    0x2161247: mov    rsi,rbp
    0x216124a: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x216124f: mov    rax,QWORD PTR [rsp+0xf0]
    0x2161257: jmp    2160d9a
    0x216125c: jmp    21612a9
    0x216125e: jmp    21612a9
    0x2161260: jmp    21612a9
    0x2161262: jmp    21612a9
    0x2161264: jmp    21612a9
    0x2161266: jmp    21612a9
    0x2161268: mov    rbx,rax
    0x216126b: jmp    21612b9
    0x216126d: mov    rbx,rax
    0x2161270: jmp    21612b9
    0x2161272: mov    rbx,rax
    0x2161275: jmp    21612b9
    0x2161277: jmp    21612a9
    0x2161279: jmp    21612a9
    0x216127b: jmp    21612a9
    0x216127d: jmp    21612a9
    0x216127f: jmp    21612a9
    0x2161281: mov    rbx,rax
    0x2161284: lea    rdi,[rsp+0x180]
    0x216128c: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2161291: jmp    21612ac
    0x2161293: jmp    21612a9
    0x2161295: jmp    21612a9
    0x2161297: jmp    21612a9
    0x2161299: jmp    21612a9
    0x216129b: jmp    21612a9
    0x216129d: jmp    21612a9
    0x216129f: jmp    21612a9
    0x21612a1: jmp    21612a9
    0x21612a3: jmp    21612a9
    0x21612a5: jmp    21612a9
    0x21612a7: jmp    21612a9
    0x21612a9: mov    rbx,rax
    0x21612ac: lea    rdi,[rsp+0x100]
    0x21612b4: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21612b9: lea    rdi,[rsp+0x168]
    0x21612c1: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21612c6: mov    rdi,rbx
    0x21612c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21604b0);
}

// XP2 pending 0x2161310
int OperationTeam::AddUnitList() {
    /* XP2 assembly
    0x2161310: push   r14
    0x2161312: push   rbx
    0x2161313: push   rax
    0x2161314: mov    rbx,rdi
    0x2161317: lea    r14,[rbx+0x78]
    0x216131b: mov    rdi,r14
    0x216131e: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2161323: test   eax,eax
    0x2161325: jne    2161338
    0x2161327: mov    rdi,r14
    0x216132a: call   1e0fec0 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x216132f: lea    rdi,[rbx+0x60]
    0x2161333: call   1dff860 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2161338: mov    rdi,r14
    0x216133b: call   1e0fec0 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2161340: add    rbx,0x60
    0x2161344: mov    rdi,rbx
    0x2161347: call   1dff860 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x216134c: mov    rdi,r14
    0x216134f: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2161354: add    eax,0xffffffff
    0x2161357: add    rsp,0x8
    0x216135b: pop    rbx
    0x216135c: pop    r14
    0x216135e: ret
    */
    xp2::unimplemented(0x2161310);
}

// XP2 pending 0x2161360
GameCore::IdList & OperationTeam::GetUnitList(unsigned int list) {
    /* XP2 assembly
    0x2161360: push   rbp
    0x2161361: push   rbx
    0x2161362: push   rax
    0x2161363: mov    ebp,esi
    0x2161365: mov    rbx,rdi
    0x2161368: add    rbx,0x78
    0x216136c: mov    rdi,rbx
    0x216136f: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2161374: xor    esi,esi
    0x2161376: cmp    eax,ebp
    0x2161378: mov    eax,ebp
    0x216137a: cmova  rsi,rax
    0x216137e: mov    rdi,rbx
    0x2161381: call   1e24830 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2161386: add    rsp,0x8
    0x216138a: pop    rbx
    0x216138b: pop    rbp
    0x216138c: ret
    */
    xp2::unimplemented(0x2161360);
}

// XP2 pending 0x2161390
const GameCore::IdList & OperationTeam::GetUnitList(unsigned int list) const {
    /* XP2 assembly
    0x2161390: push   rbp
    0x2161391: push   rbx
    0x2161392: push   rax
    0x2161393: mov    ebp,esi
    0x2161395: mov    rbx,rdi
    0x2161398: add    rbx,0x78
    0x216139c: mov    rdi,rbx
    0x216139f: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21613a4: xor    esi,esi
    0x21613a6: cmp    eax,ebp
    0x21613a8: mov    eax,ebp
    0x21613aa: cmova  rsi,rax
    0x21613ae: mov    rdi,rbx
    0x21613b1: call   1f8a840 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21613b6: add    rsp,0x8
    0x21613ba: pop    rbx
    0x21613bb: pop    rbp
    0x21613bc: ret
    */
    xp2::unimplemented(0x2161390);
}

// XP2 pending 0x21613c0
GameCore::PlotCoord & OperationTeam::GetUnitListLocation(unsigned int list) {
    /* XP2 assembly
    0x21613c0: push   rbp
    0x21613c1: push   rbx
    0x21613c2: push   rax
    0x21613c3: mov    ebp,esi
    0x21613c5: mov    rbx,rdi
    0x21613c8: add    rbx,0x60
    0x21613cc: mov    rdi,rbx
    0x21613cf: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21613d4: xor    esi,esi
    0x21613d6: cmp    eax,ebp
    0x21613d8: mov    eax,ebp
    0x21613da: cmova  rsi,rax
    0x21613de: mov    rdi,rbx
    0x21613e1: call   1f1a1a0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21613e6: add    rsp,0x8
    0x21613ea: pop    rbx
    0x21613eb: pop    rbp
    0x21613ec: ret
    */
    xp2::unimplemented(0x21613c0);
}

// XP2 pending 0x21613f0
const GameCore::PlotCoord & OperationTeam::GetUnitListLocation(unsigned int list) const {
    /* XP2 assembly
    0x21613f0: push   rbp
    0x21613f1: push   rbx
    0x21613f2: push   rax
    0x21613f3: mov    ebp,esi
    0x21613f5: mov    rbx,rdi
    0x21613f8: add    rbx,0x60
    0x21613fc: mov    rdi,rbx
    0x21613ff: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2161404: xor    esi,esi
    0x2161406: cmp    eax,ebp
    0x2161408: mov    eax,ebp
    0x216140a: cmova  rsi,rax
    0x216140e: mov    rdi,rbx
    0x2161411: call   1f47cb0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2161416: add    rsp,0x8
    0x216141a: pop    rbx
    0x216141b: pop    rbp
    0x216141c: ret
    */
    xp2::unimplemented(0x21613f0);
}

// XP2 pending 0x2161420
void OperationTeam::UpdateMovePoints() {
    /* XP2 assembly
    0x2161420: push   rbp
    0x2161421: push   r15
    0x2161423: push   r14
    0x2161425: push   r13
    0x2161427: push   r12
    0x2161429: push   rbx
    0x216142a: sub    rsp,0xd8
    0x2161431: mov    rbx,rdi
    0x2161434: cmp    QWORD PTR [rbx],0x0
    0x2161438: je     2161891
    0x216143e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2161443: mov    rbp,rbx
    0x2161446: mov    rbx,rax
    0x2161449: mov    rdi,rbx
    0x216144c: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2161451: mov    r12d,eax
    0x2161454: mov    rdi,rbx
    0x2161457: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x216145c: mov    DWORD PTR [rsp+0x3c],eax
    0x2161460: mov    rdi,rbx
    0x2161463: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2161468: mov    r14d,eax
    0x216146b: mov    QWORD PTR [rsp+0x80],rbx
    0x2161473: mov    rdi,rbx
    0x2161476: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x216147b: mov    r15d,eax
    0x216147e: lea    rbx,[rbp+0xe8]
    0x2161485: mov    QWORD PTR [rsp+0x28],rbp
    0x216148a: lea    rbp,[rbp+0xf0]
    0x2161491: mov    rdi,rbx
    0x2161494: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2161499: test   al,al
    0x216149b: jne    21614a4
    0x216149d: mov    rax,QWORD PTR [rbp+0x0]
    0x21614a1: mov    QWORD PTR [rbx],rax
    0x21614a4: movzx  r15d,r15b
    0x21614a8: mov    DWORD PTR [rsp],r15d
    0x21614ac: movzx  r9d,r14b
    0x21614b0: lea    r14,[rsp+0x40]
    0x21614b5: mov    rdi,r14
    0x21614b8: mov    QWORD PTR [rsp+0x68],rbp
    0x21614bd: mov    rsi,rbp
    0x21614c0: mov    rdx,rbx
    0x21614c3: mov    DWORD PTR [rsp+0x64],r12d
    0x21614c8: mov    ecx,r12d
    0x21614cb: mov    r8d,DWORD PTR [rsp+0x3c]
    0x21614d0: mov    DWORD PTR [rsp+0x60],r9d
    0x21614d5: call   1e2b460 <GameCore::Map::GetPlotDelta(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x21614da: mov    rdi,r14
    0x21614dd: call   1f5a6a0 <GameCore::Map::HexMagnitudeSq(GameCore::PlotCoord const&)@plt>
    0x21614e2: movss  DWORD PTR [rsp+0x24],xmm0
    0x21614e8: lea    rbp,[rsp+0x50]
    0x21614ed: mov    rdi,rbp
    0x21614f0: mov    QWORD PTR [rsp+0x78],rbx
    0x21614f5: mov    rsi,rbx
    0x21614f8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21614fd: mov    r12,QWORD PTR [rsp+0x28]
    0x2161502: mov    edi,DWORD PTR [r12+0xe8]
    0x216150a: mov    esi,DWORD PTR [r12+0xec]
    0x2161512: call   1e79890 <GameCore::Map::Hexspace::PlotXToX(int, int)@plt>
    0x2161517: mov    DWORD PTR [rsp+0x50],eax
    0x216151b: lea    rdi,[rsp+0x18]
    0x2161520: mov    rsi,rbp
    0x2161523: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2161528: lea    rbp,[r12+0x18]
    0x216152d: mov    rdi,rbp
    0x2161530: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2161535: mov    r14,rax
    0x2161538: mov    rdi,rbp
    0x216153b: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2161540: mov    rbx,rax
    0x2161543: cmp    r14,rbx
    0x2161546: je     216170c
    0x216154c: mov    DWORD PTR [rsp+0x5c],r15d
    0x2161551: movss  xmm0,DWORD PTR [rsp+0x24]
    0x2161557: cvtss2sd xmm0,xmm0
    0x216155b: movsd  QWORD PTR [rsp+0x88],xmm0
    0x2161564: xor    r15d,r15d
    0x2161567: xorpd  xmm0,xmm0
    0x216156b: movsd  QWORD PTR [rsp+0x70],xmm0
    0x2161571: mov    QWORD PTR [rsp+0x48],rbx
    0x2161576: cs nop WORD PTR [rax+rax*1+0x0]
    0x2161580: mov    ebp,DWORD PTR [r14]
    0x2161583: mov    rdi,QWORD PTR [r12]
    0x2161587: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x216158c: mov    rdi,rax
    0x216158f: mov    esi,ebp
    0x2161591: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2161596: mov    r13,rax
    0x2161599: test   r13,r13
    0x216159c: je     21616fd
    0x21615a2: mov    rdi,r13
    0x21615a5: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21615aa: test   al,al
    0x21615ac: jne    21616fd
    0x21615b2: mov    rdi,r13
    0x21615b5: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x21615ba: test   eax,eax
    0x21615bc: sete   BYTE PTR [rsp+0x17]
    0x21615c1: and    r15b,0x1
    0x21615c5: mov    DWORD PTR [rsp+0x24],r15d
    0x21615ca: mov    rdi,r13
    0x21615cd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21615d2: mov    r12d,DWORD PTR [rsp+0x5c]
    0x21615d7: mov    DWORD PTR [rsp],r12d
    0x21615db: lea    rcx,[rsp+0x30]
    0x21615e0: mov    rdi,rcx
    0x21615e3: mov    rsi,QWORD PTR [rsp+0x78]
    0x21615e8: mov    rdx,rax
    0x21615eb: mov    ebp,DWORD PTR [rsp+0x64]
    0x21615ef: mov    ecx,ebp
    0x21615f1: mov    r15d,DWORD PTR [rsp+0x3c]
    0x21615f6: mov    r8d,r15d
    0x21615f9: mov    ebx,DWORD PTR [rsp+0x60]
    0x21615fd: mov    r9d,ebx
    0x2161600: call   1e2b460 <GameCore::Map::GetPlotDelta(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x2161605: lea    rdi,[rsp+0x30]
    0x216160a: lea    rax,[rsp+0x40]
    0x216160f: mov    rsi,rax
    0x2161612: call   1ed01d0 <GameCore::Map::HexDotProduct(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x2161617: ucomiss xmm0,DWORD PTR [rip+0xc9c562]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x216161e: jbe    216162f
    0x2161620: mov    r15d,DWORD PTR [rsp+0x24]
    0x2161625: mov    rbx,QWORD PTR [rsp+0x48]
    0x216162a: jmp    21616f3
    0x216162f: cvtss2sd xmm0,xmm0
    0x2161633: movsd  QWORD PTR [rsp+0x90],xmm0
    0x216163c: mov    rdi,r13
    0x216163f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2161644: mov    DWORD PTR [rsp],r12d
    0x2161648: lea    r12,[rsp+0x98]
    0x2161650: mov    rdi,r12
    0x2161653: mov    rsi,QWORD PTR [rsp+0x68]
    0x2161658: mov    rdx,rax
    0x216165b: mov    ecx,ebp
    0x216165d: mov    r8d,r15d
    0x2161660: mov    r9d,ebx
    0x2161663: call   1e2b460 <GameCore::Map::GetPlotDelta(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x2161668: mov    rdi,r12
    0x216166b: lea    rsi,[rsp+0x40]
    0x2161670: call   1ed01d0 <GameCore::Map::HexDotProduct(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x2161675: movsd  xmm2,QWORD PTR [rsp+0x90]
    0x216167e: movsd  xmm1,QWORD PTR [rsp+0x70]
    0x2161684: ucomisd xmm1,xmm2
    0x2161688: jbe    2161620
    0x216168a: cvtss2sd xmm0,xmm0
    0x216168e: mulsd  xmm0,xmm2
    0x2161692: ucomisd xmm0,QWORD PTR [rip+0xccac0e]        # 2e2c2a8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xc8>
    0x216169a: mov    r15d,DWORD PTR [rsp+0x24]
    0x216169f: mov    rbx,QWORD PTR [rsp+0x48]
    0x21616a4: ja     21616f3
    0x21616a6: xorps  xmm0,xmm0
    0x21616a9: cvtsi2sd xmm0,DWORD PTR [rsp+0x40]
    0x21616af: mulsd  xmm0,xmm2
    0x21616b3: movsd  xmm1,QWORD PTR [rsp+0x88]
    0x21616bc: divsd  xmm0,xmm1
    0x21616c0: cvttsd2si eax,xmm0
    0x21616c4: mov    ecx,DWORD PTR [rsp+0x50]
    0x21616c8: sub    ecx,eax
    0x21616ca: mov    DWORD PTR [rsp+0x18],ecx
    0x21616ce: xorps  xmm0,xmm0
    0x21616d1: cvtsi2sd xmm0,DWORD PTR [rsp+0x44]
    0x21616d7: mulsd  xmm0,xmm2
    0x21616db: divsd  xmm0,xmm1
    0x21616df: cvttsd2si eax,xmm0
    0x21616e3: mov    ecx,DWORD PTR [rsp+0x54]
    0x21616e7: sub    ecx,eax
    0x21616e9: mov    DWORD PTR [rsp+0x1c],ecx
    0x21616ed: movsd  QWORD PTR [rsp+0x70],xmm2
    0x21616f3: or     r15b,BYTE PTR [rsp+0x17]
    0x21616f8: mov    r12,QWORD PTR [rsp+0x28]
    0x21616fd: add    r14,0x4
    0x2161701: cmp    rbx,r14
    0x2161704: jne    2161580
    0x216170a: jmp    216170f
    0x216170c: xor    r15d,r15d
    0x216170f: mov    edi,DWORD PTR [rsp+0x18]
    0x2161713: mov    esi,DWORD PTR [rsp+0x1c]
    0x2161717: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x216171c: mov    edx,DWORD PTR [rsp+0x1c]
    0x2161720: lea    rdi,[rsp+0x30]
    0x2161725: mov    esi,eax
    0x2161727: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x216172c: mov    rax,QWORD PTR [rsp+0x30]
    0x2161731: mov    QWORD PTR [rsp+0x18],rax
    0x2161736: mov    rbx,QWORD PTR [rsp+0x80]
    0x216173e: mov    rax,QWORD PTR [rbx]
    0x2161741: lea    rbp,[rsp+0x18]
    0x2161746: mov    rdi,rbx
    0x2161749: mov    rsi,rbp
    0x216174c: call   QWORD PTR [rax+0x78]
    0x216174f: mov    r14,rax
    0x2161752: mov    rdi,rbp
    0x2161755: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x216175a: test   al,al
    0x216175c: mov    rbp,QWORD PTR [rsp+0x78]
    0x2161761: je     21617d3
    0x2161763: test   r14,r14
    0x2161766: je     21617d3
    0x2161768: mov    rdi,r14
    0x216176b: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x2161770: test   al,al
    0x2161772: jne    21617d3
    0x2161774: mov    rdi,r14
    0x2161777: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x216177c: cmp    eax,0xffffffff
    0x216177f: je     216179e
    0x2161781: mov    rdi,r14
    0x2161784: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2161789: mov    r12d,eax
    0x216178c: mov    rax,QWORD PTR [rsp+0x28]
    0x2161791: mov    rdi,QWORD PTR [rax]
    0x2161794: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2161799: cmp    r12d,eax
    0x216179c: jne    21617d3
    0x216179e: mov    rax,QWORD PTR [rsp+0x28]
    0x21617a3: mov    rax,QWORD PTR [rax+0x8]
    0x21617a7: cmp    BYTE PTR [rax+0x10],0x0
    0x21617ab: je     21617ca
    0x21617ad: mov    rdi,r14
    0x21617b0: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21617b5: mov    r12d,eax
    0x21617b8: mov    rax,QWORD PTR [rsp+0x28]
    0x21617bd: mov    rdi,QWORD PTR [rax]
    0x21617c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21617c5: cmp    r12d,eax
    0x21617c8: jne    21617d3
    0x21617ca: mov    rax,QWORD PTR [rsp+0x18]
    0x21617cf: mov    QWORD PTR [rbp+0x0],rax
    0x21617d3: test   r15b,0x1
    0x21617d7: je     2161852
    0x21617d9: test   r14,r14
    0x21617dc: je     2161852
    0x21617de: mov    rdi,r14
    0x21617e1: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x21617e6: test   al,al
    0x21617e8: jne    2161852
    0x21617ea: lea    r14,[rsp+0x18]
    0x21617ef: mov    rdi,r14
    0x21617f2: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x21617f7: mov    rax,QWORD PTR [rbx]
    0x21617fa: mov    rdi,rbx
    0x21617fd: mov    rsi,QWORD PTR [rsp+0x68]
    0x2161802: call   QWORD PTR [rax+0x78]
    0x2161805: mov    r12,rax
    0x2161808: lea    r15,[rsp+0xa0]
    0x2161810: mov    rdi,r15
    0x2161813: mov    rsi,r14
    0x2161816: call   21618c0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14, void>(GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14)>
    0x216181b: mov    edx,0x3
    0x2161820: mov    rdi,rbx
    0x2161823: mov    rsi,r12
    0x2161826: mov    rcx,r15
    0x2161829: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x216182e: lea    rdi,[rsp+0xa0]
    0x2161836: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x216183b: lea    rdi,[rsp+0x18]
    0x2161840: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2161845: test   al,al
    0x2161847: je     2161852
    0x2161849: mov    rax,QWORD PTR [rsp+0x18]
    0x216184e: mov    QWORD PTR [rbp+0x0],rax
    0x2161852: mov    rdi,rbp
    0x2161855: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x216185a: test   al,al
    0x216185c: je     2161891
    0x216185e: mov    rax,QWORD PTR [rbx]
    0x2161861: mov    rdi,rbx
    0x2161864: mov    rsi,rbp
    0x2161867: call   QWORD PTR [rax+0x78]
    0x216186a: test   rax,rax
    0x216186d: je     2161891
    0x216186f: mov    rax,QWORD PTR [rbx]
    0x2161872: mov    rdi,rbx
    0x2161875: mov    rsi,rbp
    0x2161878: call   QWORD PTR [rax+0x78]
    0x216187b: lea    rdi,[rsp+0x30]
    0x2161880: mov    rsi,rax
    0x2161883: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2161888: mov    rax,QWORD PTR [rsp+0x30]
    0x216188d: mov    QWORD PTR [rbp+0x0],rax
    0x2161891: add    rsp,0xd8
    0x2161898: pop    rbx
    0x2161899: pop    r12
    0x216189b: pop    r13
    0x216189d: pop    r14
    0x216189f: pop    r15
    0x21618a1: pop    rbp
    0x21618a2: ret
    0x21618a3: mov    rbx,rax
    0x21618a6: lea    rdi,[rsp+0xa0]
    0x21618ae: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21618b3: mov    rdi,rbx
    0x21618b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2161420);
}

// XP2 pending 0x21674e0
void OperationTeam::SetRallyPoint(const GameCore::PlotCoord & rally) {
    /* XP2 assembly
    0x21674e0: mov    rax,QWORD PTR [rsi]
    0x21674e3: mov    QWORD PTR [rdi+0xe8],rax
    0x21674ea: ret
    */
    xp2::unimplemented(0x21674e0);
}

// XP2 pending 0x21674f0
void OperationTeam::SetTargetPoint(const GameCore::PlotCoord & target) {
    /* XP2 assembly
    0x21674f0: mov    rax,QWORD PTR [rsi]
    0x21674f3: mov    QWORD PTR [rdi+0xf0],rax
    0x21674fa: ret
    */
    xp2::unimplemented(0x21674f0);
}

// XP2 pending 0x2167510
bool OperationTeam::MeetsMinimumRequirements() const {
    /* XP2 assembly
    0x2167510: mov    al,BYTE PTR [rdi+0x10]
    0x2167513: ret
    */
    xp2::unimplemented(0x2167510);
}

// XP2 pending 0x21676d0
OperationTeam::OperationTeam(const GameCore::AI::Operation::OperationTeam &) {
    /* XP2 assembly
    0x21676d0: push   rbp
    0x21676d1: push   r15
    0x21676d3: push   r14
    0x21676d5: push   r13
    0x21676d7: push   r12
    0x21676d9: push   rbx
    0x21676da: sub    rsp,0x18
    0x21676de: mov    r13,rsi
    0x21676e1: mov    rbx,rdi
    0x21676e4: mov    rax,QWORD PTR [r13+0x10]
    0x21676e8: mov    QWORD PTR [rbx+0x10],rax
    0x21676ec: movups xmm0,XMMWORD PTR [r13+0x0]
    0x21676f1: movups XMMWORD PTR [rbx],xmm0
    0x21676f4: lea    rdi,[rbx+0x18]
    0x21676f8: lea    rsi,[r13+0x18]
    0x21676fc: mov    QWORD PTR [rsp+0x10],rdi
    0x2167701: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2167706: lea    r14,[rbx+0x30]
    0x216770a: lea    rsi,[r13+0x30]
    0x216770e: mov    rdi,r14
    0x2167711: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2167716: lea    rbp,[rbx+0x48]
    0x216771a: lea    rsi,[r13+0x48]
    0x216771e: mov    rdi,rbp
    0x2167721: mov    QWORD PTR [rsp+0x8],r14
    0x2167726: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216772b: mov    QWORD PTR [rsp],rbp
    0x216772f: lea    rbp,[rbx+0x60]
    0x2167733: lea    rsi,[r13+0x60]
    0x2167737: mov    rdi,rbp
    0x216773a: call   1e476d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216773f: lea    r14,[rbx+0x78]
    0x2167743: lea    rsi,[r13+0x78]
    0x2167747: mov    rdi,r14
    0x216774a: call   1ef60e0 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216774f: mov    eax,DWORD PTR [r13+0x98]
    0x2167756: mov    DWORD PTR [rbx+0x98],eax
    0x216775c: mov    rax,QWORD PTR [r13+0x90]
    0x2167763: mov    QWORD PTR [rbx+0x90],rax
    0x216776a: lea    r15,[rbx+0xa0]
    0x2167771: lea    rsi,[r13+0xa0]
    0x2167778: mov    rdi,r15
    0x216777b: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2167780: lea    r12,[rbx+0xb8]
    0x2167787: lea    rsi,[r13+0xb8]
    0x216778e: mov    rdi,r12
    0x2167791: call   1e35e20 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2167796: lea    rdi,[rbx+0xd0]
    0x216779d: lea    rsi,[r13+0xd0]
    0x21677a4: call   1e1ba10 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21677a9: add    r13,0xe8
    0x21677b0: add    rbx,0xe8
    0x21677b7: mov    ebp,0x6
    0x21677bc: nop    DWORD PTR [rax+0x0]
    0x21677c0: mov    rdi,rbx
    0x21677c3: mov    rsi,r13
    0x21677c6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21677cb: add    r13,0x8
    0x21677cf: add    rbx,0x8
    0x21677d3: add    rbp,0xffffffffffffffff
    0x21677d7: jne    21677c0
    0x21677d9: add    rsp,0x18
    0x21677dd: pop    rbx
    0x21677de: pop    r12
    0x21677e0: pop    r13
    0x21677e2: pop    r14
    0x21677e4: pop    r15
    0x21677e6: pop    rbp
    0x21677e7: ret
    0x21677e8: mov    rbx,rax
    0x21677eb: mov    rdi,r12
    0x21677ee: call   1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21677f3: jmp    21677f8
    0x21677f5: mov    rbx,rax
    0x21677f8: mov    rdi,r15
    0x21677fb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2167800: jmp    2167805
    0x2167802: mov    rbx,rax
    0x2167805: mov    rdi,r14
    0x2167808: call   1e67340 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216780d: jmp    2167812
    0x216780f: mov    rbx,rax
    0x2167812: mov    rdi,rbp
    0x2167815: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216781a: jmp    216781f
    0x216781c: mov    rbx,rax
    0x216781f: mov    rdi,QWORD PTR [rsp]
    0x2167823: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2167828: mov    rdi,QWORD PTR [rsp+0x8]
    0x216782d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2167832: mov    rdi,QWORD PTR [rsp+0x10]
    0x2167837: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216783c: mov    rdi,rbx
    0x216783f: call   1f76d40 <_Unwind_Resume@plt>
    0x2167844: mov    rbx,rax
    0x2167847: jmp    2167828
    0x2167849: mov    rbx,rax
    0x216784c: jmp    2167832
    */
    xp2::unimplemented(0x21676d0);
}

// XP2 pending 0x26d7660
xp2::Type<"GameCore::AI::Operation::OperationTeam::iterator"> OperationTeam::begin() {
    /* XP2 assembly
    0x26d7660: add    rdi,0x18
    0x26d7664: jmp    1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x26d7660);
}

// XP2 pending 0x26d7670
xp2::Type<"GameCore::AI::Operation::OperationTeam::iterator"> OperationTeam::end() {
    /* XP2 assembly
    0x26d7670: add    rdi,0x18
    0x26d7674: jmp    1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x26d7670);
}

// XP2 pending 0x26d8160
void OperationTeam::AddEndangeredUnit(GameCore::IDType unitId) {
    /* XP2 assembly
    0x26d8160: push   rax
    0x26d8161: mov    DWORD PTR [rsp+0x4],esi
    0x26d8165: add    rdi,0xa0
    0x26d816c: lea    rsi,[rsp+0x4]
    0x26d8171: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d8176: pop    rax
    0x26d8177: ret
    */
    xp2::unimplemented(0x26d8160);
}

// XP2 pending 0x26f4a60
bool OperationTeam::HasEnemiesInArea() const {
    /* XP2 assembly
    0x26f4a60: mov    al,BYTE PTR [rdi+0x90]
    0x26f4a66: ret
    */
    xp2::unimplemented(0x26f4a60);
}

// XP2 pending 0x26f4a70
const GameCore::IdList & OperationTeam::GetNewUnits() const {
    /* XP2 assembly
    0x26f4a70: lea    rax,[rdi+0x48]
    0x26f4a74: ret
    */
    xp2::unimplemented(0x26f4a70);
}

// XP2 pending 0x26f4a80
unsigned int OperationTeam::size() const {
    /* XP2 assembly
    0x26f4a80: add    rdi,0x18
    0x26f4a84: jmp    1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x26f4a80);
}

// XP2 pending 0x26f4aa0
const GameCore::IdList & OperationTeam::GetEndangeredMembers() const {
    /* XP2 assembly
    0x26f4aa0: lea    rax,[rdi+0xa0]
    0x26f4aa7: ret
    */
    xp2::unimplemented(0x26f4aa0);
}

// XP2 pending 0x26f4ab0
int OperationTeam::GetStrengthAdvantage() const {
    /* XP2 assembly
    0x26f4ab0: mov    eax,DWORD PTR [rdi+0x98]
    0x26f4ab6: sub    eax,DWORD PTR [rdi+0x94]
    0x26f4abc: ret
    */
    xp2::unimplemented(0x26f4ab0);
}

// XP2 pending 0x2702c40
bool OperationTeam::HasUnitList(unsigned int list) const {
    /* XP2 assembly
    0x2702c40: push   rbx
    0x2702c41: mov    ebx,esi
    0x2702c43: add    rdi,0x78
    0x2702c47: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2702c4c: cmp    eax,ebx
    0x2702c4e: seta   al
    0x2702c51: pop    rbx
    0x2702c52: ret
    */
    xp2::unimplemented(0x2702c40);
}

// XP2 pending 0x2702cb0
bool OperationTeam::HasUnitListLocation(unsigned int list) const {
    /* XP2 assembly
    0x2702cb0: push   rbx
    0x2702cb1: mov    ebx,esi
    0x2702cb3: add    rdi,0x60
    0x2702cb7: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2702cbc: cmp    eax,ebx
    0x2702cbe: seta   al
    0x2702cc1: pop    rbx
    0x2702cc2: ret
    */
    xp2::unimplemented(0x2702cb0);
}

// XP2 pending 0x2166c80
OperationTeam::FormationPairs::FormationPairs() {
    /* XP2 assembly
    0x2166c80: add    rdi,0x8
    0x2166c84: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x2166c80);
}

// XP2 pending 0x2168240
OperationTeam::FormationPairs::FormationPairs(const OperationTeam::FormationPairs &) {
    /* XP2 assembly
    0x2168240: mov    rax,QWORD PTR [rsi]
    0x2168243: mov    QWORD PTR [rdi],rax
    0x2168246: add    rdi,0x8
    0x216824a: add    rsi,0x8
    0x216824e: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x2168240);
}

// XP2 pending 0x21682e0
OperationTeam::FormationPairs::FormationPairs(OperationTeam::FormationPairs &&) {
    /* XP2 assembly
    0x21682e0: mov    rax,QWORD PTR [rsi]
    0x21682e3: mov    QWORD PTR [rdi],rax
    0x21682e6: add    rdi,0x8
    0x21682ea: add    rsi,0x8
    0x21682ee: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x21682e0);
}

} // namespace xp2::GameCore::AI::Operation

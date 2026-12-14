#include "xp2/GameEffects/Requirements/TeamDiplomaticVictory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f3e40
const char * TeamDiplomaticVictory::GetTypeName() {
    /* XP2 assembly
    0x23f3e40: lea    rax,[rip+0xab17b9]        # 2ea5600 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfed0>
    0x23f3e47: ret
    */
    xp2::unimplemented(0x23f3e40);
}

// XP2 pending 0x23f3e50
void TeamDiplomaticVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3e50: push   rbx
    0x23f3e51: mov    rbx,rdi
    0x23f3e54: lea    rsi,[rip+0xab17c9]        # 2ea5624 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfef4>
    0x23f3e5b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23f3e60: lea    rsi,[rip+0xab17d3]        # 2ea563a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xff0a>
    0x23f3e67: mov    rdi,rbx
    0x23f3e6a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23f3e6f: mov    rdi,rbx
    0x23f3e72: pop    rbx
    0x23f3e73: jmp    1f26be0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ITeamInterface>()@plt>
    */
    xp2::unimplemented(0x23f3e50);
}

// XP2 pending 0x23f40d0
TeamDiplomaticVictory::~TeamDiplomaticVictory() {
    /* XP2 assembly
    0x23f40d0: push   rbx
    0x23f40d1: mov    rbx,rdi
    0x23f40d4: call   1e3dfa0 <GameEffects::Requirements::TeamDiplomaticVictory::~TeamDiplomaticVictory()@plt>
    0x23f40d9: mov    rdi,rbx
    0x23f40dc: pop    rbx
    0x23f40dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f40d0);
}

// XP2 pending 0x23f4230
void TeamDiplomaticVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23f4230: push   rbp
    0x23f4231: push   r15
    0x23f4233: push   r14
    0x23f4235: push   r13
    0x23f4237: push   r12
    0x23f4239: push   rbx
    0x23f423a: sub    rsp,0x18
    0x23f423e: mov    r15,rsi
    0x23f4241: mov    rbx,rdi
    0x23f4244: cmp    DWORD PTR [rbx+0x88],0xffffffff
    0x23f424b: je     23f435e
    0x23f4251: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23f4256: mov    esi,DWORD PTR [rbx+0x88]
    0x23f425c: mov    rdi,rax
    0x23f425f: call   1f9fe70 <GameCore::Player::Manager::GetTeamPlayers(GameCore::TeamTypes) const@plt>
    0x23f4264: mov    rbx,rax
    0x23f4267: test   rbx,rbx
    0x23f426a: je     23f435e
    0x23f4270: mov    DWORD PTR [rsp+0x4],0x0
    0x23f4278: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23f427d: mov    rdi,rax
    0x23f4280: call   1e364d0 <GameCore::Game::Instance::GetParameters()@plt>
    0x23f4285: mov    rdi,rax
    0x23f4288: call   1f3d8b0 <GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const@plt>
    0x23f428d: mov    DWORD PTR [rsp+0x8],eax
    0x23f4291: mov    rdi,rbx
    0x23f4294: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23f4299: mov    rbp,rax
    0x23f429c: mov    rdi,rbx
    0x23f429f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23f42a4: mov    rbx,rax
    0x23f42a7: cmp    rbp,rbx
    0x23f42aa: je     23f4314
    0x23f42ac: lea    r12,[rsp+0x10]
    0x23f42b1: lea    r13,[rsp+0x4]
    0x23f42b6: lea    r14,[rsp+0xc]
    0x23f42bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x23f42c0: mov    rdi,QWORD PTR [rbp+0x0]
    0x23f42c4: test   rdi,rdi
    0x23f42c7: je     23f430b
    0x23f42c9: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x23f42ce: test   al,al
    0x23f42d0: je     23f430b
    0x23f42d2: mov    rdi,QWORD PTR [rbp+0x0]
    0x23f42d6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23f42db: mov    rdi,rax
    0x23f42de: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x23f42e3: mov    rdi,r12
    0x23f42e6: mov    rsi,rax
    0x23f42e9: call   1e59960 <TrackedValue::Value() const@plt>
    0x23f42ee: mov    rdi,r12
    0x23f42f1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23f42f6: mov    DWORD PTR [rsp+0xc],eax
    0x23f42fa: mov    rdi,r13
    0x23f42fd: mov    rsi,r14
    0x23f4300: call   1f3f3a0 <int const& Platform::Max<int>(int const&, int const&)@plt>
    0x23f4305: mov    eax,DWORD PTR [rax]
    0x23f4307: mov    DWORD PTR [rsp+0x4],eax
    0x23f430b: add    rbp,0x8
    0x23f430f: cmp    rbx,rbp
    0x23f4312: jne    23f42c0
    0x23f4314: mov    esi,DWORD PTR [rsp+0x4]
    0x23f4318: mov    rdi,r15
    0x23f431b: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23f4320: mov    rdi,r15
    0x23f4323: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23f4328: lea    rdx,[rip+0xab1380]        # 2ea56af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xff7f>
    0x23f432f: mov    rdi,r15
    0x23f4332: mov    esi,eax
    0x23f4334: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23f4339: mov    rdi,r15
    0x23f433c: mov    esi,DWORD PTR [rsp+0x8]
    0x23f4340: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23f4345: mov    rdi,r15
    0x23f4348: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23f434d: lea    rdx,[rip+0xab136f]        # 2ea56c3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xff93>
    0x23f4354: mov    rdi,r15
    0x23f4357: mov    esi,eax
    0x23f4359: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23f435e: add    rsp,0x18
    0x23f4362: pop    rbx
    0x23f4363: pop    r12
    0x23f4365: pop    r13
    0x23f4367: pop    r14
    0x23f4369: pop    r15
    0x23f436b: pop    rbp
    0x23f436c: ret
    */
    xp2::unimplemented(0x23f4230);
}

} // namespace xp2::GameEffects::Requirements

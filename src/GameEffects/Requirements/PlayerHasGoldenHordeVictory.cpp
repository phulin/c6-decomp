#include "GameEffects/Requirements/PlayerHasGoldenHordeVictory.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25248b0
PlayerHasGoldenHordeVictory::PlayerHasGoldenHordeVictory(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2381f90
void PlayerHasGoldenHordeVictory::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2381fa0
void PlayerHasGoldenHordeVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2381fa0: push   rbp
    0x2381fa1: push   r15
    0x2381fa3: push   r14
    0x2381fa5: push   r13
    0x2381fa7: push   r12
    0x2381fa9: push   rbx
    0x2381faa: sub    rsp,0xa8
    0x2381fb1: mov    r15,rsi
    0x2381fb4: mov    r13,rdi
    0x2381fb7: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2381fbc: mov    rdi,QWORD PTR [rax]
    0x2381fbf: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2381fc4: mov    rbx,rax
    0x2381fc7: test   rbx,rbx
    0x2381fca: je     238228f
    0x2381fd0: mov    rdi,r13
    0x2381fd3: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2381fd8: mov    r14,rax
    0x2381fdb: mov    rdi,QWORD PTR [r14]
    0x2381fde: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2381fe3: mov    rbp,rax
    0x2381fe6: test   rbp,rbp
    0x2381fe9: jne    2381fff
    0x2381feb: mov    rdi,QWORD PTR [r14]
    0x2381fee: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2381ff3: mov    rbp,rax
    0x2381ff6: test   rbp,rbp
    0x2381ff9: je     238228f
    0x2381fff: mov    rax,QWORD PTR [rbp+0x0]
    0x2382003: mov    rdi,rbp
    0x2382006: call   QWORD PTR [rax+0x10]
    0x2382009: mov    r14d,eax
    0x238200c: mov    rax,QWORD PTR [rbx]
    0x238200f: mov    rdi,rbx
    0x2382012: call   QWORD PTR [rax+0x8]
    0x2382015: mov    r12,rax
    0x2382018: test   r12,r12
    0x238201b: je     238228f
    0x2382021: mov    rax,QWORD PTR [rbp+0x0]
    0x2382025: mov    rdi,rbp
    0x2382028: call   QWORD PTR [rax]
    0x238202a: mov    rbx,rax
    0x238202d: test   rbx,rbx
    0x2382030: je     23820b7
    0x2382036: mov    rdi,rbx
    0x2382039: call   1f07490 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledNum(GameCore::Player::Instance const*)@plt>
    0x238203e: mov    rdi,r15
    0x2382041: mov    esi,eax
    0x2382043: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2382048: mov    rdi,r15
    0x238204b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2382050: lea    rdx,[rip+0xb1a703]        # 2e9c75a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x702a>
    0x2382057: mov    rdi,r15
    0x238205a: mov    esi,eax
    0x238205c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2382061: mov    rdi,rbx
    0x2382064: call   1ed2360 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedNum(GameCore::Player::Instance const*)@plt>
    0x2382069: mov    rdi,r15
    0x238206c: mov    esi,eax
    0x238206e: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2382073: mov    rdi,r15
    0x2382076: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238207b: lea    rdx,[rip+0xb1a6e4]        # 2e9c766 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7036>
    0x2382082: mov    rdi,r15
    0x2382085: mov    esi,eax
    0x2382087: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238208c: mov    rdi,rbx
    0x238208f: call   1eb9a50 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementNum(GameCore::Player::Instance const*)@plt>
    0x2382094: mov    rdi,r15
    0x2382097: mov    esi,eax
    0x2382099: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238209e: mov    rdi,r15
    0x23820a1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23820a6: lea    rdx,[rip+0xb1a6c3]        # 2e9c770 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7040>
    0x23820ad: mov    rdi,r15
    0x23820b0: mov    esi,eax
    0x23820b2: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23820b7: mov    rdi,r12
    0x23820ba: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x23820bf: mov    rdi,rax
    0x23820c2: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23820c7: mov    rbx,rax
    0x23820ca: xorps  xmm0,xmm0
    0x23820cd: movaps XMMWORD PTR [rsp],xmm0
    0x23820d1: mov    QWORD PTR [rsp+0x10],0x0
    0x23820da: mov    rsi,QWORD PTR [rip+0x1788147]        # 3b0a228 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledScore(GameCore::Player::Instance const*)+0x1787e68>
    0x23820e1: lea    rdi,[rsp+0x90]
    0x23820e9: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x23820ee: lea    rsi,[rip+0xb1a689]        # 2e9c77e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x704e>
    0x23820f5: lea    r9,[rsp+0x90]
    0x23820fd: mov    rdi,r13
    0x2382100: mov    edx,r14d
    0x2382103: mov    rcx,r15
    0x2382106: mov    r8,rbx
    0x2382109: call   1effe40 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::AddStatusIcon(char const*, GameCore::PlayerTypes, Localization::String&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238210e: mov    rsi,QWORD PTR [rip+0x1785cc3]        # 3b07dd8 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedScore(GameCore::Player::Instance const*)+0x1785a08>
    0x2382115: lea    rdi,[rsp+0x78]
    0x238211a: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238211f: lea    rsi,[rip+0xb1a668]        # 2e9c78e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x705e>
    0x2382126: lea    r9,[rsp+0x78]
    0x238212b: mov    rdi,r13
    0x238212e: mov    edx,r14d
    0x2382131: mov    rcx,r15
    0x2382134: mov    r8,rbx
    0x2382137: call   1effe40 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::AddStatusIcon(char const*, GameCore::PlayerTypes, Localization::String&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238213c: mov    rsi,QWORD PTR [rip+0x1787c55]        # 3b09d98 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementScore(GameCore::Player::Instance const*)+0x17879b8>
    0x2382143: lea    rdi,[rsp+0x60]
    0x2382148: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238214d: lea    rsi,[rip+0xb1a648]        # 2e9c79c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x706c>
    0x2382154: lea    r9,[rsp+0x60]
    0x2382159: mov    rdi,r13
    0x238215c: mov    edx,r14d
    0x238215f: mov    rcx,r15
    0x2382162: mov    r8,rbx
    0x2382165: call   1effe40 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::AddStatusIcon(char const*, GameCore::PlayerTypes, Localization::String&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238216a: mov    rsi,QWORD PTR [rip+0x17880b7]        # 3b0a228 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledScore(GameCore::Player::Instance const*)+0x1787e68>
    0x2382171: lea    rdi,[rsp+0x48]
    0x2382176: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238217b: mov    rsi,rsp
    0x238217e: lea    rcx,[rsp+0x48]
    0x2382183: mov    rdi,r13
    0x2382186: mov    rdx,rbx
    0x2382189: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238218e: mov    rsi,QWORD PTR [rip+0x1785c43]        # 3b07dd8 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedScore(GameCore::Player::Instance const*)+0x1785a08>
    0x2382195: lea    rdi,[rsp+0x30]
    0x238219a: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238219f: mov    rsi,rsp
    0x23821a2: lea    rcx,[rsp+0x30]
    0x23821a7: mov    rdi,r13
    0x23821aa: mov    rdx,rbx
    0x23821ad: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x23821b2: mov    rsi,QWORD PTR [rip+0x1787bdf]        # 3b09d98 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementScore(GameCore::Player::Instance const*)+0x17879b8>
    0x23821b9: lea    rdi,[rsp+0x18]
    0x23821be: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x23821c3: mov    rsi,rsp
    0x23821c6: lea    rcx,[rsp+0x18]
    0x23821cb: mov    rdi,r13
    0x23821ce: mov    rdx,rbx
    0x23821d1: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x23821d6: mov    rbp,QWORD PTR [rsp]
    0x23821da: xor    ebx,ebx
    0x23821dc: cmp    rbp,QWORD PTR [rsp+0x8]
    0x23821e1: jne    23821fb
    0x23821e3: jmp    238220c
    0x23821e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23821f0: add    rbp,0x10
    0x23821f4: cmp    rbp,QWORD PTR [rsp+0x8]
    0x23821f9: je     238220c
    0x23821fb: mov    rdi,QWORD PTR [rbp+0x0]
    0x23821ff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2382204: cmp    eax,r14d
    0x2382207: jne    23821f0
    0x2382209: mov    ebx,DWORD PTR [rbp+0x8]
    0x238220c: mov    rdi,r15
    0x238220f: mov    esi,ebx
    0x2382211: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2382216: mov    rdi,r15
    0x2382219: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238221e: lea    rdx,[rip+0xbe58a8]        # 2f67acd <Serialization::CurrentVersion+0x201>
    0x2382225: mov    rdi,r15
    0x2382228: mov    esi,eax
    0x238222a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238222f: mov    rsi,rsp
    0x2382232: call   1ebee60 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2382237: mov    rsi,rsp
    0x238223a: mov    edx,r14d
    0x238223d: call   1ea78e0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x2382242: xor    edi,edi
    0x2382244: test   al,al
    0x2382246: je     238225e
    0x2382248: mov    rax,QWORD PTR [rsp+0x8]
    0x238224d: sub    rax,QWORD PTR [rsp]
    0x2382251: xor    edi,edi
    0x2382253: cmp    rax,0x10
    0x2382257: sete   dil
    0x238225b: add    edi,0x1
    0x238225e: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2382263: mov    rdi,r15
    0x2382266: mov    rsi,rax
    0x2382269: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x238226e: mov    rdi,r15
    0x2382271: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2382276: lea    rdx,[rip+0xb1a52e]        # 2e9c7ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x707b>
    0x238227d: mov    rdi,r15
    0x2382280: mov    esi,eax
    0x2382282: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2382287: mov    rdi,rsp
    0x238228a: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x238228f: add    rsp,0xa8
    0x2382296: pop    rbx
    0x2382297: pop    r12
    0x2382299: pop    r13
    0x238229b: pop    r14
    0x238229d: pop    r15
    0x238229f: pop    rbp
    0x23822a0: ret
    0x23822a1: jmp    23822a9
    0x23822a3: jmp    23822a9
    0x23822a5: jmp    23822a9
    0x23822a7: jmp    23822a9
    0x23822a9: mov    rbx,rax
    0x23822ac: mov    rdi,rsp
    0x23822af: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23822b4: mov    rdi,rbx
    0x23822b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2381fa0);
}

// Linux XP2 RVA 0x23822c0
int PlayerHasGoldenHordeVictory::GetBarbariansKilledNum(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.Stats(player).GetBarbariansKilled();
}

// Linux XP2 RVA 0x23822d0
int PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedNum(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.Stats(player).GetBarbarianCampsCleared();
}

// Linux XP2 RVA 0x23822e0
int PlayerHasGoldenHordeVictory::GetUnpillagedImprovementNum(const Simulation::Requirements::ScenarioBindings& data, int player) {
    const auto* builder = data.world.transfers.improvements;
    if (!builder) throw std::logic_error("missing improvements manager");
    const auto it = builder->players.find(player);
    const std::span<const int> plots = it == builder->players.end()
        ? std::span<const int>{} : it->second.improved;
    return data.Stats(player).GetNumUnpillagedImprovements(builder->yields, plots);
}

// XP2 pending 0x23822f0
void PlayerHasGoldenHordeVictory::AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetHordeScoreFunction scoringFunction) const {
    /* XP2 assembly
    0x23822f0: push   rbp
    0x23822f1: push   r15
    0x23822f3: push   r14
    0x23822f5: push   r12
    0x23822f7: push   rbx
    0x23822f8: sub    rsp,0x30
    0x23822fc: mov    rbp,r8
    0x23822ff: mov    r12,rcx
    0x2382302: mov    r15d,edx
    0x2382305: mov    r14,rsi
    0x2382308: mov    rbx,rdi
    0x238230b: xorps  xmm0,xmm0
    0x238230e: movaps XMMWORD PTR [rsp],xmm0
    0x2382312: mov    QWORD PTR [rsp+0x10],0x0
    0x238231b: lea    rdi,[rsp+0x18]
    0x2382320: mov    rsi,r9
    0x2382323: call   1f187c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int> const&)@plt>
    0x2382328: mov    rsi,rsp
    0x238232b: lea    rcx,[rsp+0x18]
    0x2382330: mov    rdi,rbx
    0x2382333: mov    rdx,rbp
    0x2382336: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238233b: mov    rsi,rsp
    0x238233e: call   1ebee60 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2382343: mov    rsi,rsp
    0x2382346: mov    edx,r15d
    0x2382349: call   1ea78e0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x238234e: xor    edi,edi
    0x2382350: test   al,al
    0x2382352: je     238236a
    0x2382354: mov    rax,QWORD PTR [rsp+0x8]
    0x2382359: sub    rax,QWORD PTR [rsp]
    0x238235d: xor    edi,edi
    0x238235f: cmp    rax,0x10
    0x2382363: sete   dil
    0x2382367: add    edi,0x1
    0x238236a: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238236f: mov    rdi,r12
    0x2382372: mov    rsi,rax
    0x2382375: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x238237a: mov    rdi,r12
    0x238237d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2382382: mov    rdi,r12
    0x2382385: mov    esi,eax
    0x2382387: mov    rdx,r14
    0x238238a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238238f: mov    rdi,rsp
    0x2382392: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2382397: add    rsp,0x30
    0x238239b: pop    rbx
    0x238239c: pop    r12
    0x238239e: pop    r14
    0x23823a0: pop    r15
    0x23823a2: pop    rbp
    0x23823a3: ret
    0x23823a4: jmp    23823a6
    0x23823a6: mov    rbx,rax
    0x23823a9: mov    rdi,rsp
    0x23823ac: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23823b1: mov    rdi,rbx
    0x23823b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23822f0);
}

// Linux XP2 RVA 0x23823c0
int PlayerHasGoldenHordeVictory::GetBarbariansKilledScore(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return GetBarbariansKilledNum(data, player);
}

// Linux XP2 RVA 0x23823d0
int PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedScore(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return static_cast<int>(3u * GetBarbariansCampsClearedNum(data, player));
}

// Linux XP2 RVA 0x23823e0
int PlayerHasGoldenHordeVictory::GetUnpillagedImprovementScore(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return static_cast<int>(5u * GetUnpillagedImprovementNum(data, player));
}

// Linux XP2 RVA 0x23823f0
void PlayerHasGoldenHordeVictory::CalculatePoints(Simulation::Requirements::PlayerStandings& points,
    std::span<const int> players, Simulation::Requirements::PlayerMetric metric) const {
    const auto scores = Measure(data_, players, metric);
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x23824e0
void PlayerHasGoldenHordeVictory::FilterByHighestScore(Simulation::Requirements::PlayerStandings& scores) const {
    KeepLeaders(scores);
}

// Linux XP2 RVA 0x2382580
bool PlayerHasGoldenHordeVictory::ContainsPlayer(const Simulation::Requirements::PlayerStandings& scores, int player) const {
    return Includes(scores, player);
}

// Linux XP2 RVA 0x23825d0
bool PlayerHasGoldenHordeVictory::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.turn_started.Subscribe(
        // Linux XP2 RVA 0x2402400
        [this](std::uint32_t) { OnGameTurnStarted(); });
    return true;
}

// Linux XP2 RVA 0x2382680
// Linux XP2 RVA 0x23826e0
PlayerHasGoldenHordeVictory::~PlayerHasGoldenHordeVictory() { Disconnect(handles_); }

// Linux XP2 RVA 0x2382700
GameEffects::RequirementState PlayerHasGoldenHordeVictory::Test() {
    if (!data_.IsGame(GetContext())) return GameEffects::RequirementState::NotMet;
    const auto owner = data_.Player(GetSubject());
    if (!owner) return GameEffects::RequirementState::NotMet;
    const auto& majors = data_.world.game.GetAliveMajors();
    if (std::ranges::find(majors, *owner) == majors.end()) return GameEffects::RequirementState::NotMet;
    Simulation::Requirements::PlayerStandings points;
    CalculatePoints(points, majors, GetBarbariansKilledScore);
    CalculatePoints(points, majors, GetBarbariansCampsClearedScore);
    CalculatePoints(points, majors, GetUnpillagedImprovementScore);
    FilterByHighestScore(points);
    if (!ContainsPlayer(points, *owner)) return GameEffects::RequirementState::NotMet;
    if (points.size() == 1) return GameEffects::RequirementState::Met;
    std::vector<int> tied;
    for (auto row : points) tied.push_back(row.player);
    Simulation::Requirements::PlayerStandings scores;
    CalculatePoints(scores, tied, GetPlayerScore);
    // XP2 does not filter the second vector before the ID comparison.
    return ContainsPlayer(scores, *owner) && LowestId(scores) == *owner ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2382a50
int PlayerHasGoldenHordeVictory::GetPlayerScore(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.world.GetScore(player);
}

// Linux XP2 RVA 0x2382a60
void PlayerHasGoldenHordeVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2382b00
void PlayerHasGoldenHordeVictory::AwardPoints(Simulation::Requirements::PlayerStandings& points,
    const Simulation::Requirements::PlayerStandings& scores) const {
    Accumulate(points, scores);
}

} // namespace GameEffects::Requirements

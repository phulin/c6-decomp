#include "Simulation/Score/Player.hpp"
#include "GameEffects/Requirements/TeamHasAncientRivalsVictory.hpp"
#include "GameCore/City/Founding.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Requirements/Victory/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2550f80
TeamHasAncientRivalsVictory::TeamHasAncientRivalsVictory(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x23922b0
void TeamHasAncientRivalsVictory::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23922c0
void TeamHasAncientRivalsVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23922c0: push   rbp
    0x23922c1: push   r15
    0x23922c3: push   r14
    0x23922c5: push   r13
    0x23922c7: push   r12
    0x23922c9: push   rbx
    0x23922ca: sub    rsp,0x268
    0x23922d1: mov    r13,rsi
    0x23922d4: mov    rbp,rdi
    0x23922d7: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23922dc: mov    rdi,QWORD PTR [rax]
    0x23922df: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x23922e4: mov    rbx,rax
    0x23922e7: test   rbx,rbx
    0x23922ea: je     23926ee
    0x23922f0: mov    rdi,rbp
    0x23922f3: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23922f8: mov    rdi,QWORD PTR [rax]
    0x23922fb: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2392300: mov    rbp,rax
    0x2392303: test   rbp,rbp
    0x2392306: je     23926ee
    0x239230c: mov    rax,QWORD PTR [rbx]
    0x239230f: mov    rdi,rbx
    0x2392312: call   QWORD PTR [rax+0x8]
    0x2392315: mov    r15,rax
    0x2392318: test   r15,r15
    0x239231b: je     23926ee
    0x2392321: mov    rax,QWORD PTR [rbp+0x0]
    0x2392325: mov    rdi,rbp
    0x2392328: call   QWORD PTR [rax+0x8]
    0x239232b: mov    r12,rax
    0x239232e: mov    rax,QWORD PTR [rbp+0x0]
    0x2392332: mov    rdi,rbp
    0x2392335: call   QWORD PTR [rax]
    0x2392337: mov    r14d,eax
    0x239233a: mov    rsi,QWORD PTR [rip+0x1779dd7]        # 3b0c118 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance*)+0x1779868>
    0x2392341: lea    rbx,[rsp+0x230]
    0x2392349: mov    rdi,rbx
    0x239234c: call   1f8a060 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance*), void>(int (*)(GameCore::Player::Instance*))@plt>
    0x2392351: mov    rdi,r12
    0x2392354: mov    rsi,rbx
    0x2392357: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x239235c: mov    ebx,eax
    0x239235e: lea    rdi,[rsp+0x230]
    0x2392366: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239236b: mov    rdi,r13
    0x239236e: mov    esi,ebx
    0x2392370: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2392375: mov    rdi,r13
    0x2392378: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x239237d: lea    rdx,[rip+0xb0b0b1]        # 2e9d435 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d05>
    0x2392384: mov    rdi,r13
    0x2392387: mov    esi,eax
    0x2392389: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x239238e: mov    rsi,QWORD PTR [rip+0x1784deb]        # 3b17180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumTilesPillaged(GameCore::Player::Instance const*)+0x17848c0>
    0x2392395: lea    rbx,[rsp+0x200]
    0x239239d: mov    rdi,rbx
    0x23923a0: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x23923a5: mov    rdi,r12
    0x23923a8: mov    rsi,rbx
    0x23923ab: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x23923b0: mov    ebx,eax
    0x23923b2: lea    rdi,[rsp+0x200]
    0x23923ba: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23923bf: mov    rdi,r13
    0x23923c2: mov    esi,ebx
    0x23923c4: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23923c9: mov    rdi,r13
    0x23923cc: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23923d1: lea    rdx,[rip+0xbd55f4]        # 2f679cc <Serialization::CurrentVersion+0x100>
    0x23923d8: mov    rdi,r13
    0x23923db: mov    esi,eax
    0x23923dd: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23923e2: mov    rsi,QWORD PTR [rip+0x1780d97]        # 3b13180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumCivicsCompleted(GameCore::Player::Instance const*)+0x17808b0>
    0x23923e9: lea    rbx,[rsp+0x1d0]
    0x23923f1: mov    rdi,rbx
    0x23923f4: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x23923f9: mov    rdi,r12
    0x23923fc: mov    rsi,rbx
    0x23923ff: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392404: mov    ebx,eax
    0x2392406: lea    rdi,[rsp+0x1d0]
    0x239240e: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392413: mov    rdi,r13
    0x2392416: mov    esi,ebx
    0x2392418: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x239241d: mov    rdi,r13
    0x2392420: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2392425: lea    rdx,[rip+0xb7fd82]        # 2f121ae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xce>
    0x239242c: mov    rdi,r13
    0x239242f: mov    esi,eax
    0x2392431: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2392436: mov    rsi,QWORD PTR [rip+0x178495b]        # 3b16d98 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumWonders(GameCore::Player::Instance const*)+0x17844a8>
    0x239243d: lea    rbx,[rsp+0x1a0]
    0x2392445: mov    rdi,rbx
    0x2392448: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x239244d: mov    rdi,r12
    0x2392450: mov    rsi,rbx
    0x2392453: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392458: mov    ebx,eax
    0x239245a: lea    rdi,[rsp+0x1a0]
    0x2392462: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392467: mov    rdi,r13
    0x239246a: mov    esi,ebx
    0x239246c: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2392471: mov    rdi,r13
    0x2392474: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2392479: lea    rdx,[rip+0xb0afc3]        # 2e9d443 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d13>
    0x2392480: mov    rdi,r13
    0x2392483: mov    esi,eax
    0x2392485: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x239248a: mov    rdi,r15
    0x239248d: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2392492: mov    rdi,rax
    0x2392495: call   1ea7980 <GameCore::Player::Manager::GetTeamPlayersMap() const@plt>
    0x239249a: mov    rbp,rax
    0x239249d: mov    rsi,QWORD PTR [rip+0x1779c74]        # 3b0c118 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance*)+0x1779868>
    0x23924a4: lea    rbx,[rsp+0x170]
    0x23924ac: mov    rdi,rbx
    0x23924af: call   1f8a060 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance*), void>(int (*)(GameCore::Player::Instance*))@plt>
    0x23924b4: lea    rdi,[rip+0xb0af99]        # 2e9d454 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d24>
    0x23924bb: mov    esi,r14d
    0x23924be: mov    rdx,r13
    0x23924c1: mov    rcx,rbp
    0x23924c4: mov    r8,rbx
    0x23924c7: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x23924cc: lea    rdi,[rsp+0x170]
    0x23924d4: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23924d9: mov    rsi,QWORD PTR [rip+0x1784ca0]        # 3b17180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumTilesPillaged(GameCore::Player::Instance const*)+0x17848c0>
    0x23924e0: lea    rbx,[rsp+0x140]
    0x23924e8: mov    rdi,rbx
    0x23924eb: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x23924f0: lea    rdi,[rip+0xb0af70]        # 2e9d467 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d37>
    0x23924f7: mov    esi,r14d
    0x23924fa: mov    rdx,r13
    0x23924fd: mov    rcx,rbp
    0x2392500: mov    r8,rbx
    0x2392503: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392508: lea    rdi,[rsp+0x140]
    0x2392510: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392515: mov    rsi,QWORD PTR [rip+0x1780c64]        # 3b13180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumCivicsCompleted(GameCore::Player::Instance const*)+0x17808b0>
    0x239251c: lea    rbx,[rsp+0x110]
    0x2392524: mov    rdi,rbx
    0x2392527: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x239252c: lea    rdi,[rip+0xb0af47]        # 2e9d47a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d4a>
    0x2392533: mov    esi,r14d
    0x2392536: mov    rdx,r13
    0x2392539: mov    rcx,rbp
    0x239253c: mov    r8,rbx
    0x239253f: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392544: lea    rdi,[rsp+0x110]
    0x239254c: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392551: mov    rsi,QWORD PTR [rip+0x1784840]        # 3b16d98 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumWonders(GameCore::Player::Instance const*)+0x17844a8>
    0x2392558: lea    rbx,[rsp+0xe0]
    0x2392560: mov    rdi,rbx
    0x2392563: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392568: lea    rdi,[rip+0xb0af1c]        # 2e9d48b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d5b>
    0x239256f: mov    esi,r14d
    0x2392572: mov    rdx,r13
    0x2392575: mov    rcx,rbp
    0x2392578: mov    r8,rbx
    0x239257b: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392580: lea    rdi,[rsp+0xe0]
    0x2392588: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239258d: xorps  xmm0,xmm0
    0x2392590: movaps XMMWORD PTR [rsp],xmm0
    0x2392594: mov    QWORD PTR [rsp+0x10],0x0
    0x239259d: mov    rsi,QWORD PTR [rip+0x1779b74]        # 3b0c118 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance*)+0x1779868>
    0x23925a4: lea    rdi,[rsp+0xb0]
    0x23925ac: call   1f8a060 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance*), void>(int (*)(GameCore::Player::Instance*))@plt>
    0x23925b1: mov    rdi,rsp
    0x23925b4: lea    rdx,[rsp+0xb0]
    0x23925bc: mov    rsi,rbp
    0x23925bf: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x23925c4: lea    rdi,[rsp+0xb0]
    0x23925cc: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23925d1: mov    rsi,QWORD PTR [rip+0x1784ba8]        # 3b17180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumTilesPillaged(GameCore::Player::Instance const*)+0x17848c0>
    0x23925d8: lea    rdi,[rsp+0x80]
    0x23925e0: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x23925e5: mov    rdi,rsp
    0x23925e8: lea    rdx,[rsp+0x80]
    0x23925f0: mov    rsi,rbp
    0x23925f3: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x23925f8: lea    rdi,[rsp+0x80]
    0x2392600: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392605: mov    rsi,QWORD PTR [rip+0x1780b74]        # 3b13180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumCivicsCompleted(GameCore::Player::Instance const*)+0x17808b0>
    0x239260c: lea    rdi,[rsp+0x50]
    0x2392611: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392616: mov    rdi,rsp
    0x2392619: lea    rdx,[rsp+0x50]
    0x239261e: mov    rsi,rbp
    0x2392621: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392626: lea    rdi,[rsp+0x50]
    0x239262b: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392630: mov    rsi,QWORD PTR [rip+0x1784761]        # 3b16d98 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumWonders(GameCore::Player::Instance const*)+0x17844a8>
    0x2392637: lea    rdi,[rsp+0x20]
    0x239263c: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392641: mov    rdi,rsp
    0x2392644: lea    rdx,[rsp+0x20]
    0x2392649: mov    rsi,rbp
    0x239264c: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392651: lea    rdi,[rsp+0x20]
    0x2392656: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239265b: mov    rdi,rsp
    0x239265e: mov    esi,r14d
    0x2392661: call   1f0d110 <GameEffects::Requirements::Victory::GetScoreForTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2392666: xor    esi,esi
    0x2392668: test   eax,eax
    0x239266a: cmovns esi,eax
    0x239266d: mov    rdi,r13
    0x2392670: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2392675: mov    rdi,r13
    0x2392678: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x239267d: lea    rdx,[rip+0xbd5449]        # 2f67acd <Serialization::CurrentVersion+0x201>
    0x2392684: mov    rdi,r13
    0x2392687: mov    esi,eax
    0x2392689: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x239268e: mov    rdi,rsp
    0x2392691: call   1f20890 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x2392696: mov    rdi,rsp
    0x2392699: mov    esi,r14d
    0x239269c: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x23926a1: xor    edi,edi
    0x23926a3: test   al,al
    0x23926a5: je     23926bd
    0x23926a7: mov    rax,QWORD PTR [rsp+0x8]
    0x23926ac: sub    rax,QWORD PTR [rsp]
    0x23926b0: xor    edi,edi
    0x23926b2: cmp    rax,0x10
    0x23926b6: sete   dil
    0x23926ba: add    edi,0x1
    0x23926bd: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x23926c2: mov    rdi,r13
    0x23926c5: mov    rsi,rax
    0x23926c8: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x23926cd: mov    rdi,r13
    0x23926d0: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23926d5: lea    rdx,[rip+0xb0a0cf]        # 2e9c7ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x707b>
    0x23926dc: mov    rdi,r13
    0x23926df: mov    esi,eax
    0x23926e1: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23926e6: mov    rdi,rsp
    0x23926e9: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23926ee: add    rsp,0x268
    0x23926f5: pop    rbx
    0x23926f6: pop    r12
    0x23926f8: pop    r13
    0x23926fa: pop    r14
    0x23926fc: pop    r15
    0x23926fe: pop    rbp
    0x23926ff: ret
    0x2392700: jmp    2392817
    0x2392705: mov    rbx,rax
    0x2392708: lea    rdi,[rsp+0x20]
    0x239270d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392712: jmp    239281a
    0x2392717: mov    rbx,rax
    0x239271a: lea    rdi,[rsp+0x50]
    0x239271f: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392724: jmp    239281a
    0x2392729: mov    rbx,rax
    0x239272c: lea    rdi,[rsp+0x80]
    0x2392734: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392739: jmp    239281a
    0x239273e: mov    rbx,rax
    0x2392741: lea    rdi,[rsp+0xb0]
    0x2392749: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239274e: jmp    239281a
    0x2392753: mov    rbx,rax
    0x2392756: lea    rdi,[rsp+0xe0]
    0x239275e: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392763: mov    rdi,rbx
    0x2392766: call   1f76d40 <_Unwind_Resume@plt>
    0x239276b: mov    rbx,rax
    0x239276e: lea    rdi,[rsp+0x110]
    0x2392776: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239277b: mov    rdi,rbx
    0x239277e: call   1f76d40 <_Unwind_Resume@plt>
    0x2392783: mov    rbx,rax
    0x2392786: lea    rdi,[rsp+0x140]
    0x239278e: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392793: mov    rdi,rbx
    0x2392796: call   1f76d40 <_Unwind_Resume@plt>
    0x239279b: mov    rbx,rax
    0x239279e: lea    rdi,[rsp+0x170]
    0x23927a6: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23927ab: mov    rdi,rbx
    0x23927ae: call   1f76d40 <_Unwind_Resume@plt>
    0x23927b3: mov    rbx,rax
    0x23927b6: lea    rdi,[rsp+0x1a0]
    0x23927be: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23927c3: mov    rdi,rbx
    0x23927c6: call   1f76d40 <_Unwind_Resume@plt>
    0x23927cb: mov    rbx,rax
    0x23927ce: lea    rdi,[rsp+0x1d0]
    0x23927d6: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23927db: mov    rdi,rbx
    0x23927de: call   1f76d40 <_Unwind_Resume@plt>
    0x23927e3: mov    rbx,rax
    0x23927e6: lea    rdi,[rsp+0x200]
    0x23927ee: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23927f3: mov    rdi,rbx
    0x23927f6: call   1f76d40 <_Unwind_Resume@plt>
    0x23927fb: mov    rbx,rax
    0x23927fe: lea    rdi,[rsp+0x230]
    0x2392806: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239280b: mov    rdi,rbx
    0x239280e: call   1f76d40 <_Unwind_Resume@plt>
    0x2392813: jmp    2392817
    0x2392815: jmp    2392817
    0x2392817: mov    rbx,rax
    0x239281a: mov    rdi,rsp
    0x239281d: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2392822: mov    rdi,rbx
    0x2392825: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23922c0);
}

// Linux XP2 RVA 0x23928b0
int TeamHasAncientRivalsVictory::GetNumRevealedHexes(const Simulation::Requirements::ScenarioBindings& data, int player) {
    auto& game = data.world.game;
    if (!game.visibility) throw std::logic_error("missing player visibility");
    return static_cast<int>(game.players.at(player).EditVisibility(*game.visibility).GetNumRevealedHexes());
}

// Linux XP2 RVA 0x23928c0
int TeamHasAncientRivalsVictory::GetNumTilesPillaged(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.world.GetScoring(player).player.GetNumtTilesPillaged();
}

// Linux XP2 RVA 0x23928d0
int TeamHasAncientRivalsVictory::GetNumCivicsCompleted(const Simulation::Requirements::ScenarioBindings& data, int player) {
    const auto* culture = data.world.game.players.at(player).GetCulture();
    if (!culture) throw std::logic_error("missing player culture");
    return culture->GetNumCivicsCompleted(data.objects.world.grants.civics, false);
}

// Linux XP2 RVA 0x23928f0
int TeamHasAncientRivalsVictory::GetNumWonders(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.world.GetScoring(player).player.GetNumWonders();
}

// Linux XP2 RVA 0x2392c90
bool TeamHasAncientRivalsVictory::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.turn_started.Subscribe(
        // Linux XP2 RVA 0x2408240
        [this](std::uint32_t) { OnGameTurnStarted(); });
    return true;
}

// Linux XP2 RVA 0x2392d40
// Linux XP2 RVA 0x2392da0
TeamHasAncientRivalsVictory::~TeamHasAncientRivalsVictory() { Disconnect(handles_); }

// Linux XP2 RVA 0x2392dc0
GameEffects::RequirementState TeamHasAncientRivalsVictory::Test() {
    namespace v = GameEffects::Requirements::Victory;
    if (!data_.IsGame(GetContext())) return GameEffects::RequirementState::NotMet;
    const auto team = data_.Team(GetSubject());
    if (!team) return GameEffects::RequirementState::NotMet;
    const auto& game = data_.world.game;
    const auto& teams = game.GetTeamPlayersMap();
    v::TeamScoreVec points;
    v::CalculatePoints(points, teams, data_, GetNumRevealedHexes);
    v::CalculatePoints(points, teams, data_, GetNumTilesPillaged);
    v::CalculatePoints(points, teams, data_, GetNumCivicsCompleted);
    v::CalculatePoints(points, teams, data_, GetNumWonders);
    v::FilterByHighestScore(points);
    if (!v::ContainsTeam(points, game, *team)) return GameEffects::RequirementState::NotMet;
    if (points.size() == 1) return GameEffects::RequirementState::Met;
    v::TeamScoreVec scores;
    v::CalculatePoints(scores, points, data_, GetScore);
    if (!v::ContainsTeam(scores, game, *team)) return GameEffects::RequirementState::NotMet;
    int winner = -1, lowest = -1;
    for (const auto& [members, score] : scores) {
        const int player = v::FindLowestPlayerID(members);
        if (winner == -1 || player < lowest) {
            winner = int(game.GetListTeamID(members));
            lowest = player;
        }
    }
    return winner == *team ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2393200
int TeamHasAncientRivalsVictory::GetScore(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.world.GetScore(player);
}

// Linux XP2 RVA 0x2393290
int TeamHasAncientRivalsVictory::GetPlayerID(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.world.game.players.at(player).GetID();
}

// Linux XP2 RVA 0x23932a0
void TeamHasAncientRivalsVictory::OnGameTurnStarted() { Invalidate(); }

} // namespace GameEffects::Requirements

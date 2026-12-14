#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x2140eb0
InfluenceMap::InfluenceMap() {
    m_influence.m_owner = m_religiousInfluence.m_owner = &m_syncArchive;
    m_syncArchive.Register("m_influence", &m_influence);
    m_syncArchive.Register("m_religiousInfluence", &m_religiousInfluence);
}

// Linux XP2 RVA 0x2140fe0
InfluenceMap::~InfluenceMap() {
    Uninitialize();
}

// Linux XP2 RVA 0x2141060
void InfluenceMap::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_influence.m_value.clear();
    if (m_player) m_unitDiedHandle.Unsubscribe();
    m_player = nullptr;
    sites_ = nullptr;
    relations_ = nullptr;
    strength_ = nullptr;
    raids_ = nullptr;
}

// Linux XP2 RVA 0x21410c0
void InfluenceMap::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21410c0: push   r15
    0x21410c2: push   r14
    0x21410c4: push   rbx
    0x21410c5: sub    rsp,0x40
    0x21410c9: mov    r14,rsi
    0x21410cc: mov    rbx,rdi
    0x21410cf: call   1f714a0 <GameCore::AI::InfluenceMap::Uninitialize()@plt>
    0x21410d4: mov    rdi,r14
    0x21410d7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21410dc: mov    r15,rsp
    0x21410df: xor    edx,edx
    0x21410e1: mov    ecx,0x41
    0x21410e6: mov    rdi,r15
    0x21410e9: mov    esi,eax
    0x21410eb: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x21410f0: mov    rdi,r15
    0x21410f3: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x21410f8: mov    rdi,rbx
    0x21410fb: mov    rsi,rax
    0x21410fe: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2141103: mov    QWORD PTR [rbx+0x98],r14
    0x214110a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214110f: mov    rdi,rax
    0x2141112: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2141117: lea    r14,[rax+0x1470]
    0x214111e: lea    r15,[rsp+0x10]
    0x2141123: mov    rdi,r15
    0x2141126: mov    rsi,rbx
    0x2141129: call   2141190 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance*)::$_0, void>(GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance*)::$_0)>
    0x214112e: mov    rdi,rsp
    0x2141131: mov    rsi,r14
    0x2141134: mov    rdx,r15
    0x2141137: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x214113c: add    rbx,0xa0
    0x2141143: mov    rsi,rsp
    0x2141146: mov    rdi,rbx
    0x2141149: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x214114e: mov    rdi,rsp
    0x2141151: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2141156: lea    rdi,[rsp+0x10]
    0x214115b: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2141160: add    rsp,0x40
    0x2141164: pop    rbx
    0x2141165: pop    r14
    0x2141167: pop    r15
    0x2141169: ret
    0x214116a: mov    rbx,rax
    0x214116d: mov    rdi,rsp
    0x2141170: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2141175: jmp    214117a
    0x2141177: mov    rbx,rax
    0x214117a: lea    rdi,[rsp+0x10]
    0x214117f: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2141184: mov    rdi,rbx
    0x2141187: call   1f76d40 <_Unwind_Resume@plt>
    */
    Uninitialize();
    m_syncArchive.SetID(Player::ComponentID{static_cast<short>(player->GetID()), 0x41, 0}.GetBits());
    m_player = player;
    // The pending unit-death subscription refreshes active humans only (0x21425b0).
}

void InfluenceMap::bindGeneration(Simulation::DistrictConstruction::World& sites,
                                  const Simulation::Movement::Relations& relations,
                                  const Simulation::CityRangeAttack::DistrictStrength* strength,
                                  const Simulation::CoastalRaid::Capture* raids) {
    auto& grants = sites.terrain.builder.game.grants;
    if (!m_player || m_player->game != &grants.game || !grants.game.map ||
        (strength && &strength->units != &grants))
        throw std::invalid_argument("influence generation requires the initialized player's world");
    map_ = grants.game.map;
    sites_ = &sites;
    relations_ = &relations;
    strength_ = strength;
    raids_ = raids;
}

// Linux XP2 RVA 0x21411b0
void InfluenceMap::Allocate() {
    if (!map_) return;
    const int count = static_cast<int>(map_->GetPlotCount());
    if (count <= 0) return;
    m_syncArchive.variables.at(0).dirty = true;
    m_influence.m_value.assign(count, 0);
    m_syncArchive.variables.at(1).dirty = true;
    m_religiousInfluence.m_value.assign(count, 0);
}

// Linux XP2 RVA 0x2141230
void InfluenceMap::UpdateInfluenceMap() {
    /* XP2 assembly
    0x2141230: push   rbp
    0x2141231: push   r15
    0x2141233: push   r14
    0x2141235: push   r13
    0x2141237: push   r12
    0x2141239: push   rbx
    0x214123a: sub    rsp,0x198
    0x2141241: mov    r12,rdi
    0x2141244: lea    rax,[r12+0xb0]
    0x214124c: mov    QWORD PTR [rsp+0x10],rax
    0x2141251: lea    rdi,[r12+0xc0]
    0x2141259: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214125e: test   eax,eax
    0x2141260: je     2141273
    0x2141262: lea    rdi,[r12+0xe8]
    0x214126a: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214126f: test   eax,eax
    0x2141271: jne    214127b
    0x2141273: mov    rdi,r12
    0x2141276: call   1e88df0 <GameCore::AI::InfluenceMap::Allocate()@plt>
    0x214127b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2141280: mov    rdi,rax
    0x2141283: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2141288: mov    r13,rax
    0x214128b: mov    rdi,r13
    0x214128e: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2141293: mov    DWORD PTR [rsp+0x60],eax
    0x2141297: mov    rbp,QWORD PTR [rsp+0x10]
    0x214129c: mov    rdi,rbp
    0x214129f: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21412a4: mov    rdi,rax
    0x21412a7: call   1eef630 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21412ac: mov    rbx,rax
    0x21412af: mov    rdi,rbp
    0x21412b2: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21412b7: mov    rdi,rax
    0x21412ba: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21412bf: sub    rax,rbx
    0x21412c2: test   rax,rax
    0x21412c5: jle    21412d4
    0x21412c7: xor    esi,esi
    0x21412c9: mov    rdi,rbx
    0x21412cc: mov    rdx,rax
    0x21412cf: call   1f59c70 <memset@plt>
    0x21412d4: lea    rbp,[r12+0xd8]
    0x21412dc: mov    rdi,rbp
    0x21412df: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21412e4: mov    rdi,rax
    0x21412e7: call   1eef630 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21412ec: mov    rbx,rax
    0x21412ef: mov    QWORD PTR [rsp+0x68],rbp
    0x21412f4: mov    rdi,rbp
    0x21412f7: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21412fc: mov    rdi,rax
    0x21412ff: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2141304: sub    rax,rbx
    0x2141307: test   rax,rax
    0x214130a: jle    2141319
    0x214130c: xor    esi,esi
    0x214130e: mov    rdi,rbx
    0x2141311: mov    rdx,rax
    0x2141314: call   1f59c70 <memset@plt>
    0x2141319: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x214131e: mov    rdi,rax
    0x2141321: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2141326: mov    rbx,rax
    0x2141329: mov    rdi,rbx
    0x214132c: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2141331: mov    r15,rax
    0x2141334: mov    rdi,rbx
    0x2141337: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x214133c: mov    rbp,rax
    0x214133f: cmp    r15,rbp
    0x2141342: mov    QWORD PTR [rsp+0x70],r13
    0x2141347: mov    QWORD PTR [rsp+0x50],r12
    0x214134c: je     2141917
    0x2141352: lea    rbx,[rsp+0x90]
    0x214135a: jmp    21418f0
    0x214135f: nop
    0x2141360: lea    rdi,[rsp+0x28]
    0x2141365: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x214136a: mov    QWORD PTR [rsp+0x18],r14
    0x214136f: mov    rdi,r14
    0x2141372: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2141377: mov    rdi,rax
    0x214137a: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x214137f: mov    QWORD PTR [rsp+0x90],rax
    0x2141387: jmp    21413a0
    0x2141389: nop    DWORD PTR [rax+0x0]
    0x2141390: lea    rbx,[rsp+0x90]
    0x2141398: mov    rdi,rbx
    0x214139b: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21413a0: mov    rdi,QWORD PTR [rsp+0x18]
    0x21413a5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21413aa: mov    rdi,rax
    0x21413ad: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x21413b2: mov    QWORD PTR [rsp+0x78],rax
    0x21413b7: mov    rdi,rbx
    0x21413ba: lea    rsi,[rsp+0x78]
    0x21413bf: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21413c4: test   al,al
    0x21413c6: je     21413f8
    0x21413c8: mov    rdi,rbx
    0x21413cb: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21413d0: mov    rbx,rax
    0x21413d3: mov    rdi,r12
    0x21413d6: mov    rsi,rbx
    0x21413d9: call   1e30440 <GameCore::AI::InfluenceMap::ShouldIgnoreUnit(GameCore::Unit::Instance const&) const@plt>
    0x21413de: test   al,al
    0x21413e0: jne    2141390
    0x21413e2: mov    QWORD PTR [rsp+0x78],rbx
    0x21413e7: lea    rdi,[rsp+0x28]
    0x21413ec: lea    rsi,[rsp+0x78]
    0x21413f1: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x21413f6: jmp    2141390
    0x21413f8: lea    rdi,[rsp+0x28]
    0x21413fd: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2141402: mov    ebx,eax
    0x2141404: test   ebx,ebx
    0x2141406: mov    QWORD PTR [rsp+0xe8],rbp
    0x214140e: je     2141671
    0x2141414: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2141419: mov    rdi,rax
    0x214141c: call   1e986e0 <GameCore::Game::Instance::IncrementGameStateLock()@plt>
    0x2141421: call   1f19e30 <GameCore::Formation::Movement::GetInstance()@plt>
    0x2141426: mov    rdi,rax
    0x2141429: call   1ef3600 <GameCore::Formation::Movement::GetMaxPathFinders() const@plt>
    0x214142e: cmp    eax,ebx
    0x2141430: cmovb  ebx,eax
    0x2141433: cmp    ebx,0x1
    0x2141436: ja     21414e2
    0x214143c: lea    rdi,[rsp+0x90]
    0x2141444: call   1f6f130 <GameCore::AI::UnitInfluenceJob::UnitInfluenceJob()@plt>
    0x2141449: mov    rdi,QWORD PTR [r12+0x98]
    0x2141451: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2141456: mov    ebx,eax
    0x2141458: mov    rdi,QWORD PTR [rsp+0x10]
    0x214145d: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141462: mov    rbp,rax
    0x2141465: mov    rdi,QWORD PTR [rsp+0x68]
    0x214146a: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x214146f: mov    QWORD PTR [rsp],0x0
    0x2141477: xor    ecx,ecx
    0x2141479: lea    rdi,[rsp+0x90]
    0x2141481: mov    esi,ebx
    0x2141483: lea    rbx,[rsp+0x28]
    0x2141488: mov    rdx,rbx
    0x214148b: mov    r8,rbp
    0x214148e: mov    r9,rax
    0x2141491: call   1e144d0 <GameCore::AI::UnitInfluenceJob::Intialize(GameCore::PlayerTypes, Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*, Platform::CriticalSection*)@plt>
    0x2141496: mov    rdi,rbx
    0x2141499: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214149e: test   eax,eax
    0x21414a0: je     21414d0
    0x21414a2: xor    ebx,ebx
    0x21414a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21414b0: lea    rdi,[rsp+0x90]
    0x21414b8: mov    esi,ebx
    0x21414ba: call   1ececd0 <GameCore::AI::UnitInfluenceJob::ExecuteIndex(unsigned int)@plt>
    0x21414bf: add    ebx,0x1
    0x21414c2: lea    rdi,[rsp+0x28]
    0x21414c7: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21414cc: cmp    ebx,eax
    0x21414ce: jb     21414b0
    0x21414d0: lea    rdi,[rsp+0x90]
    0x21414d8: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21414dd: jmp    2141664
    0x21414e2: lea    r14,[rsp+0x78]
    0x21414e7: mov    rdi,r14
    0x21414ea: call   1f73de0 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21414ef: lea    rdi,[rsp+0x28]
    0x21414f4: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21414f9: mov    QWORD PTR [rsp+0x90],0x0
    0x2141505: mov    rdi,r14
    0x2141508: mov    esi,eax
    0x214150a: lea    rdx,[rsp+0x90]
    0x2141512: call   1e31450 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, long const&)@plt>
    0x2141517: lea    r14,[rsp+0x100]
    0x214151f: mov    rdi,r14
    0x2141522: call   1ea0770 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2141527: mov    esi,ebx
    0x2141529: mov    rdi,r14
    0x214152c: call   1e11f00 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2141531: lea    rdi,[rsp+0x90]
    0x2141539: call   1ea85b0 <Platform::CriticalSection::CriticalSection()@plt>
    0x214153e: mov    QWORD PTR [rsp+0x48],r15
    0x2141543: mov    rdi,r14
    0x2141546: call   1ec75c0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x214154b: mov    rbx,rax
    0x214154e: mov    rdi,r14
    0x2141551: call   1f03660 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2141556: mov    r14,rax
    0x2141559: cmp    rbx,r14
    0x214155c: je     21415b7
    0x214155e: xchg   ax,ax
    0x2141560: mov    rdi,QWORD PTR [r12+0x98]
    0x2141568: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214156d: mov    r15d,eax
    0x2141570: mov    rdi,QWORD PTR [rsp+0x10]
    0x2141575: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x214157a: mov    rbp,rax
    0x214157d: mov    rdi,QWORD PTR [rsp+0x68]
    0x2141582: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141587: lea    rcx,[rsp+0x90]
    0x214158f: mov    QWORD PTR [rsp],rcx
    0x2141593: mov    rdi,rbx
    0x2141596: mov    esi,r15d
    0x2141599: lea    rdx,[rsp+0x28]
    0x214159e: lea    rcx,[rsp+0x78]
    0x21415a3: mov    r8,rbp
    0x21415a6: mov    r9,rax
    0x21415a9: call   1e144d0 <GameCore::AI::UnitInfluenceJob::Intialize(GameCore::PlayerTypes, Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*, Platform::CriticalSection*)@plt>
    0x21415ae: add    rbx,0x58
    0x21415b2: cmp    r14,rbx
    0x21415b5: jne    2141560
    0x21415b7: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21415bc: mov    r15,QWORD PTR [rsp+0x48]
    0x21415c1: mov    rdi,rax
    0x21415c4: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21415c9: mov    r14,rax
    0x21415cc: lea    rbx,[rsp+0x100]
    0x21415d4: mov    rdi,rbx
    0x21415d7: call   1f754b0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21415dc: cmp    eax,0x2
    0x21415df: jb     2141616
    0x21415e1: mov    ebp,0x1
    0x21415e6: mov    rdi,rbx
    0x21415e9: mov    rsi,rbp
    0x21415ec: call   1e7abf0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21415f1: mov    rdi,r14
    0x21415f4: mov    rsi,rax
    0x21415f7: lea    rdx,[rip+0xce9765]        # 2e2ad63 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xb3>
    0x21415fe: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2141603: add    rbp,0x1
    0x2141607: mov    rdi,rbx
    0x214160a: call   1f754b0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214160f: mov    eax,eax
    0x2141611: cmp    rbp,rax
    0x2141614: jb     21415e6
    0x2141616: mov    rdi,r14
    0x2141619: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x214161e: xor    esi,esi
    0x2141620: lea    rdi,[rsp+0x100]
    0x2141628: call   1e7abf0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214162d: mov    rcx,QWORD PTR [rax]
    0x2141630: xor    esi,esi
    0x2141632: mov    rdi,rax
    0x2141635: call   QWORD PTR [rcx+0x10]
    0x2141638: mov    rdi,r14
    0x214163b: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x2141640: lea    rdi,[rsp+0x90]
    0x2141648: call   1e458f0 <Platform::CriticalSection::~CriticalSection()@plt>
    0x214164d: lea    rdi,[rsp+0x100]
    0x2141655: call   1dff280 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214165a: lea    rdi,[rsp+0x78]
    0x214165f: call   1f44b80 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141664: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2141669: mov    rdi,rax
    0x214166c: call   1e3d4f0 <GameCore::Game::Instance::DecrementGameStateLock()@plt>
    0x2141671: mov    QWORD PTR [rsp+0x48],r15
    0x2141676: lea    rbx,[rsp+0x28]
    0x214167b: mov    rdi,rbx
    0x214167e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141683: mov    rbp,QWORD PTR [rsp+0x18]
    0x2141688: mov    rdi,rbp
    0x214168b: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2141690: mov    rdi,rax
    0x2141693: call   1e6ffc0 <GameCore::Player::Districts::Begin() const@plt>
    0x2141698: mov    QWORD PTR [rsp+0x90],rax
    0x21416a0: mov    rdi,rbp
    0x21416a3: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21416a8: mov    rdi,rax
    0x21416ab: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x21416b0: mov    QWORD PTR [rsp+0x28],rax
    0x21416b5: lea    rdi,[rsp+0x90]
    0x21416bd: mov    rsi,rbx
    0x21416c0: mov    rbx,rdi
    0x21416c3: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21416c8: test   al,al
    0x21416ca: je     21418d3
    0x21416d0: mov    rdi,rbx
    0x21416d3: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21416d8: mov    rbx,rax
    0x21416db: mov    rdi,r12
    0x21416de: mov    rsi,rbx
    0x21416e1: call   1f24ef0 <GameCore::AI::InfluenceMap::ShouldIgnoreDistrict(GameCore::District::Instance const&) const@plt>
    0x21416e6: test   al,al
    0x21416e8: jne    2141892
    0x21416ee: mov    rdi,rbx
    0x21416f1: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x21416f6: mov    QWORD PTR [rsp+0x20],rax
    0x21416fb: xor    edx,edx
    0x21416fd: lea    r14,[rsp+0xf8]
    0x2141705: mov    rdi,r14
    0x2141708: mov    rsi,rbx
    0x214170b: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x2141710: xor    esi,esi
    0x2141712: lea    rbp,[rsp+0x28]
    0x2141717: mov    rdi,rbp
    0x214171a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214171f: mov    rdi,r14
    0x2141722: mov    rsi,rbp
    0x2141725: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x214172a: test   al,al
    0x214172c: je     2141771
    0x214172e: xor    edx,edx
    0x2141730: lea    rbp,[rsp+0x28]
    0x2141735: mov    rdi,rbp
    0x2141738: mov    rsi,rbx
    0x214173b: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x2141740: mov    rdi,rbp
    0x2141743: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2141748: mov    r14d,eax
    0x214174b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2141750: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141755: mov    rbp,rax
    0x2141758: mov    rdi,QWORD PTR [rsp+0x20]
    0x214175d: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2141762: movsxd rsi,eax
    0x2141765: mov    rdi,rbp
    0x2141768: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214176d: add    WORD PTR [rax],r14w
    0x2141771: mov    rdi,rbx
    0x2141774: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x2141779: test   al,al
    0x214177b: je     2141860
    0x2141781: xor    edx,edx
    0x2141783: lea    rbp,[rsp+0x28]
    0x2141788: mov    rdi,rbp
    0x214178b: mov    rsi,rbx
    0x214178e: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x2141793: mov    rdi,rbp
    0x2141796: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x214179b: mov    DWORD PTR [rsp+0x58],eax
    0x214179f: mov    rdi,rbx
    0x21417a2: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x21417a7: mov    r15d,eax
    0x21417aa: neg    eax
    0x21417ac: mov    DWORD PTR [rsp+0x44],eax
    0x21417b0: cmp    r15d,eax
    0x21417b3: jl     2141892
    0x21417b9: mov    eax,r15d
    0x21417bc: not    eax
    0x21417be: mov    DWORD PTR [rsp+0x64],eax
    0x21417c2: mov    eax,DWORD PTR [rsp+0x44]
    0x21417c6: mov    ebp,eax
    0x21417c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21417d0: mov    r14d,DWORD PTR [rsp+0x64]
    0x21417d5: cmp    r15d,DWORD PTR [rsp+0x44]
    0x21417da: jl     214184c
    0x21417dc: nop    DWORD PTR [rax+0x0]
    0x21417e0: add    r14d,0x1
    0x21417e4: lea    rbx,[rsp+0x118]
    0x21417ec: mov    rdi,rbx
    0x21417ef: mov    rsi,QWORD PTR [rsp+0x20]
    0x21417f4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21417f9: mov    rdi,r13
    0x21417fc: mov    rsi,rbx
    0x21417ff: mov    edx,ebp
    0x2141801: mov    ecx,r14d
    0x2141804: mov    r8d,r15d
    0x2141807: call   1f786b0 <GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x214180c: mov    r12,rax
    0x214180f: mov    eax,r14d
    0x2141812: or     eax,ebp
    0x2141814: je     2141847
    0x2141816: test   r12,r12
    0x2141819: je     2141847
    0x214181b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2141820: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141825: mov    r13,rax
    0x2141828: mov    rdi,r12
    0x214182b: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2141830: movsxd rsi,eax
    0x2141833: mov    rdi,r13
    0x2141836: mov    r13,QWORD PTR [rsp+0x70]
    0x214183b: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2141840: mov    ecx,DWORD PTR [rsp+0x58]
    0x2141844: add    WORD PTR [rax],cx
    0x2141847: cmp    r14d,r15d
    0x214184a: jl     21417e0
    0x214184c: lea    eax,[rbp+0x1]
    0x214184f: cmp    ebp,r15d
    0x2141852: mov    ebp,eax
    0x2141854: jl     21417d0
    0x214185a: jmp    2141892
    0x214185c: nop    DWORD PTR [rax+0x0]
    0x2141860: lea    rbx,[rsp+0x150]
    0x2141868: mov    rdi,rbx
    0x214186b: mov    rsi,QWORD PTR [rsp+0x50]
    0x2141870: call   2141cd0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_1, void>(GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_1)>
    0x2141875: mov    edx,0x1
    0x214187a: mov    rdi,r13
    0x214187d: mov    rsi,QWORD PTR [rsp+0x20]
    0x2141882: mov    rcx,rbx
    0x2141885: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x214188a: mov    rdi,rbx
    0x214188d: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2141892: lea    rbx,[rsp+0x90]
    0x214189a: mov    rdi,rbx
    0x214189d: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21418a2: mov    rdi,QWORD PTR [rsp+0x18]
    0x21418a7: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21418ac: mov    rdi,rax
    0x21418af: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x21418b4: mov    QWORD PTR [rsp+0x28],rax
    0x21418b9: mov    rdi,rbx
    0x21418bc: lea    rsi,[rsp+0x28]
    0x21418c1: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21418c6: test   al,al
    0x21418c8: mov    r12,QWORD PTR [rsp+0x50]
    0x21418cd: jne    21416d0
    0x21418d3: mov    r15,QWORD PTR [rsp+0x48]
    0x21418d8: mov    rbp,QWORD PTR [rsp+0xe8]
    0x21418e0: jmp    214190e
    0x21418e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21418f0: mov    edi,DWORD PTR [r15]
    0x21418f3: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21418f8: mov    r14,rax
    0x21418fb: mov    rdi,r12
    0x21418fe: mov    rsi,r14
    0x2141901: call   1f362d0 <GameCore::AI::InfluenceMap::ShouldIgnorePlayer(GameCore::Player::Instance const&) const@plt>
    0x2141906: test   al,al
    0x2141908: je     2141360
    0x214190e: add    r15,0x4
    0x2141912: cmp    r15,rbp
    0x2141915: jne    21418f0
    0x2141917: mov    rdi,QWORD PTR [r12+0x98]
    0x214191f: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2141924: mov    rbx,rax
    0x2141927: mov    rdi,rbx
    0x214192a: call   1e6ffc0 <GameCore::Player::Districts::Begin() const@plt>
    0x214192f: mov    QWORD PTR [rsp+0x28],rax
    0x2141934: mov    QWORD PTR [rsp+0x20],rbx
    0x2141939: mov    rdi,rbx
    0x214193c: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x2141941: mov    QWORD PTR [rsp+0x90],rax
    0x2141949: lea    rdi,[rsp+0x28]
    0x214194e: lea    rsi,[rsp+0x90]
    0x2141956: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214195b: test   al,al
    0x214195d: je     2141ac6
    0x2141963: lea    r14,[rsp+0x28]
    0x2141968: lea    r15,[rsp+0x90]
    0x2141970: mov    rdi,r14
    0x2141973: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2141978: mov    rbx,rax
    0x214197b: mov    rdi,rbx
    0x214197e: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x2141983: mov    r12,rax
    0x2141986: xor    edx,edx
    0x2141988: lea    rbp,[rsp+0xf0]
    0x2141990: mov    rdi,rbp
    0x2141993: mov    rsi,rbx
    0x2141996: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x214199b: xor    esi,esi
    0x214199d: mov    rdi,r15
    0x21419a0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21419a5: mov    rdi,rbp
    0x21419a8: mov    rsi,r15
    0x21419ab: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21419b0: test   al,al
    0x21419b2: je     21419d9
    0x21419b4: mov    rdi,QWORD PTR [rsp+0x10]
    0x21419b9: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21419be: mov    rbp,rax
    0x21419c1: mov    rdi,r12
    0x21419c4: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21419c9: movsxd rsi,eax
    0x21419cc: mov    rdi,rbp
    0x21419cf: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21419d4: mov    WORD PTR [rax],0x0
    0x21419d9: mov    rdi,rbx
    0x21419dc: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x21419e1: test   al,al
    0x21419e3: je     2141a99
    0x21419e9: mov    QWORD PTR [rsp+0x58],r12
    0x21419ee: mov    r12,r15
    0x21419f1: mov    r15,r14
    0x21419f4: mov    rdi,rbx
    0x21419f7: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x21419fc: mov    rbp,rax
    0x21419ff: xor    edx,edx
    0x2141a01: mov    rdi,r12
    0x2141a04: mov    rsi,rbx
    0x2141a07: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x2141a0c: mov    rdi,r12
    0x2141a0f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2141a14: mov    r13d,eax
    0x2141a17: mov    rdi,rbx
    0x2141a1a: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x2141a1f: mov    DWORD PTR [rsp+0x18],eax
    0x2141a23: mov    rax,QWORD PTR [rsp+0x50]
    0x2141a28: mov    QWORD PTR [rsp+0x90],rax
    0x2141a30: mov    WORD PTR [rsp+0x98],r13w
    0x2141a39: mov    r13,QWORD PTR [rsp+0x70]
    0x2141a3e: lea    rdi,[rsp+0x9c]
    0x2141a46: mov    rsi,rbp
    0x2141a49: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2141a4e: lea    rbx,[rsp+0x180]
    0x2141a56: mov    rdi,rbx
    0x2141a59: mov    rbp,r12
    0x2141a5c: mov    rsi,r12
    0x2141a5f: call   2141cf0 <GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2::$_2($_2 const&)>
    0x2141a64: lea    r14,[rsp+0x120]
    0x2141a6c: mov    rdi,r14
    0x2141a6f: mov    rsi,rbx
    0x2141a72: call   2141d10 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2, void>(GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2)>
    0x2141a77: mov    rdi,r13
    0x2141a7a: mov    rsi,QWORD PTR [rsp+0x58]
    0x2141a7f: mov    edx,DWORD PTR [rsp+0x18]
    0x2141a83: mov    rcx,r14
    0x2141a86: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2141a8b: mov    rdi,r14
    0x2141a8e: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2141a93: mov    r14,r15
    0x2141a96: mov    r15,rbp
    0x2141a99: mov    rdi,r14
    0x2141a9c: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2141aa1: mov    rdi,QWORD PTR [rsp+0x20]
    0x2141aa6: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x2141aab: mov    QWORD PTR [rsp+0x90],rax
    0x2141ab3: mov    rdi,r14
    0x2141ab6: mov    rsi,r15
    0x2141ab9: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2141abe: test   al,al
    0x2141ac0: jne    2141970
    0x2141ac6: mov    eax,DWORD PTR [rsp+0x60]
    0x2141aca: test   eax,eax
    0x2141acc: jle    2141b35
    0x2141ace: mov    r14d,eax
    0x2141ad1: xor    ebx,ebx
    0x2141ad3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2141ae0: mov    rax,QWORD PTR [r13+0x0]
    0x2141ae4: mov    rdi,r13
    0x2141ae7: mov    esi,ebx
    0x2141ae9: call   QWORD PTR [rax+0x48]
    0x2141aec: mov    rdi,rax
    0x2141aef: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2141af4: mov    ebp,eax
    0x2141af6: cmp    ebp,0xffffffff
    0x2141af9: je     2141b2c
    0x2141afb: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2141b00: mov    rdi,rax
    0x2141b03: mov    esi,ebp
    0x2141b05: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2141b0a: mov    rdi,rax
    0x2141b0d: call   1f09ba0 <GameCore::Definition::Feature::GetDangerValue() const@plt>
    0x2141b12: mov    ebp,eax
    0x2141b14: mov    rdi,QWORD PTR [rsp+0x10]
    0x2141b19: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141b1e: mov    rdi,rax
    0x2141b21: mov    rsi,rbx
    0x2141b24: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2141b29: add    WORD PTR [rax],bp
    0x2141b2c: add    rbx,0x1
    0x2141b30: cmp    r14,rbx
    0x2141b33: jne    2141ae0
    0x2141b35: add    rsp,0x198
    0x2141b3c: pop    rbx
    0x2141b3d: pop    r12
    0x2141b3f: pop    r13
    0x2141b41: pop    r14
    0x2141b43: pop    r15
    0x2141b45: pop    rbp
    0x2141b46: ret
    0x2141b47: mov    rbx,rax
    0x2141b4a: jmp    2141b9a
    0x2141b4c: mov    rbx,rax
    0x2141b4f: jmp    2141b9a
    0x2141b51: mov    rbx,rax
    0x2141b54: jmp    2141ba7
    0x2141b56: mov    rbx,rax
    0x2141b59: jmp    2141ba7
    0x2141b5b: jmp    2141bcf
    0x2141b5d: jmp    2141bcf
    0x2141b5f: jmp    2141b8a
    0x2141b61: jmp    2141b76
    0x2141b63: jmp    2141b8a
    0x2141b65: jmp    2141bcf
    0x2141b67: jmp    2141bcf
    0x2141b69: mov    rbx,rax
    0x2141b6c: lea    rdi,[rsp+0x150]
    0x2141b74: jmp    2141bbe
    0x2141b76: mov    rbx,rax
    0x2141b79: lea    rdi,[rsp+0x90]
    0x2141b81: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2141b86: jmp    2141bd2
    0x2141b88: jmp    2141bcf
    0x2141b8a: mov    rbx,rax
    0x2141b8d: lea    rdi,[rsp+0x90]
    0x2141b95: call   1e458f0 <Platform::CriticalSection::~CriticalSection()@plt>
    0x2141b9a: lea    rdi,[rsp+0x100]
    0x2141ba2: call   1dff280 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141ba7: lea    rdi,[rsp+0x78]
    0x2141bac: call   1f44b80 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141bb1: jmp    2141bd2
    0x2141bb3: mov    rbx,rax
    0x2141bb6: lea    rdi,[rsp+0x120]
    0x2141bbe: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2141bc3: mov    rdi,rbx
    0x2141bc6: call   1f76d40 <_Unwind_Resume@plt>
    0x2141bcb: jmp    2141bcf
    0x2141bcd: jmp    2141bcf
    0x2141bcf: mov    rbx,rax
    0x2141bd2: lea    rdi,[rsp+0x28]
    0x2141bd7: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141bdc: mov    rdi,rbx
    0x2141bdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!sites_ || !m_player || !map_) throw std::logic_error("missing influence generation bindings");
    auto& cells = m_influence.m_value;
    auto& religious = m_religiousInfluence.m_value;
    if (cells.empty() || religious.empty()) Allocate();
    const auto count = map_->GetPlotCount();
    if (cells.size() != count || religious.size() != count)
        throw std::logic_error("influence cells belong to a different map");
    m_syncArchive.variables.at(0).dirty = true;
    std::ranges::fill(cells, 0);
    m_syncArchive.variables.at(1).dirty = true;
    std::ranges::fill(religious, 0);

    auto& builder = sites_->terrain.builder;
    auto& grants = builder.game.grants;
    auto& game = grants.game;
    const auto districts = [&](const Player::Instance& player, bool ours) {
        const auto owner = player.GetID();
        const auto* roster = player.GetDistricts();
        if (!roster) {
            const auto it = sites_->players.find(owner);
            if (it == sites_->players.end()) return;
            roster = it->second;
        }
        for (auto it = roster->Begin(); it != roster->End(); ++it) {
            const auto [id, work] = *it;
            if (!ours && ShouldIgnoreDistrict(*work)) continue;
            const auto* plot = work->GetPlot(*map_);
            auto* city = work->EditCity(*sites_);
            auto* combat = work->GetCombat();
            if (!plot || !city || !combat) throw std::logic_error("incomplete live influence district");
            const auto values = sites_->city_defenses ? sites_->city_defenses(*city) : Simulation::CityDefenses{};
            std::optional<int> range;
            if (const auto* def = work->GetDefinition(sites_->definitions); def && Context::Globals::GetContext()) {
                if (const auto* xp2 = Definitions::GetDistrict_XP2Definitions().Find(def->hash))
                    range = xp2->GetAttackRange();
            }
            const Simulation::CityRangeAttack::District district{{owner, id}, plot->location, *city,
                *combat, values, range, work->IsComplete(), work->IsPillaged(), nullptr, strength_};
            const auto defense = FixedPointT<8>::FromRaw(district.GetDefenseStrength(false));
            if (defense.raw > 0) {
                auto& cell = cells.at(plot->index);
                cell = ours ? 0 : static_cast<short>(cell + defense.AsInt());
            }
            if (!combat->CanAttack(district.OuterHP(), values.max_ranged_strength_trained, city->turn.combat)) {
                if (!ours) map_->IterateRing(plot, 1, [&](const auto* p) { ++cells.at(p->index); });
                continue;
            }
            const auto attack = static_cast<short>(FixedPointT<8>::AsInt(district.Strength()));
            const int radius = district.GetAttackRange();
            if (ours) {
                map_->IterateNeighbors(plot, radius, [&](const auto* p) {
                    auto& value = cells.at(p->index);
                    if (p->location != plot->location && value > 0)
                        value = static_cast<short>(std::max(1, value - attack));
                });
            } else {
                for (int dx = -radius; dx <= radius; ++dx)
                    for (int dy = -radius; dy <= radius; ++dy) {
                        const auto* p = map_->GetPlotFromDeltaWithRangeCheck(plot->location, dx, dy, radius);
                        if (p && (dx || dy)) cells.at(p->index) += attack;
                    }
            }
        }
    };

    for (int owner : game.GetAliveIDs()) {
        const auto* player = game.GetPlayer(owner);
        if (!player || ShouldIgnorePlayer(*player)) continue;
        if (!game.visibility) throw std::logic_error("missing influence observer visibility");
        if (auto it = grants.players.find(owner); it != grants.players.end()) {
            const auto& roster = it->second;
            UnitInfluenceJob::UnitVector units;
            for (auto u = roster.Begin(); u != roster.End(); ++u)
                if (!ShouldIgnoreUnit(u->second)) units.push_back(&u->second);
            if (units.size()) {
                struct StateLock {
                    Simulation::Initialization::Initializer& game;
                    explicit StateLock(Simulation::Initialization::Initializer& g) : game(g) {
                        game.IncrementGameStateLock();
                    }
                    ~StateLock() { game.DecrementGameStateLock(); }
                } lock(game);
                UnitInfluenceJob job;
                job.bindWorld(*sites_, raids_);
                job.Intialize(PlayerTypes(m_player->GetID()), &units, nullptr, &cells, &religious, nullptr);
                for (unsigned i = 0; i < units.size(); ++i) job.ExecuteIndex(i);
            }
        }
        districts(*player, false);
    }
    districts(*m_player, true);
    for (unsigned i = 0; i < count; ++i) {
        const auto type = Simulation::TeleportOperations::GetFeatureType(builder.yields.plots.at(i));
        if (type != -1) cells[i] += static_cast<short>(builder.yields.defs.features.at(type).GetDangerValue());
    }
}

// Linux XP2 RVA 0x2141bf0
bool InfluenceMap::ShouldIgnorePlayer(const GameCore::Player::Instance & player) const {
    const auto owner = m_player->GetID();
    const auto& game = *m_player->game;
    return !game.GetPlayer(owner) || !game.turn_state(owner).IsAlive() ||
           !relations_->IsAtWar(player.GetID(), owner);
}

// Linux XP2 RVA 0x2141c10
bool InfluenceMap::ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const {
    const auto& visibility = m_player->GetVisibility(*m_player->game->visibility);
    if (unit.operations.IsDelayedDeath()) return true;
    auto& roster = sites_->terrain.builder.game.grants.players.at(unit.GetOwner());
    auto& moving = roster.movement.units.at(unit.GetID());
    if (!Simulation::Fortify::IsCombat(moving) || !unit.GetLocation().IsValid()) return true;
    auto& live = roster.units.at(unit.GetID());
    const Simulation::TurnUnit view{moving, live.health, live.operations, {}, nullptr, unit.GetLocation(), unit.GetType()};
    return !visibility.IsVisible(&view);
}

// Linux XP2 RVA 0x2141c80
bool InfluenceMap::ShouldIgnoreDistrict(const Simulation::DistrictWork& district) const {
    const auto& visibility = m_player->GetVisibility(*m_player->game->visibility);
    const auto* plot = district.GetPlot(*map_);
    if (!plot) throw std::logic_error("influence district outside map");
    return !visibility.IsVisible(static_cast<unsigned>(plot->index));
}

// Linux XP2 RVA 0x2141d50
unsigned int InfluenceMap::NumCells() const {
    return static_cast<unsigned>(m_influence.m_value.size());
}

// Linux XP2 RVA 0x2141d60
int InfluenceMap::GetInfluence(int index) const {
    const auto& cells = m_influence.m_value;
    return index >= 0 && static_cast<unsigned>(index) < cells.size() ? cells[index] : 0;
}

// Linux XP2 RVA 0x2141db0
int InfluenceMap::GetInfluence(const PlotCoord& plot) const {
    return GetInfluence(map_->GetPlotIndex(plot));
}

// Linux XP2 RVA 0x2141de0
int InfluenceMap::GetReligiousInfluence(int index) const {
    const auto& cells = m_religiousInfluence.m_value;
    return index >= 0 && static_cast<unsigned>(index) < cells.size() ? cells[index] : 0;
}

void InfluenceMap::bindMovement(std::span<const Map::Plot::Instance> plots, const Game::Fallout::Manager& fallout) {
    if (map_ != &fallout.map || plots.size() != map_->GetPlotCount())
        throw std::invalid_argument("influence needs one live plot per map cell and matching fallout");
    for (unsigned i = 0; i < plots.size(); ++i)
        if (&plots[i].plot != map_->GetPlot(i) || &plots[i].GetMap() != map_)
            throw std::invalid_argument("influence plot views must follow map index order");
    plots_ = plots;
    fallout_ = &fallout;
}

// Linux XP2 RVA 0x2141e30
const Map::Plot::Instance* InfluenceMap::GetSafestMovePlotFor(Unit::Instance* unit, FixedPointT<8>,
    const LocationVector* excludedPlots, bool canSwap, PlotCoord goal, int needMovesLeft) const {
    // XP2 reads the planner's cached turns and moves. The range argument is unused.
    const auto* planner = unit->GetAiPlanner();
    if (!planner) return nullptr;
    const auto charges = unit->GetReligion().GetSpreadCharges();
    struct Candidate {
        const Map::Plot::Instance* plot{};
        int danger{}, distance{};
        FixedPointT<8> moves{};
        bool district{}, owned{}, water{};
    } best;
    int goalDistance = -1;
    const auto prefer = [&](const Candidate& next, PlotCoord location) {
        if (!best.plot) return true;
        if (!best.water && !unit->health.GetCombat(true) && next.danger > 0 && next.water &&
            Simulation::FormationCommands::GetUnitCount(*planner->formation()) == 1) return false;
        if (next.district) return !best.district || next.danger < best.danger;
        if (!best.district && next.danger <= 0) {
            if (best.danger > 0 || (!best.owned && next.owned)) return true;
            return next.moves.raw < best.moves.raw;
        }
        if (next.owned) {
            if (best.danger <= 0 || best.district) return false;
            if (!best.owned || next.danger < best.danger) return true;
            return next.danger == best.danger && next.moves.raw < best.moves.raw;
        }
        if (goal.IsValid() && (goalDistance < 0 || map_->GetPlotDistance(location, goal) < goalDistance)) {
            if (unit->health.GetCombat(false) > 0 || map_->GetPlotDistance(location, goal) > 0) return true;
        }
        return next.danger < best.danger || (next.danger == best.danger && next.distance > best.distance);
    };

    FixedPointT<8> minimum;
    minimum = needMovesLeft;
    for (const auto& move : *planner) {
        const auto& location = move.ReachablePosition;
        if (move.NumTurns > 1) continue;
        if (excludedPlots && std::find(excludedPlots->begin(), excludedPlots->end(), location) != excludedPlots->end())
            continue;
        if (move.MovesRemaining.raw < minimum.raw) continue;
        if (!fallout_ || !planner->placement_ || &planner->placement_->map != map_ || &fallout_->map != map_)
            throw std::logic_error("safest move needs the planner's placement, live plots and fallout");
        const auto& plot = plots_[map_->GetPlot(location)->GetIndex(*map_)];
        const auto index = plot.plot.GetIndex(*map_);
        if (fallout_->HasFallout(index)) continue;
        const auto& build = plot.terrain.world.build;
        const auto working = Simulation::GrowthPlots::GetWorkingCity(build.game.plots.at(index));
        const auto district = plot.GetDistrictType();
        const auto& rules = *planner->placement_;
        const auto layer = unit->GetLocationLayer(planner->grants_->occupants);
        const auto occupants = rules.occupants(location, layer);
        if (!canSwap && rules.GetFriendlyUnitsOfTypeCount(occupants, false)) continue;
        bool obstructs = false;
        if (rules.HasVisibleEnemyUnit(planner->formation(), occupants, &obstructs) && obstructs) continue;

        Candidate next{&plot, GetInfluence(index), 0, move.MovesRemaining};
        if (charges > 0) next.danger += GetReligiousInfluence(index);
        if (district != -1 && working.owner == unit->GetOwner()) {
            const auto* row = Definitions::GetDistrictDefinitions().At(unsigned(district));
            next.district = row && row->GetHitPoints().has_value();
        }
        next.owned = plot.tile().GetOwner() == unit->GetOwner();
        next.water = plot.tile().IsWater(build.yields.defs);
        next.distance = map_->GetPlotDistance(unit->GetLocation(), location);
        if (!prefer(next, location)) continue;
        best = next;
        if (goal.IsValid()) goalDistance = map_->GetPlotDistance(location, goal);
    }
    return best.plot;
}

// XP2 pending 0x2142490
bool InfluenceMap::ShouldIgnoreCity(const GameCore::City::Instance & city) const {
    /* XP2 assembly
    0x2142490: push   r14
    0x2142492: push   rbx
    0x2142493: push   rax
    0x2142494: mov    r14,rsi
    0x2142497: mov    rdi,QWORD PTR [rdi+0x98]
    0x214249e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21424a3: mov    edi,eax
    0x21424a5: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x21424aa: mov    rbx,rax
    0x21424ad: mov    rdi,r14
    0x21424b0: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x21424b5: mov    rdi,rax
    0x21424b8: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21424bd: mov    rdi,rbx
    0x21424c0: mov    esi,eax
    0x21424c2: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x21424c7: xor    al,0x1
    0x21424c9: add    rsp,0x8
    0x21424cd: pop    rbx
    0x21424ce: pop    r14
    0x21424d0: ret
    */
    xp2::unimplemented(0x2142490);
}

// Linux XP2 RVA 0x2708950
const short * InfluenceMap::front() const {
    return m_influence.m_value.data();
}

} // namespace GameCore::AI

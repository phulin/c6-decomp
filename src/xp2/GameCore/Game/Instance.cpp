#include "xp2/GameCore/Game/Instance.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x1fcc330
GameCore::AI::GlobalAi & Instance::GetGlobalAi() {
    /* XP2 assembly
    0x1fcc330: mov    rax,QWORD PTR [rdi+0x258]
    0x1fcc337: ret
    */
    xp2::unimplemented(0x1fcc330);
}

// XP2 pending 0x21043d0
const GameCore::AI::GlobalAi & Instance::GetGlobalAi() const {
    /* XP2 assembly
    0x21043d0: mov    rax,QWORD PTR [rdi+0x258]
    0x21043d7: ret
    */
    xp2::unimplemented(0x21043d0);
}

// XP2 pending 0x21043e0
GameCore::AI::GlobalAi & Instance::EditGlobalAi() {
    /* XP2 assembly
    0x21043e0: mov    rax,QWORD PTR [rdi+0x258]
    0x21043e7: ret
    */
    xp2::unimplemented(0x21043e0);
}

// XP2 pending 0x21043f0
bool Instance::HasGlobalAi() const {
    /* XP2 assembly
    0x21043f0: cmp    QWORD PTR [rdi+0x258],0x0
    0x21043f8: setne  al
    0x21043fb: ret
    */
    xp2::unimplemented(0x21043f0);
}

// XP2 pending 0x2660bf0
Instance::~Instance() {
    /* XP2 assembly
    0x2660bf0: push   rbx
    0x2660bf1: mov    rbx,rdi
    0x2660bf4: call   1e31f30 <GameCore::Game::Instance::~Instance()@plt>
    0x2660bf9: mov    rdi,rbx
    0x2660bfc: pop    rbx
    0x2660bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2660bf0);
}

// XP2 pending 0x2661690
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2661690: push   rbp
    0x2661691: push   r15
    0x2661693: push   r14
    0x2661695: push   rbx
    0x2661696: push   rax
    0x2661697: mov    r14,rdi
    0x266169a: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x266169f: mov    rdi,rax
    0x26616a2: call   1fab2f0 <GameCore::Map::Instance::RestoreVisualState()@plt>
    0x26616a7: mov    BYTE PTR [rsp+0x7],al
    0x26616ab: lea    rbx,[r14+0x8]
    0x26616af: mov    rdi,rbx
    0x26616b2: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x26616b7: test   eax,eax
    0x26616b9: je     26616e4
    0x26616bb: xor    ebp,ebp
    0x26616bd: nop    DWORD PTR [rax]
    0x26616c0: mov    rdi,rbx
    0x26616c3: mov    esi,ebp
    0x26616c5: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x26616ca: mov    rcx,QWORD PTR [rax]
    0x26616cd: xor    esi,esi
    0x26616cf: mov    rdi,rax
    0x26616d2: call   QWORD PTR [rcx+0x38]
    0x26616d5: add    ebp,0x1
    0x26616d8: mov    rdi,rbx
    0x26616db: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x26616e0: cmp    ebp,eax
    0x26616e2: jb     26616c0
    0x26616e4: mov    rdi,r14
    0x26616e7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26616ec: lea    rdi,[rax+0x18c0]
    0x26616f3: lea    rdx,[rsp+0x7]
    0x26616f8: xor    esi,esi
    0x26616fa: call   1f20440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x26616ff: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2661704: mov    rdi,rax
    0x2661707: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x266170c: mov    r15,rax
    0x266170f: mov    rdi,r15
    0x2661712: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2661717: mov    rbp,rax
    0x266171a: mov    rdi,r15
    0x266171d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2661722: mov    r15,rax
    0x2661725: cmp    rbp,r15
    0x2661728: je     2661746
    0x266172a: nop    WORD PTR [rax+rax*1+0x0]
    0x2661730: mov    rdi,QWORD PTR [rbp+0x0]
    0x2661734: call   1ec0350 <GameCore::Player::Instance::RestoreVisualState()@plt>
    0x2661739: and    BYTE PTR [rsp+0x7],al
    0x266173d: add    rbp,0x8
    0x2661741: cmp    r15,rbp
    0x2661744: jne    2661730
    0x2661746: mov    rdi,rbx
    0x2661749: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x266174e: test   eax,eax
    0x2661750: je     2661787
    0x2661752: xor    ebp,ebp
    0x2661754: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2661760: mov    rdi,rbx
    0x2661763: mov    esi,ebp
    0x2661765: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x266176a: mov    rcx,QWORD PTR [rax]
    0x266176d: mov    esi,0x1
    0x2661772: mov    rdi,rax
    0x2661775: call   QWORD PTR [rcx+0x38]
    0x2661778: add    ebp,0x1
    0x266177b: mov    rdi,rbx
    0x266177e: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x2661783: cmp    ebp,eax
    0x2661785: jb     2661760
    0x2661787: mov    rdi,r14
    0x266178a: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x266178f: lea    rdi,[rax+0x18c0]
    0x2661796: lea    rdx,[rsp+0x7]
    0x266179b: mov    esi,0x1
    0x26617a0: call   1f20440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x26617a5: mov    al,BYTE PTR [rsp+0x7]
    0x26617a9: add    rsp,0x8
    0x26617ad: pop    rbx
    0x26617ae: pop    r14
    0x26617b0: pop    r15
    0x26617b2: pop    rbp
    0x26617b3: ret
    */
    xp2::unimplemented(0x2661690);
}

// XP2 pending 0x26617c0
bool Instance::InitializeVisualState() {
    /* XP2 assembly
    0x26617c0: push   rbp
    0x26617c1: push   r15
    0x26617c3: push   r14
    0x26617c5: push   rbx
    0x26617c6: push   rax
    0x26617c7: mov    r14,rdi
    0x26617ca: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x26617cf: mov    rdi,rax
    0x26617d2: call   1fab2f0 <GameCore::Map::Instance::RestoreVisualState()@plt>
    0x26617d7: mov    BYTE PTR [rsp+0x7],al
    0x26617db: lea    rbx,[r14+0x8]
    0x26617df: mov    rdi,rbx
    0x26617e2: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x26617e7: test   eax,eax
    0x26617e9: je     2661814
    0x26617eb: xor    ebp,ebp
    0x26617ed: nop    DWORD PTR [rax]
    0x26617f0: mov    rdi,rbx
    0x26617f3: mov    esi,ebp
    0x26617f5: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x26617fa: mov    rcx,QWORD PTR [rax]
    0x26617fd: xor    esi,esi
    0x26617ff: mov    rdi,rax
    0x2661802: call   QWORD PTR [rcx+0x40]
    0x2661805: add    ebp,0x1
    0x2661808: mov    rdi,rbx
    0x266180b: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x2661810: cmp    ebp,eax
    0x2661812: jb     26617f0
    0x2661814: mov    rdi,r14
    0x2661817: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x266181c: lea    rdi,[rax+0x18a8]
    0x2661823: lea    rdx,[rsp+0x7]
    0x2661828: xor    esi,esi
    0x266182a: call   1f20440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x266182f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2661834: mov    rdi,rax
    0x2661837: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x266183c: mov    r15,rax
    0x266183f: mov    rdi,r15
    0x2661842: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2661847: mov    rbp,rax
    0x266184a: mov    rdi,r15
    0x266184d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2661852: mov    r15,rax
    0x2661855: cmp    rbp,r15
    0x2661858: je     2661876
    0x266185a: nop    WORD PTR [rax+rax*1+0x0]
    0x2661860: mov    rdi,QWORD PTR [rbp+0x0]
    0x2661864: call   1e8e910 <GameCore::Player::Instance::RestoreVisibility()@plt>
    0x2661869: and    BYTE PTR [rsp+0x7],al
    0x266186d: add    rbp,0x8
    0x2661871: cmp    r15,rbp
    0x2661874: jne    2661860
    0x2661876: mov    rdi,rbx
    0x2661879: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x266187e: test   eax,eax
    0x2661880: je     26618b7
    0x2661882: xor    ebp,ebp
    0x2661884: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2661890: mov    rdi,rbx
    0x2661893: mov    esi,ebp
    0x2661895: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x266189a: mov    rcx,QWORD PTR [rax]
    0x266189d: mov    esi,0x1
    0x26618a2: mov    rdi,rax
    0x26618a5: call   QWORD PTR [rcx+0x40]
    0x26618a8: add    ebp,0x1
    0x26618ab: mov    rdi,rbx
    0x26618ae: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x26618b3: cmp    ebp,eax
    0x26618b5: jb     2661890
    0x26618b7: mov    rdi,r14
    0x26618ba: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26618bf: lea    rdi,[rax+0x18a8]
    0x26618c6: lea    rdx,[rsp+0x7]
    0x26618cb: mov    esi,0x1
    0x26618d0: call   1f20440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Game::Component::VisualStateSequence, bool&)@plt>
    0x26618d5: mov    al,BYTE PTR [rsp+0x7]
    0x26618d9: add    rsp,0x8
    0x26618dd: pop    rbx
    0x26618de: pop    r14
    0x26618e0: pop    r15
    0x26618e2: pop    rbp
    0x26618e3: ret
    */
    xp2::unimplemented(0x26617c0);
}

// XP2 pending 0x2661d00
const char * Instance::GetCurrentTurnPhaseName() const {
    /* XP2 assembly
    0x2661d00: jmp    1eab600 <GameCore::Phase::Processor::GetPhaseName()@plt>
    */
    xp2::unimplemented(0x2661d00);
}

// XP2 pending 0x2661d20
const char * Instance::GetCurrentTurnSegmentName() const {
    /* XP2 assembly
    0x2661d20: jmp    1e90250 <GameCore::Phase::Processor::GetCurrentTurnSegmentName()@plt>
    */
    xp2::unimplemented(0x2661d20);
}

// XP2 pending 0x2661dc0
uint32_t Instance::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) {
    /* XP2 assembly
    0x2661dc0: mov    edi,esi
    0x2661dc2: mov    esi,edx
    0x2661dc4: jmp    1e19ed0 <GameCore::Player::Processor::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool)@plt>
    */
    xp2::unimplemented(0x2661dc0);
}

// XP2 pending 0x2661dd0
uint32_t Instance::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) {
    /* XP2 assembly
    0x2661dd0: mov    edi,esi
    0x2661dd2: mov    esi,edx
    0x2661dd4: jmp    1f61920 <GameCore::Player::Processor::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes, bool)@plt>
    */
    xp2::unimplemented(0x2661dd0);
}

// XP2 pending 0x2661de0
uint32_t Instance::GetBasePhaseTimeLimit() {
    /* XP2 assembly
    0x2661de0: jmp    1e45aa0 <GameCore::Phase::Processor::GetPhaseTimeLimit()@plt>
    */
    xp2::unimplemented(0x2661de0);
}

// XP2 pending 0x2667800
GameCore::GameSummary::Instance & Instance::EditGameSummary() {
    /* XP2 assembly
    0x2667800: mov    rax,QWORD PTR [rdi+0x270]
    0x2667807: ret
    */
    xp2::unimplemented(0x2667800);
}

// XP2 pending 0x2667a40
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2667a40: test   esi,esi
    0x2667a42: sete   al
    0x2667a45: ret
    */
    xp2::unimplemented(0x2667a40);
}

// XP2 pending 0x2667a50
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2667a50: test   esi,esi
    0x2667a52: sete   al
    0x2667a55: ret
    */
    xp2::unimplemented(0x2667a50);
}

// XP2 pending 0x27a1060
const GameCore::Analysis::Manager & Instance::GetAnalysisManager() const {
    /* XP2 assembly
    0x27a1060: mov    rax,QWORD PTR [rdi+0x290]
    0x27a1067: ret
    */
    xp2::unimplemented(0x27a1060);
}

// XP2 pending 0x290d950
GameCore::GameSummary::Instance & Instance::GetGameSummary() {
    /* XP2 assembly
    0x290d950: mov    rax,QWORD PTR [rdi+0x270]
    0x290d957: ret
    */
    xp2::unimplemented(0x290d950);
}

// XP2 pending 0x2cb3d90
GameCore::Game::GameID Instance::GetComponentID() const {
    /* XP2 assembly
    0x2cb3d90: push   rbx
    0x2cb3d91: mov    rbx,rdi
    0x2cb3d94: mov    esi,0xffffffff
    0x2cb3d99: xor    edx,edx
    0x2cb3d9b: mov    ecx,0x4
    0x2cb3da0: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2cb3da5: mov    rax,rbx
    0x2cb3da8: pop    rbx
    0x2cb3da9: ret
    */
    xp2::unimplemented(0x2cb3d90);
}

// XP2 pending 0x2d7b500
const GameCore::GameSummary::Instance & Instance::GetGameSummary() const {
    /* XP2 assembly
    0x2d7b500: mov    rax,QWORD PTR [rdi+0x270]
    0x2d7b507: ret
    */
    xp2::unimplemented(0x2d7b500);
}

// XP2 pending 0x2662420
Instance::ComponentEntry::ComponentEntry() {
    /* XP2 assembly
    0x2662420: push   rbx
    0x2662421: mov    rbx,rdi
    0x2662424: lea    rdi,[rbx+0x8]
    0x2662428: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x266242d: mov    QWORD PTR [rbx+0x30],0x0
    0x2662435: pop    rbx
    0x2662436: ret
    */
    xp2::unimplemented(0x2662420);
}

// XP2 pending 0x2662440
Instance::ComponentEntry::~ComponentEntry() {
    /* XP2 assembly
    0x2662440: push   rbx
    0x2662441: mov    rbx,rdi
    0x2662444: lea    rdi,[rbx+0x10]
    0x2662448: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x266244d: add    rbx,0x8
    0x2662451: mov    rdi,rbx
    0x2662454: pop    rbx
    0x2662455: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2662440);
}

// XP2 pending 0x2694ec0
Instance::ComponentEntry::ComponentEntry(Instance::ComponentEntry &&) {
    /* XP2 assembly
    0x2694ec0: push   r14
    0x2694ec2: push   rbx
    0x2694ec3: push   rax
    0x2694ec4: mov    r14,rsi
    0x2694ec7: mov    rbx,rdi
    0x2694eca: mov    eax,DWORD PTR [r14]
    0x2694ecd: mov    DWORD PTR [rbx],eax
    0x2694ecf: lea    rdi,[rbx+0x8]
    0x2694ed3: lea    rsi,[r14+0x8]
    0x2694ed7: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2694edc: add    rbx,0x10
    0x2694ee0: add    r14,0x10
    0x2694ee4: mov    rdi,rbx
    0x2694ee7: mov    rsi,r14
    0x2694eea: add    rsp,0x8
    0x2694eee: pop    rbx
    0x2694eef: pop    r14
    0x2694ef1: jmp    1f88990 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()>&&)@plt>
    */
    xp2::unimplemented(0x2694ec0);
}

} // namespace xp2::GameCore::Game

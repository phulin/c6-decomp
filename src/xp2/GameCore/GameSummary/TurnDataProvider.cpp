#include "xp2/GameCore/GameSummary/TurnDataProvider.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2645870
// XP2 pending 0x2d348e0
TurnDataProvider::~TurnDataProvider() {
    /* XP2 assembly
    0x2645870: push   rbx
    0x2645871: mov    rbx,rdi
    0x2645874: mov    rax,QWORD PTR [rip+0x14cdb0d]        # 3b13388 <vtable for GameCore::GameSummary::TurnDataProvider+0x1c980>
    0x264587b: add    rax,0x10
    0x264587f: mov    QWORD PTR [rbx],rax
    0x2645882: lea    rdi,[rbx+0x10]
    0x2645886: call   1f986f0 <std::__1::__vector_base<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::~__vector_base()@plt>
    0x264588b: mov    rdi,rbx
    0x264588e: pop    rbx
    0x264588f: jmp    1ea4d80 <GameCore::GameSummary::IDataProvider::~IDataProvider()@plt>
    */
    /* XP2 assembly
    0x2d348e0: push   rbx
    0x2d348e1: mov    rbx,rdi
    0x2d348e4: call   1ed04c0 <GameCore::GameSummary::TurnDataProvider::~TurnDataProvider()@plt>
    0x2d348e9: mov    rdi,rbx
    0x2d348ec: pop    rbx
    0x2d348ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2645870);
}

// XP2 pending 0x26458c0
bool TurnDataProvider::CanInitialize() const {
    /* XP2 assembly
    0x26458c0: mov    al,0x1
    0x26458c2: ret
    */
    xp2::unimplemented(0x26458c0);
}

// XP2 pending 0x26458d0
bool TurnDataProvider::IncludeMajors() const {
    /* XP2 assembly
    0x26458d0: mov    al,0x1
    0x26458d2: ret
    */
    xp2::unimplemented(0x26458d0);
}

// XP2 pending 0x26458e0
bool TurnDataProvider::IncludeMinors() const {
    /* XP2 assembly
    0x26458e0: xor    eax,eax
    0x26458e2: ret
    */
    xp2::unimplemented(0x26458e0);
}

// XP2 pending 0x26458f0
bool TurnDataProvider::IncludeTrivial() const {
    /* XP2 assembly
    0x26458f0: xor    eax,eax
    0x26458f2: ret
    */
    xp2::unimplemented(0x26458f0);
}

// XP2 pending 0x2645cc0
TurnDataProvider::TurnDataProvider() {
    /* XP2 assembly
    0x2645cc0: push   rbx
    0x2645cc1: mov    rbx,rdi
    0x2645cc4: call   1e81370 <GameCore::GameSummary::IDataProvider::IDataProvider()@plt>
    0x2645cc9: mov    rax,QWORD PTR [rip+0x14cd6b8]        # 3b13388 <vtable for GameCore::GameSummary::TurnDataProvider+0x1c980>
    0x2645cd0: add    rax,0x10
    0x2645cd4: mov    QWORD PTR [rbx],rax
    0x2645cd7: xorps  xmm0,xmm0
    0x2645cda: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2645cde: mov    QWORD PTR [rbx+0x20],0x0
    0x2645ce6: pop    rbx
    0x2645ce7: ret
    */
    xp2::unimplemented(0x2645cc0);
}

// XP2 pending 0x2d343f0
bool TurnDataProvider::Initialize(GameCore::GameSummary::Instance * instance) {
    /* XP2 assembly
    0x2d343f0: push   r15
    0x2d343f2: push   r14
    0x2d343f4: push   rbx
    0x2d343f5: sub    rsp,0x40
    0x2d343f9: mov    rbx,rsi
    0x2d343fc: mov    r15,rdi
    0x2d343ff: mov    rax,QWORD PTR [r15]
    0x2d34402: call   QWORD PTR [rax+0x28]
    0x2d34405: test   al,al
    0x2d34407: je     2d34479
    0x2d34409: mov    QWORD PTR [r15+0x8],rbx
    0x2d3440d: test   rbx,rbx
    0x2d34410: je     2d34479
    0x2d34412: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34417: mov    r14,rax
    0x2d3441a: test   r14,r14
    0x2d3441d: je     2d34479
    0x2d3441f: mov    rax,QWORD PTR [r15]
    0x2d34422: mov    rdi,r15
    0x2d34425: mov    rsi,r14
    0x2d34428: call   QWORD PTR [rax+0x30]
    0x2d3442b: test   al,al
    0x2d3442d: je     2d34479
    0x2d3442f: mov    rdi,r14
    0x2d34432: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2d34437: lea    rbx,[rax+0x708]
    0x2d3443e: lea    r14,[rsp+0x10]
    0x2d34443: mov    rdi,r14
    0x2d34446: mov    rsi,r15
    0x2d34449: call   2d344e0 <std::__1::function<void (unsigned int)>::function<GameCore::GameSummary::TurnDataProvider::Initialize(GameCore::GameSummary::Instance*)::$_0, void>(GameCore::GameSummary::TurnDataProvider::Initialize(GameCore::GameSummary::Instance*)::$_0)>
    0x2d3444e: mov    rdi,rsp
    0x2d34451: mov    rsi,rbx
    0x2d34454: mov    rdx,r14
    0x2d34457: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2d3445c: mov    rsi,rsp
    0x2d3445f: mov    rdi,r15
    0x2d34462: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x2d34467: mov    rdi,rsp
    0x2d3446a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2d3446f: lea    rdi,[rsp+0x10]
    0x2d34474: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2d34479: xor    eax,eax
    0x2d3447b: add    rsp,0x40
    0x2d3447f: pop    rbx
    0x2d34480: pop    r14
    0x2d34482: pop    r15
    0x2d34484: ret
    0x2d34485: mov    rbx,rax
    0x2d34488: mov    rdi,rsp
    0x2d3448b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2d34490: jmp    2d34495
    0x2d34492: mov    rbx,rax
    0x2d34495: lea    rdi,[rsp+0x10]
    0x2d3449a: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2d3449f: mov    rdi,rbx
    0x2d344a2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d343f0);
}

// XP2 pending 0x2d344b0
void TurnDataProvider::Track(GameCore::Message::Handle && handle) {
    /* XP2 assembly
    0x2d344b0: push   rbx
    0x2d344b1: mov    rbx,rdi
    0x2d344b4: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d344b8: cmp    rdi,QWORD PTR [rbx+0x20]
    0x2d344bc: jae    2d344ca
    0x2d344be: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x2d344c3: add    QWORD PTR [rbx+0x18],0x10
    0x2d344c8: pop    rbx
    0x2d344c9: ret
    0x2d344ca: add    rbx,0x10
    0x2d344ce: mov    rdi,rbx
    0x2d344d1: pop    rbx
    0x2d344d2: jmp    1ee4a30 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__push_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    */
    xp2::unimplemented(0x2d344b0);
}

// XP2 pending 0x2d34500
void TurnDataProvider::Shutdown() {
    /* XP2 assembly
    0x2d34500: push   r15
    0x2d34502: push   r14
    0x2d34504: push   r12
    0x2d34506: push   rbx
    0x2d34507: push   rax
    0x2d34508: mov    r14,rdi
    0x2d3450b: mov    rbx,QWORD PTR [r14+0x10]
    0x2d3450f: mov    r15,QWORD PTR [r14+0x18]
    0x2d34513: cmp    rbx,r15
    0x2d34516: je     2d34531
    0x2d34518: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d34520: mov    rdi,rbx
    0x2d34523: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2d34528: add    rbx,0x10
    0x2d3452c: cmp    r15,rbx
    0x2d3452f: jne    2d34520
    0x2d34531: mov    r15,QWORD PTR [r14+0x10]
    0x2d34535: mov    rbx,QWORD PTR [r14+0x18]
    0x2d34539: cmp    rbx,r15
    0x2d3453c: je     2d34562
    0x2d3453e: mov    r12,r15
    0x2d34541: sub    r12,rbx
    0x2d34544: add    rbx,0xfffffffffffffff0
    0x2d34548: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d34550: mov    rdi,rbx
    0x2d34553: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2d34558: add    rbx,0xfffffffffffffff0
    0x2d3455c: add    r12,0x10
    0x2d34560: jne    2d34550
    0x2d34562: mov    QWORD PTR [r14+0x18],r15
    0x2d34566: mov    QWORD PTR [r14+0x8],0x0
    0x2d3456e: add    rsp,0x8
    0x2d34572: pop    rbx
    0x2d34573: pop    r12
    0x2d34575: pop    r14
    0x2d34577: pop    r15
    0x2d34579: ret
    */
    xp2::unimplemented(0x2d34500);
}

// XP2 pending 0x2d34580
bool TurnDataProvider::IsValidPlayer(const GameCore::Player::Instance & player) const {
    /* XP2 assembly
    0x2d34580: push   rbp
    0x2d34581: push   r15
    0x2d34583: push   r14
    0x2d34585: push   r12
    0x2d34587: push   rbx
    0x2d34588: mov    rbp,rsi
    0x2d3458b: mov    rbx,rdi
    0x2d3458e: mov    rax,QWORD PTR [rbx]
    0x2d34591: call   QWORD PTR [rax+0x38]
    0x2d34594: mov    r12d,eax
    0x2d34597: mov    rax,QWORD PTR [rbx]
    0x2d3459a: mov    rdi,rbx
    0x2d3459d: call   QWORD PTR [rax+0x40]
    0x2d345a0: mov    r14d,eax
    0x2d345a3: mov    rax,QWORD PTR [rbx]
    0x2d345a6: mov    rdi,rbx
    0x2d345a9: call   QWORD PTR [rax+0x48]
    0x2d345ac: mov    r15d,eax
    0x2d345af: mov    rdi,rbp
    0x2d345b2: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2d345b7: mov    ebx,eax
    0x2d345b9: mov    rdi,rbp
    0x2d345bc: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x2d345c1: test   r12b,bl
    0x2d345c4: jne    2d345db
    0x2d345c6: and    r14b,al
    0x2d345c9: jne    2d345db
    0x2d345cb: xor    r15b,0x1
    0x2d345cf: or     bl,r15b
    0x2d345d2: or     bl,al
    0x2d345d4: xor    bl,0x1
    0x2d345d7: mov    eax,ebx
    0x2d345d9: jmp    2d345dd
    0x2d345db: mov    al,0x1
    0x2d345dd: pop    rbx
    0x2d345de: pop    r12
    0x2d345e0: pop    r14
    0x2d345e2: pop    r15
    0x2d345e4: pop    rbp
    0x2d345e5: ret
    */
    xp2::unimplemented(0x2d34580);
}

// XP2 pending 0x2d345f0
bool TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2d345f0: push   rbp
    0x2d345f1: push   rbx
    0x2d345f2: push   rax
    0x2d345f3: mov    ebp,esi
    0x2d345f5: mov    rbx,rdi
    0x2d345f8: cmp    ebp,0xffffffff
    0x2d345fb: je     2d3462f
    0x2d345fd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34602: test   rax,rax
    0x2d34605: je     2d3462f
    0x2d34607: mov    rdi,rax
    0x2d3460a: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2d3460f: mov    rdi,rax
    0x2d34612: mov    esi,ebp
    0x2d34614: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2d34619: test   rax,rax
    0x2d3461c: je     2d3462f
    0x2d3461e: mov    rdi,rbx
    0x2d34621: mov    rsi,rax
    0x2d34624: add    rsp,0x8
    0x2d34628: pop    rbx
    0x2d34629: pop    rbp
    0x2d3462a: jmp    1e79c00 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::Player::Instance const&) const@plt>
    0x2d3462f: xor    eax,eax
    0x2d34631: add    rsp,0x8
    0x2d34635: pop    rbx
    0x2d34636: pop    rbp
    0x2d34637: ret
    */
    xp2::unimplemented(0x2d345f0);
}

// XP2 pending 0x2d34640
int TurnDataProvider::GetCurrentGameTurn() const {
    /* XP2 assembly
    0x2d34640: push   rax
    0x2d34641: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34646: test   rax,rax
    0x2d34649: je     2d34654
    0x2d3464b: mov    rdi,rax
    0x2d3464e: pop    rax
    0x2d3464f: jmp    1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2d34654: mov    eax,0xffffffff
    0x2d34659: pop    rcx
    0x2d3465a: ret
    */
    xp2::unimplemented(0x2d34640);
}

// XP2 pending 0x2d34660
GameCore::GameSummary::Instance & TurnDataProvider::GetGameSummary() {
    /* XP2 assembly
    0x2d34660: mov    rax,QWORD PTR [rdi+0x8]
    0x2d34664: ret
    */
    xp2::unimplemented(0x2d34660);
}

// XP2 pending 0x2d34670
void TurnDataProvider::OnGameTurnStarted(unsigned int iTurn) {
    /* XP2 assembly
    0x2d34670: push   rbp
    0x2d34671: push   r15
    0x2d34673: push   r14
    0x2d34675: push   r13
    0x2d34677: push   r12
    0x2d34679: push   rbx
    0x2d3467a: push   rax
    0x2d3467b: mov    DWORD PTR [rsp+0x4],esi
    0x2d3467f: mov    rbx,rdi
    0x2d34682: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34687: mov    rbp,rax
    0x2d3468a: test   rbp,rbp
    0x2d3468d: je     2d34769
    0x2d34693: mov    rax,QWORD PTR [rbx]
    0x2d34696: mov    rdi,rbx
    0x2d34699: mov    rsi,rbp
    0x2d3469c: mov    edx,DWORD PTR [rsp+0x4]
    0x2d346a0: call   QWORD PTR [rax+0x50]
    0x2d346a3: mov    rdi,rbp
    0x2d346a6: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2d346ab: mov    rdi,rax
    0x2d346ae: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2d346b3: mov    r15,rax
    0x2d346b6: mov    rax,QWORD PTR [rbx]
    0x2d346b9: mov    rdi,rbx
    0x2d346bc: call   QWORD PTR [rax+0x38]
    0x2d346bf: mov    BYTE PTR [rsp+0x3],al
    0x2d346c3: mov    rax,QWORD PTR [rbx]
    0x2d346c6: mov    rdi,rbx
    0x2d346c9: call   QWORD PTR [rax+0x40]
    0x2d346cc: mov    BYTE PTR [rsp+0x2],al
    0x2d346d0: mov    rax,QWORD PTR [rbx]
    0x2d346d3: mov    rdi,rbx
    0x2d346d6: call   QWORD PTR [rax+0x48]
    0x2d346d9: mov    r12d,eax
    0x2d346dc: mov    rdi,r15
    0x2d346df: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2d346e4: mov    rbp,rax
    0x2d346e7: mov    rdi,r15
    0x2d346ea: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2d346ef: mov    r13,rax
    0x2d346f2: cmp    rbp,r13
    0x2d346f5: je     2d34769
    0x2d346f7: xor    r12b,0x1
    0x2d346fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d34700: mov    rdi,QWORD PTR [rbp+0x0]
    0x2d34704: test   rdi,rdi
    0x2d34707: je     2d34760
    0x2d34709: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2d3470e: test   al,al
    0x2d34710: je     2d34760
    0x2d34712: mov    rdi,QWORD PTR [rbp+0x0]
    0x2d34716: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2d3471b: mov    r14d,eax
    0x2d3471e: mov    r15d,r14d
    0x2d34721: or     r15b,r12b
    0x2d34724: mov    rdi,QWORD PTR [rbp+0x0]
    0x2d34728: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x2d3472d: or     r15b,al
    0x2d34730: cmp    r15b,0x1
    0x2d34734: jne    2d34743
    0x2d34736: and    r14b,BYTE PTR [rsp+0x3]
    0x2d3473b: jne    2d34743
    0x2d3473d: and    al,BYTE PTR [rsp+0x2]
    0x2d34741: je     2d34760
    0x2d34743: mov    rax,QWORD PTR [rbx]
    0x2d34746: mov    rsi,QWORD PTR [rbp+0x0]
    0x2d3474a: mov    rdi,rbx
    0x2d3474d: mov    edx,DWORD PTR [rsp+0x4]
    0x2d34751: call   QWORD PTR [rax+0x58]
    0x2d34754: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d34760: add    rbp,0x8
    0x2d34764: cmp    r13,rbp
    0x2d34767: jne    2d34700
    0x2d34769: add    rsp,0x8
    0x2d3476d: pop    rbx
    0x2d3476e: pop    r12
    0x2d34770: pop    r13
    0x2d34772: pop    r14
    0x2d34774: pop    r15
    0x2d34776: pop    rbp
    0x2d34777: ret
    */
    xp2::unimplemented(0x2d34670);
}

// XP2 pending 0x2d34900
void TurnDataProvider::ProvideData() {
    /* XP2 assembly
    0x2d34900: ret
    */
    xp2::unimplemented(0x2d34900);
}

// XP2 pending 0x2d34910
bool TurnDataProvider::Initialize(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2d34910: mov    al,0x1
    0x2d34912: ret
    */
    xp2::unimplemented(0x2d34910);
}

// XP2 pending 0x2d34920
void TurnDataProvider::CollectGameTurnData(GameCore::Game::Instance & game, int iTurn) {
    /* XP2 assembly
    0x2d34920: ret
    */
    xp2::unimplemented(0x2d34920);
}

// XP2 pending 0x2d34930
void TurnDataProvider::CollectPlayerTurnData(GameCore::Player::Instance & player, int iTurn) {
    /* XP2 assembly
    0x2d34930: ret
    */
    xp2::unimplemented(0x2d34930);
}

} // namespace xp2::GameCore::GameSummary

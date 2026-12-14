#include "xp2/GameCore/Player/Instance.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x1fcc8d0
GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() {
    /* XP2 assembly
    0x1fcc8d0: mov    rax,QWORD PTR [rdi+0x678]
    0x1fcc8d7: ret
    */
    xp2::unimplemented(0x1fcc8d0);
}

// XP2 pending 0x1fcca90
GameCore::AI::Control::Manager & Instance::GetAiControlManager() {
    /* XP2 assembly
    0x1fcca90: mov    rax,QWORD PTR [rdi+0x6b8]
    0x1fcca97: ret
    */
    xp2::unimplemented(0x1fcca90);
}

// XP2 pending 0x1fccde0
GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() {
    /* XP2 assembly
    0x1fccde0: mov    rax,QWORD PTR [rdi+0x6b0]
    0x1fccde7: ret
    */
    xp2::unimplemented(0x1fccde0);
}

// XP2 pending 0x1fcce80
GameCore::AI::Military & Instance::GetMilitaryAI() {
    /* XP2 assembly
    0x1fcce80: mov    rax,QWORD PTR [rdi+0x688]
    0x1fcce87: ret
    */
    xp2::unimplemented(0x1fcce80);
}

// XP2 pending 0x1fcd150
const GameCore::AI::Targets & Instance::GetTargets() const {
    /* XP2 assembly
    0x1fcd150: mov    rax,QWORD PTR [rdi+0x6a0]
    0x1fcd157: ret
    */
    xp2::unimplemented(0x1fcd150);
}

// XP2 pending 0x1fceb10
GameCore::AI::CultureAi & Instance::GetCultureAI() {
    /* XP2 assembly
    0x1fceb10: mov    rax,QWORD PTR [rdi+0x660]
    0x1fceb17: ret
    */
    xp2::unimplemented(0x1fceb10);
}

// XP2 pending 0x1fcebf0
GameCore::AI::Research & Instance::GetResearchAI() {
    /* XP2 assembly
    0x1fcebf0: mov    rax,QWORD PTR [rdi+0x690]
    0x1fcebf7: ret
    */
    xp2::unimplemented(0x1fcebf0);
}

// XP2 pending 0x1fd02a0
GameCore::Player::Signals & Instance::GetSignals() {
    /* XP2 assembly
    0x1fd02a0: mov    rax,QWORD PTR [rdi+0x7a0]
    0x1fd02a7: ret
    */
    xp2::unimplemented(0x1fd02a0);
}

// XP2 pending 0x1fe23c0
const GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() const {
    /* XP2 assembly
    0x1fe23c0: mov    rax,QWORD PTR [rdi+0x678]
    0x1fe23c7: ret
    */
    xp2::unimplemented(0x1fe23c0);
}

// XP2 pending 0x1fe2560
const GameCore::AI::Research & Instance::GetResearchAI() const {
    /* XP2 assembly
    0x1fe2560: mov    rax,QWORD PTR [rdi+0x690]
    0x1fe2567: ret
    */
    xp2::unimplemented(0x1fe2560);
}

// XP2 pending 0x1fe2580
const GameCore::AI::CultureAi & Instance::GetCultureAI() const {
    /* XP2 assembly
    0x1fe2580: mov    rax,QWORD PTR [rdi+0x660]
    0x1fe2587: ret
    */
    xp2::unimplemented(0x1fe2580);
}

// XP2 pending 0x1fe2640
const GameCore::AI::Military & Instance::GetMilitaryAI() const {
    /* XP2 assembly
    0x1fe2640: mov    rax,QWORD PTR [rdi+0x688]
    0x1fe2647: ret
    */
    xp2::unimplemented(0x1fe2640);
}

// XP2 pending 0x1fe50a0
GameCore::AI::Economic & Instance::GetEconomicAI() {
    /* XP2 assembly
    0x1fe50a0: mov    rax,QWORD PTR [rdi+0x670]
    0x1fe50a7: ret
    */
    xp2::unimplemented(0x1fe50a0);
}

// XP2 pending 0x1fe5110
const GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() const {
    /* XP2 assembly
    0x1fe5110: mov    rax,QWORD PTR [rdi+0x668]
    0x1fe5117: ret
    */
    xp2::unimplemented(0x1fe5110);
}

// XP2 pending 0x1fe58f0
const GameCore::AI::Control::Manager & Instance::GetAiControlManager() const {
    /* XP2 assembly
    0x1fe58f0: mov    rax,QWORD PTR [rdi+0x6b8]
    0x1fe58f7: ret
    */
    xp2::unimplemented(0x1fe58f0);
}

// XP2 pending 0x2020230
GameCore::AI::Planning::Manager & Instance::EditUnitPlanning() {
    /* XP2 assembly
    0x2020230: mov    rax,QWORD PTR [rdi+0x6a8]
    0x2020237: ret
    */
    xp2::unimplemented(0x2020230);
}

// XP2 pending 0x2020280
GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() {
    /* XP2 assembly
    0x2020280: mov    rax,QWORD PTR [rdi+0x668]
    0x2020287: ret
    */
    xp2::unimplemented(0x2020280);
}

// XP2 pending 0x20204a0
GameCore::AI::Homeland & Instance::GetHomelandAI() {
    /* XP2 assembly
    0x20204a0: mov    rax,QWORD PTR [rdi+0x680]
    0x20204a7: ret
    */
    xp2::unimplemented(0x20204a0);
}

// XP2 pending 0x2020570
GameCore::AI::Tactical & Instance::GetTacticalAI() {
    /* XP2 assembly
    0x2020570: mov    rax,QWORD PTR [rdi+0x698]
    0x2020577: ret
    */
    xp2::unimplemented(0x2020570);
}

// XP2 pending 0x208ea40
const GameCore::Player::WMDs & Instance::GetWMDs() const {
    /* XP2 assembly
    0x208ea40: mov    rax,QWORD PTR [rdi+0x760]
    0x208ea47: ret
    */
    xp2::unimplemented(0x208ea40);
}

// XP2 pending 0x208ea90
const GameCore::AI::Economic & Instance::GetEconomicAI() const {
    /* XP2 assembly
    0x208ea90: mov    rax,QWORD PTR [rdi+0x670]
    0x208ea97: ret
    */
    xp2::unimplemented(0x208ea90);
}

// XP2 pending 0x20f31f0
const GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() const {
    /* XP2 assembly
    0x20f31f0: mov    rax,QWORD PTR [rdi+0x6b0]
    0x20f31f7: ret
    */
    xp2::unimplemented(0x20f31f0);
}

// XP2 pending 0x21269d0
const GameCore::AI::InfluenceMap & Instance::GetInfluenceMap() const {
    /* XP2 assembly
    0x21269d0: mov    rax,QWORD PTR [rdi+0x6c0]
    0x21269d7: ret
    */
    xp2::unimplemented(0x21269d0);
}

// XP2 pending 0x2421ef0
GameCore::Player::WMDs & Instance::EditWMDs() {
    /* XP2 assembly
    0x2421ef0: mov    rax,QWORD PTR [rdi+0x760]
    0x2421ef7: ret
    */
    xp2::unimplemented(0x2421ef0);
}

// XP2 pending 0x24245b0
GameCore::Player::Heroes & Instance::EditHeroes() {
    /* XP2 assembly
    0x24245b0: mov    rax,QWORD PTR [rdi+0x770]
    0x24245b7: ret
    */
    xp2::unimplemented(0x24245b0);
}

// XP2 pending 0x265a690
const GameCore::Player::Heroes & Instance::GetHeroes() const {
    /* XP2 assembly
    0x265a690: mov    rax,QWORD PTR [rdi+0x770]
    0x265a697: ret
    */
    xp2::unimplemented(0x265a690);
}

// XP2 pending 0x27a30a0
const GameCore::Player::NameManager & Instance::GetNameManager() const {
    /* XP2 assembly
    0x27a30a0: mov    rax,QWORD PTR [rdi+0x6e0]
    0x27a30a7: ret
    */
    xp2::unimplemented(0x27a30a0);
}

// XP2 pending 0x2974bb0
GameCore::Player::NameManager & Instance::EditNameManager() {
    /* XP2 assembly
    0x2974bb0: mov    rax,QWORD PTR [rdi+0x6e0]
    0x2974bb7: ret
    */
    xp2::unimplemented(0x2974bb0);
}

// XP2 pending 0x2b2f4a0
Instance::~Instance() {
    /* XP2 assembly
    0x2b2f4a0: push   rbx
    0x2b2f4a1: mov    rbx,rdi
    0x2b2f4a4: call   1fa05a0 <GameCore::Player::Instance::~Instance()@plt>
    0x2b2f4a9: mov    rdi,rbx
    0x2b2f4ac: pop    rbx
    0x2b2f4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2b2f4a0);
}

// XP2 pending 0x2b30cd0
void Instance::InitializeAiSystems() {
    /* XP2 assembly
    0x2b30cd0: push   rbx
    0x2b30cd1: mov    rbx,rdi
    0x2b30cd4: call   1f14190 <GameCore::AI::GlobalAi::IsInstanced()@plt>
    0x2b30cd9: test   al,al
    0x2b30cdb: je     2b30ddd
    0x2b30ce1: call   1f5c540 <GameCore::AI::GlobalAi::Get()@plt>
    0x2b30ce6: mov    rdi,rax
    0x2b30ce9: call   1eb0d80 <GameCore::AI::GlobalAi::IsInitialized() const@plt>
    0x2b30cee: test   al,al
    0x2b30cf0: je     2b30ddd
    0x2b30cf6: mov    rdi,QWORD PTR [rbx+0x6b8]
    0x2b30cfd: mov    rsi,rbx
    0x2b30d00: call   1ef3fe0 <GameCore::AI::Control::Manager::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d05: mov    rdi,QWORD PTR [rbx+0x6a8]
    0x2b30d0c: mov    rsi,rbx
    0x2b30d0f: call   1e19310 <GameCore::AI::Planning::Manager::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d14: mov    rdi,QWORD PTR [rbx+0x6c0]
    0x2b30d1b: mov    rsi,rbx
    0x2b30d1e: call   1f90ad0 <GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d23: mov    rdi,QWORD PTR [rbx+0x658]
    0x2b30d2a: mov    rsi,rbx
    0x2b30d2d: call   1f59e30 <GameCore::AI::CityManager::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d32: mov    rdi,QWORD PTR [rbx+0x660]
    0x2b30d39: mov    rsi,rbx
    0x2b30d3c: call   1e9e270 <GameCore::AI::CultureAi::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d41: mov    rdi,QWORD PTR [rbx+0x668]
    0x2b30d48: mov    rsi,rbx
    0x2b30d4b: call   1eb1690 <GameCore::AI::Diplomatic::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d50: mov    rdi,QWORD PTR [rbx+0x670]
    0x2b30d57: mov    rsi,rbx
    0x2b30d5a: call   1f18260 <GameCore::AI::Economic::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d5f: mov    rdi,rbx
    0x2b30d62: call   1e8f930 <GameCore::AI::Governors::Edit(GameCore::Player::IInstance*)@plt>
    0x2b30d67: mov    rcx,QWORD PTR [rax]
    0x2b30d6a: mov    rdi,rax
    0x2b30d6d: mov    rsi,rbx
    0x2b30d70: call   QWORD PTR [rcx+0x10]
    0x2b30d73: mov    rdi,QWORD PTR [rbx+0x678]
    0x2b30d7a: mov    rsi,rbx
    0x2b30d7d: call   1f5f170 <GameCore::AI::GrandStrategic::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d82: mov    rdi,QWORD PTR [rbx+0x680]
    0x2b30d89: mov    rsi,rbx
    0x2b30d8c: call   1e69300 <GameCore::AI::Homeland::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d91: mov    rdi,QWORD PTR [rbx+0x688]
    0x2b30d98: mov    rsi,rbx
    0x2b30d9b: call   1f86c30 <GameCore::AI::Military::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30da0: mov    rdi,QWORD PTR [rbx+0x690]
    0x2b30da7: mov    rsi,rbx
    0x2b30daa: call   1ec4660 <GameCore::AI::Research::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30daf: mov    rdi,QWORD PTR [rbx+0x698]
    0x2b30db6: mov    rsi,rbx
    0x2b30db9: call   1e12120 <GameCore::AI::Tactical::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30dbe: mov    rdi,QWORD PTR [rbx+0x6a0]
    0x2b30dc5: mov    rsi,rbx
    0x2b30dc8: call   1e05460 <GameCore::AI::Targets::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30dcd: mov    rdi,QWORD PTR [rbx+0x6b0]
    0x2b30dd4: mov    rsi,rbx
    0x2b30dd7: pop    rbx
    0x2b30dd8: jmp    1ec92f0 <GameCore::AI::BehaviorTree::Manager::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30ddd: pop    rbx
    0x2b30dde: ret
    */
    xp2::unimplemented(0x2b30cd0);
}

// XP2 pending 0x2b312f0
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2b312f0: push   r15
    0x2b312f2: push   r14
    0x2b312f4: push   r13
    0x2b312f6: push   r12
    0x2b312f8: push   rbx
    0x2b312f9: sub    rsp,0x10
    0x2b312fd: mov    r14,rdi
    0x2b31300: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2b31305: mov    r15,rax
    0x2b31308: mov    rdi,r15
    0x2b3130b: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2b31310: mov    QWORD PTR [rsp+0x8],rax
    0x2b31315: mov    rdi,r15
    0x2b31318: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b3131d: mov    QWORD PTR [rsp],rax
    0x2b31321: lea    rdi,[rsp+0x8]
    0x2b31326: mov    rsi,rsp
    0x2b31329: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b3132e: mov    bl,0x1
    0x2b31330: test   al,al
    0x2b31332: je     2b31375
    0x2b31334: mov    bl,0x1
    0x2b31336: lea    r12,[rsp+0x8]
    0x2b3133b: mov    r13,rsp
    0x2b3133e: xchg   ax,ax
    0x2b31340: mov    rdi,r12
    0x2b31343: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b31348: mov    rdi,rax
    0x2b3134b: call   1e8d1b0 <GameCore::City::Instance::RestoreVisualState()@plt>
    0x2b31350: and    bl,al
    0x2b31352: mov    rdi,r12
    0x2b31355: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b3135a: mov    rdi,r15
    0x2b3135d: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b31362: mov    QWORD PTR [rsp],rax
    0x2b31366: mov    rdi,r12
    0x2b31369: mov    rsi,r13
    0x2b3136c: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31371: test   al,al
    0x2b31373: jne    2b31340
    0x2b31375: mov    rdi,r14
    0x2b31378: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2b3137d: mov    r14,rax
    0x2b31380: mov    rdi,r14
    0x2b31383: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2b31388: mov    QWORD PTR [rsp+0x8],rax
    0x2b3138d: mov    rdi,r14
    0x2b31390: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b31395: mov    QWORD PTR [rsp],rax
    0x2b31399: lea    rdi,[rsp+0x8]
    0x2b3139e: mov    rsi,rsp
    0x2b313a1: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b313a6: test   al,al
    0x2b313a8: je     2b313f5
    0x2b313aa: lea    r15,[rsp+0x8]
    0x2b313af: mov    r12,rsp
    0x2b313b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b313c0: mov    rdi,r15
    0x2b313c3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b313c8: mov    rdi,rax
    0x2b313cb: call   1ed2ef0 <GameCore::Unit::Instance::RestoreVisualState()@plt>
    0x2b313d0: and    bl,al
    0x2b313d2: mov    rdi,r15
    0x2b313d5: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b313da: mov    rdi,r14
    0x2b313dd: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b313e2: mov    QWORD PTR [rsp],rax
    0x2b313e6: mov    rdi,r15
    0x2b313e9: mov    rsi,r12
    0x2b313ec: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b313f1: test   al,al
    0x2b313f3: jne    2b313c0
    0x2b313f5: mov    eax,ebx
    0x2b313f7: add    rsp,0x10
    0x2b313fb: pop    rbx
    0x2b313fc: pop    r12
    0x2b313fe: pop    r13
    0x2b31400: pop    r14
    0x2b31402: pop    r15
    0x2b31404: ret
    */
    xp2::unimplemented(0x2b312f0);
}

// XP2 pending 0x2b31410
bool Instance::RestoreVisibility() {
    /* XP2 assembly
    0x2b31410: push   r15
    0x2b31412: push   r14
    0x2b31414: push   r13
    0x2b31416: push   r12
    0x2b31418: push   rbx
    0x2b31419: sub    rsp,0x10
    0x2b3141d: mov    r14,rdi
    0x2b31420: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2b31425: mov    r15,rax
    0x2b31428: mov    rdi,r15
    0x2b3142b: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2b31430: mov    QWORD PTR [rsp+0x8],rax
    0x2b31435: mov    rdi,r15
    0x2b31438: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b3143d: mov    QWORD PTR [rsp],rax
    0x2b31441: lea    rdi,[rsp+0x8]
    0x2b31446: mov    rsi,rsp
    0x2b31449: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b3144e: mov    bl,0x1
    0x2b31450: test   al,al
    0x2b31452: je     2b31495
    0x2b31454: mov    bl,0x1
    0x2b31456: lea    r12,[rsp+0x8]
    0x2b3145b: mov    r13,rsp
    0x2b3145e: xchg   ax,ax
    0x2b31460: mov    rdi,r12
    0x2b31463: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b31468: mov    rdi,rax
    0x2b3146b: call   1f605e0 <GameCore::City::Instance::RestoreVisibility()@plt>
    0x2b31470: and    bl,al
    0x2b31472: mov    rdi,r12
    0x2b31475: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b3147a: mov    rdi,r15
    0x2b3147d: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b31482: mov    QWORD PTR [rsp],rax
    0x2b31486: mov    rdi,r12
    0x2b31489: mov    rsi,r13
    0x2b3148c: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31491: test   al,al
    0x2b31493: jne    2b31460
    0x2b31495: mov    rdi,r14
    0x2b31498: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2b3149d: mov    r14,rax
    0x2b314a0: mov    rdi,r14
    0x2b314a3: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2b314a8: mov    QWORD PTR [rsp+0x8],rax
    0x2b314ad: mov    rdi,r14
    0x2b314b0: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b314b5: mov    QWORD PTR [rsp],rax
    0x2b314b9: lea    rdi,[rsp+0x8]
    0x2b314be: mov    rsi,rsp
    0x2b314c1: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b314c6: test   al,al
    0x2b314c8: je     2b31515
    0x2b314ca: lea    r15,[rsp+0x8]
    0x2b314cf: mov    r12,rsp
    0x2b314d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b314e0: mov    rdi,r15
    0x2b314e3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b314e8: mov    rdi,rax
    0x2b314eb: call   1f1ab10 <GameCore::Unit::Instance::RestoreVisibility()@plt>
    0x2b314f0: and    bl,al
    0x2b314f2: mov    rdi,r15
    0x2b314f5: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b314fa: mov    rdi,r14
    0x2b314fd: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b31502: mov    QWORD PTR [rsp],rax
    0x2b31506: mov    rdi,r15
    0x2b31509: mov    rsi,r12
    0x2b3150c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31511: test   al,al
    0x2b31513: jne    2b314e0
    0x2b31515: mov    eax,ebx
    0x2b31517: add    rsp,0x10
    0x2b3151b: pop    rbx
    0x2b3151c: pop    r12
    0x2b3151e: pop    r13
    0x2b31520: pop    r14
    0x2b31522: pop    r15
    0x2b31524: ret
    */
    xp2::unimplemented(0x2b31410);
}

// XP2 pending 0x2b31a90
const char * Instance::GetName() const {
    /* XP2 assembly
    0x2b31a90: push   rbx
    0x2b31a91: mov    rbx,rdi
    0x2b31a94: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2b31a99: mov    esi,DWORD PTR [rbx+0xe0]
    0x2b31a9f: mov    rdi,rax
    0x2b31aa2: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b31aa7: mov    rdi,rax
    0x2b31aaa: pop    rbx
    0x2b31aab: jmp    1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    */
    xp2::unimplemented(0x2b31a90);
}

// XP2 pending 0x2b31ab0
const char * Instance::GetCivilizationDescription() const {
    /* XP2 assembly
    0x2b31ab0: push   rbx
    0x2b31ab1: mov    rbx,rdi
    0x2b31ab4: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2b31ab9: mov    esi,DWORD PTR [rbx+0xe0]
    0x2b31abf: mov    rdi,rax
    0x2b31ac2: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b31ac7: mov    rdi,rax
    0x2b31aca: pop    rbx
    0x2b31acb: jmp    1fb9280 <GameCore::Configuration::Player::Instance::GetCivilizationDescription() const@plt>
    */
    xp2::unimplemented(0x2b31ab0);
}

// XP2 pending 0x2b32ae0
GameCore::AI::Espionage & Instance::GetEspionageAI() {
    /* XP2 assembly
    0x2b32ae0: push   r14
    0x2b32ae2: push   rbx
    0x2b32ae3: push   rax
    0x2b32ae4: mov    r14,rdi
    0x2b32ae7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b32aec: mov    rdi,rax
    0x2b32aef: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2b32af4: mov    rdi,rax
    0x2b32af7: call   1f34de0 <GameCore::AI::GlobalAi::GetEspionageManager()@plt>
    0x2b32afc: mov    rbx,rax
    0x2b32aff: mov    rdi,r14
    0x2b32b02: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b32b07: mov    rdi,rbx
    0x2b32b0a: mov    esi,eax
    0x2b32b0c: add    rsp,0x8
    0x2b32b10: pop    rbx
    0x2b32b11: pop    r14
    0x2b32b13: jmp    1ec5ab0 <GameCore::AI::EspionageManager::GetEspionageAi(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2b32ae0);
}

// XP2 pending 0x2b32b20
const GameCore::AI::Espionage & Instance::GetEspionageAI() const {
    /* XP2 assembly
    0x2b32b20: push   r14
    0x2b32b22: push   rbx
    0x2b32b23: push   rax
    0x2b32b24: mov    r14,rdi
    0x2b32b27: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b32b2c: mov    rdi,rax
    0x2b32b2f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2b32b34: mov    rdi,rax
    0x2b32b37: call   1f34de0 <GameCore::AI::GlobalAi::GetEspionageManager()@plt>
    0x2b32b3c: mov    rbx,rax
    0x2b32b3f: mov    rdi,r14
    0x2b32b42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b32b47: mov    rdi,rbx
    0x2b32b4a: mov    esi,eax
    0x2b32b4c: add    rsp,0x8
    0x2b32b50: pop    rbx
    0x2b32b51: pop    r14
    0x2b32b53: jmp    1ec5ab0 <GameCore::AI::EspionageManager::GetEspionageAi(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2b32b20);
}

// XP2 pending 0x2b32b60
GameCore::AI::Religious & Instance::GetReligiousAI() {
    /* XP2 assembly
    0x2b32b60: push   r14
    0x2b32b62: push   rbx
    0x2b32b63: push   rax
    0x2b32b64: mov    r14,rdi
    0x2b32b67: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b32b6c: mov    rdi,rax
    0x2b32b6f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2b32b74: mov    rdi,rax
    0x2b32b77: call   1e267a0 <GameCore::AI::GlobalAi::GetReligiousManager()@plt>
    0x2b32b7c: mov    rbx,rax
    0x2b32b7f: mov    rdi,r14
    0x2b32b82: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b32b87: mov    rdi,rbx
    0x2b32b8a: mov    esi,eax
    0x2b32b8c: call   1e2ab80 <GameCore::AI::ReligiousManager::GetReligiousAi(GameCore::PlayerTypes)@plt>
    0x2b32b91: add    rsp,0x8
    0x2b32b95: pop    rbx
    0x2b32b96: pop    r14
    0x2b32b98: ret
    */
    xp2::unimplemented(0x2b32b60);
}

// XP2 pending 0x2b32ba0
const GameCore::AI::Religious & Instance::GetReligiousAI() const {
    /* XP2 assembly
    0x2b32ba0: push   r14
    0x2b32ba2: push   rbx
    0x2b32ba3: push   rax
    0x2b32ba4: mov    r14,rdi
    0x2b32ba7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b32bac: mov    rdi,rax
    0x2b32baf: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2b32bb4: mov    rdi,rax
    0x2b32bb7: call   1e267a0 <GameCore::AI::GlobalAi::GetReligiousManager()@plt>
    0x2b32bbc: mov    rbx,rax
    0x2b32bbf: mov    rdi,r14
    0x2b32bc2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b32bc7: mov    rdi,rbx
    0x2b32bca: mov    esi,eax
    0x2b32bcc: call   1e2ab80 <GameCore::AI::ReligiousManager::GetReligiousAi(GameCore::PlayerTypes)@plt>
    0x2b32bd1: add    rsp,0x8
    0x2b32bd5: pop    rbx
    0x2b32bd6: pop    r14
    0x2b32bd8: ret
    */
    xp2::unimplemented(0x2b32ba0);
}

// XP2 pending 0x2cd3630
GameCore::Player::PlayerID Instance::GetComponentID() const {
    /* XP2 assembly
    0x2cd3630: push   rbx
    0x2cd3631: mov    rbx,rdi
    0x2cd3634: mov    esi,DWORD PTR [rsi+0xe0]
    0x2cd363a: xor    edx,edx
    0x2cd363c: mov    ecx,0x12
    0x2cd3641: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2cd3646: mov    rax,rbx
    0x2cd3649: pop    rbx
    0x2cd364a: ret
    */
    xp2::unimplemented(0x2cd3630);
}

} // namespace xp2::GameCore::Player

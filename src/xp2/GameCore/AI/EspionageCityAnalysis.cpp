#include "xp2/GameCore/AI/EspionageCityAnalysis.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20afff0
xp2::Type<"AutoVariableString"> EspionageCityAnalysis::toString() const {
    /* XP2 assembly
    0x20afff0: push   rbp
    0x20afff1: push   r15
    0x20afff3: push   r14
    0x20afff5: push   rbx
    0x20afff6: push   rax
    0x20afff7: mov    rbx,rsi
    0x20afffa: mov    r14,rdi
    0x20afffd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x20b0002: mov    esi,0x40
    0x20b0007: mov    rdi,r14
    0x20b000a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20b000f: mov    rdi,rbx
    0x20b0012: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20b0017: mov    ebp,eax
    0x20b0019: mov    rdi,rbx
    0x20b001c: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x20b0021: mov    ecx,eax
    0x20b0023: lea    rsi,[rip+0xd59f39]        # 2e09f63 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x33>
    0x20b002a: xor    eax,eax
    0x20b002c: mov    rdi,r14
    0x20b002f: mov    edx,ebp
    0x20b0031: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20b0036: add    rbx,0x8
    0x20b003a: xor    ebp,ebp
    0x20b003c: lea    r15,[rip+0xd7c721]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x20b0043: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0050: test   rbp,rbp
    0x20b0053: je     20b0060
    0x20b0055: mov    rdi,r14
    0x20b0058: mov    rsi,r15
    0x20b005b: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x20b0060: mov    rdi,r14
    0x20b0063: mov    rsi,rbx
    0x20b0066: call   1e51ec0 <operator<<(AutoVariableString&, FixedPointT<8u> const&)@plt>
    0x20b006b: add    rbp,0x1
    0x20b006f: add    rbx,0x4
    0x20b0073: cmp    rbp,0xb
    0x20b0077: jb     20b0050
    0x20b0079: mov    rax,r14
    0x20b007c: add    rsp,0x8
    0x20b0080: pop    rbx
    0x20b0081: pop    r14
    0x20b0083: pop    r15
    0x20b0085: pop    rbp
    0x20b0086: ret
    0x20b0087: jmp    20b0089
    0x20b0089: mov    rbx,rax
    0x20b008c: mov    rdi,r14
    0x20b008f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b0094: mov    rdi,rbx
    0x20b0097: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20afff0);
}

// XP2 pending 0x20b00a0
EspionageCityAnalysis::EspionageCityAnalysis() {
    /* XP2 assembly
    0x20b00a0: push   r14
    0x20b00a2: push   rbx
    0x20b00a3: push   rax
    0x20b00a4: mov    rbx,rdi
    0x20b00a7: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x20b00ac: add    rbx,0x8
    0x20b00b0: mov    r14d,0x2c
    0x20b00b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20b00c0: mov    rdi,rbx
    0x20b00c3: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x20b00c8: add    rbx,0x4
    0x20b00cc: add    r14,0xfffffffffffffffc
    0x20b00d0: jne    20b00c0
    0x20b00d2: add    rsp,0x8
    0x20b00d6: pop    rbx
    0x20b00d7: pop    r14
    0x20b00d9: ret
    */
    xp2::unimplemented(0x20b00a0);
}

// XP2 pending 0x20b00e0
void EspionageCityAnalysis::Initialize(GameCore::Player::CityID cityId, int numCaptures) {
    /* XP2 assembly
    0x20b00e0: push   rbp
    0x20b00e1: push   r15
    0x20b00e3: push   r14
    0x20b00e5: push   r12
    0x20b00e7: push   rbx
    0x20b00e8: mov    r14d,edx
    0x20b00eb: mov    r15,rdi
    0x20b00ee: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x20b00f3: lea    rbp,[r15+0x8]
    0x20b00f7: mov    ebx,0x2c
    0x20b00fc: mov    r12,QWORD PTR [rip+0x1a5c285]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b0103: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0110: mov    rdi,rbp
    0x20b0113: mov    rsi,r12
    0x20b0116: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b011b: add    rbp,0x4
    0x20b011f: add    rbx,0xfffffffffffffffc
    0x20b0123: jne    20b0110
    0x20b0125: mov    DWORD PTR [r15+0x34],r14d
    0x20b0129: pop    rbx
    0x20b012a: pop    r12
    0x20b012c: pop    r14
    0x20b012e: pop    r15
    0x20b0130: pop    rbp
    0x20b0131: ret
    */
    xp2::unimplemented(0x20b00e0);
}

// XP2 pending 0x20b3da0
const GameCore::Player::CityID & EspionageCityAnalysis::GetCity() const {
    /* XP2 assembly
    0x20b3da0: mov    rax,rdi
    0x20b3da3: ret
    */
    xp2::unimplemented(0x20b3da0);
}

// XP2 pending 0x20b42a0
GameCore::FixedPoint EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct action) const {
    /* XP2 assembly
    0x20b42a0: push   rbx
    0x20b42a1: mov    rbx,rdi
    0x20b42a4: movsxd rax,edx
    0x20b42a7: lea    rsi,[rsi+rax*4]
    0x20b42ab: add    rsi,0x8
    0x20b42af: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b42b4: mov    rax,rbx
    0x20b42b7: pop    rbx
    0x20b42b8: ret
    */
    xp2::unimplemented(0x20b42a0);
}

// XP2 pending 0x20b42d0
xp2::Type<"GameCore::AI::EspionageCityAnalysis::const_iterator"> EspionageCityAnalysis::begin() const {
    /* XP2 assembly
    0x20b42d0: lea    rax,[rdi+0x8]
    0x20b42d4: ret
    */
    xp2::unimplemented(0x20b42d0);
}

// XP2 pending 0x20b42e0
xp2::Type<"GameCore::AI::EspionageCityAnalysis::const_iterator"> EspionageCityAnalysis::end() const {
    /* XP2 assembly
    0x20b42e0: lea    rax,[rdi+0x34]
    0x20b42e4: ret
    */
    xp2::unimplemented(0x20b42e0);
}

// XP2 pending 0x20b6680
EspionageCityAnalysis::EspionageCityAnalysis(GameCore::AI::EspionageCityAnalysis &&) {
    /* XP2 assembly
    0x20b6680: push   r15
    0x20b6682: push   r14
    0x20b6684: push   r13
    0x20b6686: push   r12
    0x20b6688: push   rbx
    0x20b6689: mov    r14,rsi
    0x20b668c: mov    r15,rdi
    0x20b668f: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x20b6694: lea    r12,[r14+0x8]
    0x20b6698: lea    rbx,[r15+0x8]
    0x20b669c: mov    r13d,0xb
    0x20b66a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b66b0: mov    rdi,rbx
    0x20b66b3: mov    rsi,r12
    0x20b66b6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b66bb: add    r12,0x4
    0x20b66bf: add    rbx,0x4
    0x20b66c3: add    r13,0xffffffffffffffff
    0x20b66c7: jne    20b66b0
    0x20b66c9: mov    eax,DWORD PTR [r14+0x34]
    0x20b66cd: mov    DWORD PTR [r15+0x34],eax
    0x20b66d1: pop    rbx
    0x20b66d2: pop    r12
    0x20b66d4: pop    r13
    0x20b66d6: pop    r14
    0x20b66d8: pop    r15
    0x20b66da: ret
    */
    xp2::unimplemented(0x20b6680);
}

} // namespace xp2::GameCore::AI

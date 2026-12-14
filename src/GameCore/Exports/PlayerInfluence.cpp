#include "GameCore/Exports/PlayerInfluence.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fc30
void PlayerInfluence::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8fc40
void* PlayerInfluence::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8fc50
PlayerInfluence::PlayerInfluence(GameCore::Player::Influence * pkInfluence)
    : m_pkPlayerInfluence(pkInfluence), m_pkCachePlayerInfluence(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fc90
PlayerInfluence::PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence)
    : m_pkPlayerInfluence(nullptr), m_pkCachePlayerInfluence(pkInfluence), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fcd0
PlayerInfluence::~PlayerInfluence() = default;

// Linux XP2 RVA 0x2c8fce0
void * PlayerInfluence::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerInfluence1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerInfluence1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8fd40
void PlayerInfluence::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c8fd50
bool PlayerInfluence::CanGiveInfluence() const {
    /* XP2 assembly
    0x2c8fd50: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fd54: test   rax,rax
    0x2c8fd57: je     2c8fd61
    0x2c8fd59: mov    rdi,rax
    0x2c8fd5c: jmp    1fb93d8 <GameCore::Player::Influence::CanGiveInfluence() const@plt>
    0x2c8fd61: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fd65: jmp    1fb8bd0 <GameCore::Cache::Player::Influence::CanGiveInfluence() const@plt>
    */
    xp2::unimplemented(0x2c8fd50);
}

// XP2 pending 0x2c8fd70
GameCore::FixedPoint PlayerInfluence::GetPointsEarned() const {
    /* XP2 assembly
    0x2c8fd70: push   rbx
    0x2c8fd71: mov    rbx,rdi
    0x2c8fd74: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8fd78: test   rax,rax
    0x2c8fd7b: je     2c8fd8a
    0x2c8fd7d: mov    rdi,rbx
    0x2c8fd80: mov    rsi,rax
    0x2c8fd83: call   1fb8a00 <GameCore::Player::Influence::GetPointsEarned() const@plt>
    0x2c8fd88: jmp    2c8fd96
    0x2c8fd8a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8fd8e: mov    rdi,rbx
    0x2c8fd91: call   1fb93e8 <GameCore::Cache::Player::Influence::GetPointsEarned() const@plt>
    0x2c8fd96: mov    rax,rbx
    0x2c8fd99: pop    rbx
    0x2c8fd9a: ret
    */
    xp2::unimplemented(0x2c8fd70);
}

// XP2 pending 0x2c8fda0
GameCore::FixedPoint PlayerInfluence::GetPointsPerTurn() const {
    /* XP2 assembly
    0x2c8fda0: push   rbx
    0x2c8fda1: mov    rbx,rdi
    0x2c8fda4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8fda8: test   rax,rax
    0x2c8fdab: je     2c8fdba
    0x2c8fdad: mov    rdi,rbx
    0x2c8fdb0: mov    rsi,rax
    0x2c8fdb3: call   1fb9218 <GameCore::Player::Influence::GetPointsPerTurn() const@plt>
    0x2c8fdb8: jmp    2c8fdc6
    0x2c8fdba: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8fdbe: mov    rdi,rbx
    0x2c8fdc1: call   1fb8e10 <GameCore::Cache::Player::Influence::GetPointsPerTurn() const@plt>
    0x2c8fdc6: mov    rax,rbx
    0x2c8fdc9: pop    rbx
    0x2c8fdca: ret
    */
    xp2::unimplemented(0x2c8fda0);
}

// XP2 pending 0x2c8fdd0
int PlayerInfluence::GetPointsThreshold() const {
    /* XP2 assembly
    0x2c8fdd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fdd4: test   rax,rax
    0x2c8fdd7: je     2c8fde1
    0x2c8fdd9: mov    rdi,rax
    0x2c8fddc: jmp    1fb8b58 <GameCore::Player::Influence::GetPointsThreshold() const@plt>
    0x2c8fde1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fde5: jmp    1fb9110 <GameCore::Cache::Player::Influence::GetPointsThreshold() const@plt>
    */
    xp2::unimplemented(0x2c8fdd0);
}

// XP2 pending 0x2c8fdf0
int PlayerInfluence::GetTokensPerThreshold() const {
    /* XP2 assembly
    0x2c8fdf0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fdf4: test   rax,rax
    0x2c8fdf7: je     2c8fe01
    0x2c8fdf9: mov    rdi,rax
    0x2c8fdfc: jmp    1fb94e0 <GameCore::Player::Influence::GetTokensPerThreshold() const@plt>
    0x2c8fe01: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe05: jmp    1fb91d0 <GameCore::Cache::Player::Influence::GetTokensPerThreshold() const@plt>
    */
    xp2::unimplemented(0x2c8fdf0);
}

// XP2 pending 0x2c8fe10
int PlayerInfluence::GetTokensToGive() const {
    /* XP2 assembly
    0x2c8fe10: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe14: test   rax,rax
    0x2c8fe17: je     2c8fe21
    0x2c8fe19: mov    rdi,rax
    0x2c8fe1c: jmp    1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x2c8fe21: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe25: jmp    1fb9518 <GameCore::Cache::Player::Influence::GetTokensToGive() const@plt>
    */
    xp2::unimplemented(0x2c8fe10);
}

// XP2 pending 0x2c8fe30
bool PlayerInfluence::CanReceiveInfluence() const {
    /* XP2 assembly
    0x2c8fe30: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe34: test   rax,rax
    0x2c8fe37: je     2c8fe41
    0x2c8fe39: mov    rdi,rax
    0x2c8fe3c: jmp    1fb8c58 <GameCore::Player::Influence::CanReceiveInfluence() const@plt>
    0x2c8fe41: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe45: jmp    1fb9408 <GameCore::Cache::Player::Influence::CanReceiveInfluence() const@plt>
    */
    xp2::unimplemented(0x2c8fe30);
}

// XP2 pending 0x2c8fe50
GameCore::PlayerTypes PlayerInfluence::GetSuzerain() const {
    /* XP2 assembly
    0x2c8fe50: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe54: test   rax,rax
    0x2c8fe57: je     2c8fe61
    0x2c8fe59: mov    rdi,rax
    0x2c8fe5c: jmp    1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x2c8fe61: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe65: jmp    1fb90d0 <GameCore::Cache::Player::Influence::GetSuzerain() const@plt>
    */
    xp2::unimplemented(0x2c8fe50);
}

// XP2 pending 0x2c8fe70
int PlayerInfluence::GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const {
    /* XP2 assembly
    0x2c8fe70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe74: test   rax,rax
    0x2c8fe77: je     2c8fe81
    0x2c8fe79: mov    rdi,rax
    0x2c8fe7c: jmp    1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x2c8fe81: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe85: jmp    1fb8b38 <GameCore::Cache::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2c8fe70);
}

// XP2 pending 0x2c8fe90
int PlayerInfluence::GetMostTokensReceived() const {
    /* XP2 assembly
    0x2c8fe90: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe94: test   rax,rax
    0x2c8fe97: je     2c8fea1
    0x2c8fe99: mov    rdi,rax
    0x2c8fe9c: jmp    1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x2c8fea1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fea5: jmp    1fb9198 <GameCore::Cache::Player::Influence::GetMostTokensReceived() const@plt>
    */
    xp2::unimplemented(0x2c8fe90);
}

// XP2 pending 0x2c8feb0
void PlayerInfluence::FillCache(GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c8feb0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8feb4: jmp    1e5b170 <GameCore::Cache::Player::Influence::Fill(GameCore::Player::Influence const*, GameCore::PlayerInfluence::Reflection::Variants1*)@plt>
    */
    xp2::unimplemented(0x2c8feb0);
}

// Linux XP2 RVA 0x2c8ff00
unsigned int PlayerInfluence::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8ff10
unsigned int PlayerInfluence::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

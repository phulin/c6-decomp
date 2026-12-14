#include "GameCore/Exports/GameAsynch.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86bb0
void GameAsynch::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c86bc0
void* GameAsynch::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c86bd0
GameAsynch::GameAsynch(GameCore::Game::Instance * pkGame)
    : m_pkGame(pkGame), m_pkCacheGame(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86c10
GameAsynch::GameAsynch(const GameCore::Cache::Game::Instance * pkGame)
    : m_pkGame(nullptr), m_pkCacheGame(pkGame), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86c50
GameAsynch::~GameAsynch() = default;

// Linux XP2 RVA 0x2c86c60
void * GameAsynch::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameAsynch1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameAsynch1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c86cc0
void GameAsynch::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c86cd0
GameCore::PlayerTypes GameAsynch::GetLocalPlayer() const {
    /* XP2 assembly
    0x2c86cd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c86cd4: test   rax,rax
    0x2c86cd7: je     2c86ce1
    0x2c86cd9: mov    rdi,rax
    0x2c86cdc: jmp    1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2c86ce1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c86ce5: jmp    1fb8998 <GameCore::Cache::Game::Instance::GetLocalPlayer() const@plt>
    */
    xp2::unimplemented(0x2c86cd0);
}

// XP2 pending 0x2c86cf0
bool GameAsynch::IsAiProcessing() const {
    /* XP2 assembly
    0x2c86cf0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86cf4: test   rdi,rdi
    0x2c86cf7: je     2c86cfe
    0x2c86cf9: jmp    1e4e460 <GameCore::Game::Instance::IsAiProcessing() const@plt>
    0x2c86cfe: xor    eax,eax
    0x2c86d00: ret
    */
    xp2::unimplemented(0x2c86cf0);
}

// XP2 pending 0x2c86d10
bool GameAsynch::IsTurnProcessing() const {
    /* XP2 assembly
    0x2c86d10: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86d14: test   rdi,rdi
    0x2c86d17: je     2c86d1e
    0x2c86d19: jmp    1e4cfd0 <GameCore::Game::Instance::IsTurnProcessing() const@plt>
    0x2c86d1e: xor    eax,eax
    0x2c86d20: ret
    */
    xp2::unimplemented(0x2c86d10);
}

// XP2 pending 0x2c86d30
bool GameAsynch::NeedsTurnAdvance() const {
    /* XP2 assembly
    0x2c86d30: jmp    1f9bf70 <GameCore::Game::Processor::NeedsTurnAdvance()@plt>
    */
    xp2::unimplemented(0x2c86d30);
}

// XP2 pending 0x2c86d40
bool GameAsynch::IsHumanFirstActivated() const {
    /* XP2 assembly
    0x2c86d40: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86d44: test   rdi,rdi
    0x2c86d47: je     2c86d4e
    0x2c86d49: jmp    1e0e450 <GameCore::Game::Instance::IsHumanFirstActivated() const@plt>
    0x2c86d4e: xor    eax,eax
    0x2c86d50: ret
    */
    xp2::unimplemented(0x2c86d40);
}

// XP2 pending 0x2c86d60
int GameAsynch::GetCurrentPhase() const {
    /* XP2 assembly
    0x2c86d60: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86d64: test   rdi,rdi
    0x2c86d67: je     2c86d6e
    0x2c86d69: jmp    1fb90c0 <GameCore::Game::Instance::GetCurrentTurnPhase() const@plt>
    0x2c86d6e: xor    eax,eax
    0x2c86d70: ret
    */
    xp2::unimplemented(0x2c86d60);
}

// XP2 pending 0x2c86d80
bool GameAsynch::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c86d80: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86d84: test   rdi,rdi
    0x2c86d87: je     2c86d8e
    0x2c86d89: jmp    1fb9050 <GameCore::Game::Instance::IsAllowStrategicCommands(GameCore::PlayerTypes)@plt>
    0x2c86d8e: xor    eax,eax
    0x2c86d90: ret
    */
    xp2::unimplemented(0x2c86d80);
}

// XP2 pending 0x2c86da0
bool GameAsynch::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c86da0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86da4: test   rdi,rdi
    0x2c86da7: je     2c86dae
    0x2c86da9: jmp    1fb9528 <GameCore::Game::Instance::IsAllowTacticalCommands(GameCore::PlayerTypes)@plt>
    0x2c86dae: xor    eax,eax
    0x2c86db0: ret
    */
    xp2::unimplemented(0x2c86da0);
}

// XP2 pending 0x2c86dc0
GameCore::PlayerTypes GameAsynch::GetFirstTurnActiveHuman() const {
    /* XP2 assembly
    0x2c86dc0: push   rax
    0x2c86dc1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86dc5: test   rdi,rdi
    0x2c86dc8: je     2c86dd8
    0x2c86dca: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2c86dcf: mov    rdi,rax
    0x2c86dd2: pop    rax
    0x2c86dd3: jmp    1ef1040 <GameCore::Player::Manager::GetFirstTurnActiveHuman() const@plt>
    0x2c86dd8: mov    eax,0xffffffff
    0x2c86ddd: pop    rcx
    0x2c86dde: ret
    */
    xp2::unimplemented(0x2c86dc0);
}

// XP2 pending 0x2c86de0
GameCore::PlayerTypes GameAsynch::GetPlayerProcessingAutomation() const {
    /* XP2 assembly
    0x2c86de0: jmp    1f6dae0 <GameCore::Player::Processor::GetPlayerProcessingAutomation()@plt>
    */
    xp2::unimplemented(0x2c86de0);
}

// XP2 pending 0x2c86df0
int GameAsynch::GetCurrentTurn() const {
    /* XP2 assembly
    0x2c86df0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c86df4: test   rax,rax
    0x2c86df7: je     2c86e01
    0x2c86df9: mov    rdi,rax
    0x2c86dfc: jmp    1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c86e01: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c86e05: jmp    1fb8fb0 <GameCore::Cache::Game::Instance::GetCurrentGameTurn() const@plt>
    */
    xp2::unimplemented(0x2c86df0);
}

// XP2 pending 0x2c86e10
uint32_t GameAsynch::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const {
    /* XP2 assembly
    0x2c86e10: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86e14: test   rdi,rdi
    0x2c86e17: je     2c86e21
    0x2c86e19: movzx  edx,dl
    0x2c86e1c: jmp    1e619b0 <GameCore::Game::Instance::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool)@plt>
    0x2c86e21: xor    eax,eax
    0x2c86e23: ret
    */
    xp2::unimplemented(0x2c86e10);
}

// XP2 pending 0x2c86e30
uint32_t GameAsynch::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) const {
    /* XP2 assembly
    0x2c86e30: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86e34: test   rdi,rdi
    0x2c86e37: je     2c86e41
    0x2c86e39: movzx  edx,dl
    0x2c86e3c: jmp    1f362a0 <GameCore::Game::Instance::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes, bool)@plt>
    0x2c86e41: xor    eax,eax
    0x2c86e43: ret
    */
    xp2::unimplemented(0x2c86e30);
}

// XP2 pending 0x2c86e50
uint32_t GameAsynch::GetBasePhaseTimeLimit() const {
    /* XP2 assembly
    0x2c86e50: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86e54: test   rdi,rdi
    0x2c86e57: je     2c86e5e
    0x2c86e59: jmp    1f638b0 <GameCore::Game::Instance::GetBasePhaseTimeLimit()@plt>
    0x2c86e5e: xor    eax,eax
    0x2c86e60: ret
    */
    xp2::unimplemented(0x2c86e50);
}

// Linux XP2 RVA 0x2c86eb0
unsigned int GameAsynch::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c86ec0
unsigned int GameAsynch::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

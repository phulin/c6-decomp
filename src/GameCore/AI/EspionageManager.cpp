#include "GameCore/AI/EspionageManager.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"

#include <stdexcept>

namespace GameCore::AI {

// XP2 pending 0x20b9420
AutoVariableString EspionageManager::toString() const {
    /* XP2 assembly
    0x20b9420: push   rbx
    0x20b9421: mov    rbx,rdi
    0x20b9424: lea    rsi,[rip+0xd43927]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x20b942b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b9430: mov    rax,rbx
    0x20b9433: pop    rbx
    0x20b9434: ret
    */
    xp2::unimplemented(0x20b9420);
}

// Linux XP2 RVA 0x20b9440
EspionageManager::EspionageManager() = default;

// Linux XP2 RVA 0x20b9450
EspionageManager::~EspionageManager() = default;

// XP2 pending 0x20b9460
EspionageManager::EspionageManager(GameCore::AI::EspionageManager && rhs) {
    /* XP2 assembly
    0x20b9460: push   r14
    0x20b9462: push   rbx
    0x20b9463: push   rax
    0x20b9464: mov    r14,rsi
    0x20b9467: mov    rbx,rdi
    0x20b946a: call   1e38540 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::vector()@plt>
    0x20b946f: mov    rdi,rbx
    0x20b9472: mov    rsi,r14
    0x20b9475: call   1f47d10 <GameCore::AI::EspionageManager::operator=(GameCore::AI::EspionageManager&&)@plt>
    0x20b947a: add    rsp,0x8
    0x20b947e: pop    rbx
    0x20b947f: pop    r14
    0x20b9481: ret
    0x20b9482: mov    r14,rax
    0x20b9485: mov    rdi,rbx
    0x20b9488: call   1e2ff20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::~vector()@plt>
    0x20b948d: mov    rdi,r14
    0x20b9490: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20b9460);
}

// XP2 pending 0x20b94a0
GameCore::AI::EspionageManager & EspionageManager::operator=(GameCore::AI::EspionageManager && rhs) {
    /* XP2 assembly
    0x20b94a0: push   r14
    0x20b94a2: push   rbx
    0x20b94a3: sub    rsp,0x28
    0x20b94a7: mov    r14,rsi
    0x20b94aa: mov    rbx,rdi
    0x20b94ad: lea    rdi,[rsp+0x8]
    0x20b94b2: mov    rsi,rbx
    0x20b94b5: call   1ed15f0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::vector(eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>&&)@plt>
    0x20b94ba: mov    rdi,rbx
    0x20b94bd: mov    rsi,r14
    0x20b94c0: call   1e8b170 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::operator=(eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>&&)@plt>
    0x20b94c5: lea    rsi,[rsp+0x8]
    0x20b94ca: mov    rdi,r14
    0x20b94cd: call   1e8b170 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::operator=(eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>&&)@plt>
    0x20b94d2: lea    rdi,[rsp+0x8]
    0x20b94d7: call   1e2ff20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::~vector()@plt>
    0x20b94dc: mov    rax,rbx
    0x20b94df: add    rsp,0x28
    0x20b94e3: pop    rbx
    0x20b94e4: pop    r14
    0x20b94e6: ret
    0x20b94e7: mov    rbx,rax
    0x20b94ea: lea    rdi,[rsp+0x8]
    0x20b94ef: call   1e2ff20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::~vector()@plt>
    0x20b94f4: mov    rdi,rbx
    0x20b94f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20b94a0);
}

// Linux XP2 RVA 0x20b9500
void EspionageManager::Initialize() {
    auto& players = Context::Globals::GetContext()->GetStream().game.GetPlayerManager();
    m_aPlayerEspionage.reserve(players.GetWasEverAliveCount());
    for (const auto* group : {&players.GetAliveMajors(), &players.GetAliveMinors(),
                              &players.GetAliveFreeCities(), &players.GetAliveBarbarians()}) {
        for (const auto id : *group) {
            m_aPlayerEspionage.push_back(std::make_unique<Espionage>());
            m_aPlayerEspionage.back()->Initialize(players.GetPlayer(id));
        }
    }
}

// Linux XP2 RVA 0x20b98c0
void EspionageManager::Destroy() {
    for (const auto& ai : m_aPlayerEspionage) ai->Uninitialize();
    m_aPlayerEspionage.clear();
}

// Linux XP2 RVA 0x20b9900
GameCore::AI::Espionage & EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) {
    for (const auto& ai : m_aPlayerEspionage)
        if (ai->GetOwner() == player) return *ai;
    if (empty()) throw std::logic_error("espionage AI roster is empty");
    return *m_aPlayerEspionage[0];
}

// Linux XP2 RVA 0x20b9970
const GameCore::AI::Espionage & EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) const {
    for (const auto& ai : m_aPlayerEspionage)
        if (ai->GetOwner() == player) return *ai;
    if (empty()) throw std::logic_error("espionage AI roster is empty");
    return *m_aPlayerEspionage[0];
}

// Linux XP2 RVA 0x20b99e0
GameCore::AI::Espionage & EspionageManager::AddEspionageAi(GameCore::PlayerTypes player) {
    auto& players = Context::Globals::GetContext()->GetStream().game.GetPlayerManager();
    const int id = static_cast<int>(player);
    if (static_cast<unsigned>(id) > players.scratch_id || !players.GetPlayer(id)) {
        if (empty()) throw std::logic_error("espionage AI roster is empty");
        return *m_aPlayerEspionage[0];
    }
    for (const auto& ai : m_aPlayerEspionage)
        if (ai->GetOwner() == player) return *ai;
    m_aPlayerEspionage.push_back(std::make_unique<Espionage>());
    m_aPlayerEspionage.back()->Initialize(players.GetPlayer(id));
    return *m_aPlayerEspionage.back();
}

// XP2 pending 0x20b9b60
void EspionageManager::RemoveEspionageAi(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x20b9b60: push   rbp
    0x20b9b61: push   r14
    0x20b9b63: push   rbx
    0x20b9b64: mov    ebp,esi
    0x20b9b66: mov    r14,rdi
    0x20b9b69: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b9b6e: mov    rdi,rax
    0x20b9b71: mov    esi,ebp
    0x20b9b73: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x20b9b78: test   al,al
    0x20b9b7a: je     20b9bc4
    0x20b9b7c: mov    rdi,r14
    0x20b9b7f: call   1f0e190 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::begin()@plt>
    0x20b9b84: mov    rbx,rax
    0x20b9b87: jmp    20b9b94
    0x20b9b89: nop    DWORD PTR [rax+0x0]
    0x20b9b90: add    rbx,0x8
    0x20b9b94: mov    rdi,r14
    0x20b9b97: call   1e95b20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::end()@plt>
    0x20b9b9c: cmp    rbx,rax
    0x20b9b9f: je     20b9bc4
    0x20b9ba1: mov    rdi,QWORD PTR [rbx]
    0x20b9ba4: call   1f35770 <GameCore::AI::Espionage::GetOwner() const@plt>
    0x20b9ba9: cmp    eax,ebp
    0x20b9bab: jne    20b9b90
    0x20b9bad: mov    rdi,QWORD PTR [rbx]
    0x20b9bb0: call   1f40500 <GameCore::AI::Espionage::Uninitialize()@plt>
    0x20b9bb5: mov    rdi,r14
    0x20b9bb8: mov    rsi,rbx
    0x20b9bbb: pop    rbx
    0x20b9bbc: pop    r14
    0x20b9bbe: pop    rbp
    0x20b9bbf: jmp    1f1d620 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >, eastl::allocator>::erase(std::__1::unique_ptr<GameCore::AI::Espionage, std::__1::default_delete<GameCore::AI::Espionage> >*)@plt>
    0x20b9bc4: pop    rbx
    0x20b9bc5: pop    r14
    0x20b9bc7: pop    rbp
    0x20b9bc8: ret
    */
    xp2::unimplemented(0x20b9b60);
}

// Linux XP2 RVA 0x20b9bd0
void EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes{-1}) AddEspionageAi(ePlayer);
}

// XP2 pending 0x20b9be0
::FAutoArchive * EspionageManager::CreateMajorCivEspionage(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x20b9be0: push   r15
    0x20b9be2: push   r14
    0x20b9be4: push   rbx
    0x20b9be5: sub    rsp,0x10
    0x20b9be9: mov    r14,rsi
    0x20b9bec: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x20b9bf1: lea    rbx,[rsp+0x8]
    0x20b9bf6: mov    rdi,rbx
    0x20b9bf9: mov    rsi,rax
    0x20b9bfc: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x20b9c01: mov    rdi,rbx
    0x20b9c04: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x20b9c09: mov    edi,eax
    0x20b9c0b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b9c10: mov    r15,rax
    0x20b9c13: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b9c18: mov    rdi,rax
    0x20b9c1b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b9c20: mov    rdi,rax
    0x20b9c23: call   1f34de0 <GameCore::AI::GlobalAi::GetEspionageManager()@plt>
    0x20b9c28: mov    rbx,rax
    0x20b9c2b: mov    rdi,r15
    0x20b9c2e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b9c33: mov    rdi,rbx
    0x20b9c36: mov    esi,eax
    0x20b9c38: call   1e35b90 <GameCore::AI::EspionageManager::AddEspionageAi(GameCore::PlayerTypes)@plt>
    0x20b9c3d: mov    rbx,rax
    0x20b9c40: mov    rdi,rbx
    0x20b9c43: call   1f87aa0 <GameCore::AI::Espionage::GetAutoArchive()@plt>
    0x20b9c48: mov    rdi,rax
    0x20b9c4b: mov    rsi,r14
    0x20b9c4e: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x20b9c53: mov    rdi,rbx
    0x20b9c56: call   1f87aa0 <GameCore::AI::Espionage::GetAutoArchive()@plt>
    0x20b9c5b: add    rsp,0x10
    0x20b9c5f: pop    rbx
    0x20b9c60: pop    r14
    0x20b9c62: pop    r15
    0x20b9c64: ret
    */
    xp2::unimplemented(0x20b9be0);
}

// XP2 pending 0x20b9c70
bool EspionageManager::DestroyMajorCivEspionage(::FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x20b9c70: push   r14
    0x20b9c72: push   rbx
    0x20b9c73: push   rax
    0x20b9c74: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x20b9c79: mov    rbx,rsp
    0x20b9c7c: mov    rdi,rbx
    0x20b9c7f: mov    rsi,rax
    0x20b9c82: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x20b9c87: mov    rdi,rbx
    0x20b9c8a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x20b9c8f: mov    edi,eax
    0x20b9c91: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b9c96: mov    r14,rax
    0x20b9c99: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b9c9e: mov    rdi,rax
    0x20b9ca1: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b9ca6: mov    rdi,rax
    0x20b9ca9: call   1f34de0 <GameCore::AI::GlobalAi::GetEspionageManager()@plt>
    0x20b9cae: mov    rbx,rax
    0x20b9cb1: mov    rdi,r14
    0x20b9cb4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b9cb9: mov    rdi,rbx
    0x20b9cbc: mov    esi,eax
    0x20b9cbe: call   1e0f650 <GameCore::AI::EspionageManager::RemoveEspionageAi(GameCore::PlayerTypes)@plt>
    0x20b9cc3: mov    al,0x1
    0x20b9cc5: add    rsp,0x8
    0x20b9cc9: pop    rbx
    0x20b9cca: pop    r14
    0x20b9ccc: ret
    */
    xp2::unimplemented(0x20b9c70);
}

bool EspionageManager::empty() const { return m_aPlayerEspionage.empty(); }

} // namespace GameCore::AI

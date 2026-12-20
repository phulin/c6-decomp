#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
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

// Linux XP2 RVA 0x20b9b60
void EspionageManager::RemoveEspionageAi(PlayerTypes player) {
    auto& players = Context::Globals::GetContext()->GetStream().game.GetPlayerManager();
    if (unsigned(player) > players.scratch_id || !players.GetPlayer(int(player))) return;
    for (auto it = m_aPlayerEspionage.begin(); it != m_aPlayerEspionage.end(); ++it) {
        if ((*it)->GetOwner() != player) continue;
        (*it)->Uninitialize();
        m_aPlayerEspionage.erase(it);
        return;
    }
}

// Linux XP2 RVA 0x20b9bd0
void EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes{-1}) AddEspionageAi(ePlayer);
}

// Linux XP2 RVA 0x20b9be0
FAutoArchive* EspionageManager::CreateMajorCivEspionage(FAutoArchiveHeader& header, Serialization::IStream& data) {
    const Player::ComponentID key{header.GetID()};
    auto& player = Context::Globals::GetPlayer(key.GetPlayer());
    auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    auto& ai = manager.AddEspionageAi(PlayerTypes{player.GetID()});
    ai.GetAutoArchive().load(data);
    return &ai.GetAutoArchive();
}

// Linux XP2 RVA 0x20b9c70
bool EspionageManager::DestroyMajorCivEspionage(FAutoArchiveHeader& header) {
    const Player::ComponentID key{header.GetID()};
    auto& player = Context::Globals::GetPlayer(key.GetPlayer());
    auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    manager.RemoveEspionageAi(PlayerTypes{player.GetID()});
    return true;
}

bool EspionageManager::empty() const { return m_aPlayerEspionage.empty(); }

} // namespace GameCore::AI

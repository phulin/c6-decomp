#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Context/Globals.hpp"
#include <stdexcept>

namespace GameCore::AI {

// XP2 pending 0x2182a20
AutoVariableString ReligiousManager::toString() const {
    /* XP2 assembly
    0x2182a20: push   rbx
    0x2182a21: mov    rbx,rdi
    0x2182a24: lea    rsi,[rip+0xc7a327]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2182a2b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2182a30: mov    rax,rbx
    0x2182a33: pop    rbx
    0x2182a34: ret
    */
    xp2::unimplemented(0x2182a20);
}

// Linux XP2 RVA 0x2182a40
ReligiousManager::ReligiousManager() = default;

// Linux XP2 RVA 0x2182a50
ReligiousManager::~ReligiousManager() = default;

// XP2 pending 0x2182a60
ReligiousManager::ReligiousManager(GameCore::AI::ReligiousManager && rhs) {
    /* XP2 assembly
    0x2182a60: push   r14
    0x2182a62: push   rbx
    0x2182a63: push   rax
    0x2182a64: mov    r14,rsi
    0x2182a67: mov    rbx,rdi
    0x2182a6a: call   1eb8330 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::vector()@plt>
    0x2182a6f: mov    rdi,rbx
    0x2182a72: mov    rsi,r14
    0x2182a75: call   1e31380 <GameCore::AI::ReligiousManager::operator=(GameCore::AI::ReligiousManager&&)@plt>
    0x2182a7a: add    rsp,0x8
    0x2182a7e: pop    rbx
    0x2182a7f: pop    r14
    0x2182a81: ret
    0x2182a82: mov    r14,rax
    0x2182a85: mov    rdi,rbx
    0x2182a88: call   1dfedf0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::~vector()@plt>
    0x2182a8d: mov    rdi,r14
    0x2182a90: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2182a60);
}

// XP2 pending 0x2182aa0
GameCore::AI::ReligiousManager & ReligiousManager::operator=(GameCore::AI::ReligiousManager && rhs) {
    /* XP2 assembly
    0x2182aa0: push   r14
    0x2182aa2: push   rbx
    0x2182aa3: sub    rsp,0x28
    0x2182aa7: mov    r14,rsi
    0x2182aaa: mov    rbx,rdi
    0x2182aad: lea    rdi,[rsp+0x8]
    0x2182ab2: mov    rsi,rbx
    0x2182ab5: call   1f47820 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::vector(eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>&&)@plt>
    0x2182aba: mov    rdi,rbx
    0x2182abd: mov    rsi,r14
    0x2182ac0: call   1f93c60 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::operator=(eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>&&)@plt>
    0x2182ac5: lea    rsi,[rsp+0x8]
    0x2182aca: mov    rdi,r14
    0x2182acd: call   1f93c60 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::operator=(eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>&&)@plt>
    0x2182ad2: lea    rdi,[rsp+0x8]
    0x2182ad7: call   1dfedf0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::~vector()@plt>
    0x2182adc: mov    rax,rbx
    0x2182adf: add    rsp,0x28
    0x2182ae3: pop    rbx
    0x2182ae4: pop    r14
    0x2182ae6: ret
    0x2182ae7: mov    rbx,rax
    0x2182aea: lea    rdi,[rsp+0x8]
    0x2182aef: call   1dfedf0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::~vector()@plt>
    0x2182af4: mov    rdi,rbx
    0x2182af7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2182aa0);
}

// Linux XP2 RVA 0x2182b00
void ReligiousManager::Initialize() {
    auto& players = Context::Globals::GetContext()->GetStream().game.GetPlayerManager();
    m_aPlayerReligious.reserve(players.GetWasEverAliveCount());
    for (const auto* group : {&players.GetAliveMajors(), &players.GetAliveMinors(),
                              &players.GetAliveFreeCities(), &players.GetAliveBarbarians()}) {
        for (const auto id : *group) {
            m_aPlayerReligious.push_back(std::make_unique<Religious>());
            m_aPlayerReligious.back()->Initialize(players.GetPlayer(id));
        }
    }
}

// Linux XP2 RVA 0x2182e80
void ReligiousManager::Destroy() {
    for (const auto& ai : m_aPlayerReligious) ai->Uninitialize();
    m_aPlayerReligious.clear();
}

// Linux XP2 RVA 0x2182ec0
GameCore::AI::Religious & ReligiousManager::GetReligiousAi(GameCore::PlayerTypes player) {
    for (const auto& ai : m_aPlayerReligious)
        if (ai->GetOwner() == player) return *ai;
    if (empty()) throw std::logic_error("religious AI roster is empty");
    return *m_aPlayerReligious[0];
}

// Linux XP2 RVA 0x2182f30
const GameCore::AI::Religious & ReligiousManager::GetReligiousAi(GameCore::PlayerTypes player) const {
    for (const auto& ai : m_aPlayerReligious)
        if (ai->GetOwner() == player) return *ai;
    if (empty()) throw std::logic_error("religious AI roster is empty");
    return *m_aPlayerReligious[0];
}

// Linux XP2 RVA 0x2182fa0
void ReligiousManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes{-1}) AddReligiousAi(ePlayer);
}

// Linux XP2 RVA 0x2182fb0
GameCore::AI::Religious & ReligiousManager::AddReligiousAi(GameCore::PlayerTypes player) {
    auto& players = Context::Globals::GetContext()->GetStream().game.GetPlayerManager();
    const int id = static_cast<int>(player);
    if (static_cast<unsigned>(id) > players.scratch_id || !players.GetPlayer(id)) {
        if (empty()) throw std::logic_error("religious AI roster is empty");
        return *m_aPlayerReligious[0];
    }
    for (const auto& ai : m_aPlayerReligious)
        if (ai->GetOwner() == player) return *ai;
    m_aPlayerReligious.push_back(std::make_unique<Religious>());
    m_aPlayerReligious.back()->Initialize(players.GetPlayer(id));
    return *m_aPlayerReligious.back();
}

// Linux XP2 RVA 0x2183120
void ReligiousManager::RemoveReligiousAi(PlayerTypes player) {
    auto& players = Context::Globals::GetContext()->GetStream().game.GetPlayerManager();
    if (unsigned(player) > players.scratch_id || !players.GetPlayer(int(player))) return;
    for (auto it = m_aPlayerReligious.begin(); it != m_aPlayerReligious.end(); ++it) {
        if ((*it)->GetOwner() != player) continue;
        (*it)->Uninitialize();
        m_aPlayerReligious.erase(it);
        return;
    }
}

// Linux XP2 RVA 0x2183190
FAutoArchive* ReligiousManager::CreateMajorCivReligious(FAutoArchiveHeader& header, Serialization::IStream& data) {
    const Player::ComponentID key{header.GetID()};
    auto& player = Context::Globals::GetPlayer(key.GetPlayer());
    auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager();
    auto& ai = manager.AddReligiousAi(PlayerTypes{player.GetID()});
    ai.GetAutoArchive().load(data);
    ai.PostAutoArchiveCreate(&player);
    return &ai.GetAutoArchive();
}

// Linux XP2 RVA 0x2183220
bool ReligiousManager::DestroyMajorCivReligious(FAutoArchiveHeader& header) {
    const Player::ComponentID key{header.GetID()};
    auto& player = Context::Globals::GetPlayer(key.GetPlayer());
    auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager();
    manager.RemoveReligiousAi(PlayerTypes{player.GetID()});
    return true;
}

bool ReligiousManager::empty() const { return m_aPlayerReligious.empty(); }

} // namespace GameCore::AI

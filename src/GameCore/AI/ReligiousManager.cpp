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

// XP2 pending 0x2183120
void ReligiousManager::RemoveReligiousAi(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2183120: push   rbp
    0x2183121: push   r14
    0x2183123: push   rbx
    0x2183124: mov    ebp,esi
    0x2183126: mov    r14,rdi
    0x2183129: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x218312e: mov    rdi,rax
    0x2183131: mov    esi,ebp
    0x2183133: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2183138: test   al,al
    0x218313a: je     2183184
    0x218313c: mov    rdi,r14
    0x218313f: call   1f90ae0 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::begin()@plt>
    0x2183144: mov    rbx,rax
    0x2183147: jmp    2183154
    0x2183149: nop    DWORD PTR [rax+0x0]
    0x2183150: add    rbx,0x8
    0x2183154: mov    rdi,r14
    0x2183157: call   1e9ab20 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::end()@plt>
    0x218315c: cmp    rbx,rax
    0x218315f: je     2183184
    0x2183161: mov    rdi,QWORD PTR [rbx]
    0x2183164: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x2183169: cmp    eax,ebp
    0x218316b: jne    2183150
    0x218316d: mov    rdi,QWORD PTR [rbx]
    0x2183170: call   1e18250 <GameCore::AI::Religious::Uninitialize()@plt>
    0x2183175: mov    rdi,r14
    0x2183178: mov    rsi,rbx
    0x218317b: pop    rbx
    0x218317c: pop    r14
    0x218317e: pop    rbp
    0x218317f: jmp    1f55f50 <eastl::vector<std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >, eastl::allocator>::erase(std::__1::unique_ptr<GameCore::AI::Religious, std::__1::default_delete<GameCore::AI::Religious> >*)@plt>
    0x2183184: pop    rbx
    0x2183185: pop    r14
    0x2183187: pop    rbp
    0x2183188: ret
    */
    xp2::unimplemented(0x2183120);
}

// XP2 pending 0x2183190
::FAutoArchive * ReligiousManager::CreateMajorCivReligious(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x2183190: push   r15
    0x2183192: push   r14
    0x2183194: push   rbx
    0x2183195: sub    rsp,0x10
    0x2183199: mov    r14,rsi
    0x218319c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x21831a1: lea    rbx,[rsp+0x8]
    0x21831a6: mov    rdi,rbx
    0x21831a9: mov    rsi,rax
    0x21831ac: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x21831b1: mov    rdi,rbx
    0x21831b4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x21831b9: mov    edi,eax
    0x21831bb: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21831c0: mov    r15,rax
    0x21831c3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21831c8: mov    rdi,rax
    0x21831cb: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21831d0: mov    rdi,rax
    0x21831d3: call   1e267a0 <GameCore::AI::GlobalAi::GetReligiousManager()@plt>
    0x21831d8: mov    rbx,rax
    0x21831db: mov    rdi,r15
    0x21831de: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21831e3: mov    rdi,rbx
    0x21831e6: mov    esi,eax
    0x21831e8: call   1ed45e0 <GameCore::AI::ReligiousManager::AddReligiousAi(GameCore::PlayerTypes)@plt>
    0x21831ed: mov    rbx,rax
    0x21831f0: mov    rdi,rbx
    0x21831f3: call   1f49ee0 <GameCore::AI::Religious::GetAutoArchive()@plt>
    0x21831f8: mov    rdi,rax
    0x21831fb: mov    rsi,r14
    0x21831fe: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x2183203: mov    rdi,rbx
    0x2183206: mov    rsi,r15
    0x2183209: call   1f2d480 <GameCore::AI::Religious::PostAutoArchiveCreate(GameCore::Player::Instance*)@plt>
    0x218320e: mov    rdi,rbx
    0x2183211: call   1f49ee0 <GameCore::AI::Religious::GetAutoArchive()@plt>
    0x2183216: add    rsp,0x10
    0x218321a: pop    rbx
    0x218321b: pop    r14
    0x218321d: pop    r15
    0x218321f: ret
    */
    xp2::unimplemented(0x2183190);
}

// XP2 pending 0x2183220
bool ReligiousManager::DestroyMajorCivReligious(::FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x2183220: push   r14
    0x2183222: push   rbx
    0x2183223: push   rax
    0x2183224: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x2183229: mov    rbx,rsp
    0x218322c: mov    rdi,rbx
    0x218322f: mov    rsi,rax
    0x2183232: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x2183237: mov    rdi,rbx
    0x218323a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x218323f: mov    edi,eax
    0x2183241: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2183246: mov    r14,rax
    0x2183249: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x218324e: mov    rdi,rax
    0x2183251: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2183256: mov    rdi,rax
    0x2183259: call   1e267a0 <GameCore::AI::GlobalAi::GetReligiousManager()@plt>
    0x218325e: mov    rbx,rax
    0x2183261: mov    rdi,r14
    0x2183264: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2183269: mov    rdi,rbx
    0x218326c: mov    esi,eax
    0x218326e: call   1e9b8f0 <GameCore::AI::ReligiousManager::RemoveReligiousAi(GameCore::PlayerTypes)@plt>
    0x2183273: mov    al,0x1
    0x2183275: add    rsp,0x8
    0x2183279: pop    rbx
    0x218327a: pop    r14
    0x218327c: ret
    */
    xp2::unimplemented(0x2183220);
}

bool ReligiousManager::empty() const { return m_aPlayerReligious.empty(); }

} // namespace GameCore::AI

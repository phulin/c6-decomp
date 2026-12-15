#include "GameCore/Quests/Logic/BaseQuest.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <stdexcept>

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c94c30
BaseQuest::BaseQuest() = default;

// Linux XP2 RVA 0x2c94c80
// Linux XP2 RVA 0x2c94cf0
BaseQuest::~BaseQuest() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPlayerDestroyedHandle.Unsubscribe();
}

Manager& BaseQuest::GetManager() const {
    auto* game = Context::Globals::GetGame();
    auto* manager = game && game->components ? Manager::Edit(*game->components) : nullptr;
    if (!manager) throw std::logic_error("no active quest manager");
    return *manager;
}

// Linux XP2 RVA 0x2c94d00
QuestTypes BaseQuest::GetType() const {
    const auto& manager = GetManager();
    const auto* definition = manager.Find(Utilities::MakeHash(GetTypeName()));
    return definition ? QuestTypes(definition - manager.definitions.data()) : QuestTypes(-1);
}

// Linux XP2 RVA 0x2c95230
bool BaseQuest::IsValidToStartQuest(PlayerTypes client, PlayerTypes actor) const {
    if (GetType() == QuestTypes(-1) || client == actor ||
        client == PlayerTypes(-1) || actor == PlayerTypes(-1)) return false;
    const auto& proposer = Context::Globals::GetPlayer(client);
    const auto& participant = Context::Globals::GetPlayer(actor);
    const auto& players = GetManager().players;
    const auto& giver = players.at(int(client));
    const auto& receiver = players.at(int(actor));
    const auto* proposals = proposer.GetQuests();
    const auto* completions = participant.GetQuests();
    if (!proposals) proposals = &giver.quests;
    if (!completions) completions = &receiver.quests;
    if (!proposals->InfluenceRole().alive || !completions->InfluenceRole().alive ||
        !proposals->CanProposeQuests() || !completions->CanCompleteQuests() ||
        !giver.met.test(int(actor)) || giver.at_war.test(int(actor))) return false;
    return IsValidToStartQuest_Impl(client, actor);
}

// Linux XP2 RVA 0x2c95310
void BaseQuest::StartQuest(QuestData& q, PlayerTypes client, PlayerTypes actor, int id) {
    if (q.m_eState != QuestStates::INACTIVE || !IsValidToStartQuest(client, actor)) return;
    q.m_eState = QuestStates::ACTIVE;
    q.m_eClient = client;
    q.m_eActor = actor;
    q.m_eType = GetType();
    q.m_iID = id;
    auto& manager = GetManager();
    q.m_iTurnStarted = manager.CurrentTurn();
    StartQuest_Impl(q, client, actor);
    if (manager.report) manager.report(q);
    if (manager.notify) manager.notify(q);
}

// Linux XP2 RVA 0x2c95530
bool BaseQuest::CompleteQuest(QuestData& q) {
    if (q.m_eState != QuestStates::ACTIVE) return false;
    q.m_eState = QuestStates::COMPLETED;
    auto& manager = GetManager();
    q.m_iTurnCompleted = manager.CurrentTurn();
    if (manager.report) manager.report(q);
    if (manager.notify) manager.notify(q);
    CompleteQuest_Impl(q);
    return true;
}

// Linux XP2 RVA 0x2c95710
void BaseQuest::CancelQuest(QuestData& q) {
    if (q.m_eState != QuestStates::ACTIVE) return;
    q.m_eState = QuestStates::CANCELLED;
    CancelQuest_Impl(q);
    auto& manager = GetManager();
    if (manager.report) manager.report(q);
}

void BaseQuest::GiveFreeToken(Player::Instance& actor, PlayerTypes client) {
    auto* influence = actor.EditInfluence();
    auto& manager = GetManager();
    const auto& sender = manager.players.at(actor.GetID());
    if (!influence) influence = sender.influence;
    if (!influence) throw std::logic_error("missing quest actor influence");
    const auto& target = manager.players.at(int(client));
    const Simulation::Influence::Recipient recipient{
        target.quests.InfluenceRole(), target.blocked_from, sender.met.test(int(client))};
    (void)influence->GiveFreeTokenToPlayer(sender.quests.InfluenceRole(), recipient, manager.envoys);
}

// XP2 pending 0x2c94d50
void BaseQuest::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c94d50: push   r15
    0x2c94d52: push   r14
    0x2c94d54: push   rbx
    0x2c94d55: sub    rsp,0x80
    0x2c94d5c: mov    r14,rdx
    0x2c94d5f: mov    rbx,rdi
    0x2c94d62: lea    rsi,[rip+0x167fe9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c94d69: mov    rdi,r14
    0x2c94d6c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94d71: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c94d76: mov    r15,rax
    0x2c94d79: mov    rax,QWORD PTR [rbx]
    0x2c94d7c: mov    rdi,rbx
    0x2c94d7f: call   QWORD PTR [rax+0x10]
    0x2c94d82: mov    rdi,rax
    0x2c94d85: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c94d8a: mov    rdi,r15
    0x2c94d8d: mov    esi,eax
    0x2c94d8f: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c94d94: test   rax,rax
    0x2c94d97: je     2c94dca
    0x2c94d99: mov    rdi,rax
    0x2c94d9c: call   1f59b70 <GameCore::Definition::Quest::GetName() const@plt>
    0x2c94da1: mov    rbx,rsp
    0x2c94da4: mov    rdi,rbx
    0x2c94da7: mov    rsi,rax
    0x2c94daa: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c94daf: mov    rdi,rbx
    0x2c94db2: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c94db7: mov    rdi,r14
    0x2c94dba: mov    rsi,rax
    0x2c94dbd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94dc2: mov    rdi,rsp
    0x2c94dc5: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94dca: add    rsp,0x80
    0x2c94dd1: pop    rbx
    0x2c94dd2: pop    r14
    0x2c94dd4: pop    r15
    0x2c94dd6: ret
    0x2c94dd7: mov    rbx,rax
    0x2c94dda: mov    rdi,rsp
    0x2c94ddd: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94de2: mov    rdi,rbx
    0x2c94de5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c94d50);
}

// XP2 pending 0x2c94df0
void BaseQuest::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c94df0: push   r15
    0x2c94df2: push   r14
    0x2c94df4: push   rbx
    0x2c94df5: sub    rsp,0x80
    0x2c94dfc: mov    r14,rdx
    0x2c94dff: mov    rbx,rdi
    0x2c94e02: lea    rsi,[rip+0x167f49]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c94e09: mov    rdi,r14
    0x2c94e0c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94e11: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c94e16: mov    r15,rax
    0x2c94e19: mov    rax,QWORD PTR [rbx]
    0x2c94e1c: mov    rdi,rbx
    0x2c94e1f: call   QWORD PTR [rax+0x10]
    0x2c94e22: mov    rdi,rax
    0x2c94e25: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c94e2a: mov    rdi,r15
    0x2c94e2d: mov    esi,eax
    0x2c94e2f: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c94e34: test   rax,rax
    0x2c94e37: je     2c94e6a
    0x2c94e39: mov    rdi,rax
    0x2c94e3c: call   1e29600 <GameCore::Definition::Quest::GetDescription() const@plt>
    0x2c94e41: mov    rbx,rsp
    0x2c94e44: mov    rdi,rbx
    0x2c94e47: mov    rsi,rax
    0x2c94e4a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c94e4f: mov    rdi,rbx
    0x2c94e52: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c94e57: mov    rdi,r14
    0x2c94e5a: mov    rsi,rax
    0x2c94e5d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94e62: mov    rdi,rsp
    0x2c94e65: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94e6a: add    rsp,0x80
    0x2c94e71: pop    rbx
    0x2c94e72: pop    r14
    0x2c94e74: pop    r15
    0x2c94e76: ret
    0x2c94e77: mov    rbx,rax
    0x2c94e7a: mov    rdi,rsp
    0x2c94e7d: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94e82: mov    rdi,rbx
    0x2c94e85: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c94df0);
}

// XP2 pending 0x2c94e90
void BaseQuest::GetReward(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c94e90: push   r15
    0x2c94e92: push   r14
    0x2c94e94: push   rbx
    0x2c94e95: sub    rsp,0x80
    0x2c94e9c: mov    r14,rdx
    0x2c94e9f: mov    rbx,rdi
    0x2c94ea2: lea    rsi,[rip+0x167ea9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c94ea9: mov    rdi,r14
    0x2c94eac: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94eb1: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c94eb6: mov    r15,rax
    0x2c94eb9: mov    rax,QWORD PTR [rbx]
    0x2c94ebc: mov    rdi,rbx
    0x2c94ebf: call   QWORD PTR [rax+0x10]
    0x2c94ec2: mov    rdi,rax
    0x2c94ec5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c94eca: mov    rdi,r15
    0x2c94ecd: mov    esi,eax
    0x2c94ecf: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c94ed4: mov    rbx,rax
    0x2c94ed7: test   rbx,rbx
    0x2c94eda: je     2c94f4f
    0x2c94edc: mov    rdi,rbx
    0x2c94edf: call   1f658a0 <GameCore::Definition::Quest::GetInstanceReward() const@plt>
    0x2c94ee4: mov    rdi,rbx
    0x2c94ee7: test   rax,rax
    0x2c94eea: je     2c94f21
    0x2c94eec: call   1f658a0 <GameCore::Definition::Quest::GetInstanceReward() const@plt>
    0x2c94ef1: mov    rbx,rsp
    0x2c94ef4: mov    rdi,rbx
    0x2c94ef7: mov    rsi,rax
    0x2c94efa: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c94eff: mov    esi,0x1
    0x2c94f04: mov    rdi,rbx
    0x2c94f07: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2c94f0c: mov    rdi,rsp
    0x2c94f0f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c94f14: mov    rdi,r14
    0x2c94f17: mov    rsi,rax
    0x2c94f1a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94f1f: jmp    2c94f47
    0x2c94f21: call   1f7a740 <GameCore::Definition::Quest::GetReward() const@plt>
    0x2c94f26: mov    rbx,rsp
    0x2c94f29: mov    rdi,rbx
    0x2c94f2c: mov    rsi,rax
    0x2c94f2f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c94f34: mov    rdi,rbx
    0x2c94f37: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c94f3c: mov    rdi,r14
    0x2c94f3f: mov    rsi,rax
    0x2c94f42: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94f47: mov    rdi,rsp
    0x2c94f4a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94f4f: add    rsp,0x80
    0x2c94f56: pop    rbx
    0x2c94f57: pop    r14
    0x2c94f59: pop    r15
    0x2c94f5b: ret
    0x2c94f5c: jmp    2c94f5e
    0x2c94f5e: mov    rbx,rax
    0x2c94f61: mov    rdi,rsp
    0x2c94f64: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94f69: mov    rdi,rbx
    0x2c94f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c94e90);
}

} // namespace GameCore::Quests::Logic

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "c6/npc.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/recycled_id_container.hpp"

namespace GameCore::AI::BehaviorTree {

int Manager::currentTurn() const { return m_player->game->GetCurrentGameTurn(); }

int Manager::adjustTurns(int turns) const { return grants->AdjustForGameSpeed(turns); }

using TreeSlots = c6::RecycledIDContainer<BehaviorTree>;

void Manager::recycle(unsigned slot) {
    if (m_behaviorTrees.erase(slot)) freeSlots.push_front(slot);
}

// Install an already resolved tree in its native slot.
BehaviorTree& Manager::install(unsigned id, std::string name, unsigned count, Control::ControlPriority priority) {
    if (id == UINT32_MAX) throw std::invalid_argument("invalid tree ID");
    const auto slot = TreeSlots::Slot(id);
    while (capacity <= slot) TreeSlots::AddBlock(capacity, freeSlots);
    auto [it, inserted] = m_behaviorTrees.try_emplace(slot);
    if (!inserted) throw std::logic_error("occupied tree slot");
    std::erase(freeSlots, slot);
    generation = std::max(generation, id - slot);
    auto& tree = it->second;
    tree.Initialize(count, *this, false);
    tree.InitializeTreeId(id);
    tree.m_name = std::move(name);
    tree.AddToAiControl(*m_player, priority);
    return tree;
}

void Manager::sweep(Control::ControlPriority priority) {
    bool removed;
    do {
        removed = false;
        for (auto it = m_behaviorTrees.begin(); it != m_behaviorTrees.end();) {
            auto& tree = (it++)->second;
            removed |= tree.CheckForDestroy(priority);
        }
    } while (removed);
}

// XP2 pending 0x2112710
GameCore::AI::TriggeredTreeVector & Manager::EditTriggeredTrees() {
    /* XP2 assembly
    0x2112710: lea    rax,[rdi+0x340]
    0x2112717: ret
    */
    xp2::unimplemented(0x2112710);
}

// Linux XP2 RVA 0x26b8170
GameCore::Player::Instance * Manager::GetOwner() {
    return m_player;
}

// Linux XP2 RVA 0x26b82a0
Blackboard & Manager::EditBlackboard() {
    m_syncArchive.variables[0].dirty = true;
    return m_blackboard;
}

// Linux XP2 RVA 0x26b8430
const Blackboard & Manager::GetBlackboard() const {
    return m_blackboard;
}

// XP2 pending 0x26e4060
void Manager::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26e4060: push   r14
    0x26e4062: push   rbx
    0x26e4063: push   rax
    0x26e4064: mov    rbx,rsi
    0x26e4067: mov    r14,rdi
    0x26e406a: mov    DWORD PTR [rsp+0x4],0x1
    0x26e4072: lea    rsi,[rsp+0x4]
    0x26e4077: mov    rdi,rbx
    0x26e407a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26e407f: mov    rdi,QWORD PTR [r14+0x338]
    0x26e4086: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26e408b: mov    DWORD PTR [rsp],eax
    0x26e408e: mov    rsi,rsp
    0x26e4091: mov    rdi,rbx
    0x26e4094: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x26e4099: lea    rsi,[r14+0x110]
    0x26e40a0: mov    rdi,rbx
    0x26e40a3: call   1f15fa0 <Serialization::OStream& operator<< <GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager>(Serialization::OStream&, FAutoVariable<GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager> const&)@plt>
    0x26e40a8: lea    rsi,[r14+0x358]
    0x26e40af: mov    rdi,rbx
    0x26e40b2: call   1f193a0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u> const&)@plt>
    0x26e40b7: add    rsp,0x8
    0x26e40bb: pop    rbx
    0x26e40bc: pop    r14
    0x26e40be: ret
    */
    xp2::unimplemented(0x26e4060);
}

// XP2 pending 0x26e40e0
void Manager::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26e40e0: push   r14
    0x26e40e2: push   rbx
    0x26e40e3: push   rax
    0x26e40e4: mov    r14,rsi
    0x26e40e7: mov    rbx,rdi
    0x26e40ea: lea    rsi,[rsp+0x4]
    0x26e40ef: mov    rdi,r14
    0x26e40f2: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26e40f7: mov    rsi,rsp
    0x26e40fa: mov    rdi,r14
    0x26e40fd: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26e4102: mov    edi,DWORD PTR [rsp]
    0x26e4105: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26e410a: mov    QWORD PTR [rbx+0x338],rax
    0x26e4111: lea    rsi,[rbx+0x110]
    0x26e4118: mov    rdi,r14
    0x26e411b: call   1f406a0 <Serialization::IStream& operator>><GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager>(Serialization::IStream&, FAutoVariable<GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager>&)@plt>
    0x26e4120: lea    rsi,[rbx+0x358]
    0x26e4127: mov    rdi,r14
    0x26e412a: call   1e65510 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>&)@plt>
    0x26e412f: mov    rdi,rbx
    0x26e4132: call   1e00f40 <GameCore::AI::BehaviorTree::Manager::InitializeLists()@plt>
    0x26e4137: mov    rdi,rbx
    0x26e413a: call   1f23e60 <GameCore::AI::BehaviorTree::Manager::InitializeArchive()@plt>
    0x26e413f: add    rsp,0x8
    0x26e4143: pop    rbx
    0x26e4144: pop    r14
    0x26e4146: ret
    */
    xp2::unimplemented(0x26e40e0);
}

// Linux XP2 RVA 0x26e4150
Manager::Manager() {
    m_syncArchive.Register("m_blackboard", &m_blackboard);
}

// Linux XP2 RVA 0x26e4390
Manager::~Manager() = default;

// Linux XP2 RVA 0x26e4460
void Manager::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    if (player && player->ai_control) player->ai_control->owner = player;
    EditBlackboard().Initialize();
    InitializeLists();
    InitializeArchive();
}

// Linux XP2 RVA 0x26e4490
void Manager::InitializeLists() {
    /* XP2 assembly
    0x26e4490: push   rbp
    0x26e4491: push   r15
    0x26e4493: push   r14
    0x26e4495: push   r12
    0x26e4497: push   rbx
    0x26e4498: sub    rsp,0x100
    0x26e449f: mov    rbx,rdi
    0x26e44a2: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e44a9: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x26e44ae: test   al,al
    0x26e44b0: je     26e45c6
    0x26e44b6: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x26e44bb: mov    rdi,rax
    0x26e44be: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x26e44c3: mov    r14,rax
    0x26e44c6: mov    rax,QWORD PTR [r14]
    0x26e44c9: lea    rsi,[rip+0x820f78]        # 2f05448 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x78>
    0x26e44d0: mov    edx,0xffffffff
    0x26e44d5: mov    rdi,r14
    0x26e44d8: call   QWORD PTR [rax+0x18]
    0x26e44db: mov    rdi,QWORD PTR [rbx+0xf8]
    0x26e44e2: mov    QWORD PTR [rbx+0xf8],rax
    0x26e44e9: test   rdi,rdi
    0x26e44ec: je     26e44f3
    0x26e44ee: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e44f3: mov    rax,QWORD PTR [r14]
    0x26e44f6: lea    rsi,[rip+0x821261]        # 2f0575e <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x38e>
    0x26e44fd: mov    edx,0xffffffff
    0x26e4502: mov    rdi,r14
    0x26e4505: call   QWORD PTR [rax+0x18]
    0x26e4508: mov    rdi,QWORD PTR [rbx+0x100]
    0x26e450f: mov    QWORD PTR [rbx+0x100],rax
    0x26e4516: test   rdi,rdi
    0x26e4519: je     26e4520
    0x26e451b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e4520: mov    rax,QWORD PTR [r14]
    0x26e4523: lea    rsi,[rip+0x821071]        # 2f0559b <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x1cb>
    0x26e452a: mov    edx,0xffffffff
    0x26e452f: mov    rdi,r14
    0x26e4532: call   QWORD PTR [rax+0x18]
    0x26e4535: mov    rdi,QWORD PTR [rbx+0x108]
    0x26e453c: mov    QWORD PTR [rbx+0x108],rax
    0x26e4543: test   rdi,rdi
    0x26e4546: je     26e454d
    0x26e4548: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e454d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26e4552: mov    rdi,rax
    0x26e4555: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26e455a: mov    rdi,rax
    0x26e455d: call   1e37810 <GameCore::AI::GlobalAi::GetTriggeredTreesHandler()@plt>
    0x26e4562: mov    r14,rax
    0x26e4565: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e456c: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x26e4571: mov    ebp,eax
    0x26e4573: cmp    ebp,0xffffffff
    0x26e4576: je     26e45c6
    0x26e4578: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x26e457d: mov    rdi,rax
    0x26e4580: mov    esi,ebp
    0x26e4582: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x26e4587: mov    rdi,rax
    0x26e458a: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x26e458f: mov    r15,rax
    0x26e4592: lea    r12,[rbx+0x340]
    0x26e4599: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e45a0: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x26e45a5: mov    ebp,eax
    0x26e45a7: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e45ae: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x26e45b3: mov    rdi,r14
    0x26e45b6: mov    rsi,r12
    0x26e45b9: mov    rdx,r15
    0x26e45bc: mov    ecx,ebp
    0x26e45be: mov    r8d,eax
    0x26e45c1: call   1f431c0 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::ExecuteLeaderQuery(Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x26e45c6: mov    rdi,rbx
    0x26e45c9: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26e45ce: mov    rdi,rax
    0x26e45d1: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26e45d6: lea    rbp,[rax+0x1f8]
    0x26e45dd: mov    rdx,QWORD PTR [rip+0x1430b2c]        # 3b15110 <GameCore::AI::BehaviorTree::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1430310>
    0x26e45e4: lea    r14,[rsp+0xd0]
    0x26e45ec: xor    ecx,ecx
    0x26e45ee: mov    rdi,r14
    0x26e45f1: mov    rsi,rbx
    0x26e45f4: call   1e9cec0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x26e45f9: mov    rdi,rsp
    0x26e45fc: mov    rsi,rbp
    0x26e45ff: mov    rdx,r14
    0x26e4602: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x26e4607: lea    rdi,[rbx+0x98]
    0x26e460e: mov    rsi,rsp
    0x26e4611: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26e4616: mov    rdi,rsp
    0x26e4619: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e461e: lea    rdi,[rsp+0xd0]
    0x26e4626: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x26e462b: mov    rdi,rbx
    0x26e462e: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26e4633: mov    rdi,rax
    0x26e4636: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26e463b: lea    rbp,[rax+0x210]
    0x26e4642: mov    rdx,QWORD PTR [rip+0x14279ef]        # 3b0c038 <GameCore::AI::BehaviorTree::Manager::DoTurn(GameCore::AI::Control::ControlPriority)+0x1427198>
    0x26e4649: lea    r14,[rsp+0xa0]
    0x26e4651: xor    ecx,ecx
    0x26e4653: mov    rdi,r14
    0x26e4656: mov    rsi,rbx
    0x26e4659: call   1f465d0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager*, bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x26e465e: mov    rdi,rsp
    0x26e4661: mov    rsi,rbp
    0x26e4664: mov    rdx,r14
    0x26e4667: call   1e335a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x26e466c: lea    rdi,[rbx+0xa8]
    0x26e4673: mov    rsi,rsp
    0x26e4676: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26e467b: mov    rdi,rsp
    0x26e467e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e4683: lea    rdi,[rsp+0xa0]
    0x26e468b: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x26e4690: mov    rdi,rbx
    0x26e4693: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26e4698: mov    rdi,rax
    0x26e469b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26e46a0: lea    rbp,[rax+0x2b8]
    0x26e46a7: mov    rdx,QWORD PTR [rip+0x143c22a]        # 3b208d8 <GameCore::AI::BehaviorTree::Manager::OnAiEvent(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)+0x143b918>
    0x26e46ae: lea    r14,[rsp+0x70]
    0x26e46b3: xor    ecx,ecx
    0x26e46b5: mov    rdi,r14
    0x26e46b8: mov    rsi,rbx
    0x26e46bb: call   1e4d2b0 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*))@plt>
    0x26e46c0: mov    rdi,rsp
    0x26e46c3: mov    rsi,rbp
    0x26e46c6: mov    rdx,r14
    0x26e46c9: call   1fa0440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>)@plt>
    0x26e46ce: lea    rdi,[rbx+0xc8]
    0x26e46d5: mov    rsi,rsp
    0x26e46d8: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26e46dd: mov    rdi,rsp
    0x26e46e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e46e5: lea    rdi,[rsp+0x70]
    0x26e46ea: call   1ec6100 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::~function()@plt>
    0x26e46ef: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26e46f4: mov    rdi,rax
    0x26e46f7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26e46fc: lea    rbp,[rax+0x1878]
    0x26e4703: mov    rdx,QWORD PTR [rip+0x14293b6]        # 3b0dac0 <GameCore::AI::BehaviorTree::Manager::OnPlayerConnectionChange(GameCore::PlayerTypes)+0x14287c0>
    0x26e470a: lea    r14,[rsp+0x40]
    0x26e470f: xor    ecx,ecx
    0x26e4711: mov    rdi,r14
    0x26e4714: mov    rsi,rbx
    0x26e4717: call   1e37180 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::PlayerTypes>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::PlayerTypes))@plt>
    0x26e471c: mov    rdi,rsp
    0x26e471f: mov    rsi,rbp
    0x26e4722: mov    rdx,r14
    0x26e4725: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x26e472a: lea    rdi,[rbx+0xd8]
    0x26e4731: mov    rsi,rsp
    0x26e4734: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26e4739: mov    rdi,rsp
    0x26e473c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e4741: lea    rdi,[rsp+0x40]
    0x26e4746: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x26e474b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26e4750: mov    rdi,rax
    0x26e4753: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26e4758: lea    rbp,[rax+0x1890]
    0x26e475f: mov    rdx,QWORD PTR [rip+0x142935a]        # 3b0dac0 <GameCore::AI::BehaviorTree::Manager::OnPlayerConnectionChange(GameCore::PlayerTypes)+0x14287c0>
    0x26e4766: lea    r14,[rsp+0x10]
    0x26e476b: xor    ecx,ecx
    0x26e476d: mov    rdi,r14
    0x26e4770: mov    rsi,rbx
    0x26e4773: call   1e37180 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, void, GameCore::PlayerTypes>(GameCore::AI::BehaviorTree::Manager*, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::PlayerTypes))@plt>
    0x26e4778: mov    rdi,rsp
    0x26e477b: mov    rsi,rbp
    0x26e477e: mov    rdx,r14
    0x26e4781: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x26e4786: add    rbx,0xe8
    0x26e478d: mov    rsi,rsp
    0x26e4790: mov    rdi,rbx
    0x26e4793: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26e4798: mov    rdi,rsp
    0x26e479b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e47a0: lea    rdi,[rsp+0x10]
    0x26e47a5: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x26e47aa: add    rsp,0x100
    0x26e47b1: pop    rbx
    0x26e47b2: pop    r12
    0x26e47b4: pop    r14
    0x26e47b6: pop    r15
    0x26e47b8: pop    rbp
    0x26e47b9: ret
    0x26e47ba: mov    rbx,rax
    0x26e47bd: mov    rdi,rsp
    0x26e47c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e47c5: jmp    26e47ca
    0x26e47c7: mov    rbx,rax
    0x26e47ca: lea    rdi,[rsp+0x10]
    0x26e47cf: jmp    26e47e6
    0x26e47d1: mov    rbx,rax
    0x26e47d4: mov    rdi,rsp
    0x26e47d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e47dc: jmp    26e47e1
    0x26e47de: mov    rbx,rax
    0x26e47e1: lea    rdi,[rsp+0x40]
    0x26e47e6: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x26e47eb: mov    rdi,rbx
    0x26e47ee: call   1f76d40 <_Unwind_Resume@plt>
    0x26e47f3: mov    rbx,rax
    0x26e47f6: mov    rdi,rsp
    0x26e47f9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e47fe: jmp    26e4803
    0x26e4800: mov    rbx,rax
    0x26e4803: lea    rdi,[rsp+0x70]
    0x26e4808: call   1ec6100 <std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)>::~function()@plt>
    0x26e480d: mov    rdi,rbx
    0x26e4810: call   1f76d40 <_Unwind_Resume@plt>
    0x26e4815: mov    rbx,rax
    0x26e4818: mov    rdi,rsp
    0x26e481b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e4820: jmp    26e4825
    0x26e4822: mov    rbx,rax
    0x26e4825: lea    rdi,[rsp+0xa0]
    0x26e482d: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x26e4832: mov    rdi,rbx
    0x26e4835: call   1f76d40 <_Unwind_Resume@plt>
    0x26e483a: mov    rbx,rax
    0x26e483d: mov    rdi,rsp
    0x26e4840: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26e4845: jmp    26e484a
    0x26e4847: mov    rbx,rax
    0x26e484a: lea    rdi,[rsp+0xd0]
    0x26e4852: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x26e4857: mov    rdi,rbx
    0x26e485a: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto& control = m_player->GetAiControlManager();
    connection = std::make_shared<int>();
    const std::weak_ptr<int> live = connection;
    control.listeners.emplace_back(c6::AIControl::Listener{
        [this, live](int priority, bool first, c6::Random&) {
            if (!live.expired()) DoTurnActivate(static_cast<Control::ControlPriority>(priority), first);
        }});
    control.update.emplace_back([this, live](int priority) {
        return live.expired() || DoTurn(static_cast<Control::ControlPriority>(priority));
    });
}

// Linux XP2 RVA 0x26e4860
void Manager::InitializeArchive() {
    const Player::ComponentID id{static_cast<std::int16_t>(m_player->id), 0x3e, 0};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(3);
}

// XP2 pending 0x26e4910
void Manager::InitializePostLoad() {
    /* XP2 assembly
    0x26e4910: push   r14
    0x26e4912: push   rbx
    0x26e4913: sub    rsp,0x18
    0x26e4917: mov    rbx,rdi
    0x26e491a: add    rbx,0x358
    0x26e4921: mov    rdi,rbx
    0x26e4924: call   1e9c1d0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::begin()@plt>
    0x26e4929: mov    QWORD PTR [rsp+0x10],rax
    0x26e492e: mov    rdi,rbx
    0x26e4931: call   1ee2fe0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::end()@plt>
    0x26e4936: mov    QWORD PTR [rsp+0x8],rax
    0x26e493b: lea    rdi,[rsp+0x10]
    0x26e4940: lea    rsi,[rsp+0x8]
    0x26e4945: call   1eac940 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator const&)@plt>
    0x26e494a: test   al,al
    0x26e494c: je     26e4987
    0x26e494e: lea    rbx,[rsp+0x10]
    0x26e4953: lea    r14,[rsp+0x8]
    0x26e4958: nop    DWORD PTR [rax+rax*1+0x0]
    0x26e4960: mov    rdi,rbx
    0x26e4963: call   1e0d830 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator::operator*()@plt>
    0x26e4968: mov    rdi,rax
    0x26e496b: call   1f0ede0 <GameCore::AI::BehaviorTree::BehaviorTree::InitializePostLoad()@plt>
    0x26e4970: mov    rdi,rbx
    0x26e4973: call   1ec4840 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator::operator++()@plt>
    0x26e4978: mov    rdi,rbx
    0x26e497b: mov    rsi,r14
    0x26e497e: call   1eac940 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator const&)@plt>
    0x26e4983: test   al,al
    0x26e4985: jne    26e4960
    0x26e4987: add    rsp,0x18
    0x26e498b: pop    rbx
    0x26e498c: pop    r14
    0x26e498e: ret
    */
    xp2::unimplemented(0x26e4910);
}

// Linux XP2 RVA 0x26e4990
void Manager::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x26e49b0
void Manager::Reset() {
    /* XP2 assembly
    0x26e49b0: push   rbx
    0x26e49b1: mov    rbx,rdi
    0x26e49b4: lea    rdi,[rbx+0x110]
    0x26e49bb: call   1f47ea0 <FAutoVariable<GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager>::edit()@plt>
    0x26e49c0: mov    rdi,rax
    0x26e49c3: call   1ed12d0 <GameCore::AI::BehaviorTree::Blackboard::Clear()@plt>
    0x26e49c8: lea    rdi,[rbx+0x358]
    0x26e49cf: call   1f22150 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Destroy()@plt>
    0x26e49d4: mov    rdi,QWORD PTR [rbx+0xf8]
    0x26e49db: mov    QWORD PTR [rbx+0xf8],0x0
    0x26e49e6: test   rdi,rdi
    0x26e49e9: je     26e49f0
    0x26e49eb: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e49f0: mov    rdi,QWORD PTR [rbx+0x100]
    0x26e49f7: mov    QWORD PTR [rbx+0x100],0x0
    0x26e4a02: test   rdi,rdi
    0x26e4a05: je     26e4a0c
    0x26e4a07: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e4a0c: mov    rdi,QWORD PTR [rbx+0x108]
    0x26e4a13: mov    QWORD PTR [rbx+0x108],0x0
    0x26e4a1e: test   rdi,rdi
    0x26e4a21: je     26e4a28
    0x26e4a23: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26e4a28: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e4a2f: test   rdi,rdi
    0x26e4a32: je     26e4ace
    0x26e4a38: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26e4a3d: lea    rdi,[rax+0x210]
    0x26e4a44: lea    rsi,[rbx+0xa8]
    0x26e4a4b: call   1f26440 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x26e4a50: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e4a57: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26e4a5c: lea    rdi,[rax+0x1f8]
    0x26e4a63: lea    rsi,[rbx+0x98]
    0x26e4a6a: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x26e4a6f: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e4a76: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26e4a7b: lea    rdi,[rax+0x2b8]
    0x26e4a82: lea    rsi,[rbx+0xc8]
    0x26e4a89: call   1f55500 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x26e4a8e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26e4a93: mov    rdi,rax
    0x26e4a96: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26e4a9b: lea    rdi,[rax+0x1878]
    0x26e4aa2: lea    rsi,[rbx+0xd8]
    0x26e4aa9: call   1ee52a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x26e4aae: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26e4ab3: mov    rdi,rax
    0x26e4ab6: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26e4abb: lea    rdi,[rax+0x1890]
    0x26e4ac2: lea    rsi,[rbx+0xe8]
    0x26e4ac9: call   1ee52a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x26e4ace: add    rbx,0x340
    0x26e4ad5: mov    rdi,rbx
    0x26e4ad8: pop    rbx
    0x26e4ad9: jmp    1fa8eb0 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    EditBlackboard().Clear();
    m_behaviorTrees.clear();
    TreeSlots::ClearFreeSlots(freeSlots, capacity);
    generation = 0;
    m_treeCountQuery.reset();
    m_treeNodesQuery.reset();
    m_treeNodeDataQuery.reset();
    connection.reset();
}

// Linux XP2 RVA 0x26e4ae0
BehaviorTree* Manager::CreateBehaviorTree(const std::string& treeName, const std::string& ownerName, BehaviorTree* parentTree, const char* parentTag) {
    /* XP2 assembly
    0x26e4ae0: push   rbp
    0x26e4ae1: push   r15
    0x26e4ae3: push   r14
    0x26e4ae5: push   r13
    0x26e4ae7: push   r12
    0x26e4ae9: push   rbx
    0x26e4aea: sub    rsp,0x18
    0x26e4aee: mov    r12,rdx
    0x26e4af1: mov    rbp,rsi
    0x26e4af4: mov    rbx,rdi
    0x26e4af7: test   rcx,rcx
    0x26e4afa: je     26e4b03
    0x26e4afc: xor    eax,eax
    0x26e4afe: jmp    26e4bc0
    0x26e4b03: mov    QWORD PTR [rsp+0x8],0x0
    0x26e4b0c: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e4b13: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26e4b18: test   al,al
    0x26e4b1a: jne    26e4bbb
    0x26e4b20: lea    r15,[rbx+0x358]
    0x26e4b27: lea    rsi,[rsp+0x8]
    0x26e4b2c: mov    rdi,r15
    0x26e4b2f: call   1eaaf90 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Add(GameCore::AI::BehaviorTree::BehaviorTree**)@plt>
    0x26e4b34: mov    r14d,eax
    0x26e4b37: cmp    QWORD PTR [rsp+0x8],0x0
    0x26e4b3d: je     26e4bbb
    0x26e4b3f: lea    r13,[rsp+0x10]
    0x26e4b44: mov    rdi,r13
    0x26e4b47: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26e4b4c: lea    rsi,[rip+0x84fa49]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x26e4b53: xor    eax,eax
    0x26e4b55: mov    rdi,r13
    0x26e4b58: mov    edx,r14d
    0x26e4b5b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26e4b60: call   1f87b70 <GameCore::AI::BehaviorTree::Factory::Get()@plt>
    0x26e4b65: mov    rsi,QWORD PTR [rsp+0x8]
    0x26e4b6a: mov    rdi,rax
    0x26e4b6d: mov    rdx,rbp
    0x26e4b70: mov    rcx,r12
    0x26e4b73: mov    r8,rbx
    0x26e4b76: call   1f472f0 <GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const@plt>
    0x26e4b7b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e4b80: call   1e46a00 <GameCore::AI::BehaviorTree::BehaviorTree::IsInitialized() const@plt>
    0x26e4b85: test   al,al
    0x26e4b87: je     26e4b9d
    0x26e4b89: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e4b8e: test   rdi,rdi
    0x26e4b91: je     26e4bb1
    0x26e4b93: mov    esi,r14d
    0x26e4b96: call   1f69160 <GameCore::AI::BehaviorTree::BehaviorTree::InitializeTreeId(unsigned int)@plt>
    0x26e4b9b: jmp    26e4bb1
    0x26e4b9d: mov    rdi,r15
    0x26e4ba0: mov    esi,r14d
    0x26e4ba3: call   1f4e2f0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Remove(unsigned int)@plt>
    0x26e4ba8: mov    QWORD PTR [rsp+0x8],0x0
    0x26e4bb1: lea    rdi,[rsp+0x10]
    0x26e4bb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e4bbb: mov    rax,QWORD PTR [rsp+0x8]
    0x26e4bc0: add    rsp,0x18
    0x26e4bc4: pop    rbx
    0x26e4bc5: pop    r12
    0x26e4bc7: pop    r13
    0x26e4bc9: pop    r14
    0x26e4bcb: pop    r15
    0x26e4bcd: pop    rbp
    0x26e4bce: ret
    0x26e4bcf: mov    rbx,rax
    0x26e4bd2: lea    rdi,[rsp+0x10]
    0x26e4bd7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e4bdc: mov    rdi,rbx
    0x26e4bdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (parentTree) return nullptr;
    const auto& actor = m_player->game->config.GetPlayerConfiguration(m_player->id);
    if (actor.IsHuman() || (!actor.IsMinor() && actor.level != c6::initialization::barbarian)) return nullptr;
    if (freeSlots.empty()) TreeSlots::AddBlock(capacity, freeSlots);
    if (freeSlots.empty()) return nullptr;
    const unsigned slot = freeSlots.front();
    freeSlots.pop_front();
    auto& tree = m_behaviorTrees.try_emplace(slot).first->second;
    generation += TreeSlots::limit;
    const unsigned id = generation | slot;
    if (factory) factory->CopyBehaviorTree(tree, treeName, ownerName, *this);
    if (!tree.IsInitialized()) {
        recycle(slot);
        return nullptr;
    }
    tree.InitializeTreeId(id);
    return &tree;
}

// Linux XP2 RVA 0x26e4bf0
BehaviorTree* Manager::CreateOneUseBehaviorTree(const std::string& treeName, const std::string& ownerName) {
    auto* tree = CreateBehaviorTree(treeName, ownerName, nullptr, nullptr);
    if (tree) tree->MakeTemporary();
    return tree;
}

// Linux XP2 RVA 0x26e4c10
void Manager::DestroyTree(unsigned id, unsigned operationId) {
    /* XP2 assembly
    0x26e4c10: push   rbp
    0x26e4c11: push   rbx
    0x26e4c12: push   rax
    0x26e4c13: mov    ebp,edx
    0x26e4c15: mov    rbx,rdi
    0x26e4c18: lea    rdi,[rbx+0x358]
    0x26e4c1f: call   1f4e2f0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Remove(unsigned int)@plt>
    0x26e4c24: cmp    ebp,0xffffffff
    0x26e4c27: je     26e4c45
    0x26e4c29: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e4c30: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26e4c35: mov    rdi,rax
    0x26e4c38: mov    esi,ebp
    0x26e4c3a: add    rsp,0x8
    0x26e4c3e: pop    rbx
    0x26e4c3f: pop    rbp
    0x26e4c40: jmp    1f16a30 <GameCore::AI::Military::EndOperation(unsigned int)@plt>
    0x26e4c45: add    rsp,0x8
    0x26e4c49: pop    rbx
    0x26e4c4a: pop    rbp
    0x26e4c4b: ret
    */
    if (id != UINT32_MAX) recycle(TreeSlots::Slot(id));
    if (operationId != UINT32_MAX) throw std::logic_error("military operation end is pending");
}

// Linux XP2 RVA 0x26e4c50
void Manager::RemoveTree(unsigned id) {
    if (auto* tree = FindById(id)) tree->MarkForDestroy();
}

// Linux XP2 RVA 0x26e4c70
BehaviorTree * Manager::FindById(unsigned id) {
    if (id == UINT32_MAX) return nullptr;
    const auto it = m_behaviorTrees.find(c6::RecycledIDContainer<BehaviorTree>::Slot(id));
    return it != m_behaviorTrees.end() && it->second.GetTreeId() == id ? &it->second : nullptr;
}

// Linux XP2 RVA 0x26e4cb0
const BehaviorTree * Manager::FindById(unsigned id) const {
    if (id == UINT32_MAX) return nullptr;
    const auto it = m_behaviorTrees.find(c6::RecycledIDContainer<BehaviorTree>::Slot(id));
    return it != m_behaviorTrees.end() && it->second.GetTreeId() == id ? &it->second : nullptr;
}

// XP2 pending 0x26e4cf0
::c6::FAutoArchive * Manager::CreateBehaviorTree(::c6::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x26e4cf0: push   r15
    0x26e4cf2: push   r14
    0x26e4cf4: push   r12
    0x26e4cf6: push   rbx
    0x26e4cf7: push   rax
    0x26e4cf8: mov    r14,rsi
    0x26e4cfb: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x26e4d00: mov    r12,rsp
    0x26e4d03: mov    rdi,r12
    0x26e4d06: mov    rsi,rax
    0x26e4d09: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x26e4d0e: mov    rdi,r12
    0x26e4d11: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x26e4d16: mov    edi,eax
    0x26e4d18: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26e4d1d: mov    rdi,rax
    0x26e4d20: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x26e4d25: mov    r15,rax
    0x26e4d28: lea    rbx,[r15+0x358]
    0x26e4d2f: mov    rdi,r12
    0x26e4d32: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26e4d37: mov    rdi,rbx
    0x26e4d3a: mov    esi,eax
    0x26e4d3c: call   1f6b510 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::AddAt(unsigned int)@plt>
    0x26e4d41: mov    rbx,rax
    0x26e4d44: test   rbx,rbx
    0x26e4d47: je     26e4d75
    0x26e4d49: mov    rdi,rbx
    0x26e4d4c: call   1e57750 <GameCore::AI::BehaviorTree::BehaviorTree::GetAutoArchive()@plt>
    0x26e4d51: mov    rdi,rax
    0x26e4d54: mov    rsi,r14
    0x26e4d57: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x26e4d5c: mov    QWORD PTR [rbx+0x230],r15
    0x26e4d63: mov    rdi,rbx
    0x26e4d66: call   1e093e0 <GameCore::AI::BehaviorTree::BehaviorTree::SyncDefsToBlackboard()@plt>
    0x26e4d6b: mov    rdi,rbx
    0x26e4d6e: call   1e57750 <GameCore::AI::BehaviorTree::BehaviorTree::GetAutoArchive()@plt>
    0x26e4d73: jmp    26e4d77
    0x26e4d75: xor    eax,eax
    0x26e4d77: add    rsp,0x8
    0x26e4d7b: pop    rbx
    0x26e4d7c: pop    r12
    0x26e4d7e: pop    r14
    0x26e4d80: pop    r15
    0x26e4d82: ret
    */
    xp2::unimplemented(0x26e4cf0);
}

// XP2 pending 0x26e4d90
bool Manager::DestroyBehaviorTree(::c6::FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x26e4d90: push   r14
    0x26e4d92: push   rbx
    0x26e4d93: push   rax
    0x26e4d94: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x26e4d99: mov    r14,rsp
    0x26e4d9c: mov    rdi,r14
    0x26e4d9f: mov    rsi,rax
    0x26e4da2: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x26e4da7: mov    rdi,r14
    0x26e4daa: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x26e4daf: mov    edi,eax
    0x26e4db1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26e4db6: mov    rdi,rax
    0x26e4db9: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x26e4dbe: mov    rbx,rax
    0x26e4dc1: add    rbx,0x358
    0x26e4dc8: mov    rdi,r14
    0x26e4dcb: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26e4dd0: mov    rdi,rbx
    0x26e4dd3: mov    esi,eax
    0x26e4dd5: call   1fa12a0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Find(unsigned int) const@plt>
    0x26e4dda: test   rax,rax
    0x26e4ddd: je     26e4df5
    0x26e4ddf: mov    rdi,rsp
    0x26e4de2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26e4de7: mov    rdi,rbx
    0x26e4dea: mov    esi,eax
    0x26e4dec: call   1f4e2f0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Remove(unsigned int)@plt>
    0x26e4df1: mov    al,0x1
    0x26e4df3: jmp    26e4df7
    0x26e4df5: xor    eax,eax
    0x26e4df7: add    rsp,0x8
    0x26e4dfb: pop    rbx
    0x26e4dfc: pop    r14
    0x26e4dfe: ret
    */
    xp2::unimplemented(0x26e4d90);
}

// Linux XP2 RVA 0x26e4e00
void Manager::DoTurnActivate(Control::ControlPriority priority, bool firstActivation) {
    if (firstActivation)
        for (auto& [slot, tree] : m_behaviorTrees) tree.Reset(priority, firstActivation);
}

// Linux XP2 RVA 0x26e4ea0
bool Manager::DoTurn(Control::ControlPriority priority) {
    bool done = true;
    for (auto& [slot, tree] : m_behaviorTrees) done &= tree.Update(priority);
    sweep(priority);
    return done;
}

// XP2 pending 0x26e4fc0
void Manager::OnAiEvent(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger) {
    /* XP2 assembly
    0x26e4fc0: push   rbp
    0x26e4fc1: push   r15
    0x26e4fc3: push   r14
    0x26e4fc5: push   r13
    0x26e4fc7: push   r12
    0x26e4fc9: push   rbx
    0x26e4fca: sub    rsp,0x28
    0x26e4fce: mov    rbx,rdx
    0x26e4fd1: mov    ebp,esi
    0x26e4fd3: mov    r13,rdi
    0x26e4fd6: cmp    ebp,0xffffffff
    0x26e4fd9: je     26e52c7
    0x26e4fdf: lea    r15,[r13+0x340]
    0x26e4fe6: mov    rdi,r15
    0x26e4fe9: call   1ebcfe0 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e4fee: cmp    eax,ebp
    0x26e4ff0: jle    26e52c7
    0x26e4ff6: call   1f07010 <GameCore::Definitions::GetAiEventDefinitions()@plt>
    0x26e4ffb: mov    rdi,rax
    0x26e4ffe: mov    esi,ebp
    0x26e5000: call   1f69030 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiEvent>::At(unsigned int) const@plt>
    0x26e5005: mov    r14,rax
    0x26e5008: movsxd r12,ebp
    0x26e500b: mov    rdi,r15
    0x26e500e: mov    rsi,r12
    0x26e5011: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e5016: lea    rdi,[rax+0x8]
    0x26e501a: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26e501f: test   al,al
    0x26e5021: je     26e5169
    0x26e5027: mov    rdi,r15
    0x26e502a: mov    rsi,r12
    0x26e502d: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e5032: mov    rdi,rax
    0x26e5035: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x26e503a: test   al,al
    0x26e503c: jne    26e52c7
    0x26e5042: mov    rdi,r15
    0x26e5045: mov    rsi,r12
    0x26e5048: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e504d: mov    rdi,rax
    0x26e5050: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26e5055: mov    rdi,rsp
    0x26e5058: mov    rsi,rax
    0x26e505b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26e5060: mov    rdi,r14
    0x26e5063: call   1e7ff50 <GameCore::Definition::AiEvent::GetEventType() const@plt>
    0x26e5068: lea    rdi,[rsp+0x10]
    0x26e506d: mov    rsi,rax
    0x26e5070: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26e5075: mov    rsi,rsp
    0x26e5078: lea    rdx,[rsp+0x10]
    0x26e507d: mov    rdi,r13
    0x26e5080: call   1e0c530 <GameCore::AI::BehaviorTree::Manager::CreateOneUseBehaviorTree(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26e5085: mov    rbp,rax
    0x26e5088: lea    rdi,[rsp+0x10]
    0x26e508d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e5092: mov    rdi,rsp
    0x26e5095: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e509a: test   rbp,rbp
    0x26e509d: je     26e52c7
    0x26e50a3: mov    r14,QWORD PTR [r13+0x338]
    0x26e50aa: mov    rdi,r15
    0x26e50ad: mov    rsi,r12
    0x26e50b0: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e50b5: mov    edx,DWORD PTR [rax+0x10]
    0x26e50b8: mov    rdi,rbp
    0x26e50bb: mov    rsi,r14
    0x26e50be: call   1ecda90 <GameCore::AI::BehaviorTree::BehaviorTree::AddToAiControl(GameCore::Player::Instance&, GameCore::AI::Control::ControlPriority)@plt>
    0x26e50c3: test   rbx,rbx
    0x26e50c6: je     26e52c7
    0x26e50cc: mov    QWORD PTR [rsp+0x18],rbp
    0x26e50d1: mov    rdi,rbp
    0x26e50d4: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e50d9: mov    r15d,eax
    0x26e50dc: mov    QWORD PTR [rsp+0x8],rbx
    0x26e50e1: lea    rbp,[rbx+0x98]
    0x26e50e8: mov    rdi,rbp
    0x26e50eb: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26e50f0: mov    rbx,rax
    0x26e50f3: mov    rdi,rbp
    0x26e50f6: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26e50fb: mov    r12,rax
    0x26e50fe: cmp    rbx,r12
    0x26e5101: je     26e5155
    0x26e5103: mov    rbp,rsp
    0x26e5106: cs nop WORD PTR [rax+rax*1+0x0]
    0x26e5110: mov    rdi,QWORD PTR [r13+0x338]
    0x26e5117: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26e511c: mov    esi,DWORD PTR [rbx]
    0x26e511e: mov    rdi,rax
    0x26e5121: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26e5126: mov    r14,rax
    0x26e5129: test   r14,r14
    0x26e512c: je     26e514c
    0x26e512e: mov    rdi,r14
    0x26e5131: mov    esi,r15d
    0x26e5134: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26e5139: mov    rdi,rbp
    0x26e513c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26e5141: mov    rdi,r14
    0x26e5144: mov    rsi,rbp
    0x26e5147: call   1e96040 <GameCore::Unit::Instance::SetAiGoal(GameCore::PlotCoord const&)@plt>
    0x26e514c: add    rbx,0x4
    0x26e5150: cmp    r12,rbx
    0x26e5153: jne    26e5110
    0x26e5155: mov    rdi,QWORD PTR [rsp+0x18]
    0x26e515a: mov    rsi,QWORD PTR [rsp+0x8]
    0x26e515f: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x26e5164: jmp    26e52c7
    0x26e5169: mov    rdi,rsp
    0x26e516c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26e5171: test   rbx,rbx
    0x26e5174: je     26e51c0
    0x26e5176: lea    rbp,[rbx+0x98]
    0x26e517d: mov    rdi,rbp
    0x26e5180: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e5185: test   eax,eax
    0x26e5187: je     26e51c0
    0x26e5189: mov    rdi,QWORD PTR [r13+0x338]
    0x26e5190: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26e5195: mov    r14,rax
    0x26e5198: xor    esi,esi
    0x26e519a: mov    rdi,rbp
    0x26e519d: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e51a2: mov    esi,DWORD PTR [rax]
    0x26e51a4: mov    rdi,r14
    0x26e51a7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26e51ac: test   rax,rax
    0x26e51af: je     26e51c0
    0x26e51b1: mov    rdi,rax
    0x26e51b4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26e51b9: mov    rax,QWORD PTR [rax]
    0x26e51bc: mov    QWORD PTR [rsp],rax
    0x26e51c0: mov    QWORD PTR [rsp+0x8],rbx
    0x26e51c5: mov    rdi,QWORD PTR [r13+0x338]
    0x26e51cc: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26e51d1: mov    r14,rax
    0x26e51d4: mov    rdi,r15
    0x26e51d7: mov    rsi,r12
    0x26e51da: call   1f60240 <Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26e51df: lea    rdi,[rax+0x8]
    0x26e51e3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26e51e8: mov    rdi,rax
    0x26e51eb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26e51f0: mov    ebp,eax
    0x26e51f2: lea    rbx,[rsp+0x20]
    0x26e51f7: mov    rsi,rsp
    0x26e51fa: mov    rdi,rbx
    0x26e51fd: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26e5202: mov    ecx,0x1
    0x26e5207: mov    rdi,r14
    0x26e520a: mov    esi,ebp
    0x26e520c: mov    rdx,rbx
    0x26e520f: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x26e5214: mov    r15,rax
    0x26e5217: test   r15,r15
    0x26e521a: je     26e52c7
    0x26e5220: mov    r14,QWORD PTR [rsp+0x8]
    0x26e5225: test   r14,r14
    0x26e5228: je     26e52ab
    0x26e522e: lea    rbx,[r14+0x98]
    0x26e5235: mov    rdi,rbx
    0x26e5238: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26e523d: mov    rbp,rax
    0x26e5240: mov    rdi,rbx
    0x26e5243: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26e5248: mov    rbx,rax
    0x26e524b: cmp    rbp,rbx
    0x26e524e: je     26e5282
    0x26e5250: mov    rdi,QWORD PTR [r13+0x338]
    0x26e5257: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26e525c: mov    esi,DWORD PTR [rbp+0x0]
    0x26e525f: mov    rdi,rax
    0x26e5262: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26e5267: test   rax,rax
    0x26e526a: je     26e5279
    0x26e526c: xor    edx,edx
    0x26e526e: mov    rdi,r15
    0x26e5271: mov    rsi,rax
    0x26e5274: call   1ed2800 <GameCore::AI::Operation::Operation::AssignToTeam(GameCore::Unit::Instance*, unsigned int)@plt>
    0x26e5279: add    rbp,0x4
    0x26e527d: cmp    rbx,rbp
    0x26e5280: jne    26e5250
    0x26e5282: add    r13,0x358
    0x26e5289: mov    rdi,r15
    0x26e528c: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x26e5291: mov    rdi,r13
    0x26e5294: mov    esi,eax
    0x26e5296: call   1fa12a0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Find(unsigned int) const@plt>
    0x26e529b: test   rax,rax
    0x26e529e: je     26e52ab
    0x26e52a0: mov    rdi,rax
    0x26e52a3: mov    rsi,r14
    0x26e52a6: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x26e52ab: mov    rdi,r15
    0x26e52ae: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26e52b3: mov    rdi,rax
    0x26e52b6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26e52bb: test   al,al
    0x26e52bd: jne    26e52c7
    0x26e52bf: mov    rdi,r15
    0x26e52c2: call   1f76e80 <GameCore::AI::Operation::Operation::ForceTargetSwitch()@plt>
    0x26e52c7: add    rsp,0x28
    0x26e52cb: pop    rbx
    0x26e52cc: pop    r12
    0x26e52ce: pop    r13
    0x26e52d0: pop    r14
    0x26e52d2: pop    r15
    0x26e52d4: pop    rbp
    0x26e52d5: ret
    0x26e52d6: mov    rbx,rax
    0x26e52d9: lea    rdi,[rsp+0x10]
    0x26e52de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e52e3: jmp    26e52e8
    0x26e52e5: mov    rbx,rax
    0x26e52e8: mov    rdi,rsp
    0x26e52eb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e52f0: mov    rdi,rbx
    0x26e52f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26e4fc0);
}

// XP2 pending 0x26e5300
void Manager::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x26e5300: push   rbp
    0x26e5301: push   rbx
    0x26e5302: push   rax
    0x26e5303: mov    ebp,esi
    0x26e5305: mov    rbx,rdi
    0x26e5308: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e530f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26e5314: cmp    eax,ebp
    0x26e5316: jne    26e533d
    0x26e5318: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e531f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26e5324: test   al,al
    0x26e5326: je     26e533d
    0x26e5328: add    rbx,0x358
    0x26e532f: mov    rdi,rbx
    0x26e5332: add    rsp,0x8
    0x26e5336: pop    rbx
    0x26e5337: pop    rbp
    0x26e5338: jmp    1f22150 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Destroy()@plt>
    0x26e533d: add    rsp,0x8
    0x26e5341: pop    rbx
    0x26e5342: pop    rbp
    0x26e5343: ret
    */
    xp2::unimplemented(0x26e5300);
}

// XP2 pending 0x26e5350
void Manager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x26e5350: push   rbp
    0x26e5351: push   r14
    0x26e5353: push   rbx
    0x26e5354: mov    r14d,esi
    0x26e5357: mov    rbx,rdi
    0x26e535a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26e535f: mov    rdi,rax
    0x26e5362: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26e5367: mov    rdi,rax
    0x26e536a: call   1e37810 <GameCore::AI::GlobalAi::GetTriggeredTreesHandler()@plt>
    0x26e536f: mov    rbp,rax
    0x26e5372: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e5379: lea    rbx,[rbx+0x340]
    0x26e5380: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x26e5385: mov    rdi,rbp
    0x26e5388: mov    rsi,rbx
    0x26e538b: mov    edx,r14d
    0x26e538e: mov    ecx,eax
    0x26e5390: pop    rbx
    0x26e5391: pop    r14
    0x26e5393: pop    rbp
    0x26e5394: jmp    1e57150 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::ExecuteAgendaQuery(Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    xp2::unimplemented(0x26e5350);
}

// Linux XP2 RVA 0x26e53a0
void Manager::DoTurnEnd(Control::ControlPriority priority) {
    for (auto& [slot, tree] : m_behaviorTrees) tree.DoGameCoreActions(priority);
    sweep(priority);
}

} // namespace GameCore::AI::BehaviorTree

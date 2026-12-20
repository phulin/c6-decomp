#include "GameCore/AI/Governors.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Operations/Manager.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x2115d40
void Governors::InitArchive() {
    /* XP2 assembly
    0x2115d40: push   r14
    0x2115d42: push   rbx
    0x2115d43: push   rax
    0x2115d44: mov    rbx,rdi
    0x2115d47: lea    r14,[rbx+0x8]
    0x2115d4b: add    rbx,0xa0
    0x2115d52: mov    rdi,rbx
    0x2115d55: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2115d5a: mov    rdi,rax
    0x2115d5d: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2115d62: test   al,al
    0x2115d64: je     2115d9a
    0x2115d66: mov    rdi,rbx
    0x2115d69: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2115d6e: mov    rdi,rax
    0x2115d71: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2115d76: mov    rbx,rsp
    0x2115d79: xor    edx,edx
    0x2115d7b: mov    ecx,0x34
    0x2115d80: mov    rdi,rbx
    0x2115d83: mov    esi,eax
    0x2115d85: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2115d8a: mov    rdi,rbx
    0x2115d8d: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2115d92: mov    rdi,r14
    0x2115d95: mov    rsi,rax
    0x2115d98: jmp    2115da2
    0x2115d9a: mov    esi,0xffffffff
    0x2115d9f: mov    rdi,r14
    0x2115da2: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2115da7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2115dac: mov    rbx,QWORD PTR [rax]
    0x2115daf: lea    rdx,[rip+0xd11bc6]        # 2e2797c <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x16c>
    0x2115db6: lea    r8,[rip+0xd11b6a]        # 2e27927 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x117>
    0x2115dbd: mov    esi,0xc048889e
    0x2115dc2: xor    ecx,ecx
    0x2115dc4: mov    rdi,rax
    0x2115dc7: call   QWORD PTR [rbx+0x40]
    0x2115dca: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2115dcf: mov    rbx,rax
    0x2115dd2: mov    rax,QWORD PTR [rbx]
    0x2115dd5: mov    r14,QWORD PTR [rax+0x28]
    0x2115dd9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2115dde: mov    rcx,QWORD PTR [rax]
    0x2115de1: mov    esi,0x10b39140
    0x2115de6: mov    rdi,rax
    0x2115de9: call   QWORD PTR [rcx+0x20]
    0x2115dec: movzx  edx,al
    0x2115def: mov    esi,0xc048889e
    0x2115df4: mov    rdi,rbx
    0x2115df7: call   r14
    0x2115dfa: add    rsp,0x8
    0x2115dfe: pop    rbx
    0x2115dff: pop    r14
    0x2115e01: ret
    */
    if (m_player->IsParticipant()) {
        Player::ComponentID id;
        id.Set(PlayerTypes(m_player->GetID()), 0, Player::ComponentID::AI_GOVERNORS);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2115e10
void Governors::InitializeLists() {
    auto& signals = m_player->GetSignals();
    m_offTurnSignal = signals.off_turn_processing.Subscribe(Message::Slot(this, &Governors::DoOffTurn));
    m_receivedContractSignal = signals.received_new_contract.Subscribe(Message::Slot(this, &Governors::ReceiveContract));
    m_startTurnSignal = signals.start_new_turn.Subscribe([this](Control::ControlPriority) {
        // The lambda at 0x2118320 clears both flags. Its wrapper returns true at 0x21182da.
        m_doneOffTurn.edit() = false;
        m_governorAnalyzer.ResetTurn();
        return true;
    });

    auto& governors = m_governorAnalyzers.edit();
    auto& promotions = m_governorPromotionAnalyzers.edit();
    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        governors.Reset();
        promotions.Reset();
        for (int i = 0; i < int(Definitions::GetGovernorDefinitions().GetCount()); ++i)
            governors[i].Initialize(GovernorTypes{i}, m_player.get());
        for (int i = 0; i < int(Definitions::GetGovernorPromotionDefinitions().GetCount()); ++i)
            promotions[i].Initialize(GovernorPromotionTypes{i}, m_player.get());
    } else {
        governors.edit().clear();
        promotions.edit().clear();
    }
    m_governorAnalyzer.Initialize(governors, promotions, m_player->game->config.GetPlayerConfiguration(m_player->GetID()).IsMajor());
}

// Linux XP2 RVA 0x2116bb0
const Governors& Governors::Get(GameCore::PlayerTypes id) {
    auto& manager = *Context::Globals::GetGame()->components->ActiveManager();
    return Get(manager.roster.at(static_cast<unsigned int>(id)));
}

// Linux XP2 RVA 0x2116be0
const Governors& Governors::Get(const GameCore::Player::IInstance* player) {
    return dynamic_cast<const Governors&>(*player->GetAIComponentByIndex(player->registry->ai_governors_index));
}

// Linux XP2 RVA 0x2116c00
const Governors& Governors::Get(const GameCore::Player::IInstance& player) {
    return Get(&player);
}

// Linux XP2 RVA 0x2116c20
Governors& Governors::Edit(GameCore::PlayerTypes id) {
    auto& manager = *Context::Globals::GetGame()->components->ActiveManager();
    return Edit(manager.roster.at(static_cast<unsigned int>(id)));
}

// Linux XP2 RVA 0x2116c50
GameCore::AI::Governors & Governors::Edit(GameCore::Player::IInstance * pkPlayer) {
    return dynamic_cast<Governors&>(*pkPlayer->EditAIComponentByIndex(pkPlayer->registry->ai_governors_index));
}

// Linux XP2 RVA 0x2116c70
Governors& Governors::Edit(GameCore::Player::IInstance& player) {
    return Edit(&player);
}

// Linux XP2 RVA 0x2116c90
void Governors::Register(Simulation::Components::PlayerManager& manager, const char* id, GameCore::Player::CreateAIComponentFunc create) {
    manager.ai_governors_index = manager.RegisterAIComponent(id, std::move(create));
}

// Linux XP2 RVA 0x2116d00
GameCore::AI::Governors * Governors::Create() {
    return new Governors;
}

// Linux XP2 RVA 0x2116d70
Governors::Governors()
    : m_doneOffTurn("m_doneOffTurn", m_syncArchive, false),
      m_governorAnalyzers("m_governorAnalyzers", m_syncArchive),
      m_governorPromotionAnalyzers("m_governorPromotionAnalyzers", m_syncArchive) {}

// Linux XP2 RVA 0x2116fb0
// Linux XP2 RVA 0x2117040
Governors::~Governors() = default;

const Player::Governors* Governors::Titles(const Player::Instance& player) {
    if (auto* components = player.game->components)
        if (auto* registry = components->ActiveManager())
            if (auto* titles = Player::Governors::Get(*registry, player.GetID())) return titles;
    const auto* upkeep = player.active_upkeep();
    return upkeep ? upkeep->governors : nullptr;
}

const Governors* Governors::Find(const Player::Instance& player) {
    if (player.game && player.game->components && unsigned(player.GetID()) < 64) {
        if (auto* registry = player.game->components->ActiveManager()) {
            const auto& entry = registry->roster.at(player.GetID());
            if (auto* component = dynamic_cast<const Governors*>(entry.GetAIComponentByIndex(registry->ai_governors_index)))
                return component;
        }
    }
    return dynamic_cast<const Governors*>(player.owned_governors_ai.get());
}

Governors* Governors::Find(Player::Instance& player) {
    if (player.game && player.game->components && unsigned(player.GetID()) < 64) {
        if (auto* registry = player.game->components->ActiveManager()) {
            auto& entry = registry->roster.at(player.GetID());
            if (auto* component = dynamic_cast<Governors*>(entry.EditAIComponentByIndex(registry->ai_governors_index)))
                return component;
        }
    }
    return dynamic_cast<Governors*>(player.owned_governors_ai.get());
}

void Governors::Attach(Player::Instance& player) {
    const auto& slot = player.game->config.GetPlayerConfiguration(player.GetID());
    auto* component = Find(player);
    if (component && component != player.owned_governors_ai.get())
        player.owned_governors_ai.reset();
    if (!slot.IsMinor() && slot.level != Simulation::Initialization::barbarian &&
        !player.IsFreeCities(player.game->config)) {
        if (component && component->boundTo(player)) component->Uninitialize();
        return;
    }
    if (component && component->boundTo(player)) return;
    if (!component) {
        component = Create();
        player.owned_governors_ai.reset(component);
    }
    if (component == player.owned_governors_ai.get()) {
        component->Bind(player);
    } else {
        auto& owner = player.game->components->ActiveManager()->roster.at(player.GetID());
        Edit(&owner).Initialize(&owner);
    }
}

void Governors::Bind(Player::Instance& player) {
    if (!m_player.IsNULL()) Uninitialize();
    if (!player.player_signals) player.player_signals = std::make_unique<Player::Signals>();
    m_player = &player;
    InitArchive();
    InitializeLists();
}

// Linux XP2 RVA 0x2117060
void Governors::Initialize(GameCore::Player::IInstance * player) {
    auto& registry = *player->registry;
    const auto slot = player - registry.roster.data();
    Bind(registry.storage->players.at(slot));
}

// Linux XP2 RVA 0x21170b0
void Governors::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_offTurnSignal.Unsubscribe();
    m_receivedContractSignal.Unsubscribe();
    m_startTurnSignal.Unsubscribe();
    m_player = nullptr;
}

// Linux XP2 RVA 0x2117120
void Governors::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    (void)firstActivation;
    if (priority != Control::ControlPriority{2}) return;
    // Diagnostic LogGovernorAnalysis() (0x2117660) is omitted.
    if (m_player->game->config.GetPlayerConfiguration(m_player->GetID()).IsHuman()) return;
    const auto* titles = Titles(*m_player);
    if (!titles) return;

    FixedPoint bestValue{0};
    if (titles->CanAppoint() || titles->CanPromote()) {
        const auto& definitions = Definitions::GetGovernorDefinitions();
        GovernorTypes bestGovernor{-1};
        GovernorPromotionTypes bestPromotion{-1};
        for (const auto& definition : definitions) {
            const int govIndex = static_cast<int>(definition->GetCollectionIndex());
            if (titles->HasGovernor(govIndex)) {
                for (const int promoIndex : definition->GetPromotionCollection()) {
                    if (promoIndex < 0 || static_cast<std::size_t>(promoIndex) >= m_governorPromotionAnalyzers.m_value.get().size())
                        continue;
                    const auto promoValue = m_governorPromotionAnalyzers.m_value[promoIndex].Value();
                    if (promoValue > bestValue) {
                        const auto* gov = titles->GetGovernor(govIndex);
                        if (gov && !gov->HasPromotion(promoIndex) && titles->CanEarnPromotion(gov, promoIndex)) {
                            bestValue = promoValue;
                            bestPromotion = GovernorPromotionTypes{promoIndex};
                            bestGovernor = GovernorTypes{govIndex};
                        }
                    }
                }
            } else if (govIndex >= 0 && static_cast<std::size_t>(govIndex) < m_governorAnalyzers.m_value.get().size()) {
                const auto govValue = m_governorAnalyzers.m_value[govIndex].Value();
                if (govValue > bestValue) {
                    bestValue = govValue;
                    bestPromotion = GovernorPromotionTypes{-1};
                    bestGovernor = GovernorTypes{govIndex};
                }
            }
        }

        if (bestGovernor != GovernorTypes{-1}) {
            const int owner = m_player->GetID();
            const auto* operations = m_player->game->messages
                ? m_player->game->messages->FindPlayerOperations(owner)
                : nullptr;
            if (operations && operations->player == owner) {
                namespace ops = Simulation::PlayerOperations;
                Player::Operations::Request request;
                if (bestPromotion != GovernorPromotionTypes{-1}) {
                    const ops::Parameters params{
                        {ops::Key::governor, ops::Hash(bestGovernor), {}, true},
                        {ops::Key::promotion, ops::Hash(bestPromotion), {}, true},
                    };
                    if (operations->MakeRequest(ops::Operation::promote_governor, params, request) &&
                        operations->CanStart(request, false)) {
                        Messages::PlayerOperation{owner, request}.Execute(*operations);
                    }
                } else {
                    const ops::Parameters params{
                        {ops::Key::governor, ops::Hash(bestGovernor), {}, true},
                    };
                    if (operations->MakeRequest(ops::Operation::appoint_governor, params, request) &&
                        operations->CanStart(request, false)) {
                        Messages::PlayerOperation{owner, request}.Execute(*operations);
                    }
                }
            }
        }
    }

    DoKnapsackAssignments();
}

// XP2 pending 0x2117660
void Governors::LogGovernorAnalysis() const {
    /* XP2 assembly
    0x2117660: push   rbp
    0x2117661: push   r15
    0x2117663: push   r14
    0x2117665: push   r13
    0x2117667: push   r12
    0x2117669: push   rbx
    0x211766a: sub    rsp,0x48
    0x211766e: mov    r14,rdi
    0x2117671: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2117676: mov    rcx,QWORD PTR [rax]
    0x2117679: mov    esi,0xc048889e
    0x211767e: mov    rdi,rax
    0x2117681: call   QWORD PTR [rcx+0x48]
    0x2117684: mov    r15,rax
    0x2117687: test   r15,r15
    0x211768a: je     211789f
    0x2117690: mov    rax,QWORD PTR [r15]
    0x2117693: mov    rdi,r15
    0x2117696: call   QWORD PTR [rax+0x38]
    0x2117699: test   al,al
    0x211769b: je     211789f
    0x21176a1: lea    rdi,[r14+0xa0]
    0x21176a8: mov    QWORD PTR [rsp+0x40],rdi
    0x21176ad: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x21176b2: mov    rdi,rax
    0x21176b5: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21176ba: test   al,al
    0x21176bc: je     211789f
    0x21176c2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21176c7: mov    rdi,rax
    0x21176ca: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21176cf: mov    DWORD PTR [rsp+0x2c],eax
    0x21176d3: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x21176d8: mov    rbp,rax
    0x21176db: mov    rdi,rbp
    0x21176de: call   1e22e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin() const@plt>
    0x21176e3: mov    rbx,rax
    0x21176e6: mov    rdi,rbp
    0x21176e9: call   1e50360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end() const@plt>
    0x21176ee: mov    r12,rax
    0x21176f1: mov    QWORD PTR [rsp+0x10],rbx
    0x21176f6: cmp    rbx,r12
    0x21176f9: je     211789f
    0x21176ff: lea    rax,[r14+0x140]
    0x2117706: mov    QWORD PTR [rsp+0x38],rax
    0x211770b: add    r14,0x1a8
    0x2117712: lea    rbx,[rip+0xce5639]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2117719: lea    rbp,[rsp+0x18]
    0x211771e: lea    r13,[rsp+0x20]
    0x2117723: mov    QWORD PTR [rsp+0x30],r12
    0x2117728: mov    rdi,rbp
    0x211772b: mov    rsi,rbx
    0x211772e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2117733: mov    rdi,r13
    0x2117736: mov    rsi,rbx
    0x2117739: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x211773e: mov    rdi,QWORD PTR [rsp+0x40]
    0x2117743: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x2117748: mov    rdi,rax
    0x211774b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117750: mov    r12d,eax
    0x2117753: mov    rax,QWORD PTR [rsp+0x10]
    0x2117758: mov    rdi,QWORD PTR [rax]
    0x211775b: call   1f694b0 <GameCore::Definition::Governor::GetGovernorType() const@plt>
    0x2117760: mov    rbp,rax
    0x2117763: mov    rax,QWORD PTR [rsp+0x10]
    0x2117768: mov    rdi,QWORD PTR [rax]
    0x211776b: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x2117770: mov    rdi,QWORD PTR [rsp+0x38]
    0x2117775: mov    esi,eax
    0x2117777: call   1f4cd70 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::operator[](int) const@plt>
    0x211777c: lea    rdi,[rsp+0x8]
    0x2117781: mov    rsi,rax
    0x2117784: call   1e6bee0 <GameCore::AI::GovernorAnalysis::Value() const@plt>
    0x2117789: lea    rdi,[rsp+0x8]
    0x211778e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2117793: mov    r9d,eax
    0x2117796: xor    eax,eax
    0x2117798: lea    rdi,[rsp+0x18]
    0x211779d: lea    rsi,[rip+0xd101b7]        # 2e2795b <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x14b>
    0x21177a4: mov    edx,DWORD PTR [rsp+0x2c]
    0x21177a8: mov    ecx,r12d
    0x21177ab: mov    r8,rbp
    0x21177ae: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21177b3: mov    rax,QWORD PTR [rsp+0x10]
    0x21177b8: mov    rdi,QWORD PTR [rax]
    0x21177bb: call   1f18320 <GameCore::Definition::Governor::GetPromotionCollection() const@plt>
    0x21177c0: mov    rbp,rax
    0x21177c3: mov    rdi,rbp
    0x21177c6: call   1e992a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::begin() const@plt>
    0x21177cb: mov    r13,rax
    0x21177ce: mov    rdi,rbp
    0x21177d1: call   1efe5c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::end() const@plt>
    0x21177d6: mov    r12,rax
    0x21177d9: cmp    r13,r12
    0x21177dc: je     211784a
    0x21177de: xchg   ax,ax
    0x21177e0: mov    rdi,QWORD PTR [r13+0x0]
    0x21177e4: test   rdi,rdi
    0x21177e7: je     2117841
    0x21177e9: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x21177ee: mov    rdi,r14
    0x21177f1: mov    esi,eax
    0x21177f3: call   1f924e0 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::operator[](int) const@plt>
    0x21177f8: lea    rdi,[rsp+0x8]
    0x21177fd: mov    rsi,rax
    0x2117800: call   1ea4760 <GameCore::AI::GovernorPromotionAnalysis::Value() const@plt>
    0x2117805: lea    rdi,[rsp+0x8]
    0x211780a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x211780f: mov    ebp,eax
    0x2117811: mov    rdi,QWORD PTR [r13+0x0]
    0x2117815: call   1ed1700 <GameCore::Definition::GovernorPromotion::GetGovernorPromotionType() const@plt>
    0x211781a: mov    rcx,rax
    0x211781d: xor    eax,eax
    0x211781f: lea    rdi,[rsp+0x20]
    0x2117824: lea    rsi,[rip+0xcec93e]        # 2e04169 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5c9>
    0x211782b: mov    edx,ebp
    0x211782d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2117832: lea    rdi,[rsp+0x18]
    0x2117837: lea    rsi,[rsp+0x20]
    0x211783c: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2117841: add    r13,0x8
    0x2117845: cmp    r12,r13
    0x2117848: jne    21177e0
    0x211784a: mov    rax,QWORD PTR [r15]
    0x211784d: mov    r12,QWORD PTR [rax+0x10]
    0x2117851: lea    rdi,[rsp+0x18]
    0x2117856: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x211785b: mov    rcx,rax
    0x211785e: xor    eax,eax
    0x2117860: mov    rdi,r15
    0x2117863: mov    rsi,rcx
    0x2117866: call   r12
    0x2117869: lea    r13,[rsp+0x20]
    0x211786e: mov    rdi,r13
    0x2117871: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2117876: lea    rbp,[rsp+0x18]
    0x211787b: mov    rdi,rbp
    0x211787e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2117883: mov    rax,QWORD PTR [rsp+0x10]
    0x2117888: add    rax,0x8
    0x211788c: mov    r12,QWORD PTR [rsp+0x30]
    0x2117891: mov    QWORD PTR [rsp+0x10],rax
    0x2117896: cmp    rax,r12
    0x2117899: jne    2117728
    0x211789f: add    rsp,0x48
    0x21178a3: pop    rbx
    0x21178a4: pop    r12
    0x21178a6: pop    r13
    0x21178a8: pop    r14
    0x21178aa: pop    r15
    0x21178ac: pop    rbp
    0x21178ad: ret
    0x21178ae: mov    rbx,rax
    0x21178b1: jmp    21178c6
    0x21178b3: jmp    21178b9
    0x21178b5: jmp    21178b9
    0x21178b7: jmp    21178b9
    0x21178b9: mov    rbx,rax
    0x21178bc: lea    rdi,[rsp+0x20]
    0x21178c1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21178c6: lea    rdi,[rsp+0x18]
    0x21178cb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21178d0: mov    rdi,rbx
    0x21178d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2117660);
}

// Linux XP2 RVA 0x21178e0
void Governors::DoKnapsackAssignments() {
    const auto* ownCities = m_player->GetCities();
    const unsigned ownCount = ownCities ? ownCities->Size() : 0u;
    const auto& aliveMinors = m_player->game->GetAliveMinors();

    std::vector<Player::CityID> cities;
    cities.assign(ownCount + aliveMinors.size() + 1u, Player::CityID{PlayerTypes{-1}, UINT32_MAX});

    std::size_t index = 1;
    if (ownCities) {
        for (auto it = ownCities->Begin(); it != ownCities->End(); ++it) {
            const auto id = it->second.GetComponentID();
            cities[index++] = Player::CityID{id.GetOwner(), id.GetID()};
        }
    }
    for (const int minorId : aliveMinors) {
        const auto* minorPlayer = m_player->game->GameGetPlayer(minorId);
        const auto* minorCities = minorPlayer ? minorPlayer->GetCities() : nullptr;
        const City::Instance* capital = nullptr;
        if (minorCities) {
            for (auto it = minorCities->Begin(); it != minorCities->End(); ++it) {
                if (it->second.IsCapital()) {
                    capital = &it->second;
                    break;
                }
            }
        }
        if (capital) {
            const auto id = capital->GetComponentID();
            cities[index] = Player::CityID{id.GetOwner(), id.GetID()};
        }
        ++index;
    }

    std::vector<int> cityAssignments(cities.size(), -1);
    const auto* governors = Titles(*m_player);
    if (!governors) return;

    const unsigned numGovernors = Definitions::GetGovernorDefinitions().GetCount();
    const unsigned numCities = static_cast<unsigned>(cities.size());

    // Linux XP2 RVA 0x2118430
    auto setup = [governors, &cities, &cityAssignments](GENERALIZEDASSIGNMENT_ALGORITHM::IntVector& assignments) {
        for (const auto& gov : *governors) {
            Simulation::Governors::CityID assigned = gov.GetAssignedCityID();
            if (!governors->cities.empty()) {
                const auto* site = gov.GetAssignedCity(*governors);
                if (!site) continue;
                assigned = site->key();
            } else if (assigned.owner == -1) {
                continue;
            }
            const Player::CityID target{PlayerTypes{assigned.owner}, assigned.id};
            const auto it = std::find(cities.begin(), cities.end(), target);
            const auto cityIndex = static_cast<std::size_t>(it - cities.begin());
            if (it != cities.end() && static_cast<int>(assignments.size()) > static_cast<int>(cityIndex)) {
                const int govType = gov.GetType();
                if (govType >= 0 && static_cast<std::size_t>(govType) < assignments.size()) {
                    assignments[static_cast<unsigned>(govType)] = static_cast<int>(cityIndex);
                    cityAssignments[cityIndex] = govType;
                }
            }
        }
    };

    // Linux XP2 RVA 0x2118660
    auto profit = [this, governors, &cities](unsigned govIndex, unsigned cityIndex, int) -> unsigned {
        if (!governors->HasGovernor(static_cast<int>(govIndex))) return UINT32_MAX;
        return static_cast<unsigned>(m_governorAnalyzers.m_value[static_cast<int>(govIndex)].Value(cities[cityIndex]).AsInt());
    };

    auto weight = [](unsigned, unsigned) -> unsigned { return 1u; };
    auto capacity = [](unsigned) -> unsigned { return 1u; };

    // Linux XP2 RVA 0x2118900
    auto assign = [&cityAssignments](unsigned govIndex, int cityIndex, int, int) -> int {
        const int displaced = cityAssignments[static_cast<std::size_t>(cityIndex)];
        cityAssignments[static_cast<std::size_t>(cityIndex)] = static_cast<int>(govIndex);
        return displaced;
    };

    // Linux XP2 RVA 0x2118a70
    auto singleKnapsack = [](GENERALIZEDASSIGNMENT_ALGORITHM::IntVector weights,
                             GENERALIZEDASSIGNMENT_ALGORITHM::IntVector profits,
                             unsigned cap) -> GENERALIZEDASSIGNMENT_ALGORITHM::IntVector {
        GENERALIZEDASSIGNMENT_ALGORITHM::IntVector selected;
        selected.assign(weights.size(), 0);
        if (cap == 0u) return selected;
        const auto best = std::max_element(profits.begin(), profits.end());
        if (best != profits.end() && *best > 0) {
            selected[static_cast<unsigned>(best - profits.begin())] = 1;
        }
        return selected;
    };

    const auto assignments = GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        numGovernors, numCities, setup, profit, weight, capacity, assign, singleKnapsack, 1u);

    const int owner = m_player->GetID();
    const auto* operations = m_player->game->messages
        ? m_player->game->messages->FindPlayerOperations(owner)
        : nullptr;
    if (!operations || operations->player != owner) return;

    namespace ops = Simulation::PlayerOperations;
    for (unsigned govIndex = 0; govIndex < assignments.size(); ++govIndex) {
        const int cityIndex = assignments[govIndex];
        if (cityIndex < 0) continue;
        const Player::CityID cityId = cities[static_cast<std::size_t>(cityIndex)];
        Player::Operations::Request request;
        const ops::Parameters params{
            {ops::Key::player_one, ops::Hash(cityId.GetOwner()), {}, true},
            {ops::Key::governor, ops::Hash(govIndex), {}, true},
            {ops::Key::city_dest, ops::Hash(cityId.GetID()), {}, false},
        };
        if (operations->MakeRequest(ops::Operation::assign_governor, params, request) &&
            operations->CanStart(request, false)) {
            Messages::PlayerOperation{owner, request}.Execute(*operations);
        }
    }
}

// Linux XP2 RVA 0x2117eb0
GameCore::FixedPoint Governors::BestGovernorValue() const {
    const auto* titles = Titles(*m_player.get());
    FixedPoint best{0};
    for (int i = 0; i < int(Definitions::GetGovernorDefinitions().GetCount()); ++i) {
        if (!titles) throw std::logic_error("governor values require player titles");
        if (titles->HasGovernor(i)) {
            for (const auto& promotion : m_governorPromotionAnalyzers.m_value)
                if (promotion.HasGovernor(GovernorTypes{i}) && promotion.Value() > best)
                    best = promotion.Value();
        } else {
            const auto value = m_governorAnalyzers.m_value[i].Value();
            if (best < value) best = value;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2118080
GameCore::AI::OffTurnProcessingStatus Governors::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    using Status = OffTurnProcessingStatus;
    if (m_doneOffTurn.m_value) return Status::NOT_PROCESSED;
    if (!m_player->grand_strategic_ai || !m_player->GetGrandStrategicAI().GetUnitProduction().IsReady())
        return Status::NOT_PROCESSED;
    if (!m_player->culture_ai || !m_player->GetCultureAI().HasAnalyzedPolicyTree())
        return Status::NOT_PROCESSED;
    if (!m_player->m_pkDiplomaticAi || !m_player->GetDiplomaticAI().HasAnalyzedDiplomaticRelations())
        return Status::NOT_PROCESSED;

    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    Simulation::JobSubmission submission(ai.m_aiJobList);
    ai.SubmitJob(m_governorAnalyzer, "Governor Analyzer");
    ai.RunJobs();
    m_doneOffTurn.edit() = true;
    return shouldContinue();
}

// Linux XP2 RVA 0x2118170
bool Governors::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    return false;
}

bool Governors::boundTo(const Player::Instance& player) const { return m_player.get() == &player; }

} // namespace GameCore::AI

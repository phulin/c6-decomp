#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/DealItemEval.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/BoundedKnapsack.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Validation.hpp"
#include "Serialization/GameStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2421780
void Diplomatic::SetNoOccupationPenalties(bool value) { no_penalties = value; }

// Linux XP2 RVA 0x289be70
bool Diplomatic::IsNoOccupationPenalties() const {
    return no_penalties;
}


// Linux XP2 RVA 0x2aa7410
bool Diplomatic::IsOccupyingOriginalCity(std::int32_t other) const {
    return static_cast<std::uint32_t>(other) < occupying.size() && occupying[other];
}

// Linux XP2 RVA 0x2aac210
void Diplomatic::SetOccupyingOriginalCity(std::int32_t other, bool value) {
    if (std::uint32_t(other) < occupying.size()) occupying[other] = value;
}

// Linux XP2 RVA 0x281a2f0
void Diplomatic::ChangeNumCitiesLiberated(std::int32_t other, std::int32_t delta) {
    auto& count = liberated.at(other);
    count = std::int32_t(std::uint32_t(count) + std::uint32_t(delta));
}

// Linux XP2 RVA 0x2429b10
std::int32_t Diplomatic::GetNumCitiesLiberated(std::int32_t other) const {
    return liberated.at(other);
}

// Linux XP2 RVA 0x281a3d0
void Diplomatic::ChangeNumCitiesRazed(std::int32_t other, std::int32_t delta) {
    auto& count = razed.at(other);
    count = std::int32_t(std::uint32_t(count) + std::uint32_t(delta));
}

// Linux XP2 RVA 0x2429bc0
std::int32_t Diplomatic::GetNumCitiesRazed(std::int32_t other) const {
    return razed.at(other);
}

// Linux XP2 RVA 0x2166c40
bool Diplomatic::CanEnforceBorders() const {
    return relations && relations->state ? relations->enforce_borders : enforce_borders;
}


// Linux XP2 RVA 0x2063b50
std::int32_t Diplomatic::DisposeOfRebelledCity(const Simulation::ActivationCity& city) const {
    const std::int32_t previous = city.GetJustRebelledFrom();
    if (previous == -1) return 0;
    return relations && relations->allied.at(previous) && !permanent.at(previous) ? 4 : 0;
}


const Game::DiplomaticRelations* DiplomaticRelationsFor(const Player::Instance& player) {
    const auto& game = *player.game;
    const auto* state = game.player_lifecycle.diplomacy;
    return state ? &state->contacts.relations :
        game.components ? Game::DiplomaticRelations::Get(*game.components) : nullptr;
}

// Linux XP2 RVA 0x1fe5120
bool Diplomatic::HasAnalyzedDiplomaticRelations() const {
    return m_doneOffTurn.m_value;
}

void Diplomatic::DisconnectSignals() {
    m_metPlayerSignal.Unsubscribe();
    m_turnActivatedSignal.Unsubscribe();
    m_startTurnSignal.Unsubscribe();
    m_offTurnSignal.Unsubscribe();
    m_gaveInfluenceSignal.Unsubscribe();
    m_receivedInfluenceSignal.Unsubscribe();
    m_warStartedSignal.Unsubscribe();
    m_warEndedSignal.Unsubscribe();
    m_dealEnactedSignal.Unsubscribe();
    m_dealRenegedSignal.Unsubscribe();
    m_denouncementHandle.Unsubscribe();
    m_denouncementEndedHandle.Unsubscribe();
    m_declaredFriendHandle.Unsubscribe();
    m_declaredFriendEndedHandle.Unsubscribe();
    m_allianceHandle.Unsubscribe();
    m_allianceEndedHandle.Unsubscribe();
    m_receivedContractSignal.Unsubscribe();
    m_playerRevivedSignal.Unsubscribe();
    m_playerIntroducedSignal.Unsubscribe();
    m_changedDiplomaticStateSignal.Unsubscribe();
}

// Linux XP2 RVA 0x205c360
void Diplomatic::InitializeLists(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x205c360: push   rbp
    0x205c361: push   r15
    0x205c363: push   r14
    0x205c365: push   r13
    0x205c367: push   r12
    0x205c369: push   rbx
    0x205c36a: sub    rsp,0x548
    0x205c371: mov    rbx,rsi
    0x205c374: mov    r14,rdi
    0x205c377: mov    BYTE PTR [rsp],0x0
    0x205c37b: lea    rdi,[r14+0x230]
    0x205c382: mov    rsi,rsp
    0x205c385: call   1f124e0 <FAutoVariable<bool, GameCore::AI::Diplomatic>::operator=(bool&&)@plt>
    0x205c38a: mov    rdi,rbx
    0x205c38d: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x205c392: test   al,al
    0x205c394: je     205cf75
    0x205c39a: mov    rdi,rbx
    0x205c39d: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x205c3a2: test   al,al
    0x205c3a4: jne    205cf75
    0x205c3aa: mov    rdi,rbx
    0x205c3ad: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x205c3b2: mov    ebp,eax
    0x205c3b4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c3b9: mov    rdi,rax
    0x205c3bc: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x205c3c1: mov    rdi,rax
    0x205c3c4: call   1f46b90 <GameCore::AI::GlobalAi::GetAllianceHandler()@plt>
    0x205c3c9: mov    r12,rax
    0x205c3cc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c3d1: mov    rdi,rax
    0x205c3d4: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x205c3d9: mov    rdi,rax
    0x205c3dc: call   1eb74a0 <GameCore::AI::GlobalAi::GetDiploActionHandler()@plt>
    0x205c3e1: mov    r15,rax
    0x205c3e4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c3e9: mov    rdi,rax
    0x205c3ec: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x205c3f1: mov    rdi,rax
    0x205c3f4: call   1e82b50 <GameCore::AI::GlobalAi::GetPoliciesHandler()@plt>
    0x205c3f9: cmp    ebp,0xffffffff
    0x205c3fc: je     205c616
    0x205c402: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x205c407: mov    rdi,rax
    0x205c40a: mov    esi,ebp
    0x205c40c: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x205c411: mov    rdi,rax
    0x205c414: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x205c419: mov    r13,rax
    0x205c41c: lea    rdi,[r14+0x6048]
    0x205c423: call   1ec5e40 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::edit()@plt>
    0x205c428: mov    rbp,rax
    0x205c42b: mov    rdi,rbx
    0x205c42e: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x205c433: mov    QWORD PTR [rsp+0x18],r15
    0x205c438: mov    r15d,eax
    0x205c43b: mov    rdi,rbx
    0x205c43e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x205c443: mov    rdi,r12
    0x205c446: mov    rsi,rbp
    0x205c449: mov    rdx,r13
    0x205c44c: mov    ecx,r15d
    0x205c44f: mov    r8d,eax
    0x205c452: call   1f2e280 <GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::ExecuteLeaderQuery(Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x205c457: mov    QWORD PTR [rsp+0x20],r14
    0x205c45c: lea    rdi,[r14+0x5fa8]
    0x205c463: call   1dff5e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205c468: mov    r15,rax
    0x205c46b: mov    rdi,rbx
    0x205c46e: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x205c473: mov    ebp,eax
    0x205c475: mov    rdi,rbx
    0x205c478: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x205c47d: mov    rdi,QWORD PTR [rsp+0x18]
    0x205c482: mov    rsi,r15
    0x205c485: mov    rdx,r13
    0x205c488: mov    ecx,ebp
    0x205c48a: mov    r8d,eax
    0x205c48d: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x205c492: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c497: mov    rdi,rax
    0x205c49a: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x205c49f: mov    rdi,rax
    0x205c4a2: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x205c4a7: mov    rbx,rax
    0x205c4aa: call   1f6f7f0 <GameEffects::DatabaseUtility::GetPlayerTraitModifiersSql()@plt>
    0x205c4af: mov    rdi,rsp
    0x205c4b2: mov    rsi,rbx
    0x205c4b5: mov    rdx,rax
    0x205c4b8: mov    rcx,r13
    0x205c4bb: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x205c4c0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c4c5: mov    rdi,rax
    0x205c4c8: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x205c4cd: mov    rdi,rax
    0x205c4d0: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x205c4d5: mov    r14,rax
    0x205c4d8: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x205c4dd: mov    QWORD PTR [rsp+0x18],rax
    0x205c4e2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c4e7: mov    rdi,rax
    0x205c4ea: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x205c4ef: mov    rdi,rax
    0x205c4f2: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x205c4f7: mov    QWORD PTR [rsp+0x28],rax
    0x205c4fc: mov    rax,QWORD PTR [rsp+0x20]
    0x205c501: lea    rdi,[rax+0x61f0]
    0x205c508: mov    rax,QWORD PTR [rsp+0x8]
    0x205c50d: sub    rax,QWORD PTR [rsp]
    0x205c511: shr    rax,0x4
    0x205c515: mov    esi,eax
    0x205c517: mov    QWORD PTR [rsp+0x30],rdi
    0x205c51c: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x205c521: mov    rbp,QWORD PTR [rsp]
    0x205c525: mov    rax,QWORD PTR [rsp+0x8]
    0x205c52a: mov    QWORD PTR [rsp+0x38],rax
    0x205c52f: cmp    rbp,rax
    0x205c532: je     205c607
    0x205c538: lea    rbx,[rsp+0x50]
    0x205c53d: lea    r13,[rsp+0x40]
    0x205c542: mov    rdi,QWORD PTR [rbp+0x0]
    0x205c546: mov    rax,QWORD PTR [rdi]
    0x205c549: call   QWORD PTR [rax+0x68]
    0x205c54c: mov    rdi,rbx
    0x205c54f: mov    rsi,r14
    0x205c552: mov    rdx,rax
    0x205c555: call   1e02fd0 <GameEffects::RequirementSystem::GetRequirementSetDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x205c55a: mov    rdi,QWORD PTR [rsp+0x50]
    0x205c55f: test   rdi,rdi
    0x205c562: je     205c5f0
    0x205c568: mov    rax,QWORD PTR [rdi]
    0x205c56b: call   QWORD PTR [rax+0x20]
    0x205c56e: mov    r12,QWORD PTR [rax]
    0x205c571: mov    r15,QWORD PTR [rax+0x8]
    0x205c575: cmp    r12,r15
    0x205c578: je     205c5f0
    0x205c57a: nop    WORD PTR [rax+rax*1+0x0]
    0x205c580: mov    rdi,r13
    0x205c583: mov    rsi,r14
    0x205c586: mov    rdx,r12
    0x205c589: call   1eaaf80 <GameEffects::RequirementSystem::GetRequirementDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x205c58e: mov    rdi,QWORD PTR [rsp+0x40]
    0x205c593: test   rdi,rdi
    0x205c596: je     205c5b5
    0x205c598: mov    rax,QWORD PTR [rdi]
    0x205c59b: call   QWORD PTR [rax+0x18]
    0x205c59e: mov    rdi,QWORD PTR [rsp+0x18]
    0x205c5a3: mov    esi,eax
    0x205c5a5: lea    rdx,[rip+0xda7add]        # 2e04089 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4e9>
    0x205c5ac: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x205c5b1: test   al,al
    0x205c5b3: jne    205c5c8
    0x205c5b5: mov    rdi,r13
    0x205c5b8: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x205c5bd: add    r12,0x18
    0x205c5c1: cmp    r15,r12
    0x205c5c4: jne    205c580
    0x205c5c6: jmp    205c5f0
    0x205c5c8: mov    rdi,QWORD PTR [rsp+0x30]
    0x205c5cd: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x205c5d2: mov    rdi,QWORD PTR [rsp+0x28]
    0x205c5d7: mov    rsi,rbp
    0x205c5da: mov    rdx,rax
    0x205c5dd: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x205c5e2: mov    rdi,r13
    0x205c5e5: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x205c5ea: nop    WORD PTR [rax+rax*1+0x0]
    0x205c5f0: mov    rdi,rbx
    0x205c5f3: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x205c5f8: add    rbp,0x10
    0x205c5fc: cmp    rbp,QWORD PTR [rsp+0x38]
    0x205c601: jne    205c542
    0x205c607: mov    rdi,rsp
    0x205c60a: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x205c60f: mov    r14,QWORD PTR [rsp+0x20]
    0x205c614: jmp    205c646
    0x205c616: lea    rdi,[r14+0x5fa8]
    0x205c61d: call   1dff5e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205c622: mov    rbx,rax
    0x205c625: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x205c62a: mov    rdi,rax
    0x205c62d: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x205c632: mov    DWORD PTR [rsp],0x0
    0x205c639: mov    rdx,rsp
    0x205c63c: mov    rdi,rbx
    0x205c63f: mov    esi,eax
    0x205c641: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x205c646: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x205c64b: mov    rdi,rax
    0x205c64e: call   1f7a5c0 <GameCore::Context::Instance::GetWorldBuilder()@plt>
    0x205c653: mov    rdi,rax
    0x205c656: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x205c65b: test   al,al
    0x205c65d: jne    205cf75
    0x205c663: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c668: mov    rdi,rax
    0x205c66b: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c670: lea    rbx,[rax+0xc78]
    0x205c677: mov    rdx,QWORD PTR [rip+0x1ab5b9a]        # 3b12218 <GameCore::AI::Diplomatic::OnHasMet(GameCore::Player::Instance*, GameCore::Player::Instance*)+0x1ab0ee8>
    0x205c67e: lea    rbp,[rsp+0x510]
    0x205c686: xor    ecx,ecx
    0x205c688: mov    rdi,rbp
    0x205c68b: mov    rsi,r14
    0x205c68e: call   1e0bdb0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))@plt>
    0x205c693: mov    rdi,rsp
    0x205c696: mov    rsi,rbx
    0x205c699: mov    rdx,rbp
    0x205c69c: call   1e5b200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>)@plt>
    0x205c6a1: lea    rdi,[r14+0xc0]
    0x205c6a8: mov    rsi,rsp
    0x205c6ab: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c6b0: mov    rdi,rsp
    0x205c6b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c6b8: lea    rdi,[rsp+0x510]
    0x205c6c0: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205c6c5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c6ca: mov    rdi,rax
    0x205c6cd: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c6d2: lea    rbx,[rax+0xcc0]
    0x205c6d9: mov    rdx,QWORD PTR [rip+0x1ab4760]        # 3b10e40 <GameCore::AI::Diplomatic::GoToWarWith(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)+0x1aaf010>
    0x205c6e0: lea    rbp,[rsp+0x4e0]
    0x205c6e8: xor    ecx,ecx
    0x205c6ea: mov    rdi,rbp
    0x205c6ed: mov    rsi,r14
    0x205c6f0: call   1f6ad50 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool))@plt>
    0x205c6f5: mov    rdi,rsp
    0x205c6f8: mov    rsi,rbx
    0x205c6fb: mov    rdx,rbp
    0x205c6fe: call   1f86770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>)@plt>
    0x205c703: lea    rdi,[r14+0x120]
    0x205c70a: mov    rsi,rsp
    0x205c70d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c712: mov    rdi,rsp
    0x205c715: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c71a: lea    rdi,[rsp+0x4e0]
    0x205c722: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x205c727: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c72c: mov    rdi,rax
    0x205c72f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c734: lea    rbx,[rax+0xcd8]
    0x205c73b: mov    rdx,QWORD PTR [rip+0x1ab53ee]        # 3b11b30 <GameCore::AI::Diplomatic::MakePeaceWith(GameCore::Player::Instance*, GameCore::Player::Instance*)+0x1aafc40>
    0x205c742: lea    rbp,[rsp+0x4b0]
    0x205c74a: xor    ecx,ecx
    0x205c74c: mov    rdi,rbp
    0x205c74f: mov    rsi,r14
    0x205c752: call   1e0bdb0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance*, GameCore::Player::Instance*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance*, GameCore::Player::Instance*))@plt>
    0x205c757: mov    rdi,rsp
    0x205c75a: mov    rsi,rbx
    0x205c75d: mov    rdx,rbp
    0x205c760: call   1e5b200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>)@plt>
    0x205c765: lea    rdi,[r14+0x130]
    0x205c76c: mov    rsi,rsp
    0x205c76f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c774: mov    rdi,rsp
    0x205c777: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c77c: lea    rdi,[rsp+0x4b0]
    0x205c784: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205c789: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c78e: mov    rdi,rax
    0x205c791: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c796: lea    rbx,[rax+0x5a0]
    0x205c79d: mov    rdx,QWORD PTR [rip+0x1abd40c]        # 3b19bb0 <GameCore::AI::Diplomatic::OnDealEnacted(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)+0x1ab7c00>
    0x205c7a4: lea    rbp,[rsp+0x480]
    0x205c7ac: xor    ecx,ecx
    0x205c7ae: mov    rdi,rbp
    0x205c7b1: mov    rsi,r14
    0x205c7b4: call   1ee8c00 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&))@plt>
    0x205c7b9: mov    rdi,rsp
    0x205c7bc: mov    rsi,rbx
    0x205c7bf: mov    rdx,rbp
    0x205c7c2: call   1f41680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>)@plt>
    0x205c7c7: lea    rdi,[r14+0x140]
    0x205c7ce: mov    rsi,rsp
    0x205c7d1: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c7d6: mov    rdi,rsp
    0x205c7d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c7de: lea    rdi,[rsp+0x480]
    0x205c7e6: call   1fb3790 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::~function()@plt>
    0x205c7eb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c7f0: mov    rdi,rax
    0x205c7f3: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c7f8: lea    rbx,[rax+0x5d0]
    0x205c7ff: mov    rdx,QWORD PTR [rip+0x1ab3d42]        # 3b10548 <GameCore::AI::Diplomatic::OnDealReneged(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)+0x1aae528>
    0x205c806: lea    rbp,[rsp+0x450]
    0x205c80e: xor    ecx,ecx
    0x205c810: mov    rdi,rbp
    0x205c813: mov    rsi,r14
    0x205c816: call   1e17050 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&))@plt>
    0x205c81b: mov    rdi,rsp
    0x205c81e: mov    rsi,rbx
    0x205c821: mov    rdx,rbp
    0x205c824: call   1edad10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>)@plt>
    0x205c829: lea    rdi,[r14+0x150]
    0x205c830: mov    rsi,rsp
    0x205c833: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c838: mov    rdi,rsp
    0x205c83b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c840: lea    rdi,[rsp+0x450]
    0x205c848: call   1f14c90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::~function()@plt>
    0x205c84d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c852: mov    rdi,rax
    0x205c855: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c85a: lea    rbx,[rax+0xcf0]
    0x205c861: mov    rdx,QWORD PTR [rip+0x1abc860]        # 3b190c8 <GameCore::AI::Diplomatic::OnDenounce(GameCore::Player::Instance const*, GameCore::Player::Instance const*)+0x1ab7058>
    0x205c868: lea    rbp,[rsp+0x420]
    0x205c870: xor    ecx,ecx
    0x205c872: mov    rdi,rbp
    0x205c875: mov    rsi,r14
    0x205c878: call   1e37ad0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))@plt>
    0x205c87d: mov    rdi,rsp
    0x205c880: mov    rsi,rbx
    0x205c883: mov    rdx,rbp
    0x205c886: call   1fb2d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x205c88b: lea    rdi,[r14+0x160]
    0x205c892: mov    rsi,rsp
    0x205c895: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c89a: mov    rdi,rsp
    0x205c89d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c8a2: lea    rdi,[rsp+0x420]
    0x205c8aa: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205c8af: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c8b4: mov    rdi,rax
    0x205c8b7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c8bc: lea    rbx,[rax+0xd08]
    0x205c8c3: mov    rdx,QWORD PTR [rip+0x1aaf49e]        # 3b0bd68 <GameCore::AI::Diplomatic::OnDenounceEnded(GameCore::Player::Instance const*, GameCore::Player::Instance const*)+0x1aa9c78>
    0x205c8ca: lea    rbp,[rsp+0x3f0]
    0x205c8d2: xor    ecx,ecx
    0x205c8d4: mov    rdi,rbp
    0x205c8d7: mov    rsi,r14
    0x205c8da: call   1e37ad0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))@plt>
    0x205c8df: mov    rdi,rsp
    0x205c8e2: mov    rsi,rbx
    0x205c8e5: mov    rdx,rbp
    0x205c8e8: call   1fb2d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x205c8ed: lea    rdi,[r14+0x170]
    0x205c8f4: mov    rsi,rsp
    0x205c8f7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c8fc: mov    rdi,rsp
    0x205c8ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c904: lea    rdi,[rsp+0x3f0]
    0x205c90c: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205c911: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c916: mov    rdi,rax
    0x205c919: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c91e: mov    rbx,rax
    0x205c921: mov    rdx,QWORD PTR [rip+0x1aa9b00]        # 3b06428 <GameCore::AI::Diplomatic::OnDeclaredFriend(GameCore::Player::Instance const*, GameCore::Player::Instance const*)+0x1aa42b8>
    0x205c928: lea    rbp,[rsp+0x3c0]
    0x205c930: xor    ecx,ecx
    0x205c932: mov    rdi,rbp
    0x205c935: mov    rsi,r14
    0x205c938: call   1e37ad0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))@plt>
    0x205c93d: lea    rdi,[rsp+0xc0]
    0x205c945: mov    rsi,rbp
    0x205c948: call   1e62c00 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::function<std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>, void>(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x205c94d: add    rbx,0xd20
    0x205c954: mov    rdi,rsp
    0x205c957: lea    rdx,[rsp+0xc0]
    0x205c95f: mov    rsi,rbx
    0x205c962: call   1e5b200 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>)@plt>
    0x205c967: lea    rdi,[r14+0x180]
    0x205c96e: mov    rsi,rsp
    0x205c971: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c976: mov    rdi,rsp
    0x205c979: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c97e: lea    rdi,[rsp+0xc0]
    0x205c986: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205c98b: lea    rdi,[rsp+0x3c0]
    0x205c993: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205c998: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c99d: mov    rdi,rax
    0x205c9a0: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205c9a5: lea    rbx,[rax+0xd38]
    0x205c9ac: mov    rdx,QWORD PTR [rip+0x1aaf835]        # 3b0c1e8 <GameCore::AI::Diplomatic::OnDeclaredFriendEnded(GameCore::Player::Instance const*, GameCore::Player::Instance const*)+0x1aa9fb8>
    0x205c9b3: lea    rbp,[rsp+0x390]
    0x205c9bb: xor    ecx,ecx
    0x205c9bd: mov    rdi,rbp
    0x205c9c0: mov    rsi,r14
    0x205c9c3: call   1e37ad0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))@plt>
    0x205c9c8: mov    rdi,rsp
    0x205c9cb: mov    rsi,rbx
    0x205c9ce: mov    rdx,rbp
    0x205c9d1: call   1fb2d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x205c9d6: lea    rdi,[r14+0x190]
    0x205c9dd: mov    rsi,rsp
    0x205c9e0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205c9e5: mov    rdi,rsp
    0x205c9e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205c9ed: lea    rdi,[rsp+0x390]
    0x205c9f5: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205c9fa: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205c9ff: mov    rdi,rax
    0x205ca02: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ca07: mov    rbx,rax
    0x205ca0a: mov    rdx,QWORD PTR [rip+0x1ac4d17]        # 3b21728 <GameCore::AI::Diplomatic::OnAlliance(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)+0x1abf478>
    0x205ca11: lea    rbp,[rsp+0x360]
    0x205ca19: xor    ecx,ecx
    0x205ca1b: mov    rdi,rbp
    0x205ca1e: mov    rsi,r14
    0x205ca21: call   1f00e60 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int))@plt>
    0x205ca26: lea    rdi,[rsp+0x90]
    0x205ca2e: mov    rsi,rbp
    0x205ca31: call   1efc3e0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::function<std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>, void>(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>)@plt>
    0x205ca36: add    rbx,0xd50
    0x205ca3d: mov    rdi,rsp
    0x205ca40: lea    rdx,[rsp+0x90]
    0x205ca48: mov    rsi,rbx
    0x205ca4b: call   1e97c70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>)@plt>
    0x205ca50: lea    rdi,[r14+0x1a0]
    0x205ca57: mov    rsi,rsp
    0x205ca5a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ca5f: mov    rdi,rsp
    0x205ca62: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205ca67: lea    rdi,[rsp+0x90]
    0x205ca6f: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x205ca74: lea    rdi,[rsp+0x360]
    0x205ca7c: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x205ca81: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205ca86: mov    rdi,rax
    0x205ca89: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205ca8e: mov    rbx,rax
    0x205ca91: mov    rdx,QWORD PTR [rip+0x1ab0920]        # 3b0d3b8 <GameCore::AI::Diplomatic::OnAllianceEnded(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)+0x1aab088>
    0x205ca98: lea    rbp,[rsp+0x330]
    0x205caa0: xor    ecx,ecx
    0x205caa2: mov    rdi,rbp
    0x205caa5: mov    rsi,r14
    0x205caa8: call   1f00e60 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int))@plt>
    0x205caad: lea    rdi,[rsp+0x60]
    0x205cab2: mov    rsi,rbp
    0x205cab5: call   1efc3e0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::function<std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>, void>(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>)@plt>
    0x205caba: add    rbx,0xd68
    0x205cac1: mov    rdi,rsp
    0x205cac4: lea    rdx,[rsp+0x60]
    0x205cac9: mov    rsi,rbx
    0x205cacc: call   1e97c70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>)@plt>
    0x205cad1: lea    rdi,[r14+0x1b0]
    0x205cad8: mov    rsi,rsp
    0x205cadb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cae0: mov    rdi,rsp
    0x205cae3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cae8: lea    rdi,[rsp+0x60]
    0x205caed: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x205caf2: lea    rdi,[rsp+0x330]
    0x205cafa: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x205caff: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cb04: mov    rdi,rax
    0x205cb07: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cb0c: lea    rbx,[rax+0x918]
    0x205cb13: mov    rdx,QWORD PTR [rip+0x1ab670e]        # 3b13228 <GameCore::AI::Diplomatic::ReinitializeStates(GameCore::Player::Instance const*)+0x1ab1d18>
    0x205cb1a: lea    rbp,[rsp+0x300]
    0x205cb22: xor    ecx,ecx
    0x205cb24: mov    rdi,rbp
    0x205cb27: mov    rsi,r14
    0x205cb2a: call   1f80a50 <std::__1::function<void (GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*))@plt>
    0x205cb2f: mov    rdi,rsp
    0x205cb32: mov    rsi,rbx
    0x205cb35: mov    rdx,rbp
    0x205cb38: call   1f20f30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*)>)@plt>
    0x205cb3d: lea    rdi,[r14+0x1d0]
    0x205cb44: mov    rsi,rsp
    0x205cb47: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cb4c: mov    rdi,rsp
    0x205cb4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cb54: lea    rdi,[rsp+0x300]
    0x205cb5c: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x205cb61: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cb66: mov    rdi,rax
    0x205cb69: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cb6e: lea    rbx,[rax+0x930]
    0x205cb75: mov    rdx,QWORD PTR [rip+0x1ab8b54]        # 3b156d0 <GameCore::AI::Diplomatic::OnPlayerIntroduced(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)+0x1ab31d0>
    0x205cb7c: lea    rbp,[rsp+0x2d0]
    0x205cb84: xor    ecx,ecx
    0x205cb86: mov    rdi,rbp
    0x205cb89: mov    rsi,r14
    0x205cb8c: call   1f7e760 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))@plt>
    0x205cb91: mov    rdi,rsp
    0x205cb94: mov    rsi,rbx
    0x205cb97: mov    rdx,rbp
    0x205cb9a: call   1e6d960 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>)@plt>
    0x205cb9f: lea    rdi,[r14+0x1e0]
    0x205cba6: mov    rsi,rsp
    0x205cba9: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cbae: mov    rdi,rsp
    0x205cbb1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cbb6: lea    rdi,[rsp+0x2d0]
    0x205cbbe: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x205cbc3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cbc8: mov    rdi,rax
    0x205cbcb: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cbd0: lea    rbx,[rax+0xa98]
    0x205cbd7: mov    rdx,QWORD PTR [rip+0x1ab9292]        # 3b15e70 <GameCore::AI::Diplomatic::OnEmergencyAllianceOffered(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)+0x1ab3960>
    0x205cbde: lea    rbp,[rsp+0x2a0]
    0x205cbe6: xor    ecx,ecx
    0x205cbe8: mov    rdi,rbp
    0x205cbeb: mov    rsi,r14
    0x205cbee: call   1f92740 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))@plt>
    0x205cbf3: mov    rdi,rsp
    0x205cbf6: mov    rsi,rbx
    0x205cbf9: mov    rdx,rbp
    0x205cbfc: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x205cc01: lea    rdi,[r14+0x200]
    0x205cc08: mov    rsi,rsp
    0x205cc0b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cc10: mov    rdi,rsp
    0x205cc13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cc18: lea    rdi,[rsp+0x2a0]
    0x205cc20: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205cc25: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cc2a: mov    rdi,rax
    0x205cc2d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cc32: lea    rbx,[rax+0xab0]
    0x205cc39: mov    rdx,QWORD PTR [rip+0x1ab9d50]        # 3b16990 <GameCore::AI::Diplomatic::OnEmergencyAllianceStarted(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)+0x1ab4320>
    0x205cc40: lea    rbp,[rsp+0x270]
    0x205cc48: xor    ecx,ecx
    0x205cc4a: mov    rdi,rbp
    0x205cc4d: mov    rsi,r14
    0x205cc50: call   1f92740 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))@plt>
    0x205cc55: mov    rdi,rsp
    0x205cc58: mov    rsi,rbx
    0x205cc5b: mov    rdx,rbp
    0x205cc5e: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x205cc63: lea    rdi,[r14+0x210]
    0x205cc6a: mov    rsi,rsp
    0x205cc6d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cc72: mov    rdi,rsp
    0x205cc75: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cc7a: lea    rdi,[rsp+0x270]
    0x205cc82: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205cc87: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205cc8c: mov    rdi,rax
    0x205cc8f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x205cc94: lea    rbx,[rax+0xac8]
    0x205cc9b: mov    rdx,QWORD PTR [rip+0x1ac3316]        # 3b1ffb8 <GameCore::AI::Diplomatic::OnEmergencyAllianceEnded(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)+0x1abd588>
    0x205cca2: lea    rbp,[rsp+0x240]
    0x205ccaa: xor    ecx,ecx
    0x205ccac: mov    rdi,rbp
    0x205ccaf: mov    rsi,r14
    0x205ccb2: call   1f92740 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))@plt>
    0x205ccb7: mov    rdi,rsp
    0x205ccba: mov    rsi,rbx
    0x205ccbd: mov    rdx,rbp
    0x205ccc0: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x205ccc5: lea    rdi,[r14+0x220]
    0x205cccc: mov    rsi,rsp
    0x205cccf: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ccd4: mov    rdi,rsp
    0x205ccd7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205ccdc: lea    rdi,[rsp+0x240]
    0x205cce4: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205cce9: mov    rdi,QWORD PTR [r14+0xa0]
    0x205ccf0: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ccf5: lea    rbx,[rax+0x1f8]
    0x205ccfc: mov    rdx,QWORD PTR [rip+0x1ac3ba5]        # 3b208a8 <GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ac1948>
    0x205cd03: lea    rbp,[rsp+0x210]
    0x205cd0b: xor    ecx,ecx
    0x205cd0d: mov    rdi,rbp
    0x205cd10: mov    rsi,r14
    0x205cd13: call   1efe3d0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x205cd18: mov    rdi,rsp
    0x205cd1b: mov    rsi,rbx
    0x205cd1e: mov    rdx,rbp
    0x205cd21: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x205cd26: lea    rdi,[r14+0xd0]
    0x205cd2d: mov    rsi,rsp
    0x205cd30: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cd35: mov    rdi,rsp
    0x205cd38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cd3d: lea    rdi,[rsp+0x210]
    0x205cd45: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x205cd4a: mov    rdi,QWORD PTR [r14+0xa0]
    0x205cd51: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205cd56: lea    rbx,[rax+0x1e0]
    0x205cd5d: lea    rbp,[rsp+0x1e0]
    0x205cd65: mov    rdi,rbp
    0x205cd68: mov    rsi,r14
    0x205cd6b: call   2063be0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_5, void>(GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_5)>
    0x205cd70: mov    rdi,rsp
    0x205cd73: mov    rsi,rbx
    0x205cd76: mov    rdx,rbp
    0x205cd79: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x205cd7e: lea    rdi,[r14+0xe0]
    0x205cd85: mov    rsi,rsp
    0x205cd88: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cd8d: mov    rdi,rsp
    0x205cd90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cd95: lea    rdi,[rsp+0x1e0]
    0x205cd9d: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x205cda2: mov    rdi,QWORD PTR [r14+0xa0]
    0x205cda9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205cdae: lea    rbx,[rax+0x258]
    0x205cdb5: mov    rdx,QWORD PTR [rip+0x1ab1d7c]        # 3b0eb38 <GameCore::AI::Diplomatic::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x1aadfc8>
    0x205cdbc: lea    rbp,[rsp+0x1b0]
    0x205cdc4: xor    ecx,ecx
    0x205cdc6: mov    rdi,rbp
    0x205cdc9: mov    rsi,r14
    0x205cdcc: call   1ed1f20 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Diplomatic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Diplomatic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x205cdd1: mov    rdi,rsp
    0x205cdd4: mov    rsi,rbx
    0x205cdd7: mov    rdx,rbp
    0x205cdda: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x205cddf: lea    rdi,[r14+0xf0]
    0x205cde6: mov    rsi,rsp
    0x205cde9: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cdee: mov    rdi,rsp
    0x205cdf1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cdf6: lea    rdi,[rsp+0x1b0]
    0x205cdfe: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x205ce03: mov    rdi,QWORD PTR [r14+0xa0]
    0x205ce0a: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ce0f: lea    rbx,[rax+0x120]
    0x205ce16: lea    rbp,[rsp+0x180]
    0x205ce1e: mov    rdi,rbp
    0x205ce21: mov    rsi,r14
    0x205ce24: call   2063c00 <std::__1::function<void (GameCore::PlayerTypes, int)>::function<GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_6, void>(GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_6)>
    0x205ce29: mov    rdi,rsp
    0x205ce2c: mov    rsi,rbx
    0x205ce2f: mov    rdx,rbp
    0x205ce32: call   1e96a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, int)>)@plt>
    0x205ce37: lea    rdi,[r14+0x100]
    0x205ce3e: mov    rsi,rsp
    0x205ce41: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ce46: mov    rdi,rsp
    0x205ce49: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205ce4e: lea    rdi,[rsp+0x180]
    0x205ce56: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x205ce5b: mov    rdi,QWORD PTR [r14+0xa0]
    0x205ce62: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205ce67: lea    rbx,[rax+0x138]
    0x205ce6e: lea    rbp,[rsp+0x150]
    0x205ce76: mov    rdi,rbp
    0x205ce79: mov    rsi,r14
    0x205ce7c: call   2063c20 <std::__1::function<void (GameCore::PlayerTypes, int)>::function<GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7, void>(GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7)>
    0x205ce81: mov    rdi,rsp
    0x205ce84: mov    rsi,rbx
    0x205ce87: mov    rdx,rbp
    0x205ce8a: call   1e96a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, int)>)@plt>
    0x205ce8f: lea    rdi,[r14+0x110]
    0x205ce96: mov    rsi,rsp
    0x205ce99: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ce9e: mov    rdi,rsp
    0x205cea1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cea6: lea    rdi,[rsp+0x150]
    0x205ceae: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x205ceb3: mov    rdi,QWORD PTR [r14+0xa0]
    0x205ceba: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205cebf: lea    rbx,[rax+0x270]
    0x205cec6: mov    rdx,QWORD PTR [rip+0x1aa9f5b]        # 3b06e28 <GameCore::AI::Diplomatic::ReceiveContract(GameCore::AI::Control::Handle&)+0x1aa5b58>
    0x205cecd: lea    rbp,[rsp+0x120]
    0x205ced5: xor    ecx,ecx
    0x205ced7: mov    rdi,rbp
    0x205ceda: mov    rsi,r14
    0x205cedd: call   1e5e2d0 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::Diplomatic, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Diplomatic*, bool (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::Handle&))@plt>
    0x205cee2: mov    rdi,rsp
    0x205cee5: mov    rsi,rbx
    0x205cee8: mov    rdx,rbp
    0x205ceeb: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x205cef0: lea    rdi,[r14+0x1c0]
    0x205cef7: mov    rsi,rsp
    0x205cefa: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205ceff: mov    rdi,rsp
    0x205cf02: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cf07: lea    rdi,[rsp+0x120]
    0x205cf0f: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x205cf14: mov    rdi,QWORD PTR [r14+0xa0]
    0x205cf1b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x205cf20: lea    rbx,[rax+0x2a0]
    0x205cf27: mov    rdx,QWORD PTR [rip+0x1aaca2a]        # 3b09958 <GameCore::AI::Diplomatic::OnChangedDiplomaticState(GameCore::PlayerTypes, int, int)+0x1aa7568>
    0x205cf2e: lea    rbp,[rsp+0xf0]
    0x205cf36: xor    ecx,ecx
    0x205cf38: mov    rdi,rbp
    0x205cf3b: mov    rsi,r14
    0x205cf3e: call   1f0d040 <std::__1::function<void (GameCore::PlayerTypes, int, int)> GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))@plt>
    0x205cf43: mov    rdi,rsp
    0x205cf46: mov    rsi,rbx
    0x205cf49: mov    rdx,rbp
    0x205cf4c: call   1f2a3e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, int, int)>)@plt>
    0x205cf51: lea    rdi,[r14+0x1f0]
    0x205cf58: mov    rsi,rsp
    0x205cf5b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x205cf60: mov    rdi,rsp
    0x205cf63: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cf68: lea    rdi,[rsp+0xf0]
    0x205cf70: call   1f47850 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::~function()@plt>
    0x205cf75: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x205cf7a: mov    rdi,rax
    0x205cf7d: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x205cf82: mov    rcx,QWORD PTR [rax]
    0x205cf85: lea    rsi,[rip+0xda7113]        # 2e0409f <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4ff>
    0x205cf8c: mov    edx,0xffffffff
    0x205cf91: mov    rdi,rax
    0x205cf94: call   QWORD PTR [rcx+0x18]
    0x205cf97: mov    rdi,QWORD PTR [r14+0xab8]
    0x205cf9e: mov    QWORD PTR [r14+0xab8],rax
    0x205cfa5: test   rdi,rdi
    0x205cfa8: je     205cfaf
    0x205cfaa: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x205cfaf: add    rsp,0x548
    0x205cfb6: pop    rbx
    0x205cfb7: pop    r12
    0x205cfb9: pop    r13
    0x205cfbb: pop    r14
    0x205cfbd: pop    r15
    0x205cfbf: pop    rbp
    0x205cfc0: ret
    0x205cfc1: mov    rbx,rax
    0x205cfc4: mov    rdi,rsp
    0x205cfc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cfcc: jmp    205cfd1
    0x205cfce: mov    rbx,rax
    0x205cfd1: lea    rdi,[rsp+0xf0]
    0x205cfd9: call   1f47850 <std::__1::function<void (GameCore::PlayerTypes, int, int)>::~function()@plt>
    0x205cfde: mov    rdi,rbx
    0x205cfe1: call   1f76d40 <_Unwind_Resume@plt>
    0x205cfe6: mov    rbx,rax
    0x205cfe9: mov    rdi,rsp
    0x205cfec: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205cff1: jmp    205cff6
    0x205cff3: mov    rbx,rax
    0x205cff6: lea    rdi,[rsp+0x120]
    0x205cffe: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x205d003: mov    rdi,rbx
    0x205d006: call   1f76d40 <_Unwind_Resume@plt>
    0x205d00b: mov    rbx,rax
    0x205d00e: mov    rdi,rsp
    0x205d011: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d016: jmp    205d01b
    0x205d018: mov    rbx,rax
    0x205d01b: lea    rdi,[rsp+0x150]
    0x205d023: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x205d028: mov    rdi,rbx
    0x205d02b: call   1f76d40 <_Unwind_Resume@plt>
    0x205d030: mov    rbx,rax
    0x205d033: mov    rdi,rsp
    0x205d036: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d03b: jmp    205d040
    0x205d03d: mov    rbx,rax
    0x205d040: lea    rdi,[rsp+0x180]
    0x205d048: call   1e337e0 <std::__1::function<void (GameCore::PlayerTypes, int)>::~function()@plt>
    0x205d04d: mov    rdi,rbx
    0x205d050: call   1f76d40 <_Unwind_Resume@plt>
    0x205d055: mov    rbx,rax
    0x205d058: mov    rdi,rsp
    0x205d05b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d060: jmp    205d065
    0x205d062: mov    rbx,rax
    0x205d065: lea    rdi,[rsp+0x1b0]
    0x205d06d: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x205d072: mov    rdi,rbx
    0x205d075: call   1f76d40 <_Unwind_Resume@plt>
    0x205d07a: mov    rbx,rax
    0x205d07d: mov    rdi,rsp
    0x205d080: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d085: jmp    205d08a
    0x205d087: mov    rbx,rax
    0x205d08a: lea    rdi,[rsp+0x1e0]
    0x205d092: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x205d097: mov    rdi,rbx
    0x205d09a: call   1f76d40 <_Unwind_Resume@plt>
    0x205d09f: mov    rbx,rax
    0x205d0a2: mov    rdi,rsp
    0x205d0a5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d0aa: jmp    205d0af
    0x205d0ac: mov    rbx,rax
    0x205d0af: lea    rdi,[rsp+0x210]
    0x205d0b7: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x205d0bc: mov    rdi,rbx
    0x205d0bf: call   1f76d40 <_Unwind_Resume@plt>
    0x205d0c4: mov    rbx,rax
    0x205d0c7: mov    rdi,rsp
    0x205d0ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d0cf: jmp    205d0d4
    0x205d0d1: mov    rbx,rax
    0x205d0d4: lea    rdi,[rsp+0x240]
    0x205d0dc: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205d0e1: mov    rdi,rbx
    0x205d0e4: call   1f76d40 <_Unwind_Resume@plt>
    0x205d0e9: mov    rbx,rax
    0x205d0ec: mov    rdi,rsp
    0x205d0ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d0f4: jmp    205d0f9
    0x205d0f6: mov    rbx,rax
    0x205d0f9: lea    rdi,[rsp+0x270]
    0x205d101: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205d106: mov    rdi,rbx
    0x205d109: call   1f76d40 <_Unwind_Resume@plt>
    0x205d10e: mov    rbx,rax
    0x205d111: mov    rdi,rsp
    0x205d114: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d119: jmp    205d11e
    0x205d11b: mov    rbx,rax
    0x205d11e: lea    rdi,[rsp+0x2a0]
    0x205d126: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x205d12b: mov    rdi,rbx
    0x205d12e: call   1f76d40 <_Unwind_Resume@plt>
    0x205d133: mov    rbx,rax
    0x205d136: mov    rdi,rsp
    0x205d139: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d13e: jmp    205d143
    0x205d140: mov    rbx,rax
    0x205d143: lea    rdi,[rsp+0x2d0]
    0x205d14b: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x205d150: mov    rdi,rbx
    0x205d153: call   1f76d40 <_Unwind_Resume@plt>
    0x205d158: mov    rbx,rax
    0x205d15b: mov    rdi,rsp
    0x205d15e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d163: jmp    205d168
    0x205d165: mov    rbx,rax
    0x205d168: lea    rdi,[rsp+0x300]
    0x205d170: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x205d175: mov    rdi,rbx
    0x205d178: call   1f76d40 <_Unwind_Resume@plt>
    0x205d17d: mov    rbx,rax
    0x205d180: mov    rdi,rsp
    0x205d183: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d188: jmp    205d18d
    0x205d18a: mov    rbx,rax
    0x205d18d: lea    rdi,[rsp+0x60]
    0x205d192: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x205d197: jmp    205d19c
    0x205d199: mov    rbx,rax
    0x205d19c: lea    rdi,[rsp+0x330]
    0x205d1a4: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x205d1a9: mov    rdi,rbx
    0x205d1ac: call   1f76d40 <_Unwind_Resume@plt>
    0x205d1b1: mov    rbx,rax
    0x205d1b4: mov    rdi,rsp
    0x205d1b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d1bc: jmp    205d1c1
    0x205d1be: mov    rbx,rax
    0x205d1c1: lea    rdi,[rsp+0x90]
    0x205d1c9: call   1f4ea00 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)>::~function()@plt>
    0x205d1ce: jmp    205d1d3
    0x205d1d0: mov    rbx,rax
    0x205d1d3: lea    rdi,[rsp+0x360]
    0x205d1db: call   1eaf390 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)>::~function()@plt>
    0x205d1e0: mov    rdi,rbx
    0x205d1e3: call   1f76d40 <_Unwind_Resume@plt>
    0x205d1e8: mov    rbx,rax
    0x205d1eb: mov    rdi,rsp
    0x205d1ee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d1f3: jmp    205d1f8
    0x205d1f5: mov    rbx,rax
    0x205d1f8: lea    rdi,[rsp+0x390]
    0x205d200: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205d205: mov    rdi,rbx
    0x205d208: call   1f76d40 <_Unwind_Resume@plt>
    0x205d20d: mov    rbx,rax
    0x205d210: mov    rdi,rsp
    0x205d213: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d218: jmp    205d21d
    0x205d21a: mov    rbx,rax
    0x205d21d: lea    rdi,[rsp+0xc0]
    0x205d225: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205d22a: jmp    205d22f
    0x205d22c: mov    rbx,rax
    0x205d22f: lea    rdi,[rsp+0x3c0]
    0x205d237: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205d23c: mov    rdi,rbx
    0x205d23f: call   1f76d40 <_Unwind_Resume@plt>
    0x205d244: mov    rbx,rax
    0x205d247: mov    rdi,rsp
    0x205d24a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d24f: jmp    205d254
    0x205d251: mov    rbx,rax
    0x205d254: lea    rdi,[rsp+0x3f0]
    0x205d25c: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205d261: mov    rdi,rbx
    0x205d264: call   1f76d40 <_Unwind_Resume@plt>
    0x205d269: mov    rbx,rax
    0x205d26c: mov    rdi,rsp
    0x205d26f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d274: jmp    205d279
    0x205d276: mov    rbx,rax
    0x205d279: lea    rdi,[rsp+0x420]
    0x205d281: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x205d286: mov    rdi,rbx
    0x205d289: call   1f76d40 <_Unwind_Resume@plt>
    0x205d28e: mov    rbx,rax
    0x205d291: mov    rdi,rsp
    0x205d294: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d299: jmp    205d29e
    0x205d29b: mov    rbx,rax
    0x205d29e: lea    rdi,[rsp+0x450]
    0x205d2a6: call   1f14c90 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&)>::~function()@plt>
    0x205d2ab: mov    rdi,rbx
    0x205d2ae: call   1f76d40 <_Unwind_Resume@plt>
    0x205d2b3: mov    rbx,rax
    0x205d2b6: mov    rdi,rsp
    0x205d2b9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d2be: jmp    205d2c3
    0x205d2c0: mov    rbx,rax
    0x205d2c3: lea    rdi,[rsp+0x480]
    0x205d2cb: call   1fb3790 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)>::~function()@plt>
    0x205d2d0: mov    rdi,rbx
    0x205d2d3: call   1f76d40 <_Unwind_Resume@plt>
    0x205d2d8: mov    rbx,rax
    0x205d2db: mov    rdi,rsp
    0x205d2de: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d2e3: jmp    205d2e8
    0x205d2e5: mov    rbx,rax
    0x205d2e8: lea    rdi,[rsp+0x4b0]
    0x205d2f0: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205d2f5: mov    rdi,rbx
    0x205d2f8: call   1f76d40 <_Unwind_Resume@plt>
    0x205d2fd: mov    rbx,rax
    0x205d300: mov    rdi,rsp
    0x205d303: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d308: jmp    205d30d
    0x205d30a: mov    rbx,rax
    0x205d30d: lea    rdi,[rsp+0x4e0]
    0x205d315: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x205d31a: mov    rdi,rbx
    0x205d31d: call   1f76d40 <_Unwind_Resume@plt>
    0x205d322: mov    rbx,rax
    0x205d325: mov    rdi,rsp
    0x205d328: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x205d32d: jmp    205d332
    0x205d32f: mov    rbx,rax
    0x205d332: lea    rdi,[rsp+0x510]
    0x205d33a: call   1f16da0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*)>::~function()@plt>
    0x205d33f: mov    rdi,rbx
    0x205d342: call   1f76d40 <_Unwind_Resume@plt>
    0x205d347: jmp    205d354
    0x205d349: jmp    205d354
    0x205d34b: jmp    205d354
    0x205d34d: jmp    205d35e
    0x205d34f: mov    rbx,rax
    0x205d352: jmp    205d36b
    0x205d354: mov    rbx,rax
    0x205d357: jmp    205d375
    0x205d359: mov    rbx,rax
    0x205d35c: jmp    205d36b
    0x205d35e: mov    rbx,rax
    0x205d361: lea    rdi,[rsp+0x40]
    0x205d366: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x205d36b: lea    rdi,[rsp+0x50]
    0x205d370: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x205d375: mov    rdi,rsp
    0x205d378: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x205d37d: mov    rdi,rbx
    0x205d380: call   1f76d40 <_Unwind_Resume@plt>
    */
    m_doneOffTurn.edit() = false;
    auto& game = *player->game;
    DisconnectSignals();
    m_influenceModifiers.clear();
    if (!GlobalAi::HasAiPersonality(player) ||
        player->GetLevel(game.config) == Simulation::Initialization::barbarian) return;
    if (Context::Globals::GetDefinitions()) {
        const auto leader = GlobalAi::GetLeaderType(player);
        if (leader == LeaderTypes{-1}) {
            EditDiplomaticPreferences().assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), 0);
        } else if (auto* active = Context::Globals::GetGame(); active && active->HasGlobalAi()) {
            const auto* row = Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader));
            active->GetGlobalAi().GetAllianceHandler().ExecuteLeaderQuery(
                m_favoredAlliances.edit(), row->GetLeaderType(),
                CivilizationTypes{player->GetCivilizationType(game.config)}, HandicapTypes{player->difficulty});
            active->GetGlobalAi().GetDiploActionHandler().ExecuteLeaderQuery(
                EditDiplomaticPreferences(), row->GetLeaderType(),
                CivilizationTypes{player->GetCivilizationType(game.config)}, HandicapTypes{player->difficulty});
            // 0x205c492..0x205c607. Count each matching trait modifier only once.
            const auto* tags = active->effects ? Context::Globals::GetTags() : nullptr;
            if (tags) {
                const auto definitions = active->effects->GetDatabaseUtility().GetModifierDefinitions(
                    GameEffects::DatabaseUtility::GetPlayerTraitModifiersSql(), row->GetLeaderType());
                const auto& requirements = active->effects->GetRequirementSystem();
                auto& analyzer = active->GetGlobalAi().GetEffectAnalyzer();
                m_influenceModifiers.reserve(definitions.size());
                for (const auto& definition : definitions) {
                    auto set = requirements.GetRequirementSetDefinition(definition->subject_set);
                    if (!set) continue;
                    for (const auto& id : set->GetRequirements()) {
                        const auto leaf = requirements.GetRequirementDefinition(id);
                        if (!leaf || !tags->HasTag(leaf->GetTypeId(), "INFLUENCE_REQUIREMENT")) continue;
                        analyzer.InitializeModifierAnalysis(std::make_shared<Simulation::Modifiers::DefinitionRef>(definition),
                                                            m_influenceModifiers.emplace_back());
                        break;
                    }
                }
            }
        }
    }
    if (game.config.IsWorldBuilderEditor()) return;
    m_metPlayerSignal = game.GetSignals().players_met.SubscribeHandle(
        [this, &game](int first, int second) {
            OnHasMet(&game.players.at(first), &game.players.at(second));
        });
    m_warStartedSignal = game.GetSignals().war_declared.SubscribeHandle(
        [this, &game](int first, int second, unsigned war, bool joint) {
            GoToWarWith(&game.players.at(first), &game.players.at(second), static_cast<WarTypes>(war), joint);
        });
    m_warEndedSignal = game.GetSignals().peace_declared.SubscribeHandle(
        [this, &game](int first, int second) {
            MakePeaceWith(&game.players.at(first), &game.players.at(second));
        });
    m_dealEnactedSignal = game.GetSignals().deal_enacted.SubscribeHandle(
        [this](int a, int b, const auto& deal) { OnDealEnacted(PlayerTypes{a}, PlayerTypes{b}, deal); });
    m_dealRenegedSignal = game.GetSignals().deal_item_reneged.SubscribeHandle(
        [this](int a, int b, const auto& item) { OnDealReneged(PlayerTypes{a}, PlayerTypes{b}, item); });
    m_denouncementHandle = game.GetSignals().player_denounced.SubscribeHandle(
        [this](const auto* first, const auto* second) { OnDenounce(first, second); });
    m_denouncementEndedHandle = game.GetSignals().denounce_ended.SubscribeHandle(
        [this](const auto* first, const auto* second) { OnDenounceEnded(first, second); });
    m_declaredFriendHandle = game.GetSignals().friendship_declared.SubscribeHandle(
        Message::Slot(this, &Diplomatic::OnDeclaredFriend));
    m_declaredFriendEndedHandle = game.GetSignals().friendship_ended.SubscribeHandle(
        Message::Slot(this, &Diplomatic::OnDeclaredFriendEnded));
    m_allianceHandle = game.GetSignals().alliance_declared.SubscribeHandle(
        Message::Slot(this, &Diplomatic::OnAlliance));
    m_allianceEndedHandle = game.GetSignals().alliance_ended.SubscribeHandle(
        Message::Slot(this, &Diplomatic::OnAllianceEnded));
    m_playerRevivedSignal = game.GetSignals().player_revived.SubscribeHandle(
        Message::Slot(this, &Diplomatic::ReinitializeStates));
    m_playerIntroducedSignal = game.GetSignals().player_introduced.SubscribeHandle(
        [this](const auto* player, int reason) { OnPlayerIntroduced(player, PlayerIntroductionTypes{reason}); });

    if (!m_pPlayer->player_signals) m_pPlayer->player_signals = std::make_unique<Player::Signals>();
    auto& signals = m_pPlayer->GetSignals();
    m_turnActivatedSignal = signals.turn_activate.SubscribeHandle([this](int priority, bool first) {
        DoTurnActivate(Control::ControlPriority{priority}, first);
    });
    // The wrapper at 0x20699ca returns true after the reset at 0x2069a10.
    // Linux XP2 RVA 0x2069a10
    const auto reset = [this](const Control::ControlPriority&) {
        m_diplomaticStates.edit().ResetTurn();
        m_diploActionEvaluator.edit().ResetTurn();
        m_doneOffTurn.edit() = false;
    };
    m_startTurnSignal = signals.start_new_turn.Subscribe([reset](Control::ControlPriority priority) {
        reset(priority);
        return true;
    });
    m_offTurnSignal = signals.off_turn_processing.Subscribe(Message::Slot(this, &Diplomatic::DoOffTurn));
    // Linux XP2 RVA 0x2069b30
    const auto gave = [this](PlayerTypes other, int amount) {
        m_baseDiploScores.edit()[int(other)] += FixedPoint{amount};
    };
    m_gaveInfluenceSignal = signals.influence_given_to.SubscribeHandle(
        [gave](int other, int amount) { gave(PlayerTypes{other}, amount); });
    // Linux XP2 RVA 0x2069c50
    const auto received = [this](PlayerTypes other, int amount) {
        m_baseDiploScores.edit()[int(other)] += FixedPoint{amount};
    };
    m_receivedInfluenceSignal = signals.influence_received_from.SubscribeHandle(
        [received](int other, int amount) { received(PlayerTypes{other}, amount); });
    m_receivedContractSignal = signals.received_new_contract.Subscribe(Message::Slot(this, &Diplomatic::ReceiveContract));
    m_changedDiplomaticStateSignal = signals.changed_diplomatic_state.SubscribeHandle(
        [this](int opponent, int oldState, int newState) {
            OnChangedDiplomaticState(PlayerTypes{opponent}, oldState, newState);
        });
    auto* db = Context::Globals::GetContext() ? Context::Globals::GetGameplayDatabase() : nullptr;
    m_modTagQuery.reset(db ? db->Query(
        "SELECT Tags.Type FROM TypeTags AS Tags INNER JOIN Types as ModifierTypes ON Tags.Type=ModifierTypes.Type "
        "WHERE Tags.Tag='DIPLOMACY_MODIFIER' AND ModifierTypes.Hash=?", -1) : nullptr);
}

// Linux XP2 RVA 0x205d390
void Diplomatic::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{GetPlayerId(), 0, Player::ComponentID::AI_DIPLOMACY}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x205d5a0
Diplomatic::Diplomatic()
    : m_priority("m_priority", m_syncArchive, Control::ControlPriority{3}),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive),
      m_diplomaticScores("m_diplomaticScores", m_syncArchive),
      m_baseDiploScores("m_baseDiploScores", m_syncArchive),
      m_visibleScores("m_visibleScores", m_syncArchive),
      m_diploActionEvaluator("m_diploActionEvaluator", m_syncArchive),
      m_diplomaticStates("m_diplomaticStates", m_syncArchive),
      m_canAcceptPeace("m_canAcceptPeace", m_syncArchive, true),
      m_actionPreference("m_actionPreference", m_syncArchive),
      m_partnerActionPreference("m_partnerActionPreference", m_syncArchive),
      m_partnerActionWorth("m_partnerActionWorth", m_syncArchive),
      m_closedPartnerAction("m_closedPartnerAction", m_syncArchive),
      m_numMajorsMet("m_numMajorsMet", m_syncArchive),
      m_playerThreats("m_playerThreats", m_syncArchive),
      m_playerMajorThreats("m_playerMajorThreats", m_syncArchive),
      m_playerTrusts("m_playerTrusts", m_syncArchive),
      m_requestedItems("m_requestedItems", m_syncArchive),
      m_excludedItems("m_excludedItems", m_syncArchive),
      m_favorTradedThisTurn("m_favorTradedThisTurn", m_syncArchive),
      m_managedContracts(Research::diplomaticContracts(m_syncArchive)),
      m_bestPotentialFriend("m_bestPotentialFriend", m_syncArchive, PlayerTypes{-1}),
      m_minForceToNotice("m_minForceToNotice", m_syncArchive),
      m_minTroublingForce("m_minTroublingForce", m_syncArchive) {}

// Linux XP2 RVA 0x205e370
// Linux XP2 RVA 0x205e600
Diplomatic::~Diplomatic() = default;

// Linux XP2 RVA 0x205e620
void Diplomatic::Initialize(GameCore::Player::Instance * pPlayer) {
    if (m_pPlayer) Uninitialize();
    m_pPlayer = pPlayer;
    InitArchive();
    auto& scores = m_diplomaticScores.edit();
    scores.clear();
    scores.resize(64);
    auto& base = m_baseDiploScores.edit();
    base.clear();
    base.resize(64);
    auto& visible = m_visibleScores.edit();
    visible.clear();
    visible.resize(5);
    for (auto& row : visible) row.resize(64);
    m_diploActionEvaluator.edit().Initialize(64);
    auto& states = m_diplomaticStates.edit();
    states.Initialize(64);
    m_partnerActionPreference.edit().clear();
    m_partnerActionPreference.edit().resize(64);
    m_partnerActionWorth.edit().clear();
    m_partnerActionWorth.edit().resize(64);
    m_closedPartnerAction.edit().clear();
    m_closedPartnerAction.edit().resize(64);

    const auto* context = Context::Globals::GetContext();
    if (context && Context::Globals::GetDefinitions())
        m_favoredAlliances.Initialize(DiplomaticPreference::NEUTRAL);
    else
        m_favoredAlliances = {};
    m_numMajorsMet.edit() = 0;
    m_playerThreats.edit().assign(64, FixedPoint{});
    m_playerMajorThreats.edit().assign(64, false);
    m_playerTrusts.edit().assign(64, FixedPoint{});
    m_requestedItems.edit().clear();
    m_excludedItems.edit().clear();
    m_favorTradedThisTurn.edit() = 0;
    if (pPlayer->game && context && &context->GetStream().game == pPlayer->game) {
        for (int i = 0; i < 64; ++i) {
            states[i].Initialize(GetPlayerId(), PlayerTypes{i}, true);
            if (Context::Globals::GetDefinitions()) {
                m_partnerActionPreference.edit()[i].Reset(0);
                m_partnerActionWorth.edit()[i].Reset(FixedPoint{0});
                m_closedPartnerAction.edit()[i].Reset(false);
            }
        }
        if (pPlayer->GetLevel(pPlayer->game->config) != Simulation::Initialization::barbarian &&
            GlobalAi::HasAiPersonality(pPlayer))
            InitializeLists(pPlayer);
    }
    m_tradeWithHuman = false;
    m_doneOffTurn.edit() = false;
    m_canAcceptPeace.edit() = true;
    m_bestPotentialFriend.edit() = PlayerTypes{-1};
    m_minForceToNotice.edit() = FixedPoint{};
    m_minTroublingForce.edit() = FixedPoint{};
    m_syncArchive.debug_full_payload_delta_union = true;
}

// Linux XP2 RVA 0x205eab0
void Diplomatic::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    for (auto& handler : m_diploActionEvaluator.edit()) handler.Uninitialize();
    m_diplomaticStates.edit().Uninitialize();
    m_diploActionEvaluator.edit().Uninitialize();
    m_influenceModifiers.clear();
    Research::contracts(m_managedContracts).clear();
    m_requestedItems.edit().clear();
    m_excludedItems.edit().clear();
    m_favorTradedThisTurn.edit() = 0;
    if (!m_pPlayer) return;
    DisconnectSignals();
    // Both jobs have cleared their slots before the final XP2 teardown loops.
    m_pPlayer = nullptr;
}

// Linux XP2 RVA 0x205ef60
void Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x205ef60: push   rbp
    0x205ef61: push   r15
    0x205ef63: push   r14
    0x205ef65: push   r13
    0x205ef67: push   r12
    0x205ef69: push   rbx
    0x205ef6a: sub    rsp,0xb8
    0x205ef71: mov    ebx,edx
    0x205ef73: mov    r12,rdi
    0x205ef76: mov    DWORD PTR [rsp+0x6c],esi
    0x205ef7a: lea    rdi,[r12+0xa8]
    0x205ef82: lea    rsi,[rsp+0x6c]
    0x205ef87: call   1e15aa0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Diplomatic>::operator!=(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x205ef8c: test   al,al
    0x205ef8e: jne    205f41a
    0x205ef94: test   bl,bl
    0x205ef96: je     205f41a
    0x205ef9c: lea    rdi,[r12+0xac0]
    0x205efa4: mov    QWORD PTR [rsp+0x78],rdi
    0x205efa9: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205efae: mov    rcx,QWORD PTR [rax]
    0x205efb1: xor    esi,esi
    0x205efb3: mov    rdi,rax
    0x205efb6: call   QWORD PTR [rcx+0x10]
    0x205efb9: lea    rdi,[r12+0x2d28]
    0x205efc1: mov    QWORD PTR [rsp+0x18],rdi
    0x205efc6: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205efcb: mov    rcx,QWORD PTR [rax]
    0x205efce: xor    esi,esi
    0x205efd0: mov    rdi,rax
    0x205efd3: call   QWORD PTR [rcx+0x10]
    0x205efd6: lea    r14,[r12+0x6160]
    0x205efde: mov    rdi,r14
    0x205efe1: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205efe6: mov    rbp,rax
    0x205efe9: mov    rdi,rbp
    0x205efec: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205eff1: mov    rbx,rax
    0x205eff4: mov    rdi,rbp
    0x205eff7: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205effc: mov    rbp,rax
    0x205efff: cmp    rbx,rbp
    0x205f002: je     205f0a5
    0x205f008: nop    DWORD PTR [rax+rax*1+0x0]
    0x205f010: mov    rdi,rbx
    0x205f013: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x205f018: test   rax,rax
    0x205f01b: je     205f090
    0x205f01d: mov    rdi,rbx
    0x205f020: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f025: mov    rcx,QWORD PTR [rax]
    0x205f028: mov    rdi,rax
    0x205f02b: mov    rsi,r12
    0x205f02e: call   QWORD PTR [rcx+0x88]
    0x205f034: test   al,al
    0x205f036: je     205f090
    0x205f038: mov    rdi,rbx
    0x205f03b: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f040: mov    rdi,rax
    0x205f043: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x205f048: cmp    eax,0x5
    0x205f04b: je     205f062
    0x205f04d: mov    rdi,rbx
    0x205f050: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f055: mov    rdi,rax
    0x205f058: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x205f05d: cmp    eax,0x3
    0x205f060: jne    205f090
    0x205f062: mov    rdi,rbx
    0x205f065: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f06a: mov    rcx,QWORD PTR [rax]
    0x205f06d: mov    rdi,rax
    0x205f070: mov    rsi,r12
    0x205f073: call   QWORD PTR [rcx+0x58]
    0x205f076: test   al,al
    0x205f078: je     205f098
    0x205f07a: mov    rdi,rbx
    0x205f07d: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f082: mov    rcx,QWORD PTR [rax]
    0x205f085: mov    rdi,rax
    0x205f088: mov    rsi,r12
    0x205f08b: call   QWORD PTR [rcx+0x28]
    0x205f08e: jmp    205f098
    0x205f090: mov    rdi,rbx
    0x205f093: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x205f098: add    rbx,0x10
    0x205f09c: cmp    rbp,rbx
    0x205f09f: jne    205f010
    0x205f0a5: mov    rdi,r14
    0x205f0a8: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f0ad: mov    rbx,rax
    0x205f0b0: mov    rdi,r14
    0x205f0b3: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f0b8: mov    rdi,rax
    0x205f0bb: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205f0c0: mov    rbp,rax
    0x205f0c3: mov    rdi,r14
    0x205f0c6: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f0cb: mov    rdi,rax
    0x205f0ce: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f0d3: mov    QWORD PTR [rsp+0x40],0x0
    0x205f0dc: lea    rdx,[rsp+0x40]
    0x205f0e1: mov    rdi,rbp
    0x205f0e4: mov    rsi,rax
    0x205f0e7: call   1e27390 <GameCore::AI::Control::Handle* std::__1::remove<GameCore::AI::Control::Handle*, decltype(nullptr)>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, decltype(nullptr) const&)@plt>
    0x205f0ec: mov    rbp,rax
    0x205f0ef: mov    QWORD PTR [rsp+0x80],r14
    0x205f0f7: mov    rdi,r14
    0x205f0fa: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f0ff: mov    rdi,rax
    0x205f102: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f107: mov    rdi,rbx
    0x205f10a: mov    rsi,rbp
    0x205f10d: mov    rdx,rax
    0x205f110: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x205f115: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x205f11a: mov    rdi,rax
    0x205f11d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x205f122: lea    r15d,[rax-0x32]
    0x205f126: lea    rbx,[r12+0x60f8]
    0x205f12e: mov    rdi,rbx
    0x205f131: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f136: mov    r14,rax
    0x205f139: mov    rdi,rbx
    0x205f13c: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f141: mov    rdi,rax
    0x205f144: call   1e90c40 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205f149: mov    rbp,rax
    0x205f14c: mov    rdi,rbx
    0x205f14f: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f154: mov    rdi,rax
    0x205f157: call   1e2acc0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f15c: mov    rdi,rbp
    0x205f15f: mov    rsi,rax
    0x205f162: mov    edx,r15d
    0x205f165: call   205fcd0 <GameCore::AI::TradeItem* std::__1::remove_if<GameCore::AI::TradeItem*, GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0>(GameCore::AI::TradeItem*, GameCore::AI::TradeItem*, GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0)>
    0x205f16a: mov    rbp,rax
    0x205f16d: mov    rdi,rbx
    0x205f170: call   1e990a0 <FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f175: mov    rdi,rax
    0x205f178: call   1e2acc0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f17d: mov    rdi,r14
    0x205f180: mov    rsi,rbp
    0x205f183: mov    rdx,rax
    0x205f186: call   1f3dca0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::TradeItem*, GameCore::AI::TradeItem*)@plt>
    0x205f18b: mov    DWORD PTR [rsp+0x40],0x0
    0x205f193: lea    rdi,[r12+0x6148]
    0x205f19b: lea    rsi,[rsp+0x40]
    0x205f1a0: call   1e1a220 <FAutoVariable<int, GameCore::AI::Diplomatic>::operator=(int&&)@plt>
    0x205f1a5: mov    rdi,r12
    0x205f1a8: call   1f649c0 <GameCore::AI::Diplomatic::AdjustAllianceCosts()@plt>
    0x205f1ad: lea    rbx,[rsp+0x40]
    0x205f1b2: xor    esi,esi
    0x205f1b4: mov    rdi,rbx
    0x205f1b7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205f1bc: lea    r13,[r12+0x61b8]
    0x205f1c4: mov    rdi,r13
    0x205f1c7: mov    rsi,rbx
    0x205f1ca: call   1f96930 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>::operator=(FixedPointT<8u>&&)@plt>
    0x205f1cf: lea    rdi,[r12+0x61d0]
    0x205f1d7: lea    rsi,[rax+0x10]
    0x205f1db: mov    QWORD PTR [rsp+0x60],rdi
    0x205f1e0: call   1f585c0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>&, FixedPointT<8u> const&)@plt>
    0x205f1e5: mov    QWORD PTR [rsp+0x28],r12
    0x205f1ea: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f1f2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x205f1f7: mov    rbx,rax
    0x205f1fa: mov    rdi,rbx
    0x205f1fd: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x205f202: mov    QWORD PTR [rsp+0x40],rax
    0x205f207: mov    rdi,rbx
    0x205f20a: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x205f20f: mov    QWORD PTR [rsp],rax
    0x205f213: lea    rdi,[rsp+0x40]
    0x205f218: mov    rsi,rsp
    0x205f21b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x205f220: test   al,al
    0x205f222: je     205f2d7
    0x205f228: mov    rax,QWORD PTR [rsp+0x28]
    0x205f22d: lea    rbx,[rax+0x61c8]
    0x205f234: lea    rbp,[rax+0x61e0]
    0x205f23b: lea    r14,[rsp+0x40]
    0x205f240: lea    r12,[rsp+0x10]
    0x205f245: lea    r15,[rsp+0x8]
    0x205f24a: nop    WORD PTR [rax+rax*1+0x0]
    0x205f250: mov    rdi,r14
    0x205f253: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x205f258: mov    rdi,rax
    0x205f25b: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x205f260: xor    edx,edx
    0x205f262: mov    rdi,r12
    0x205f265: mov    rsi,rax
    0x205f268: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x205f26d: xor    esi,esi
    0x205f26f: mov    rdi,r15
    0x205f272: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205f277: mov    rdi,rbx
    0x205f27a: mov    rsi,r15
    0x205f27d: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x205f282: test   al,al
    0x205f284: jne    205f295
    0x205f286: mov    rdi,r12
    0x205f289: mov    rsi,rbx
    0x205f28c: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x205f291: test   al,al
    0x205f293: je     205f2a0
    0x205f295: mov    rdi,r13
    0x205f298: mov    rsi,r12
    0x205f29b: call   1f585c0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>&, FixedPointT<8u> const&)@plt>
    0x205f2a0: mov    rdi,r12
    0x205f2a3: mov    rsi,rbp
    0x205f2a6: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205f2ab: test   al,al
    0x205f2ad: je     205f2bc
    0x205f2af: mov    rdi,QWORD PTR [rsp+0x60]
    0x205f2b4: mov    rsi,r12
    0x205f2b7: call   1f585c0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::Diplomatic>&, FixedPointT<8u> const&)@plt>
    0x205f2bc: mov    rdi,r14
    0x205f2bf: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x205f2c4: mov    rdi,r14
    0x205f2c7: mov    rsi,rsp
    0x205f2ca: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x205f2cf: test   al,al
    0x205f2d1: jne    205f250
    0x205f2d7: mov    rdi,QWORD PTR [rsp+0x18]
    0x205f2dc: call   1e98e10 <FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205f2e1: mov    rbp,rax
    0x205f2e4: mov    rdi,rbp
    0x205f2e7: call   1e6fc70 <GameCore::AI::StateVector::begin()@plt>
    0x205f2ec: mov    rbx,rax
    0x205f2ef: mov    rdi,rbp
    0x205f2f2: call   1f78290 <GameCore::AI::StateVector::end()@plt>
    0x205f2f7: mov    r14,rax
    0x205f2fa: cmp    rbx,r14
    0x205f2fd: mov    r12,QWORD PTR [rsp+0x28]
    0x205f302: mov    r15,QWORD PTR [rsp+0x80]
    0x205f30a: je     205f37c
    0x205f30c: nop    DWORD PTR [rax+0x0]
    0x205f310: mov    rdi,rbx
    0x205f313: mov    rsi,r12
    0x205f316: call   1f55c30 <GameCore::AI::DiplomaticState::UpdateState(GameCore::AI::Diplomatic*)@plt>
    0x205f31b: mov    rdi,rbx
    0x205f31e: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x205f323: test   al,al
    0x205f325: jne    205f370
    0x205f327: mov    rdi,rbx
    0x205f32a: call   1ed0fa0 <GameCore::AI::DiplomaticState::GetOpponent() const@plt>
    0x205f32f: cmp    eax,0xffffffff
    0x205f332: je     205f370
    0x205f334: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f33c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x205f341: mov    rbp,rax
    0x205f344: mov    rdi,rbx
    0x205f347: call   1ed0fa0 <GameCore::AI::DiplomaticState::GetOpponent() const@plt>
    0x205f34c: mov    rdi,rbp
    0x205f34f: mov    esi,eax
    0x205f351: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x205f356: test   al,al
    0x205f358: je     205f370
    0x205f35a: mov    esi,0x1
    0x205f35f: mov    rdi,rbx
    0x205f362: call   1ea8ba0 <GameCore::AI::DiplomaticState::Activate(bool)@plt>
    0x205f367: nop    WORD PTR [rax+rax*1+0x0]
    0x205f370: add    rbx,0xc8
    0x205f377: cmp    r14,rbx
    0x205f37a: jne    205f310
    0x205f37c: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f384: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x205f389: test   al,al
    0x205f38b: je     205f42c
    0x205f391: mov    rdi,r12
    0x205f394: call   1f3ff00 <GameCore::AI::Diplomatic::LogDiplomaticScores()@plt>
    0x205f399: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205f39e: mov    rcx,QWORD PTR [rax]
    0x205f3a1: mov    esi,0xddb0b817
    0x205f3a6: mov    rdi,rax
    0x205f3a9: call   QWORD PTR [rcx+0x38]
    0x205f3ac: test   eax,eax
    0x205f3ae: je     205f3b8
    0x205f3b0: mov    rdi,r12
    0x205f3b3: call   1e52260 <GameCore::AI::Diplomatic::LogActionScores()@plt>
    0x205f3b8: mov    rdi,r12
    0x205f3bb: call   1e39390 <GameCore::AI::Diplomatic::AnalyzeDiplomaticPartners()@plt>
    0x205f3c0: mov    rdi,r15
    0x205f3c3: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x205f3c8: mov    rbp,rax
    0x205f3cb: mov    rdi,rbp
    0x205f3ce: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205f3d3: mov    rbx,rax
    0x205f3d6: mov    rdi,rbp
    0x205f3d9: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x205f3de: mov    rbp,rax
    0x205f3e1: cmp    rbx,rbp
    0x205f3e4: je     205f41a
    0x205f3e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x205f3f0: mov    rdi,rbx
    0x205f3f3: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x205f3f8: test   rax,rax
    0x205f3fb: je     205f411
    0x205f3fd: mov    rdi,rbx
    0x205f400: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x205f405: mov    rcx,QWORD PTR [rax]
    0x205f408: mov    rdi,rax
    0x205f40b: mov    rsi,r12
    0x205f40e: call   QWORD PTR [rcx+0x58]
    0x205f411: add    rbx,0x10
    0x205f415: cmp    rbp,rbx
    0x205f418: jne    205f3f0
    0x205f41a: add    rsp,0xb8
    0x205f421: pop    rbx
    0x205f422: pop    r12
    0x205f424: pop    r13
    0x205f426: pop    r14
    0x205f428: pop    r15
    0x205f42a: pop    rbp
    0x205f42b: ret
    0x205f42c: lea    rdi,[rsp+0x10]
    0x205f431: xor    esi,esi
    0x205f433: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205f438: lea    rbx,[rsp+0x40]
    0x205f43d: mov    rdi,rbx
    0x205f440: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x205f445: mov    BYTE PTR [rsp],0x0
    0x205f449: mov    rdx,rsp
    0x205f44c: mov    esi,0x40
    0x205f451: mov    rdi,rbx
    0x205f454: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x205f459: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x205f45e: mov    rcx,QWORD PTR [rax]
    0x205f461: mov    esi,0x63048aa5
    0x205f466: mov    rdi,rax
    0x205f469: call   QWORD PTR [rcx+0x48]
    0x205f46c: mov    rbx,rax
    0x205f46f: test   rbx,rbx
    0x205f472: je     205f4ad
    0x205f474: mov    rax,QWORD PTR [rbx]
    0x205f477: mov    rdi,rbx
    0x205f47a: call   QWORD PTR [rax+0x38]
    0x205f47d: test   al,al
    0x205f47f: je     205f4ad
    0x205f481: mov    rax,QWORD PTR [rbx]
    0x205f484: mov    rdi,rbx
    0x205f487: call   QWORD PTR [rax+0x48]
    0x205f48a: mov    ebp,eax
    0x205f48c: mov    rax,QWORD PTR [rbx]
    0x205f48f: mov    rdi,rbx
    0x205f492: call   QWORD PTR [rax+0x48]
    0x205f495: xor    r13d,r13d
    0x205f498: cmp    ebp,0x1
    0x205f49b: mov    ebp,0x0
    0x205f4a0: cmova  rbp,rbx
    0x205f4a4: cmp    eax,0x2
    0x205f4a7: cmova  r13,rbx
    0x205f4ab: jmp    205f4b2
    0x205f4ad: xor    ebp,ebp
    0x205f4af: xor    r13d,r13d
    0x205f4b2: mov    rdi,rsp
    0x205f4b5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x205f4ba: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f4c2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x205f4c7: mov    DWORD PTR [rsp+0x18],eax
    0x205f4cb: lea    rax,[r12+0x2d38]
    0x205f4d3: mov    QWORD PTR [rsp+0xa8],rax
    0x205f4db: lea    rax,[r12+0xad0]
    0x205f4e3: mov    QWORD PTR [rsp+0xa0],rax
    0x205f4eb: lea    rax,[r12+0x5fb8]
    0x205f4f3: mov    QWORD PTR [rsp+0x70],rax
    0x205f4f8: mov    QWORD PTR [rsp+0x90],rbp
    0x205f500: jmp    205f520
    0x205f502: movsxd rsi,r14d
    0x205f505: lea    rdi,[rsp+0x40]
    0x205f50a: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205f50f: mov    BYTE PTR [rax],0x1
    0x205f512: xor    esi,esi
    0x205f514: lea    rdi,[rsp+0x10]
    0x205f519: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x205f51e: xchg   ax,ax
    0x205f520: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x205f525: mov    rdi,rax
    0x205f528: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x205f52d: mov    rbx,rax
    0x205f530: mov    rdi,rbx
    0x205f533: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x205f538: mov    r15,rax
    0x205f53b: mov    rdi,rbx
    0x205f53e: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x205f543: mov    QWORD PTR [rsp+0x60],rax
    0x205f548: cmp    r15,rax
    0x205f54b: je     205fc60
    0x205f551: mov    DWORD PTR [rsp+0x24],0xffffffff
    0x205f559: mov    DWORD PTR [rsp+0x20],0x0
    0x205f561: mov    eax,0xffffffff
    0x205f566: mov    QWORD PTR [rsp+0x38],rax
    0x205f56b: nop    DWORD PTR [rax+rax*1+0x0]
    0x205f570: mov    rdi,QWORD PTR [r15]
    0x205f573: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x205f578: mov    ebp,eax
    0x205f57a: movsxd rsi,ebp
    0x205f57d: lea    rdi,[rsp+0x40]
    0x205f582: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205f587: cmp    BYTE PTR [rax],0x0
    0x205f58a: je     205f5d0
    0x205f58c: test   r13,r13
    0x205f58f: je     205f660
    0x205f595: xor    eax,eax
    0x205f597: mov    rdi,rsp
    0x205f59a: lea    rsi,[rip+0xda4810]        # 2e03db1 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x211>
    0x205f5a1: mov    edx,ebp
    0x205f5a3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f5a8: mov    rdi,rsp
    0x205f5ab: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f5b0: mov    rdi,r13
    0x205f5b3: mov    esi,DWORD PTR [rsp+0x18]
    0x205f5b7: mov    rdx,rax
    0x205f5ba: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f5bf: jmp    205f660
    0x205f5c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x205f5d0: mov    rdi,QWORD PTR [rsp+0xa8]
    0x205f5d8: mov    esi,ebp
    0x205f5da: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x205f5df: mov    rbx,rax
    0x205f5e2: mov    rdi,rbx
    0x205f5e5: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x205f5ea: test   al,al
    0x205f5ec: je     205f62b
    0x205f5ee: mov    rdi,rbx
    0x205f5f1: call   1e93700 <GameCore::AI::DiplomaticState::HasChangedState() const@plt>
    0x205f5f6: test   al,al
    0x205f5f8: je     205f674
    0x205f5fa: test   r13,r13
    0x205f5fd: je     205f660
    0x205f5ff: xor    eax,eax
    0x205f601: mov    rdi,rsp
    0x205f604: lea    rsi,[rip+0xda47dc]        # 2e03de7 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x247>
    0x205f60b: mov    edx,ebp
    0x205f60d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f612: mov    rdi,rsp
    0x205f615: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f61a: mov    rdi,r13
    0x205f61d: mov    esi,DWORD PTR [rsp+0x18]
    0x205f621: mov    rdx,rax
    0x205f624: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f629: jmp    205f660
    0x205f62b: test   r13,r13
    0x205f62e: je     205f660
    0x205f630: xor    eax,eax
    0x205f632: mov    rdi,rsp
    0x205f635: lea    rsi,[rip+0xda478c]        # 2e03dc8 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x228>
    0x205f63c: mov    edx,ebp
    0x205f63e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f643: mov    rdi,rsp
    0x205f646: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f64b: mov    rdi,r13
    0x205f64e: mov    esi,DWORD PTR [rsp+0x18]
    0x205f652: mov    rdx,rax
    0x205f655: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f65a: nop    WORD PTR [rax+rax*1+0x0]
    0x205f660: add    r15,0x8
    0x205f664: cmp    r15,QWORD PTR [rsp+0x60]
    0x205f669: jne    205f570
    0x205f66f: jmp    205fbe6
    0x205f674: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f67c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x205f681: mov    edx,0x2
    0x205f686: mov    edi,eax
    0x205f688: mov    esi,ebp
    0x205f68a: call   1e05e40 <GameCore::Diplomacy::Manager::HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    0x205f68f: test   al,al
    0x205f691: je     205f6c4
    0x205f693: test   r13,r13
    0x205f696: je     205f660
    0x205f698: xor    eax,eax
    0x205f69a: mov    rdi,rsp
    0x205f69d: lea    rsi,[rip+0xda4762]        # 2e03e06 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x266>
    0x205f6a4: mov    edx,ebp
    0x205f6a6: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f6ab: mov    rdi,rsp
    0x205f6ae: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f6b3: mov    rdi,r13
    0x205f6b6: mov    esi,DWORD PTR [rsp+0x18]
    0x205f6ba: mov    rdx,rax
    0x205f6bd: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f6c2: jmp    205f660
    0x205f6c4: mov    rdi,rbx
    0x205f6c7: call   1e7b620 <GameCore::AI::DiplomaticState::GetAllowedActions() const@plt>
    0x205f6cc: mov    rbx,rax
    0x205f6cf: mov    rdi,rbx
    0x205f6d2: call   1e57dd0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin() const@plt>
    0x205f6d7: mov    r14,rax
    0x205f6da: mov    rdi,rbx
    0x205f6dd: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x205f6e2: mov    QWORD PTR [rsp+0x98],rax
    0x205f6ea: cmp    r14,rax
    0x205f6ed: je     205f660
    0x205f6f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x205f700: mov    rdi,QWORD PTR [rsp+0xa0]
    0x205f708: mov    esi,ebp
    0x205f70a: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x205f70f: mov    rbx,rax
    0x205f712: mov    rdi,rbx
    0x205f715: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x205f71a: test   al,al
    0x205f71c: je     205fb50
    0x205f722: mov    edx,DWORD PTR [r14]
    0x205f725: xor    ecx,ecx
    0x205f727: xor    r8d,r8d
    0x205f72a: xor    r9d,r9d
    0x205f72d: lea    rdi,[rsp+0x8]
    0x205f732: mov    rsi,rbx
    0x205f735: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x205f73a: mov    rdi,QWORD PTR [rsp+0x70]
    0x205f73f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205f744: mov    r12d,DWORD PTR [r14]
    0x205f747: cmp    eax,r12d
    0x205f74a: jbe    205f94c
    0x205f750: mov    rdi,QWORD PTR [rsp+0x28]
    0x205f755: mov    esi,r12d
    0x205f758: mov    r12,rdi
    0x205f75b: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x205f760: cmp    eax,0xffffffff
    0x205f763: je     205f9b9
    0x205f769: mov    edx,DWORD PTR [r14]
    0x205f76c: mov    rdi,r12
    0x205f76f: mov    esi,ebp
    0x205f771: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x205f776: cmp    eax,0xffffffff
    0x205f779: je     205fa04
    0x205f77f: mov    QWORD PTR [rsp+0x30],r13
    0x205f784: xor    esi,esi
    0x205f786: lea    r13,[rsp+0xb0]
    0x205f78e: mov    rdi,r13
    0x205f791: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205f796: lea    rdi,[rsp+0x8]
    0x205f79b: mov    rsi,r13
    0x205f79e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205f7a3: test   al,al
    0x205f7a5: je     205fa4f
    0x205f7ab: mov    rdi,QWORD PTR [r12+0xa0]
    0x205f7b3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x205f7b8: mov    esi,DWORD PTR [r14]
    0x205f7bb: mov    ecx,0x0
    0x205f7c0: mov    r8d,0x0
    0x205f7c6: mov    r9d,0x0
    0x205f7cc: mov    rdi,rax
    0x205f7cf: mov    edx,ebp
    0x205f7d1: push   0x1
    0x205f7d3: push   0x0
    0x205f7d5: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x205f7da: add    rsp,0x10
    0x205f7de: mov    r13,QWORD PTR [rsp+0x30]
    0x205f7e3: test   al,al
    0x205f7e5: je     205fa9f
    0x205f7eb: mov    esi,DWORD PTR [r14]
    0x205f7ee: mov    edx,0x1
    0x205f7f3: mov    rdi,rbx
    0x205f7f6: call   1f30390 <GameCore::AI::DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions, bool) const@plt>
    0x205f7fb: test   al,al
    0x205f7fd: je     205fae7
    0x205f803: mov    esi,DWORD PTR [r14]
    0x205f806: mov    rdi,r12
    0x205f809: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x205f80e: mov    bl,0x1
    0x205f810: cmp    eax,0x1
    0x205f813: je     205f828
    0x205f815: mov    edx,DWORD PTR [r14]
    0x205f818: mov    rdi,r12
    0x205f81b: mov    esi,ebp
    0x205f81d: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x205f822: cmp    eax,0x1
    0x205f825: sete   bl
    0x205f828: cmp    DWORD PTR [rsp+0x24],0xffffffff
    0x205f82d: je     205f86f
    0x205f82f: test   bl,bl
    0x205f831: je     205f84d
    0x205f833: test   BYTE PTR [rsp+0x20],0x1
    0x205f838: je     205f86f
    0x205f83a: lea    rdi,[rsp+0x8]
    0x205f83f: lea    rsi,[rsp+0x10]
    0x205f844: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205f849: test   al,al
    0x205f84b: jne    205f86f
    0x205f84d: test   BYTE PTR [rsp+0x20],0x1
    0x205f852: jne    205fb67
    0x205f858: lea    rdi,[rsp+0x8]
    0x205f85d: lea    rsi,[rsp+0x10]
    0x205f862: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x205f867: test   al,al
    0x205f869: je     205fb67
    0x205f86f: test   r13,r13
    0x205f872: je     205f924
    0x205f878: mov    eax,DWORD PTR [r14]
    0x205f87b: mov    DWORD PTR [rsp+0x68],eax
    0x205f87f: lea    rdi,[rsp+0x8]
    0x205f884: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205f889: cvtss2sd xmm0,xmm0
    0x205f88d: movsd  QWORD PTR [rsp+0x88],xmm0
    0x205f896: test   bl,bl
    0x205f898: lea    rax,[rip+0xda45ea]        # 2e03e89 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e9>
    0x205f89f: mov    BYTE PTR [rsp+0x58],bl
    0x205f8a3: mov    rbx,rax
    0x205f8a6: mov    r12,rbx
    0x205f8a9: lea    rax,[rip+0xda45d4]        # 2e03e84 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e4>
    0x205f8b0: cmovne r12,rax
    0x205f8b4: lea    rdi,[rsp+0x10]
    0x205f8b9: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205f8be: cvtss2sd xmm1,xmm0
    0x205f8c2: test   BYTE PTR [rsp+0x20],0x1
    0x205f8c7: lea    rax,[rip+0xda45b6]        # 2e03e84 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e4>
    0x205f8ce: cmovne rbx,rax
    0x205f8d2: mov    al,0x2
    0x205f8d4: mov    rdi,rsp
    0x205f8d7: lea    rsi,[rip+0xda453d]        # 2e03e1b <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x27b>
    0x205f8de: mov    edx,DWORD PTR [rsp+0x68]
    0x205f8e2: movsd  xmm0,QWORD PTR [rsp+0x88]
    0x205f8eb: mov    r8,r12
    0x205f8ee: mov    r12,QWORD PTR [rsp+0x28]
    0x205f8f3: mov    ecx,ebp
    0x205f8f5: mov    r9d,DWORD PTR [rsp+0x24]
    0x205f8fa: push   rbx
    0x205f8fb: movzx  ebx,BYTE PTR [rsp+0x60]
    0x205f900: push   QWORD PTR [rsp+0x40]
    0x205f904: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f909: add    rsp,0x10
    0x205f90d: mov    rdi,rsp
    0x205f910: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f915: mov    rdi,r13
    0x205f918: mov    esi,DWORD PTR [rsp+0x18]
    0x205f91c: mov    rdx,rax
    0x205f91f: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f924: lea    rdi,[rsp+0x10]
    0x205f929: lea    rsi,[rsp+0x8]
    0x205f92e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205f933: mov    eax,DWORD PTR [r14]
    0x205f936: mov    DWORD PTR [rsp+0x24],eax
    0x205f93a: mov    eax,ebx
    0x205f93c: mov    DWORD PTR [rsp+0x20],eax
    0x205f940: mov    eax,ebp
    0x205f942: mov    QWORD PTR [rsp+0x38],rax
    0x205f947: jmp    205fb50
    0x205f94c: test   r13,r13
    0x205f94f: je     205f9af
    0x205f951: lea    rdi,[rsp+0x8]
    0x205f956: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205f95b: cvtss2sd xmm0,xmm0
    0x205f95f: movsd  QWORD PTR [rsp+0x30],xmm0
    0x205f965: mov    rdi,QWORD PTR [rsp+0x70]
    0x205f96a: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205f96f: mov    ecx,eax
    0x205f971: mov    al,0x1
    0x205f973: mov    rdi,rsp
    0x205f976: lea    rsi,[rip+0xda4669]        # 2e03fe6 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x446>
    0x205f97d: mov    edx,r12d
    0x205f980: movsd  xmm0,QWORD PTR [rsp+0x30]
    0x205f986: mov    r8d,ebp
    0x205f989: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f98e: mov    r12,QWORD PTR [rsp+0x28]
    0x205f993: mov    rdi,rsp
    0x205f996: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f99b: mov    rdi,r13
    0x205f99e: mov    esi,DWORD PTR [rsp+0x18]
    0x205f9a2: mov    rdx,rax
    0x205f9a5: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f9aa: jmp    205fb50
    0x205f9af: mov    r12,QWORD PTR [rsp+0x28]
    0x205f9b4: jmp    205fb50
    0x205f9b9: test   r13,r13
    0x205f9bc: je     205fb50
    0x205f9c2: mov    ebx,DWORD PTR [r14]
    0x205f9c5: lea    rdi,[rsp+0x8]
    0x205f9ca: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205f9cf: cvtss2sd xmm0,xmm0
    0x205f9d3: mov    al,0x1
    0x205f9d5: mov    rdi,rsp
    0x205f9d8: lea    rsi,[rip+0xda45cc]        # 2e03fab <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x40b>
    0x205f9df: mov    edx,ebx
    0x205f9e1: mov    ecx,ebp
    0x205f9e3: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205f9e8: mov    rdi,rsp
    0x205f9eb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205f9f0: mov    rdi,r13
    0x205f9f3: mov    esi,DWORD PTR [rsp+0x18]
    0x205f9f7: mov    rdx,rax
    0x205f9fa: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205f9ff: jmp    205fb50
    0x205fa04: test   r13,r13
    0x205fa07: je     205fb50
    0x205fa0d: mov    ebx,DWORD PTR [r14]
    0x205fa10: lea    rdi,[rsp+0x8]
    0x205fa15: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fa1a: cvtss2sd xmm0,xmm0
    0x205fa1e: mov    al,0x1
    0x205fa20: mov    rdi,rsp
    0x205fa23: lea    rsi,[rip+0xda4544]        # 2e03f6e <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x3ce>
    0x205fa2a: mov    edx,ebx
    0x205fa2c: mov    ecx,ebp
    0x205fa2e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fa33: mov    rdi,rsp
    0x205fa36: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fa3b: mov    rdi,r13
    0x205fa3e: mov    esi,DWORD PTR [rsp+0x18]
    0x205fa42: mov    rdx,rax
    0x205fa45: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fa4a: jmp    205fb50
    0x205fa4f: mov    r13,QWORD PTR [rsp+0x30]
    0x205fa54: test   r13,r13
    0x205fa57: je     205fb50
    0x205fa5d: mov    ebx,DWORD PTR [r14]
    0x205fa60: lea    rdi,[rsp+0x8]
    0x205fa65: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fa6a: cvtss2sd xmm0,xmm0
    0x205fa6e: mov    al,0x1
    0x205fa70: mov    rdi,rsp
    0x205fa73: lea    rsi,[rip+0xda44c9]        # 2e03f43 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x3a3>
    0x205fa7a: mov    edx,ebx
    0x205fa7c: mov    ecx,ebp
    0x205fa7e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fa83: mov    rdi,rsp
    0x205fa86: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fa8b: mov    rdi,r13
    0x205fa8e: mov    esi,DWORD PTR [rsp+0x18]
    0x205fa92: mov    rdx,rax
    0x205fa95: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fa9a: jmp    205fb50
    0x205fa9f: test   r13,r13
    0x205faa2: je     205fb50
    0x205faa8: mov    ebx,DWORD PTR [r14]
    0x205faab: lea    rdi,[rsp+0x8]
    0x205fab0: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fab5: cvtss2sd xmm0,xmm0
    0x205fab9: mov    al,0x1
    0x205fabb: mov    rdi,rsp
    0x205fabe: lea    rsi,[rip+0xda444c]        # 2e03f11 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x371>
    0x205fac5: mov    edx,ebx
    0x205fac7: mov    ecx,ebp
    0x205fac9: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205face: mov    rdi,rsp
    0x205fad1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fad6: mov    rdi,r13
    0x205fad9: mov    esi,DWORD PTR [rsp+0x18]
    0x205fadd: mov    rdx,rax
    0x205fae0: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fae5: jmp    205fb50
    0x205fae7: test   r13,r13
    0x205faea: je     205fb29
    0x205faec: mov    ebx,DWORD PTR [r14]
    0x205faef: lea    rdi,[rsp+0x8]
    0x205faf4: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205faf9: cvtss2sd xmm0,xmm0
    0x205fafd: mov    al,0x1
    0x205faff: mov    rdi,rsp
    0x205fb02: lea    rsi,[rip+0xda43db]        # 2e03ee4 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x344>
    0x205fb09: mov    edx,ebx
    0x205fb0b: mov    ecx,ebp
    0x205fb0d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fb12: mov    rdi,rsp
    0x205fb15: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fb1a: mov    rdi,r13
    0x205fb1d: mov    esi,DWORD PTR [rsp+0x18]
    0x205fb21: mov    rdx,rax
    0x205fb24: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fb29: mov    rdi,QWORD PTR [rsp+0x78]
    0x205fb2e: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205fb33: mov    rdi,rax
    0x205fb36: mov    esi,ebp
    0x205fb38: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x205fb3d: mov    esi,DWORD PTR [r14]
    0x205fb40: mov    rdi,rax
    0x205fb43: call   1f4d180 <GameCore::AI::DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions)@plt>
    0x205fb48: nop    DWORD PTR [rax+rax*1+0x0]
    0x205fb50: add    r14,0x4
    0x205fb54: cmp    QWORD PTR [rsp+0x98],r14
    0x205fb5c: jne    205f700
    0x205fb62: jmp    205f660
    0x205fb67: test   r13,r13
    0x205fb6a: je     205fb50
    0x205fb6c: mov    ebx,DWORD PTR [r14]
    0x205fb6f: lea    rdi,[rsp+0x8]
    0x205fb74: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fb79: cvtss2sd xmm0,xmm0
    0x205fb7d: movsd  QWORD PTR [rsp+0x58],xmm0
    0x205fb83: lea    rdi,[rsp+0x10]
    0x205fb88: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fb8d: cvtss2sd xmm1,xmm0
    0x205fb91: test   BYTE PTR [rsp+0x20],0x1
    0x205fb96: lea    r9,[rip+0xda42ec]        # 2e03e89 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e9>
    0x205fb9d: lea    rax,[rip+0xda42e0]        # 2e03e84 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2e4>
    0x205fba4: cmovne r9,rax
    0x205fba8: mov    al,0x2
    0x205fbaa: mov    rdi,rsp
    0x205fbad: lea    rsi,[rip+0xda42db]        # 2e03e8f <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x2ef>
    0x205fbb4: mov    edx,ebx
    0x205fbb6: movsd  xmm0,QWORD PTR [rsp+0x58]
    0x205fbbc: mov    ecx,DWORD PTR [rsp+0x24]
    0x205fbc0: mov    r8,QWORD PTR [rsp+0x38]
    0x205fbc5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fbca: mov    rdi,rsp
    0x205fbcd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fbd2: mov    rdi,r13
    0x205fbd5: mov    esi,DWORD PTR [rsp+0x18]
    0x205fbd9: mov    rdx,rax
    0x205fbdc: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fbe1: jmp    205fb50
    0x205fbe6: mov    ebx,DWORD PTR [rsp+0x24]
    0x205fbea: cmp    ebx,0xffffffff
    0x205fbed: mov    rbp,QWORD PTR [rsp+0x90]
    0x205fbf5: je     205fc60
    0x205fbf7: test   rbp,rbp
    0x205fbfa: mov    r14,QWORD PTR [rsp+0x38]
    0x205fbff: je     205fc3c
    0x205fc01: lea    rdi,[rsp+0x10]
    0x205fc06: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x205fc0b: cvtss2sd xmm0,xmm0
    0x205fc0f: mov    al,0x1
    0x205fc11: mov    rdi,rsp
    0x205fc14: lea    rsi,[rip+0xda4405]        # 2e04020 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x480>
    0x205fc1b: mov    edx,ebx
    0x205fc1d: mov    ecx,r14d
    0x205fc20: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x205fc25: mov    rdi,rsp
    0x205fc28: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x205fc2d: mov    rdi,rbp
    0x205fc30: mov    esi,DWORD PTR [rsp+0x18]
    0x205fc34: mov    rdx,rax
    0x205fc37: call   20601d0 <GameCore::AI::LogIt(GameCore::Interfaces::ILogFile1*, GameCore::PlayerTypes, char const*)>
    0x205fc3c: mov    rdi,QWORD PTR [rsp+0x78]
    0x205fc41: call   1e989f0 <FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::edit()@plt>
    0x205fc46: mov    rdi,rax
    0x205fc49: mov    esi,r14d
    0x205fc4c: call   1e08500 <GameCore::AI::ActionEvalVector::operator[](int)@plt>
    0x205fc51: mov    rdi,rax
    0x205fc54: mov    esi,ebx
    0x205fc56: call   1e30870 <GameCore::AI::DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions)@plt>
    0x205fc5b: jmp    205f502
    0x205fc60: mov    rdi,rsp
    0x205fc63: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x205fc68: lea    rdi,[rsp+0x40]
    0x205fc6d: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205fc72: mov    r15,QWORD PTR [rsp+0x80]
    0x205fc7a: jmp    205f391
    0x205fc7f: mov    rbx,rax
    0x205fc82: jmp    205fcb3
    0x205fc84: mov    rbx,rax
    0x205fc87: jmp    205fcb3
    0x205fc89: jmp    205fca8
    0x205fc8b: mov    rbx,rax
    0x205fc8e: jmp    205fcb3
    0x205fc90: mov    rbx,rax
    0x205fc93: jmp    205fcb3
    0x205fc95: mov    rbx,rax
    0x205fc98: jmp    205fcb3
    0x205fc9a: jmp    205fca8
    0x205fc9c: jmp    205fca8
    0x205fc9e: jmp    205fca8
    0x205fca0: jmp    205fca8
    0x205fca2: jmp    205fca8
    0x205fca4: jmp    205fca8
    0x205fca6: jmp    205fca8
    0x205fca8: mov    rbx,rax
    0x205fcab: mov    rdi,rsp
    0x205fcae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x205fcb3: lea    rdi,[rsp+0x40]
    0x205fcb8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205fcbd: mov    rdi,rbx
    0x205fcc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (priority != m_priority.m_value || !firstActivation) return;
    // Both calls are direct virtual Execute(0), before contract and state processing.
    m_diploActionEvaluator.edit().Execute(0);
    auto& states = m_diplomaticStates.edit();
    states.Execute(0);

    using Progress = Control::Contract::ContractProgress;
    auto& contracts = Research::contracts(m_managedContracts);
    for (auto& handle : contracts) {
        if (!handle.get() || !handle->Validate(*this) ||
            (handle->GetProgress() != Progress::CP_IN_PROGRESS && handle->GetProgress() != Progress::CP_ACCEPTED)) {
            handle.Release();
        } else if (handle->Update(*this)) {
            handle->Execute(*this);
        }
    }
    auto* tail = std::remove(contracts.begin(), contracts.end(), nullptr);
    while (contracts.end() != tail) contracts.erase(contracts.end() - 1);

    const int cutoff = int(unsigned(m_pPlayer->game->GetCurrentGameTurn()) - 50u);
    auto& requests = m_requestedItems.edit();
    // Linux XP2 RVA 0x2069870
    const auto isExpired = [cutoff](TradeItem& item) { return item.GameTurn <= cutoff; };
    auto* expired = std::remove_if(requests.begin(), requests.end(), isExpired);
    while (requests.end() != expired) requests.erase(requests.end() - 1);
    m_favorTradedThisTurn.edit() = 0;
    AdjustAllianceCosts();

    auto& watch = m_minForceToNotice.edit();
    auto& worry = m_minTroublingForce.edit();
    watch = worry = FixedPoint{};
    const auto* manager = m_pPlayer->GetCityManager();
    const auto* strength = manager ? manager->district_strength : nullptr;
    const auto* targets = m_pPlayer->external_targets;
    if (targets && targets->m_player != m_pPlayer) targets = nullptr;
    if (!strength && targets) strength = targets->strength_;
    if (auto* cities = m_pPlayer->EditCities(); cities && strength) {
        for (auto&& [id, city] : cities->cities) {
            const auto* center = city.GetDistrict();
            if (!center || !center->defenses) continue;
            const auto* sites = city.GetDistricts().production->player.sites;
            if (!sites && targets) sites = targets->sites_;
            auto defenses = sites && sites->city_defenses ? sites->city_defenses(city) : Simulation::CityDefenses{};
            defenses.free_cities = m_pPlayer->IsFreeCities(m_pPlayer->game->config);
            const Simulation::CityRangeAttack::District district{{city.GetOwner(), center->id}, city.GetLocation(),
                city, *center->defenses, defenses, {}, center->IsComplete(), center->IsPillaged(), nullptr, strength};
            const auto defense = FixedPoint::FromRaw(district.GetDefenseStrength(false));
            if (watch == FixedPoint{} || defense < watch) watch = defense;
            if (defense > worry) worry = defense;
        }
    }

    const auto* diplomacy = m_pPlayer->GetDiplomacy();
    const auto* world = DiplomaticRelationsFor(*m_pPlayer);
    for (auto& state : states) {
        state.UpdateState(this);
        if (!state.IsValid() && state.GetOpponent() != PlayerTypes{-1} && diplomacy && world &&
            diplomacy->HasMet(int(state.GetOpponent()), *world))
            state.Activate(true);
    }
    // Stock minor and Free Cities states have no autonomous diplomatic actions.
    AnalyzeDiplomaticPartners();
    for (auto& handle : contracts)
        if (handle.get()) handle->Update(*this);
}

// Linux XP2 RVA 0x205fd60
void Diplomatic::AdjustAllianceCosts() {
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return;
    const auto& alliances = Definitions::GetAllianceDefinitions();
    const auto visit = [&](auto&& action) {
        for (const auto& alliance : alliances)
            for (const auto* row : alliance->GetActionCollection())
                if (row) action(static_cast<DiplomaticActions>(row->GetCollectionIndex()));
    };
    const auto& game = *m_pPlayer->game;
    for (auto& handler : m_diploActionEvaluator.edit()) {
        if (!handler.IsInitialized()) continue;
        const auto* other = game.GetPlayer(int(handler.GetOpponent()));
        const bool ai = other && other->IsAI(game.config);
        const auto desirability = [&](DiplomaticActions action) {
            return handler.Desirability(action, nullptr, nullptr, DealDirection{0});
        };
        const auto cost = [](const DiplomaticActionHandler& source, DiplomaticActions action) {
            return source.Cost(action, nullptr, nullptr, DealDirection{1});
        };
        FixedPoint best{};
        DiplomaticActions preferred{-1};
        visit([&](DiplomaticActions action) {
            const auto value = desirability(action);
            if (value > best) {
                best = value;
                preferred = action;
            }
        });
        if (preferred == DiplomaticActions{-1}) continue;
        visit([&](DiplomaticActions action) {
            const auto value = desirability(action);
            const auto gap = best - value;
            handler.ChangeDesirability(action, gap * FixedPoint{-1});
            if (ai && other->m_pkDiplomaticAi) {
                const auto& reverse = other->GetDiplomaticAI().GetDiploActionEvaluators()[m_pPlayer->GetID()];
                if (cost(reverse, action) > value)
                    handler.ChangeDesirability(action, desirability(action) * FixedPoint{-1});
            }
            handler.ChangeCost(action, gap);
            if (cost(handler, action) < FixedPoint{} && action != preferred)
                handler.ChangeCost(action, cost(handler, action) * FixedPoint{-1} + FixedPoint{50});
        });
    }
}

// Linux XP2 RVA 0x2060290
GameCore::AI::DiplomaticPreference Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    if (action == DiplomaticActions{-1}) return DiplomaticPreference::DISFAVORED;
    const int value = m_partnerActionPreference.m_value.at(static_cast<int>(opponent))[static_cast<int>(action)];
    return value > 0 ? DiplomaticPreference::FAVORED :
           value < 0 ? DiplomaticPreference::DISFAVORED : DiplomaticPreference::NEUTRAL;
}

// XP2 pending 0x20602e0
void Diplomatic::LogDiplomaticScores() {
    /* XP2 assembly
    0x20602e0: push   rbp
    0x20602e1: push   r15
    0x20602e3: push   r14
    0x20602e5: push   r13
    0x20602e7: push   r12
    0x20602e9: push   rbx
    0x20602ea: sub    rsp,0x48
    0x20602ee: mov    r15,rdi
    0x20602f1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20602f6: mov    rcx,QWORD PTR [rax]
    0x20602f9: mov    esi,0x63048aa5
    0x20602fe: mov    rdi,rax
    0x2060301: call   QWORD PTR [rcx+0x48]
    0x2060304: mov    r14,rax
    0x2060307: test   r14,r14
    0x206030a: je     2060572
    0x2060310: mov    rax,QWORD PTR [r14]
    0x2060313: mov    rdi,r14
    0x2060316: call   QWORD PTR [rax+0x38]
    0x2060319: test   al,al
    0x206031b: je     2060572
    0x2060321: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2060326: mov    rdi,rax
    0x2060329: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x206032e: mov    ebx,eax
    0x2060330: lea    rbp,[rip+0xd9ca1b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2060337: lea    rdi,[rsp+0x20]
    0x206033c: mov    rsi,rbp
    0x206033f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060344: lea    rdi,[rsp+0x18]
    0x2060349: mov    rsi,rbp
    0x206034c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060351: lea    rsi,[rip+0xd9c9fa]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2060358: lea    rdi,[rsp+0x10]
    0x206035d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060362: lea    rsi,[rip+0xd9c9e9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2060369: lea    rdi,[rsp+0x8]
    0x206036e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060373: mov    rdi,QWORD PTR [r15+0xa0]
    0x206037a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x206037f: mov    ecx,eax
    0x2060381: lea    rsi,[rip+0xda3dbd]        # 2e04145 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5a5>
    0x2060388: lea    rdi,[rsp+0x20]
    0x206038d: xor    eax,eax
    0x206038f: mov    edx,ebx
    0x2060391: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2060396: mov    rdi,QWORD PTR [r15+0xa0]
    0x206039d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20603a2: mov    ecx,eax
    0x20603a4: lea    rsi,[rip+0xda3da4]        # 2e0414f <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5af>
    0x20603ab: lea    rdi,[rsp+0x10]
    0x20603b0: xor    eax,eax
    0x20603b2: mov    edx,ebx
    0x20603b4: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20603b9: lea    rbx,[r15+0x2d38]
    0x20603c0: lea    rax,[r15+0x258]
    0x20603c7: mov    QWORD PTR [rsp+0x40],rax
    0x20603cc: lea    rax,[r15+0x6090]
    0x20603d3: mov    QWORD PTR [rsp+0x38],rax
    0x20603d8: lea    rax,[r15+0x60e0]
    0x20603df: mov    QWORD PTR [rsp+0x30],rax
    0x20603e4: xor    r12d,r12d
    0x20603e7: mov    rdi,rbx
    0x20603ea: mov    esi,r12d
    0x20603ed: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x20603f2: mov    rdi,rax
    0x20603f5: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x20603fa: test   al,al
    0x20603fc: je     20604c0
    0x2060402: mov    rdi,QWORD PTR [rsp+0x40]
    0x2060407: mov    rsi,r12
    0x206040a: call   1e74a90 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x206040f: mov    rdi,rax
    0x2060412: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2060417: mov    r13d,eax
    0x206041a: mov    rdi,rbx
    0x206041d: mov    esi,r12d
    0x2060420: call   1e32f70 <GameCore::AI::StateVector::operator[](int) const@plt>
    0x2060425: mov    rdi,rax
    0x2060428: call   1f43ac0 <GameCore::AI::DiplomaticState::GetStateName() const@plt>
    0x206042d: mov    rcx,rax
    0x2060430: xor    eax,eax
    0x2060432: lea    rdi,[rsp+0x18]
    0x2060437: lea    rsi,[rip+0xda3d2b]        # 2e04169 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5c9>
    0x206043e: mov    edx,r13d
    0x2060441: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2060446: mov    rdi,QWORD PTR [rsp+0x38]
    0x206044b: mov    rsi,r12
    0x206044e: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2060453: mov    rdi,rax
    0x2060456: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x206045b: movss  DWORD PTR [rsp+0x28],xmm0
    0x2060461: mov    rdi,r15
    0x2060464: mov    esi,r12d
    0x2060467: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x206046c: mov    ebp,eax
    0x206046e: movss  xmm0,DWORD PTR [rsp+0x28]
    0x2060474: cvtss2sd xmm0,xmm0
    0x2060478: movsd  QWORD PTR [rsp+0x28],xmm0
    0x206047e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2060483: mov    rsi,r12
    0x2060486: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x206048b: mov    rdi,rax
    0x206048e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2060493: cvtss2sd xmm1,xmm0
    0x2060497: mov    al,0x2
    0x2060499: lea    rdi,[rsp+0x8]
    0x206049e: lea    rsi,[rip+0xda3ccc]        # 2e04171 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5d1>
    0x20604a5: movsd  xmm0,QWORD PTR [rsp+0x28]
    0x20604ab: mov    edx,ebp
    0x20604ad: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20604b2: jmp    20604e2
    0x20604b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20604c0: lea    rdi,[rsp+0x18]
    0x20604c5: lea    rsi,[rip+0xda3c81]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x20604cc: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20604d1: lea    rdi,[rsp+0x8]
    0x20604d6: lea    rsi,[rip+0xda3c70]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x20604dd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20604e2: lea    rdi,[rsp+0x20]
    0x20604e7: lea    rsi,[rsp+0x18]
    0x20604ec: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20604f1: lea    rdi,[rsp+0x10]
    0x20604f6: lea    rsi,[rsp+0x8]
    0x20604fb: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2060500: add    r12,0x1
    0x2060504: cmp    r12,0x40
    0x2060508: jb     20603e7
    0x206050e: mov    rax,QWORD PTR [r14]
    0x2060511: mov    rbx,QWORD PTR [rax+0x10]
    0x2060515: lea    rdi,[rsp+0x20]
    0x206051a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x206051f: mov    rcx,rax
    0x2060522: xor    eax,eax
    0x2060524: mov    rdi,r14
    0x2060527: mov    rsi,rcx
    0x206052a: call   rbx
    0x206052c: mov    rax,QWORD PTR [r14]
    0x206052f: mov    rbx,QWORD PTR [rax+0x10]
    0x2060533: lea    rdi,[rsp+0x10]
    0x2060538: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x206053d: mov    rcx,rax
    0x2060540: xor    eax,eax
    0x2060542: mov    rdi,r14
    0x2060545: mov    rsi,rcx
    0x2060548: call   rbx
    0x206054a: lea    rdi,[rsp+0x8]
    0x206054f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060554: lea    rdi,[rsp+0x10]
    0x2060559: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206055e: lea    rdi,[rsp+0x18]
    0x2060563: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060568: lea    rdi,[rsp+0x20]
    0x206056d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060572: add    rsp,0x48
    0x2060576: pop    rbx
    0x2060577: pop    r12
    0x2060579: pop    r13
    0x206057b: pop    r14
    0x206057d: pop    r15
    0x206057f: pop    rbp
    0x2060580: ret
    0x2060581: mov    rbx,rax
    0x2060584: jmp    206059f
    0x2060586: mov    rbx,rax
    0x2060589: jmp    20605a9
    0x206058b: mov    rbx,rax
    0x206058e: jmp    20605b3
    0x2060590: jmp    2060592
    0x2060592: mov    rbx,rax
    0x2060595: lea    rdi,[rsp+0x8]
    0x206059a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206059f: lea    rdi,[rsp+0x10]
    0x20605a4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20605a9: lea    rdi,[rsp+0x18]
    0x20605ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20605b3: lea    rdi,[rsp+0x20]
    0x20605b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20605bd: mov    rdi,rbx
    0x20605c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20602e0);
}

// XP2 pending 0x20605d0
void Diplomatic::LogActionScores() {
    /* XP2 assembly
    0x20605d0: push   rbp
    0x20605d1: push   r15
    0x20605d3: push   r14
    0x20605d5: push   r13
    0x20605d7: push   r12
    0x20605d9: push   rbx
    0x20605da: sub    rsp,0x58
    0x20605de: mov    r14,rdi
    0x20605e1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20605e6: mov    rcx,QWORD PTR [rax]
    0x20605e9: mov    esi,0x63048aa5
    0x20605ee: mov    rdi,rax
    0x20605f1: call   QWORD PTR [rcx+0x48]
    0x20605f4: mov    r12,rax
    0x20605f7: test   r12,r12
    0x20605fa: je     2060835
    0x2060600: mov    rax,QWORD PTR [r12]
    0x2060604: mov    rdi,r12
    0x2060607: call   QWORD PTR [rax+0x38]
    0x206060a: test   al,al
    0x206060c: je     2060835
    0x2060612: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2060617: mov    rdi,rax
    0x206061a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x206061f: mov    DWORD PTR [rsp+0x2c],eax
    0x2060623: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2060628: mov    rbx,rax
    0x206062b: mov    rdi,rbx
    0x206062e: call   1ef4400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x2060633: mov    rbp,rax
    0x2060636: mov    rdi,rbx
    0x2060639: call   1f25c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x206063e: mov    rbx,rax
    0x2060641: mov    QWORD PTR [rsp+0x10],rbp
    0x2060646: cmp    rbp,rbx
    0x2060649: je     2060835
    0x206064f: lea    rax,[r14+0xad0]
    0x2060656: mov    QWORD PTR [rsp+0x40],rax
    0x206065b: lea    rbp,[rip+0xd9c6f0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2060662: lea    r15,[rsp+0x18]
    0x2060667: lea    r13,[rsp+0x50]
    0x206066c: mov    QWORD PTR [rsp+0x38],rbx
    0x2060671: mov    QWORD PTR [rsp+0x30],r14
    0x2060676: mov    rdi,r15
    0x2060679: mov    rsi,rbp
    0x206067c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2060681: mov    rdi,r13
    0x2060684: mov    rsi,rbp
    0x2060687: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x206068c: mov    rdi,QWORD PTR [r14+0xa0]
    0x2060693: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2060698: mov    r15d,eax
    0x206069b: mov    ebp,DWORD PTR [rsp+0x2c]
    0x206069f: mov    rax,QWORD PTR [rsp+0x10]
    0x20606a4: mov    rdi,QWORD PTR [rax]
    0x20606a7: call   1ecda40 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionType() const@plt>
    0x20606ac: mov    rbx,rax
    0x20606af: xor    eax,eax
    0x20606b1: lea    rdi,[rsp+0x18]
    0x20606b6: lea    rsi,[rip+0xda3ac5]        # 2e04182 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5e2>
    0x20606bd: mov    edx,ebp
    0x20606bf: mov    ecx,r15d
    0x20606c2: mov    r8,rbx
    0x20606c5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20606ca: mov    rbp,r13
    0x20606cd: mov    rax,QWORD PTR [rsp+0x10]
    0x20606d2: mov    rdi,QWORD PTR [rax]
    0x20606d5: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x20606da: mov    DWORD PTR [rsp+0xc],eax
    0x20606de: xor    r14d,r14d
    0x20606e1: lea    r13,[rsp+0x18]
    0x20606e6: mov    rbx,QWORD PTR [rsp+0x40]
    0x20606eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20606f0: mov    rdi,rbx
    0x20606f3: mov    esi,r14d
    0x20606f6: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x20606fb: mov    rdi,rax
    0x20606fe: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x2060703: test   al,al
    0x2060705: je     20607b0
    0x206070b: mov    rdi,rbx
    0x206070e: mov    esi,r14d
    0x2060711: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2060716: lea    r15,[rsp+0x48]
    0x206071b: xor    ecx,ecx
    0x206071d: xor    r8d,r8d
    0x2060720: xor    r9d,r9d
    0x2060723: mov    rdi,r15
    0x2060726: mov    rsi,rax
    0x2060729: mov    edx,DWORD PTR [rsp+0xc]
    0x206072d: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2060732: mov    rdi,r15
    0x2060735: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x206073a: movss  DWORD PTR [rsp+0x20],xmm0
    0x2060740: mov    rdi,rbx
    0x2060743: mov    esi,r14d
    0x2060746: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x206074b: xor    ecx,ecx
    0x206074d: xor    r8d,r8d
    0x2060750: mov    r9d,0x1
    0x2060756: lea    rdi,[rsp+0x28]
    0x206075b: mov    rsi,rax
    0x206075e: mov    edx,DWORD PTR [rsp+0xc]
    0x2060762: call   1f073d0 <GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2060767: movss  xmm0,DWORD PTR [rsp+0x20]
    0x206076d: cvtss2sd xmm0,xmm0
    0x2060771: movsd  QWORD PTR [rsp+0x20],xmm0
    0x2060777: lea    rdi,[rsp+0x28]
    0x206077c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2060781: xorps  xmm1,xmm1
    0x2060784: cvtss2sd xmm1,xmm0
    0x2060788: mov    al,0x2
    0x206078a: mov    rdi,rbp
    0x206078d: lea    rsi,[rip+0xda39fb]        # 2e0418f <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ef>
    0x2060794: movsd  xmm0,QWORD PTR [rsp+0x20]
    0x206079a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x206079f: mov    rdi,r13
    0x20607a2: mov    rsi,rbp
    0x20607a5: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20607aa: jmp    20607ca
    0x20607ac: nop    DWORD PTR [rax+0x0]
    0x20607b0: mov    rdi,rbp
    0x20607b3: lea    rsi,[rip+0xda3993]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x20607ba: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20607bf: mov    rdi,r13
    0x20607c2: mov    rsi,rbp
    0x20607c5: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20607ca: add    r14d,0x1
    0x20607ce: cmp    r14d,0x40
    0x20607d2: jb     20606f0
    0x20607d8: mov    rax,QWORD PTR [r12]
    0x20607dc: mov    rbx,QWORD PTR [rax+0x10]
    0x20607e0: mov    rdi,r13
    0x20607e3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20607e8: mov    rcx,rax
    0x20607eb: xor    eax,eax
    0x20607ed: mov    rdi,r12
    0x20607f0: mov    rsi,rcx
    0x20607f3: call   rbx
    0x20607f5: mov    r13,rbp
    0x20607f8: mov    rdi,r13
    0x20607fb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060800: lea    r15,[rsp+0x18]
    0x2060805: mov    rdi,r15
    0x2060808: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206080d: mov    rax,QWORD PTR [rsp+0x10]
    0x2060812: add    rax,0x8
    0x2060816: mov    QWORD PTR [rsp+0x10],rax
    0x206081b: mov    rbx,QWORD PTR [rsp+0x38]
    0x2060820: cmp    rax,rbx
    0x2060823: mov    r14,QWORD PTR [rsp+0x30]
    0x2060828: lea    rbp,[rip+0xd9c523]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x206082f: jne    2060676
    0x2060835: add    rsp,0x58
    0x2060839: pop    rbx
    0x206083a: pop    r12
    0x206083c: pop    r13
    0x206083e: pop    r14
    0x2060840: pop    r15
    0x2060842: pop    rbp
    0x2060843: ret
    0x2060844: jmp    2060851
    0x2060846: mov    rbx,rax
    0x2060849: jmp    206085e
    0x206084b: jmp    2060851
    0x206084d: jmp    2060851
    0x206084f: jmp    2060851
    0x2060851: mov    rbx,rax
    0x2060854: lea    rdi,[rsp+0x50]
    0x2060859: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206085e: lea    rdi,[rsp+0x18]
    0x2060863: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060868: mov    rdi,rbx
    0x206086b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20605d0);
}

// Linux XP2 RVA 0x2060870
void Diplomatic::AnalyzeDiplomaticPartners() {
    m_bestPotentialFriend.m_value = PlayerTypes{-1};
    const auto* diplomacy = m_pPlayer->GetDiplomacy();
    const auto* world = DiplomaticRelationsFor(*m_pPlayer);
    if (!diplomacy || !world) return;
    const auto& game = *m_pPlayer->game;
    const int limit = world->speed.AdjustForGameSpeed(world->alliance_limit, 0xafc894aa);
    const int expiry = int(unsigned(game.GetCurrentGameTurn()) + 1u - unsigned(limit));
    int budget = 1;
    int best = 0;
    for (int id : game.GetAliveMajors()) {
        const auto& other = game.players.at(id);
        if (&other == m_pPlayer || !diplomacy->HasMet(id, *world)) continue;
        const auto visibility = DiplomaticVisibilityTypes{diplomacy->GetVisibilityOn(id)};
        // External major slots may not have supplied an AI score table.
        const auto* partner = other.m_pkDiplomaticAi;
        const int score = partner && !partner->m_visibleScores.m_value.empty()
            ? partner->GetKnownDiplomaticScore(GetPlayerId(), visibility) : 0;
        if (diplomacy->HasDeclaredFriendship(id, *world)) {
            if (score <= best || world->GetDeclaredFriendshipTurn(m_pPlayer->GetID(), id) > expiry) {
                budget -= 2;
                continue;
            }
            --budget;
        } else if (diplomacy->at_war.at(id) ||
                   (other.GetDiplomacy() && other.GetDiplomacy()->HasDenounced(m_pPlayer->GetID()))) {
            ++budget;
            continue;
        } else if (score <= best) continue;

        best = score;
        m_bestPotentialFriend.m_value = PlayerTypes{id};
    }
    if (budget <= 0) m_bestPotentialFriend.m_value = PlayerTypes{-1};
}

// Linux XP2 RVA 0x2060b70
GameCore::AI::OffTurnProcessingStatus Diplomatic::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn.m_value) return OffTurnProcessingStatus::NOT_PROCESSED;
    if (!m_pPlayer->military_ai || !m_pPlayer->GetMilitaryAI().HasAnalyzedForces())
        return OffTurnProcessingStatus::PROCESSED_CONTINUE;
    if (!m_diploActionEvaluator.m_value.IsReady()) {
        auto& scores = m_diplomaticScores.m_value;
        const auto& base = m_baseDiploScores.m_value;
        const auto& game = *m_pPlayer->game;
        const auto* diplomacy = m_pPlayer->GetDiplomacy();
        if (!diplomacy || diplomacy->GetBlackboard().trackers.size() != 64)
            return OffTurnProcessingStatus::PROCESSED_CONTINUE;
        const auto& board = diplomacy->GetBlackboard();
        std::copy(base.begin(), base.end(), scores.begin());
        for (int id : game.GetAliveIDs()) {
            scores[id] += FixedPoint::FromRaw(board.GetDiplomaticModifier(id, -1));
            for (int access = 0; access < 5; ++access)
                m_visibleScores.m_value[access][id] = FixedPoint::FromRaw(board.GetDiplomaticModifier(id, access));
        }
        CalculateThreatAndTrust();
        for (auto& state : m_diplomaticStates.m_value) state.UpdateScore(this);
    }
    const auto result = shouldContinue();
    m_doneOffTurn.m_value = true;
    return result;
}

// Linux XP2 RVA 0x2060e10
void Diplomatic::CalculateThreatAndTrust() {
    const auto& game = *m_pPlayer->game;
    const auto* diplomacy = m_pPlayer->GetDiplomacy();
    const auto* world = DiplomaticRelationsFor(*m_pPlayer);
    const auto* stats = m_pPlayer->GetStats();
    const int ownStrength = stats ? stats->GetMilitaryStrength(-1, true) : 0;
    m_numMajorsMet.m_value = 0;
    auto& threats = m_playerThreats.m_value;
    auto& major = m_playerMajorThreats.m_value;
    std::fill(threats.begin(), threats.end(), FixedPoint{});
    std::fill(major.begin(), major.end(), false);
    for (int id : game.GetAliveMajors()) {
        if (id != m_pPlayer->GetID() && (!world || !diplomacy || !diplomacy->HasMet(id, *world))) continue;
        ++m_numMajorsMet.m_value;
        const auto& other = game.players.at(id);
        auto& threat = threats[id];
        if (!m_pPlayer->external_targets) throw std::logic_error("missing diplomatic threat knowledge");
        const auto& knowledge = m_pPlayer->GetTargets().GetKnowledgeBase();
        const auto progress = knowledge.GetPlayerKnowledge(PlayerTypes{id}).VictoryProgress();
        const FixedPoint threshold{0.4f};
        if (threshold < progress) {
            auto excess = FixedPoint::FromRaw(progress.raw - threshold.raw);
            excess *= FixedPoint{100};
            threat += excess;
        }
        if (game.victory && diplomacy && world && diplomacy->GetAllianceLevelWithPlayer(id, *world) <= 2 &&
            game.victory->GetWinningTeam() == -1) {
            for (const auto& victory : Definitions::GetVictoryDefinitions()) {
                const int type = victory->GetCollectionIndex();
                if (!game.victory->IsVictoryEnabled(type)) continue;
                const int critical = victory->GetCriticalPercentage();
                int current, total;
                (void)game.victory->GetVictoryProgress(game.GetTeam(id), type, current, total);
                if (critical < 100 && int(unsigned(critical) * total) <= int(100u * current)) major[id] = true;
            }
        }
        const auto addStrength = [&](int strength, float weight) {
            const int difference = int(unsigned(strength) - unsigned(ownStrength));
            if (difference > 100) threat += FixedPoint{float(difference) * weight};
        };
        if (const auto* otherStats = other.GetStats()) addStrength(otherStats->GetMilitaryStrength(-1, true), 0.05f);
        addStrength(m_pPlayer->GetMilitaryAI().GetRegionalStrengthOf(PlayerTypes{id}), 0.2f);
    }
}

// Linux XP2 RVA 0x20612d0
bool Diplomatic::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (contract == nullptr || !contract->Validate(*this)) return false;
    Research::contracts(m_managedContracts).push_back(contract);
    return true;
}

// Linux XP2 RVA 0x2061330
void Diplomatic::OnHasMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2) {
    const auto* other = m_pPlayer == player1 ? player2 : m_pPlayer == player2 ? player1 : nullptr;
    if (!other || !m_pPlayer) return;
    auto& states = m_diplomaticStates.m_value;
    const int index = other->GetID();
    if (static_cast<unsigned>(index) >= states.size() || states[index].IsValid()) return;
    const auto& config = m_pPlayer->game->config;
    if (other->GetLevel(config) != Simulation::Initialization::barbarian && !other->IsFreeCities(config)) {
        auto& handler = m_diploActionEvaluator.m_value[index];
        handler.Initialize(GetPlayerId(), PlayerTypes{index});
        handler.Execute(0);
    }
    states[index].Activate(true);
}

// Linux XP2 RVA 0x2061510
void Diplomatic::ReinitializeStates(const GameCore::Player::Instance * revivedPlayer) {
    auto* owner = m_pPlayer;
    const auto* diplomacy = owner->GetDiplomacy();
    const auto* world = DiplomaticRelationsFor(*owner);
    if (!diplomacy || !world) return;
    auto& game = *owner->game;
    const auto restore = [&](int id) {
        const PlayerTypes opponent{id};
        m_diploActionEvaluator.edit()[id].Initialize(GetPlayerId(), opponent);
        auto& state = m_diplomaticStates.edit()[id];
        state.Initialize(GetPlayerId(), opponent, false);
        state.Activate(true);
    };
    if (owner != revivedPlayer) {
        if (owner->GetLevel(game.config) != Simulation::Initialization::barbarian &&
            diplomacy->HasMet(revivedPlayer->GetID(), *world))
            restore(revivedPlayer->GetID());
        return;
    }

    // Declarations dispatch synchronously and may rebuild the manager's lists.
    const auto alive = game.GetAliveIDs();
    for (int id : alive) {
        if (game.players.at(id).GetLevel(game.config) == Simulation::Initialization::barbarian ||
            !diplomacy->HasMet(id, *world)) continue;
        restore(id);
        if (!diplomacy->HasPermanentAlliance(id, *world)) continue;
        const auto candidates = game.GetAliveIDs();
        for (int enemy : candidates) {
            if (game.players.at(enemy).GetLevel(game.config) == Simulation::Initialization::barbarian ||
                !world->IsAtWar(id, enemy)) continue;
            auto* state = game.player_lifecycle.diplomacy;
            if (!state) throw std::logic_error("revival war requires diplomatic services");
            owner->EditDiplomacy()->IndividualDeclareWarOn(enemy, world->GetWarType(id, enemy),
                                                           true, false, state->proposals.world);
            if (m_pPlayer != owner) return;
        }
    }
}

// Linux XP2 RVA 0x20617f0
std::vector<std::pair<FixedPointT<8>, Localization::String>> Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x20617f0: push   rbp
    0x20617f1: push   r15
    0x20617f3: push   r14
    0x20617f5: push   r13
    0x20617f7: push   r12
    0x20617f9: push   rbx
    0x20617fa: sub    rsp,0x158
    0x2061801: mov    r14d,edx
    0x2061804: mov    rbp,rsi
    0x2061807: mov    r15,rdi
    0x206180a: xorps  xmm0,xmm0
    0x206180d: movups XMMWORD PTR [r15],xmm0
    0x2061811: mov    QWORD PTR [r15+0x10],0x0
    0x2061819: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2061820: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2061825: test   al,al
    0x2061827: jne    2061bd2
    0x206182d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2061832: mov    rdi,rax
    0x2061835: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x206183a: mov    rdi,rax
    0x206183d: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2061842: mov    rbx,rax
    0x2061845: mov    rsi,QWORD PTR [rbp+0xa0]
    0x206184c: lea    rdi,[rsp+0xc0]
    0x2061854: call   1f24290 <GameEffects::MakeObject(GameCore::Player::Instance const*)@plt>
    0x2061859: lea    rdi,[rsp+0x10]
    0x206185e: lea    rdx,[rsp+0xc0]
    0x2061866: mov    rsi,rbx
    0x2061869: call   1e0d070 <GameEffects::ModifierSystem::GetModifiersOwnedBy(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x206186e: lea    rdi,[rsp+0xc0]
    0x2061876: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x206187b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2061880: mov    rsi,QWORD PTR [rsp+0x18]
    0x2061885: mov    rdx,rbp
    0x2061888: call   2061ce0 <std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier>*> std::__1::remove_if<std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier>*>, GameCore::AI::Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes) const::$_1>(std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier>*>, std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier>*>, GameCore::AI::Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes) const::$_1)>
    0x206188d: mov    rdx,QWORD PTR [rsp+0x18]
    0x2061892: lea    rdi,[rsp+0x10]
    0x2061897: mov    rsi,rax
    0x206189a: call   1f24ed0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::erase(std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier> const*>, std::__1::__wrap_iter<std::__1::shared_ptr<GameEffects::IModifier> const*>)@plt>
    0x206189f: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x20618a4: mov    rdi,rax
    0x20618a7: mov    esi,r14d
    0x20618aa: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x20618af: lea    rdi,[rsp+0x30]
    0x20618b4: mov    rsi,rax
    0x20618b7: call   1f24290 <GameEffects::MakeObject(GameCore::Player::Instance const*)@plt>
    0x20618bc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20618c1: mov    rdi,rax
    0x20618c4: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20618c9: mov    rdi,rax
    0x20618cc: call   1f17950 <GameEffects::Instance::GetMetaDataProvider()@plt>
    0x20618d1: mov    r12,rax
    0x20618d4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20618d9: mov    rdi,rax
    0x20618dc: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20618e1: mov    rdi,rax
    0x20618e4: call   1f31a60 <GameEffects::Instance::GetTextProvider()@plt>
    0x20618e9: mov    QWORD PTR [rsp+0x28],rax
    0x20618ee: mov    rsi,QWORD PTR [rsp+0x18]
    0x20618f3: sub    rsi,QWORD PTR [rsp+0x10]
    0x20618f8: sar    rsi,0x4
    0x20618fc: mov    rdi,r15
    0x20618ff: call   1ec5230 <std::__1::vector<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::reserve(unsigned long)@plt>
    0x2061904: mov    QWORD PTR [rsp],r15
    0x2061908: mov    rbx,QWORD PTR [rsp+0x10]
    0x206190d: mov    rbp,QWORD PTR [rsp+0x18]
    0x2061912: cmp    rbx,rbp
    0x2061915: je     2061bba
    0x206191b: lea    r13,[rsp+0x98]
    0x2061923: lea    r15,[rsp+0xa0]
    0x206192b: mov    QWORD PTR [rsp+0x8],rbp
    0x2061930: xor    esi,esi
    0x2061932: mov    rdi,r13
    0x2061935: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x206193a: xorps  xmm0,xmm0
    0x206193d: movaps XMMWORD PTR [rsp+0xa0],xmm0
    0x2061945: mov    QWORD PTR [rsp+0xb0],0x0
    0x2061951: lea    r14,[rip+0xda26e8]        # 2e04040 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4a0>
    0x2061958: mov    rdi,r14
    0x206195b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2061960: mov    rdi,r15
    0x2061963: mov    rsi,r14
    0x2061966: mov    rdx,rax
    0x2061969: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x206196e: mov    rdi,r12
    0x2061971: mov    rsi,rbx
    0x2061974: mov    rdx,r15
    0x2061977: lea    rcx,[rsp+0x30]
    0x206197c: mov    r8,r13
    0x206197f: call   1f1f070 <GameEffects::MetaDataProvider::GetValue(std::__1::shared_ptr<GameEffects::IModifier>&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&, FixedPointT<8u>&)@plt>
    0x2061984: test   al,al
    0x2061986: je     2061ba5
    0x206198c: mov    rdi,r13
    0x206198f: call   1f62260 <FixedPointT<8u>::IsZero() const@plt>
    0x2061994: test   al,al
    0x2061996: jne    2061ba5
    0x206199c: xorps  xmm0,xmm0
    0x206199f: movaps XMMWORD PTR [rsp+0x60],xmm0
    0x20619a4: mov    QWORD PTR [rsp+0x70],0x0
    0x20619ad: lea    rbp,[rip+0xda269c]        # 2e04050 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4b0>
    0x20619b4: mov    rdi,rbp
    0x20619b7: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20619bc: lea    rdi,[rsp+0x60]
    0x20619c1: mov    rsi,rbp
    0x20619c4: mov    rdx,rax
    0x20619c7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20619cc: mov    rdi,QWORD PTR [rbx]
    0x20619cf: mov    rax,QWORD PTR [rdi]
    0x20619d2: call   QWORD PTR [rax+0x20]
    0x20619d5: lea    rbp,[rsp+0x140]
    0x20619dd: mov    rdi,QWORD PTR [rax]
    0x20619e0: mov    rax,QWORD PTR [rdi]
    0x20619e3: call   QWORD PTR [rax+0x10]
    0x20619e6: mov    rdi,rbp
    0x20619e9: mov    rsi,rax
    0x20619ec: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x20619f1: lea    rdi,[rsp+0x80]
    0x20619f9: mov    rsi,QWORD PTR [rsp+0x28]
    0x20619fe: mov    rdx,rbp
    0x2061a01: lea    rcx,[rsp+0x60]
    0x2061a06: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x2061a0b: mov    rdi,rbp
    0x2061a0e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061a13: movzx  eax,BYTE PTR [rsp+0x80]
    0x2061a1b: test   al,0x1
    0x2061a1d: je     2061a29
    0x2061a1f: mov    rax,QWORD PTR [rsp+0x88]
    0x2061a27: jmp    2061a2e
    0x2061a29: shr    al,1
    0x2061a2b: movzx  eax,al
    0x2061a2e: lea    rcx,[rsp+0x50]
    0x2061a33: lea    rbp,[rsp+0x40]
    0x2061a38: test   rax,rax
    0x2061a3b: je     2061af9
    0x2061a41: mov    rax,QWORD PTR [rbx]
    0x2061a44: mov    QWORD PTR [rsp+0x50],rax
    0x2061a49: mov    rax,QWORD PTR [rbx+0x8]
    0x2061a4d: mov    QWORD PTR [rsp+0x58],rax
    0x2061a52: test   rax,rax
    0x2061a55: je     2061a60
    0x2061a57: lock add QWORD PTR [rax+0x8],0x1
    0x2061a60: mov    rax,QWORD PTR [rsp+0x30]
    0x2061a65: mov    QWORD PTR [rsp+0x40],rax
    0x2061a6a: mov    rax,QWORD PTR [rsp+0x38]
    0x2061a6f: mov    QWORD PTR [rsp+0x48],rax
    0x2061a74: test   rax,rax
    0x2061a77: je     2061a82
    0x2061a79: lock add QWORD PTR [rax+0x8],0x1
    0x2061a82: lea    rdi,[rsp+0xc0]
    0x2061a8a: mov    rsi,QWORD PTR [rsp+0x28]
    0x2061a8f: mov    r14,rcx
    0x2061a92: mov    rdx,r14
    0x2061a95: lea    rcx,[rsp+0x80]
    0x2061a9d: mov    r8,rbp
    0x2061aa0: call   1fb28b0 <GameEffects::TextProvider::GetText(std::__1::shared_ptr<GameEffects::IModifier>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2061aa5: mov    rdi,rbp
    0x2061aa8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061aad: mov    rdi,r14
    0x2061ab0: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2061ab5: mov    rdi,QWORD PTR [rsp]
    0x2061ab9: mov    r14,QWORD PTR [rdi+0x8]
    0x2061abd: cmp    r14,QWORD PTR [rdi+0x10]
    0x2061ac1: jae    2061b48
    0x2061ac7: mov    rdi,r14
    0x2061aca: mov    rsi,r13
    0x2061acd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2061ad2: mov    rbp,QWORD PTR [rsp+0x8]
    0x2061ad7: add    r14,0x8
    0x2061adb: mov    rdi,r14
    0x2061ade: lea    rsi,[rsp+0xc0]
    0x2061ae6: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2061aeb: mov    rax,QWORD PTR [rsp]
    0x2061aef: add    QWORD PTR [rax+0x8],0x88
    0x2061af7: jmp    2061b5d
    0x2061af9: lea    rdi,[rsp+0xc0]
    0x2061b01: lea    rsi,[rip+0xda254f]        # 2e04057 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4b7>
    0x2061b08: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2061b0d: mov    rdi,QWORD PTR [rsp]
    0x2061b11: mov    rbp,QWORD PTR [rdi+0x8]
    0x2061b15: cmp    rbp,QWORD PTR [rdi+0x10]
    0x2061b19: jae    2061b6c
    0x2061b1b: mov    rdi,rbp
    0x2061b1e: mov    rsi,r13
    0x2061b21: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2061b26: add    rbp,0x8
    0x2061b2a: mov    rdi,rbp
    0x2061b2d: lea    rsi,[rsp+0xc0]
    0x2061b35: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2061b3a: mov    rax,QWORD PTR [rsp]
    0x2061b3e: add    QWORD PTR [rax+0x8],0x88
    0x2061b46: jmp    2061b7c
    0x2061b48: mov    rsi,r13
    0x2061b4b: lea    rdx,[rsp+0xc0]
    0x2061b53: call   1e560b0 <void std::__1::vector<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::__emplace_back_slow_path<FixedPointT<8u>&, Localization::String&>(FixedPointT<8u>&, Localization::String&)@plt>
    0x2061b58: mov    rbp,QWORD PTR [rsp+0x8]
    0x2061b5d: lea    rdi,[rsp+0xc0]
    0x2061b65: call   1e2f960 <Localization::String::~String()@plt>
    0x2061b6a: jmp    2061b8e
    0x2061b6c: mov    rsi,r13
    0x2061b6f: lea    rdx,[rsp+0xc0]
    0x2061b77: call   1e560b0 <void std::__1::vector<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::__emplace_back_slow_path<FixedPointT<8u>&, Localization::String&>(FixedPointT<8u>&, Localization::String&)@plt>
    0x2061b7c: lea    rdi,[rsp+0xc0]
    0x2061b84: call   1e2f960 <Localization::String::~String()@plt>
    0x2061b89: mov    rbp,QWORD PTR [rsp+0x8]
    0x2061b8e: lea    rdi,[rsp+0x80]
    0x2061b96: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061b9b: lea    rdi,[rsp+0x60]
    0x2061ba0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061ba5: mov    rdi,r15
    0x2061ba8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061bad: add    rbx,0x10
    0x2061bb1: cmp    rbp,rbx
    0x2061bb4: jne    2061930
    0x2061bba: lea    rdi,[rsp+0x30]
    0x2061bbf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061bc4: lea    rdi,[rsp+0x10]
    0x2061bc9: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x2061bce: mov    r15,QWORD PTR [rsp]
    0x2061bd2: mov    rax,r15
    0x2061bd5: add    rsp,0x158
    0x2061bdc: pop    rbx
    0x2061bdd: pop    r12
    0x2061bdf: pop    r13
    0x2061be1: pop    r14
    0x2061be3: pop    r15
    0x2061be5: pop    rbp
    0x2061be6: ret
    0x2061be7: mov    rbx,rax
    0x2061bea: jmp    2061cc2
    0x2061bef: mov    rbx,rax
    0x2061bf2: jmp    2061cc2
    0x2061bf7: mov    rbx,rax
    0x2061bfa: jmp    2061cc2
    0x2061bff: mov    rbx,rax
    0x2061c02: lea    rdi,[rsp+0xc0]
    0x2061c0a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061c0f: jmp    2061ccc
    0x2061c14: jmp    2061c28
    0x2061c16: mov    rbx,rax
    0x2061c19: jmp    2061cb8
    0x2061c1e: mov    rbx,rax
    0x2061c21: jmp    2061cc2
    0x2061c26: jmp    2061c28
    0x2061c28: mov    rbx,rax
    0x2061c2b: jmp    2061ccc
    0x2061c30: mov    rbx,rax
    0x2061c33: jmp    2061cb8
    0x2061c38: mov    rbx,rax
    0x2061c3b: jmp    2061c68
    0x2061c3d: jmp    2061c58
    0x2061c3f: mov    rbx,rax
    0x2061c42: lea    rdi,[rsp+0x40]
    0x2061c47: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061c4c: lea    rdi,[rsp+0x50]
    0x2061c51: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2061c56: jmp    2061c68
    0x2061c58: mov    rbx,rax
    0x2061c5b: lea    rdi,[rsp+0xc0]
    0x2061c63: call   1e2f960 <Localization::String::~String()@plt>
    0x2061c68: lea    rdi,[rsp+0x80]
    0x2061c70: jmp    2061c7d
    0x2061c72: mov    rbx,rax
    0x2061c75: lea    rdi,[rsp+0x140]
    0x2061c7d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061c82: jmp    2061c89
    0x2061c84: jmp    2061c99
    0x2061c86: mov    rbx,rax
    0x2061c89: mov    r15,QWORD PTR [rsp]
    0x2061c8d: lea    rdi,[rsp+0x60]
    0x2061c92: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061c97: jmp    2061ca0
    0x2061c99: mov    rbx,rax
    0x2061c9c: mov    r15,QWORD PTR [rsp]
    0x2061ca0: lea    rdi,[rsp+0xa0]
    0x2061ca8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2061cad: jmp    2061cb8
    0x2061caf: jmp    2061cb1
    0x2061cb1: mov    rbx,rax
    0x2061cb4: mov    r15,QWORD PTR [rsp]
    0x2061cb8: lea    rdi,[rsp+0x30]
    0x2061cbd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2061cc2: lea    rdi,[rsp+0x10]
    0x2061cc7: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x2061ccc: mov    rdi,r15
    0x2061ccf: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2061cd4: mov    rdi,rbx
    0x2061cd7: call   1f76d40 <_Unwind_Resume@plt>
    */
    std::vector<std::pair<FixedPoint, Localization::String>> result;
    const auto& game = *m_pPlayer->game;
    if (m_pPlayer->GetLevel(game.config) == Simulation::Initialization::barbarian) return result;
    auto* active = Context::Globals::GetGame();
    auto* effects = active ? active->effects : nullptr;
    auto* objects = effects && effects->units() ? effects->units()->objects : nullptr;
    if (!objects || !m_modTagQuery) return result;
    auto modifiers = effects->GetModifierSystem().GetModifiersOwnedBy(objects->MakeObject(m_pPlayer));
    // Linux XP2 RVA 0x2069880
    std::erase_if(modifiers, [this](const auto& modifier) {
        m_modTagQuery->Bind(1, int(modifier->GetDefinition()->GetTypeId()));
        bool remove = true;
        while (m_modTagQuery->Step()) remove = false;
        m_modTagQuery->Reset();
        return remove;
    });
    auto subject = objects->MakeObject(game.GetPlayer(int(player)));
    auto& metadata = effects->GetMetaDataProvider();
    auto& text = effects->GetTextProvider();
    result.reserve(modifiers.size());
    for (auto& modifier : modifiers) {
        FixedPoint value{};
        GameEffects::ModifierReference reference = modifier;
        if (!metadata.GetValue(reference, "DiplomaticValue", subject, value) || value.IsZero()) continue;
        const auto key = text.GetTextKeyByContext(modifier->GetDefinition()->GetId(), "Sample");
        result.emplace_back(value, key.empty() ? Localization::Lookup("LOC_TOOLTIP_DIPLOMACY_UNKNOWN_REASON")
                                               : text.GetText(reference, key, subject));
    }
    return result;
}

// Linux XP2 RVA 0x2061e30
void Diplomatic::GoToWarWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second, GameCore::WarTypes war, bool bIsJointWar) {
    const auto* other = m_pPlayer == first ? second : m_pPlayer == second ? first : nullptr;
    if (!other) return;
    const auto enemy = other->GetID();
    m_diplomaticStates.m_value[enemy].Trigger(DiplomaticTriggers{0});
    if (!m_pPlayer->military_ai || !m_pPlayer->GetMilitaryAI().boundTo(*m_pPlayer)) return;
    m_pPlayer->GetMilitaryAI().EndNonwarOperations();
    m_pPlayer->GetMilitaryAI().PrepareForWarWith(PlayerTypes{enemy}, false);
}

// Linux XP2 RVA 0x2061ef0
void Diplomatic::MakePeaceWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second) {
    const auto* other = m_pPlayer == first ? second : m_pPlayer == second ? first : nullptr;
    if (!other) return;
    const auto enemy = other->GetID();
    m_diplomaticStates.m_value[enemy].Trigger(DiplomaticTriggers{1});
    if (!m_pPlayer->military_ai || !m_pPlayer->GetMilitaryAI().boundTo(*m_pPlayer)) return;
    m_pPlayer->GetMilitaryAI().EndOperationsAgainst(PlayerTypes{enemy});
}

// Linux XP2 RVA 0x2061fb0
void Diplomatic::OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance &) {
    const auto self = GetPlayerId();
    if (self == a || self == b) AdjustTrustValue(self == a ? b : a, 2);
}

// Linux XP2 RVA 0x2062020
void Diplomatic::OnDealReneged(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Item::Instance &) {
    if (GetPlayerId() == b) AdjustTrustValue(a, -10);
}

// Linux XP2 RVA 0x2062070
void Diplomatic::OnDenounce(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    const auto* other = m_pPlayer == first ? second : m_pPlayer == second ? first : nullptr;
    if (other) m_diplomaticStates.m_value[other->GetID()].Trigger(DiplomaticTriggers{2});
}

// Linux XP2 RVA 0x20620f0
void Diplomatic::OnDenounceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    const auto* other = m_pPlayer == first ? second : m_pPlayer == second ? first : nullptr;
    if (other) m_diplomaticStates.m_value[other->GetID()].Trigger(DiplomaticTriggers{3});
}

// Linux XP2 RVA 0x2062170
void Diplomatic::OnDeclaredFriend(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    const auto* other = m_pPlayer == first ? second : m_pPlayer == second ? first : nullptr;
    if (other) m_diplomaticStates.edit()[other->GetID()].Trigger(DiplomaticTriggers{4});
    if (other && m_pPlayer->military_ai)
        m_pPlayer->GetMilitaryAI().EndOperationsAgainst(PlayerTypes{other->GetID()});
}

// Linux XP2 RVA 0x2062230
void Diplomatic::OnDeclaredFriendEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    const auto* other = m_pPlayer == first ? second : m_pPlayer == second ? first : nullptr;
    if (other) m_diplomaticStates.edit()[other->GetID()].Trigger(DiplomaticTriggers{5});
}

// Linux XP2 RVA 0x20622b0
void Diplomatic::OnAlliance(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, unsigned int) {
    const auto* other = m_pPlayer == first ? second : m_pPlayer == second ? first : nullptr;
    if (other) m_diplomaticStates.edit()[other->GetID()].Trigger(DiplomaticTriggers{6});
}

// Linux XP2 RVA 0x2062330
void Diplomatic::OnAllianceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, unsigned int) {
    if (first && second && first->game && first->GetDiplomacy()) {
        const auto* world = DiplomaticRelationsFor(*first);
        if (world && first->GetDiplomacy()->HasPermanentAlliance(second->GetID(), *world)) return;
    }
    const auto* other = m_pPlayer == first ? second : m_pPlayer == second ? first : nullptr;
    if (other) m_diplomaticStates.edit()[other->GetID()].Trigger(DiplomaticTriggers{7});
}

// Linux XP2 RVA 0x20623f0
void Diplomatic::OnChangedDiplomaticState(GameCore::PlayerTypes opponent, int oldState, int newState) {
    if (opponent != PlayerTypes{-1} && newState >= 0)
        m_diploActionEvaluator.edit()[int(opponent)].Execute(0);
    Reporting::Event::Send(
        Reporting::Event::Type{0xeaa9d373u, 0x8654469fu},
        Reporting::Value{0xd6fcf3e4u, m_pPlayer->GetID()},
        Reporting::Value{0xa1fbc372u, static_cast<int>(opponent)},
        Reporting::Value{0x15808e44u, oldState != newState});
}

// Linux XP2 RVA 0x2062500
void Diplomatic::OnPlayerIntroduced(const Player::Instance*, PlayerIntroductionTypes) {}

// XP2 pending 0x2062510
void Diplomatic::OnEmergencyAllianceOffered(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    /* XP2 assembly
    0x2062510: push   rbp
    0x2062511: push   r15
    0x2062513: push   r14
    0x2062515: push   r13
    0x2062517: push   r12
    0x2062519: push   rbx
    0x206251a: sub    rsp,0x28
    0x206251e: mov    ebx,ecx
    0x2062520: mov    r14d,edx
    0x2062523: mov    r12d,esi
    0x2062526: mov    rbp,rdi
    0x2062529: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x206252e: mov    rdi,rax
    0x2062531: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2062536: cmp    eax,ebx
    0x2062538: jne    206265b
    0x206253e: call   1e68cd0 <GameCore::Emergency::Manager::Edit()@plt>
    0x2062543: mov    rbx,rax
    0x2062546: mov    rdi,QWORD PTR [rbp+0xa0]
    0x206254d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2062552: test   al,al
    0x2062554: jne    206265b
    0x206255a: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2062561: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062566: cmp    eax,r12d
    0x2062569: je     206265b
    0x206256f: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2062576: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x206257b: lea    rdi,[rsp+0x10]
    0x2062580: mov    rsi,rax
    0x2062583: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2062588: mov    rdi,rbx
    0x206258b: mov    esi,r12d
    0x206258e: mov    edx,r14d
    0x2062591: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x2062596: mov    r15,rax
    0x2062599: test   r15,r15
    0x206259c: je     206265b
    0x20625a2: xor    esi,esi
    0x20625a4: mov    rdi,r15
    0x20625a7: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x20625ac: mov    rbx,rax
    0x20625af: mov    rdi,r15
    0x20625b2: call   1f9b560 <GameCore::Emergency::Instance::GetDataEnd() const@plt>
    0x20625b7: cmp    rbx,rax
    0x20625ba: je     2062605
    0x20625bc: mov    edi,DWORD PTR [rbx]
    0x20625be: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x20625c3: mov    rbx,rax
    0x20625c6: test   rbx,rbx
    0x20625c9: je     2062605
    0x20625cb: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20625d2: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x20625d7: mov    rdi,rax
    0x20625da: call   1e5b400 <GameCore::AI::Targets::EditKnowledgeBase()@plt>
    0x20625df: mov    r13,rax
    0x20625e2: mov    rdi,rbx
    0x20625e5: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20625ea: lea    rbx,[rsp+0x20]
    0x20625ef: mov    rdi,rbx
    0x20625f2: mov    rsi,rax
    0x20625f5: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x20625fa: mov    rdi,r13
    0x20625fd: mov    rsi,rbx
    0x2062600: call   1f39b70 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)@plt>
    0x2062605: mov    BYTE PTR [rsp+0xf],0x0
    0x206260a: lea    rbx,[rsp+0x18]
    0x206260f: lea    rsi,[rsp+0x10]
    0x2062614: mov    rdi,rbx
    0x2062617: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206261c: mov    rdi,r15
    0x206261f: call   1f4fda0 <GameCore::Emergency::Instance::GetTurnsRemaining() const@plt>
    0x2062624: mov    r9,QWORD PTR [rbp+0xa0]
    0x206262b: lea    r10,[rsp+0xf]
    0x2062630: lea    rbp,[rsp+0x20]
    0x2062635: mov    ecx,0x0
    0x206263a: mov    esi,r14d
    0x206263d: mov    rdi,rbp
    0x2062640: mov    rdx,rbx
    0x2062643: mov    r8d,eax
    0x2062646: push   r10
    0x2062648: push   r12
    0x206264a: call   1e08280 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)@plt>
    0x206264f: add    rsp,0x10
    0x2062653: mov    rdi,rbp
    0x2062656: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x206265b: add    rsp,0x28
    0x206265f: pop    rbx
    0x2062660: pop    r12
    0x2062662: pop    r13
    0x2062664: pop    r14
    0x2062666: pop    r15
    0x2062668: pop    rbp
    0x2062669: ret
    */
    ::xp2::unimplemented(0x2062510);
}

// XP2 pending 0x2062670
void Diplomatic::OnEmergencyAllianceStarted(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    /* XP2 assembly
    0x2062670: push   rbp
    0x2062671: push   r15
    0x2062673: push   r14
    0x2062675: push   r13
    0x2062677: push   r12
    0x2062679: push   rbx
    0x206267a: sub    rsp,0x28
    0x206267e: mov    ebx,edx
    0x2062680: mov    DWORD PTR [rsp+0xc],esi
    0x2062684: mov    QWORD PTR [rsp+0x10],rdi
    0x2062689: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x206268e: mov    rdi,rax
    0x2062691: mov    esi,ebx
    0x2062693: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x2062698: mov    r15,rax
    0x206269b: test   r15,r15
    0x206269e: je     206289c
    0x20626a4: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x20626a9: mov    rdi,rax
    0x20626ac: mov    esi,DWORD PTR [rsp+0xc]
    0x20626b0: mov    edx,ebx
    0x20626b2: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x20626b7: mov    rbx,rax
    0x20626ba: test   rbx,rbx
    0x20626bd: je     206289c
    0x20626c3: mov    rax,QWORD PTR [rsp+0x10]
    0x20626c8: mov    rdi,QWORD PTR [rax+0xa0]
    0x20626cf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20626d4: mov    rdi,rbx
    0x20626d7: mov    esi,eax
    0x20626d9: call   1e9d4f0 <GameCore::Emergency::Instance::ContainsPlayerID(GameCore::PlayerTypes) const@plt>
    0x20626de: test   al,al
    0x20626e0: je     206289c
    0x20626e6: mov    rdi,r15
    0x20626e9: call   1f95a50 <GameCore::Definition::EmergencyAlliance::IsWarOnTarget() const@plt>
    0x20626ee: test   al,al
    0x20626f0: je     20627dc
    0x20626f6: mov    rdi,rbx
    0x20626f9: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x20626fe: mov    ebp,eax
    0x2062700: mov    rax,QWORD PTR [rsp+0x10]
    0x2062705: mov    rdi,QWORD PTR [rax+0xa0]
    0x206270c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062711: cmp    ebp,eax
    0x2062713: je     20627dc
    0x2062719: xor    esi,esi
    0x206271b: mov    rdi,rbx
    0x206271e: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x2062723: test   rax,rax
    0x2062726: je     20627dc
    0x206272c: mov    edi,DWORD PTR [rax]
    0x206272e: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x2062733: mov    r12,rax
    0x2062736: test   r12,r12
    0x2062739: je     20627dc
    0x206273f: mov    rdi,r12
    0x2062742: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2062747: cmp    eax,DWORD PTR [rsp+0xc]
    0x206274b: jne    20627dc
    0x2062751: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2062756: mov    rbx,rax
    0x2062759: lea    rdi,[rip+0xda191c]        # 2e0407c <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4dc>
    0x2062760: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2062765: mov    rdi,rbx
    0x2062768: mov    esi,eax
    0x206276a: call   1e1dd60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::Find(unsigned int) const@plt>
    0x206276f: mov    rbx,rax
    0x2062772: test   rbx,rbx
    0x2062775: je     20627dc
    0x2062777: mov    rax,QWORD PTR [rsp+0x10]
    0x206277c: mov    rdi,QWORD PTR [rax+0xa0]
    0x2062783: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2062788: mov    r14,rax
    0x206278b: mov    rdi,rbx
    0x206278e: call   1f05b50 <GameCore::Definition::AiOperationType::GetValue() const@plt>
    0x2062793: mov    ebp,eax
    0x2062795: lea    rsi,[rip+0xf199e5]        # 2f7c181 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x911>
    0x206279c: lea    rdi,[rsp+0x18]
    0x20627a1: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x20627a6: mov    rdi,r12
    0x20627a9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20627ae: mov    rbx,rax
    0x20627b1: mov    rdi,r12
    0x20627b4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20627b9: lea    rdx,[rsp+0x18]
    0x20627be: mov    rdi,r14
    0x20627c1: mov    esi,ebp
    0x20627c3: mov    ecx,DWORD PTR [rsp+0xc]
    0x20627c7: mov    r8,rbx
    0x20627ca: mov    r9,rax
    0x20627cd: call   1ec1480 <GameCore::AI::Military::StartEmergencyOperation(unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x20627d2: lea    rdi,[rsp+0x18]
    0x20627d7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20627dc: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x20627e1: mov    rbx,rax
    0x20627e4: mov    rdi,r15
    0x20627e7: call   1e325c0 <GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const@plt>
    0x20627ec: mov    rdi,rbx
    0x20627ef: mov    esi,eax
    0x20627f1: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x20627f6: test   rax,rax
    0x20627f9: je     206289c
    0x20627ff: mov    rdi,rax
    0x2062802: call   1e9f720 <GameCore::Definition::EmergencyAlliance_XP2::GetScoreSources() const@plt>
    0x2062807: mov    rbp,rax
    0x206280a: mov    rdi,rbp
    0x206280d: call   1f0ebe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::begin() const@plt>
    0x2062812: mov    rbx,rax
    0x2062815: mov    rdi,rbp
    0x2062818: call   1eb4950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::end() const@plt>
    0x206281d: mov    r12,rax
    0x2062820: cmp    rbx,r12
    0x2062823: je     206289c
    0x2062825: lea    r15,[rsp+0x20]
    0x206282a: mov    r13,QWORD PTR [rsp+0x10]
    0x206282f: mov    r14d,DWORD PTR [rsp+0xc]
    0x2062834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2062840: mov    rdi,QWORD PTR [rbx]
    0x2062843: call   1f67e20 <GameCore::Definition::EmergencyScoreSource::IsFromGold() const@plt>
    0x2062848: test   al,al
    0x206284a: je     2062893
    0x206284c: mov    rax,QWORD PTR [rip+0x1aa70fd]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x2062853: mov    rbp,rax
    0x2062856: mov    edx,DWORD PTR [rbp+0x0]
    0x2062859: mov    ecx,0x1
    0x206285e: mov    rdi,r13
    0x2062861: mov    esi,r14d
    0x2062864: call   1fa7df0 <GameCore::AI::Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticPreference)@plt>
    0x2062869: mov    ebp,DWORD PTR [rbp+0x0]
    0x206286c: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2062871: mov    rdi,rax
    0x2062874: call   1f2ba40 <GameCore::Game::GlobalParameters::AI_TRADE_VALUE_FOR_AID() const@plt>
    0x2062879: mov    rdi,r15
    0x206287c: mov    esi,eax
    0x206287e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062883: mov    rdi,r13
    0x2062886: mov    esi,r14d
    0x2062889: mov    edx,ebp
    0x206288b: mov    rcx,r15
    0x206288e: call   1eb2330 <GameCore::AI::Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2062893: add    rbx,0x8
    0x2062897: cmp    r12,rbx
    0x206289a: jne    2062840
    0x206289c: add    rsp,0x28
    0x20628a0: pop    rbx
    0x20628a1: pop    r12
    0x20628a3: pop    r13
    0x20628a5: pop    r14
    0x20628a7: pop    r15
    0x20628a9: pop    rbp
    0x20628aa: ret
    0x20628ab: mov    rbx,rax
    0x20628ae: lea    rdi,[rsp+0x18]
    0x20628b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20628b8: mov    rdi,rbx
    0x20628bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2062670);
}

// Linux XP2 RVA 0x20628c0
void Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::AI::DiplomaticPreference preference) {
    const int i = static_cast<int>(opponent);
    const int j = static_cast<int>(action);
    switch (preference) {
    case DiplomaticPreference::FAVORED:
    case DiplomaticPreference::DISFAVORED: {
        auto& value = m_partnerActionPreference.edit()[i][j];
        value = static_cast<int>(static_cast<unsigned>(value) + static_cast<int>(preference));
        break;
    }
    case DiplomaticPreference::NEUTRAL: {
        const int previous = m_partnerActionPreference.m_value.at(i)[j];
        auto& value = m_partnerActionPreference.edit()[i][j];
        value = previous > 0 ? value - 1 : std::min(0, value + 1);
        break;
    }
    }
}

// Linux XP2 RVA 0x20629e0
void Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount) {
    if (action != DiplomaticActions{-1})
        m_partnerActionWorth.edit()[static_cast<int>(opponent)][static_cast<int>(action)] += amount;
}

// XP2 pending 0x2062a30
void Diplomatic::OnEmergencyAllianceEnded(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    /* XP2 assembly
    0x2062a30: push   rbp
    0x2062a31: push   r15
    0x2062a33: push   r14
    0x2062a35: push   r13
    0x2062a37: push   r12
    0x2062a39: push   rbx
    0x2062a3a: push   rax
    0x2062a3b: mov    ebp,edx
    0x2062a3d: mov    r15d,esi
    0x2062a40: mov    r14,rdi
    0x2062a43: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x2062a48: mov    rdi,rax
    0x2062a4b: mov    esi,ebp
    0x2062a4d: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x2062a52: mov    rbx,rax
    0x2062a55: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x2062a5a: mov    rdi,rax
    0x2062a5d: mov    esi,r15d
    0x2062a60: mov    edx,ebp
    0x2062a62: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x2062a67: mov    rbp,rax
    0x2062a6a: test   rbp,rbp
    0x2062a6d: je     2062b3b
    0x2062a73: mov    rdi,QWORD PTR [r14+0xa0]
    0x2062a7a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062a7f: mov    rdi,rbp
    0x2062a82: mov    esi,eax
    0x2062a84: call   1e9d4f0 <GameCore::Emergency::Instance::ContainsPlayerID(GameCore::PlayerTypes) const@plt>
    0x2062a89: test   al,al
    0x2062a8b: je     2062b3b
    0x2062a91: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x2062a96: mov    rbp,rax
    0x2062a99: mov    rdi,rbx
    0x2062a9c: call   1e325c0 <GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const@plt>
    0x2062aa1: mov    rdi,rbp
    0x2062aa4: mov    esi,eax
    0x2062aa6: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x2062aab: test   rax,rax
    0x2062aae: je     2062b3b
    0x2062ab4: mov    rdi,rax
    0x2062ab7: call   1e9f720 <GameCore::Definition::EmergencyAlliance_XP2::GetScoreSources() const@plt>
    0x2062abc: mov    rbp,rax
    0x2062abf: mov    rdi,rbp
    0x2062ac2: call   1f0ebe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::begin() const@plt>
    0x2062ac7: mov    rbx,rax
    0x2062aca: mov    rdi,rbp
    0x2062acd: call   1eb4950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::end() const@plt>
    0x2062ad2: mov    r13,rax
    0x2062ad5: cmp    rbx,r13
    0x2062ad8: je     2062b3b
    0x2062ada: mov    r12,rsp
    0x2062add: nop    DWORD PTR [rax]
    0x2062ae0: mov    rdi,QWORD PTR [rbx]
    0x2062ae3: call   1f67e20 <GameCore::Definition::EmergencyScoreSource::IsFromGold() const@plt>
    0x2062ae8: test   al,al
    0x2062aea: je     2062b32
    0x2062aec: mov    rax,QWORD PTR [rip+0x1aa6e5d]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x2062af3: mov    rbp,rax
    0x2062af6: mov    edx,DWORD PTR [rbp+0x0]
    0x2062af9: xor    ecx,ecx
    0x2062afb: mov    rdi,r14
    0x2062afe: mov    esi,r15d
    0x2062b01: call   1fa7df0 <GameCore::AI::Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticPreference)@plt>
    0x2062b06: mov    ebp,DWORD PTR [rbp+0x0]
    0x2062b09: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2062b0e: mov    rdi,rax
    0x2062b11: call   1f2ba40 <GameCore::Game::GlobalParameters::AI_TRADE_VALUE_FOR_AID() const@plt>
    0x2062b16: neg    eax
    0x2062b18: mov    rdi,r12
    0x2062b1b: mov    esi,eax
    0x2062b1d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062b22: mov    rdi,r14
    0x2062b25: mov    esi,r15d
    0x2062b28: mov    edx,ebp
    0x2062b2a: mov    rcx,r12
    0x2062b2d: call   1eb2330 <GameCore::AI::Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2062b32: add    rbx,0x8
    0x2062b36: cmp    r13,rbx
    0x2062b39: jne    2062ae0
    0x2062b3b: add    rsp,0x8
    0x2062b3f: pop    rbx
    0x2062b40: pop    r12
    0x2062b42: pop    r13
    0x2062b44: pop    r14
    0x2062b46: pop    r15
    0x2062b48: pop    rbp
    0x2062b49: ret
    */
    ::xp2::unimplemented(0x2062a30);
}

// Linux XP2 RVA 0x2062b50
const char * Diplomatic::GetDiplomaticState(GameCore::PlayerTypes player) const {
    return m_diplomaticStates.m_value[static_cast<int>(player)].GetStateName();
}

// Linux XP2 RVA 0x2062b70
int Diplomatic::GetDiplomaticStateIndex(GameCore::PlayerTypes player) const {
    return m_diplomaticStates.m_value[static_cast<int>(player)].GetStateIndex();
}

// Linux XP2 RVA 0x2062b90
void Diplomatic::AdjustBaseDiplomacy(GameCore::PlayerTypes player, int amount) {
    m_baseDiploScores.m_value[int(player)] += FixedPoint{amount};
    AdjustDiplomaticScore(FixedPoint{amount}, player, DiplomaticVisibilityTypes{5});
}

// Linux XP2 RVA 0x2062c10
void Diplomatic::AdjustDiplomaticScore(GameCore::FixedPoint adjustment, GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes visibility) {
    m_diplomaticScores.m_value[int(player)] += adjustment;
    for (int i = int(visibility); i <= 4; ++i)
        m_visibleScores.m_value[i][int(player)] += adjustment;
}

// Linux XP2 RVA 0x2062ca0
GameCore::PlayerTypes Diplomatic::GetPlayerId() const {
    return PlayerTypes{m_pPlayer->GetID()};
}

// XP2 pending 0x2062cb0
bool Diplomatic::WillUseNukesAgainst(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2062cb0: push   rbp
    0x2062cb1: push   r14
    0x2062cb3: push   rbx
    0x2062cb4: sub    rsp,0x10
    0x2062cb8: mov    r14d,esi
    0x2062cbb: mov    rbx,rdi
    0x2062cbe: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2062cc5: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2062cca: mov    rdi,rax
    0x2062ccd: mov    esi,r14d
    0x2062cd0: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2062cd5: test   al,al
    0x2062cd7: je     2062d0a
    0x2062cd9: mov    rbp,QWORD PTR [rip+0x1aa79d8]        # 3b0a6b8 <GameCore::AI::INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON-0xf6308>
    0x2062ce0: mov    esi,DWORD PTR [rbp+0x0]
    0x2062ce3: mov    rdi,rbx
    0x2062ce6: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x2062ceb: test   eax,eax
    0x2062ced: jne    2062cfd
    0x2062cef: mov    edx,DWORD PTR [rbp+0x0]
    0x2062cf2: mov    rdi,rbx
    0x2062cf5: mov    esi,r14d
    0x2062cf8: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x2062cfd: mov    bpl,0x1
    0x2062d00: cmp    eax,0x1
    0x2062d03: je     2062d0c
    0x2062d05: cmp    eax,0xffffffff
    0x2062d08: jne    2062d17
    0x2062d0a: xor    ebp,ebp
    0x2062d0c: mov    eax,ebp
    0x2062d0e: add    rsp,0x10
    0x2062d12: pop    rbx
    0x2062d13: pop    r14
    0x2062d15: pop    rbp
    0x2062d16: ret
    0x2062d17: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2062d1e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2062d23: mov    rdi,rax
    0x2062d26: mov    esi,r14d
    0x2062d29: call   1f8aa10 <GameCore::Player::Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes) const@plt>
    0x2062d2e: test   eax,eax
    0x2062d30: jg     2062d0c
    0x2062d32: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2062d39: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2062d3e: mov    rdi,rax
    0x2062d41: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2062d46: mov    rdi,rax
    0x2062d49: mov    esi,r14d
    0x2062d4c: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x2062d51: lea    rbx,[rsp+0x8]
    0x2062d56: mov    rdi,rbx
    0x2062d59: mov    rsi,rax
    0x2062d5c: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x2062d61: mov    rbp,rsp
    0x2062d64: xor    esi,esi
    0x2062d66: mov    rdi,rbp
    0x2062d69: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062d6e: mov    rdi,rbx
    0x2062d71: mov    rsi,rbp
    0x2062d74: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2062d79: mov    ebp,eax
    0x2062d7b: jmp    2062d0c
    */
    ::xp2::unimplemented(0x2062cb0);
}

// Linux XP2 RVA 0x2062d80
void Diplomatic::MakePromise(GameCore::PlayerTypes toPlayer, GameCore::PromiseTypes promise) {
    const auto* map = m_pPlayer->game ? m_pPlayer->game->map : nullptr;
    switch (static_cast<std::uint32_t>(promise)) {
    case 0xfadf5055u: {
        const auto minDistance = Context::Globals::GetParameters()->CITY_MIN_DISTANCE_FOR_INCURSION();
        const auto* units = m_pPlayer->GetUnits();
        if (!units || !map) return;
        const auto& defs = Definitions::GetUnitDefinitions();
        for (const auto& unit : units->GetList().Native()) {
            const auto* def = defs.At(unit.GetType());
            if (!def || !def->IsFoundCity()) continue;
            auto* tree = m_pPlayer->GetBehaviorTreeManager().FindById(unit.GetAiController());
            if (!tree || !tree->GetOperation()) continue;
            const PlotCoord target = tree->GetOperation()->GetTargetPoint();
            if (!target.IsValid()) continue;
            for (const auto& city : m_pPlayer->GetTargets().GetKnowledgeBase().GetKnownCities()) {
                if (city.GetOwner() == toPlayer && map->GetPlotDistance(city.GetLocation(), target) <= minDistance)
                    tree->MarkForDestroy();
            }
        }
        break;
    }
    case 0xc298a89cu: {
        auto* units = m_pPlayer->EditUnits();
        if (!units || !map) return;
        const auto& game = *m_pPlayer->game;
        auto* formation = game.commands ? game.commands->worlds.formation : nullptr;
        if (!formation) return;
        for (auto& unit : units->units.Native()) {
            if (unit.GetEspionage().espionage_operation == -1) continue;
            const auto* plot = unit.GetPlot(*map);
            if (!plot) continue;
            const int owner = game.map_instance
                ? game.map_instance->View(plot->index).tile().GetOwner()
                : m_pPlayer->roster->player.world.cities.plots.at(plot->index).owner;
            if (owner == static_cast<int>(toPlayer))
                formation->operations(unit).Clear();
        }
        break;
    }
    case 0x1347b09fu: {
        const auto* units = m_pPlayer->GetUnits();
        if (!units) return;
        const auto& defs = Definitions::GetUnitDefinitions();
        for (const auto& unit : units->GetList().Native()) {
            const auto* def = defs.At(unit.GetType());
            if (!def || !def->IsExtractsArtifacts()) continue;
            auto* tree = m_pPlayer->GetBehaviorTreeManager().FindById(unit.GetAiController());
            if (!tree) continue;
            const auto* plot = tree->GetTrigger().Plot;
            if (plot && plot->tile().GetOwner() == static_cast<int>(toPlayer))
                tree->MarkForDestroy();
        }
        break;
    }
    default:
        break;
    }
}

// Linux XP2 RVA 0x2063120
GameCore::FixedPoint Diplomatic::PseudoYieldBonus(GameCore::PseudoYieldTypes yield, GameCore::PlayerTypes opponent) const {
    const auto index = static_cast<int>(opponent);
    if (index == -1 || yield == PseudoYieldTypes{-1} ||
        static_cast<int>(yield) != ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_BONUS"))
        return {};
    const auto& states = m_diplomaticStates.m_value;
    if (static_cast<unsigned>(index) >= states.size() || !states[index].IsValid()) return {};
    return states[index].GetDiplomaticBonus();
}

// Linux XP2 RVA 0x2063190
GameCore::FixedPoint Diplomatic::DealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent) const {
    const auto& game = *m_pPlayer->game;
    const auto* other = game.GetPlayer(static_cast<int>(opponent));
    const auto* state = game.player_lifecycle.diplomacy;
    if (!other || !state || !state->proposals.world.action_valid) return FixedPoint{0};
    if (!state->proposals.world.action_valid(
            m_pPlayer->GetID(), static_cast<int>(action), static_cast<int>(opponent),
            false, true, true, nullptr, true))
        return FixedPoint{0};
    return m_diploActionEvaluator.m_value[other->GetID()].Desirability(action, nullptr, nullptr, DealDirection{0});
}

// Linux XP2 RVA 0x2063230
void Diplomatic::ChangeDealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    if (action == DiplomaticActions{-1}) return;
    m_diploActionEvaluator.edit()[static_cast<int>(opponent)].ChangeDesirability(action, value);
}

// Linux XP2 RVA 0x2063290
GameCore::FixedPoint Diplomatic::GetPartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    if (action == DiplomaticActions{-1}) return FixedPoint{0};
    return m_partnerActionWorth.m_value.at(static_cast<int>(opponent))[static_cast<int>(action)];
}

// Linux XP2 RVA 0x20632e0
bool Diplomatic::GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    return action != DiplomaticActions{-1} && m_closedPartnerAction.m_value.at(int(opponent))[int(action)];
}

// Linux XP2 RVA 0x2063310
void Diplomatic::ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close) {
    if (action != DiplomaticActions{-1}) m_closedPartnerAction.edit()[int(opponent)][int(action)] = close;
}

// XP2 pending 0x2063350
GameCore::PlayerTypes Diplomatic::GetGreatestThreat() const {
    /* XP2 assembly
    0x2063350: push   r15
    0x2063352: push   r14
    0x2063354: push   r13
    0x2063356: push   r12
    0x2063358: push   rbx
    0x2063359: mov    r14,rdi
    0x206335c: add    r14,0x6090
    0x2063363: mov    rdi,r14
    0x2063366: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x206336b: mov    rbx,rax
    0x206336e: mov    r12,rbx
    0x2063371: mov    rdi,r14
    0x2063374: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2063379: mov    r13,rax
    0x206337c: cmp    rbx,r13
    0x206337f: je     20633b3
    0x2063381: add    rbx,0x4
    0x2063385: cmp    rbx,r13
    0x2063388: je     20633b3
    0x206338a: nop    WORD PTR [rax+rax*1+0x0]
    0x2063390: mov    rdi,r12
    0x2063393: mov    rsi,rbx
    0x2063396: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x206339b: mov    r15,rbx
    0x206339e: test   al,al
    0x20633a0: jne    20633a5
    0x20633a2: mov    r15,r12
    0x20633a5: add    rbx,0x4
    0x20633a9: mov    r12,r15
    0x20633ac: cmp    r13,rbx
    0x20633af: jne    2063390
    0x20633b1: jmp    20633b6
    0x20633b3: mov    r15,r12
    0x20633b6: mov    rdi,r14
    0x20633b9: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20633be: cmp    r15,rax
    0x20633c1: je     20633d4
    0x20633c3: mov    rdi,r14
    0x20633c6: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20633cb: sub    r15,rax
    0x20633ce: shr    r15,0x2
    0x20633d2: jmp    20633da
    0x20633d4: mov    r15d,0xffffffff
    0x20633da: mov    eax,r15d
    0x20633dd: pop    rbx
    0x20633de: pop    r12
    0x20633e0: pop    r13
    0x20633e2: pop    r14
    0x20633e4: pop    r15
    0x20633e6: ret
    */
    ::xp2::unimplemented(0x2063350);
}

// Linux XP2 RVA 0x20633f0
int Diplomatic::GetThreatRanking(GameCore::PlayerTypes opponent) const {
    const auto& threats = m_playerThreats.m_value;
    const auto value = threats[int(opponent)];
    if (value.raw < 0) return -1;
    // Linux XP2 RVA 0x20698f0
    const auto stronger = [value](const FixedPoint& other) { return other > value; };
    return 1 + std::count_if(threats.begin(), threats.end(), stronger);
}

// Linux XP2 RVA 0x20634c0
GameCore::FixedPoint Diplomatic::GetTradeDiscountValue(GameCore::PlayerTypes opponent) const {
    auto discount = m_pPlayer->grand_strategic_ai ? m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount()
                                                 : GlobalAi::Get().GetDefaultAiDiscount();
    auto trust = GetTrustValue(opponent);
    trust *= FixedPoint{0.05f};
    FixedPoint scale{3};
    scale -= trust;
    discount *= std::max(scale, FixedPoint{1});
    return discount;
}

// XP2 pending 0x20635a0
GameCore::AI::DiplomaticThreat Diplomatic::GetOpponentThreatRatingOfMe(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x20635a0: push   rbp
    0x20635a1: push   r14
    0x20635a3: push   rbx
    0x20635a4: sub    rsp,0x10
    0x20635a8: mov    ebp,esi
    0x20635aa: mov    r14,rdi
    0x20635ad: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20635b2: mov    rdi,rax
    0x20635b5: call   1f5cad0 <GameCore::Game::GlobalParameters::DIPLOMACY_VISIBILITY_TO_SEE_THREAT() const@plt>
    0x20635ba: mov    ebx,eax
    0x20635bc: mov    rdi,QWORD PTR [r14+0xa0]
    0x20635c3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20635c8: mov    rdi,rax
    0x20635cb: mov    esi,ebp
    0x20635cd: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x20635d2: mov    ecx,eax
    0x20635d4: mov    eax,0xffffffff
    0x20635d9: cmp    ecx,ebx
    0x20635db: jl     2063654
    0x20635dd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20635e2: mov    rdi,rax
    0x20635e5: mov    esi,ebp
    0x20635e7: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20635ec: mov    rdi,rax
    0x20635ef: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x20635f4: mov    rbx,rax
    0x20635f7: mov    rdi,QWORD PTR [r14+0xa0]
    0x20635fe: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2063603: mov    rdi,rbx
    0x2063606: mov    esi,eax
    0x2063608: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x206360d: cvtsi2ss xmm0,eax
    0x2063611: movss  DWORD PTR [rsp+0xc],xmm0
    0x2063617: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x206361c: mov    rdi,rax
    0x206361f: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x2063624: xorps  xmm0,xmm0
    0x2063627: cvtsi2ss xmm0,eax
    0x206362b: movss  xmm1,DWORD PTR [rsp+0xc]
    0x2063631: divss  xmm1,xmm0
    0x2063635: mulss  xmm1,DWORD PTR [rip+0xda028f]        # 2e038cc <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x3c>
    0x206363d: movaps xmm0,xmm1
    0x2063640: call   1e1c460 <ceilf@plt>
    0x2063645: cvttss2si ecx,xmm0
    0x2063649: cmp    ecx,0x5
    0x206364c: mov    eax,0x4
    0x2063651: cmovl  eax,ecx
    0x2063654: add    rsp,0x10
    0x2063658: pop    rbx
    0x2063659: pop    r14
    0x206365b: pop    rbp
    0x206365c: ret
    */
    ::xp2::unimplemented(0x20635a0);
}

// XP2 pending 0x2063660
GameCore::AI::DiplomaticTrust Diplomatic::GetOpponentTrustRatingOfMe(GameCore::PlayerTypes opponent) const {
    /* XP2 assembly
    0x2063660: push   rbp
    0x2063661: push   r15
    0x2063663: push   r14
    0x2063665: push   rbx
    0x2063666: sub    rsp,0x18
    0x206366a: mov    ebp,esi
    0x206366c: mov    r14,rdi
    0x206366f: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2063674: mov    rdi,rax
    0x2063677: call   1f3ae80 <GameCore::Game::GlobalParameters::DIPLOMACY_VISIBILITY_TO_SEE_TRUST() const@plt>
    0x206367c: mov    ebx,eax
    0x206367e: mov    rdi,QWORD PTR [r14+0xa0]
    0x2063685: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x206368a: mov    rdi,rax
    0x206368d: mov    esi,ebp
    0x206368f: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x2063694: mov    ecx,eax
    0x2063696: mov    eax,0xffffffff
    0x206369b: cmp    ecx,ebx
    0x206369d: jl     2063719
    0x206369f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20636a4: mov    rdi,rax
    0x20636a7: mov    esi,ebp
    0x20636a9: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20636ae: mov    rdi,rax
    0x20636b1: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x20636b6: mov    rbx,rax
    0x20636b9: mov    rdi,QWORD PTR [r14+0xa0]
    0x20636c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20636c5: lea    r15,[rsp+0x10]
    0x20636ca: mov    rdi,r15
    0x20636cd: mov    rsi,rbx
    0x20636d0: mov    edx,eax
    0x20636d2: call   1ef8e60 <GameCore::AI::Diplomatic::GetTradeDiscountValue(GameCore::PlayerTypes) const@plt>
    0x20636d7: mov    rdi,QWORD PTR [r14+0xa0]
    0x20636de: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20636e3: lea    rbx,[rsp+0x8]
    0x20636e8: mov    rdi,rbx
    0x20636eb: mov    rsi,rax
    0x20636ee: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20636f3: mov    rbp,rsp
    0x20636f6: mov    rdi,rbp
    0x20636f9: mov    rsi,r15
    0x20636fc: mov    rdx,rbx
    0x20636ff: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2063704: mov    rdi,rbp
    0x2063707: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x206370c: mov    ecx,eax
    0x206370e: cmp    ecx,0x7
    0x2063711: mov    eax,0x6
    0x2063716: cmovl  eax,ecx
    0x2063719: add    rsp,0x18
    0x206371d: pop    rbx
    0x206371e: pop    r14
    0x2063720: pop    r15
    0x2063722: pop    rbp
    0x2063723: ret
    */
    ::xp2::unimplemented(0x2063660);
}

// Linux XP2 RVA 0x2063730
bool Diplomatic::IsItemExcluded(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype) const {
    for (const auto& item : m_excludedItems.m_value)
        if (item.OtherPlayer == otherPlayer && item.ItemType == itemType && item.ItemSubType == itemSubtype)
            return true;
    return false;
}

const ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>>& Diplomatic::excludedItems() const {
    return m_excludedItems.m_value;
}

// Linux XP2 RVA 0x20637c0
void Diplomatic::ClearExcludedItem(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype) {
    auto& items = m_excludedItems.edit();
    // Linux XP2 RVA 0x2069920
    const auto matches = [=](const TradeItem& item) {
        return item.OtherPlayer == otherPlayer && item.ItemType == itemType && item.ItemSubType == itemSubtype;
    };
    const auto tail = std::remove_if(items.begin(), items.end(), matches);
    while (tail != items.end()) items.erase(items.end() - 1);
}

// Linux XP2 RVA 0x2063900
void Diplomatic::SetExcludedItem(std::int32_t other, std::uint32_t type, std::uint32_t subtype) {
    GameCore::AI::TradeItem item;
    item.OtherPlayer = GameCore::PlayerTypes(other);
    item.ItemType = type;
    item.ItemSubType = subtype;
    m_excludedItems.edit().push_back(item);
}

// Linux XP2 RVA 0x2063960
GameCore::AI::CityDisposition Diplomatic::DisposeOfCapturedCity(const GameCore::City::Instance * capturedCity) const {
    const auto& game = *m_pPlayer->game;
    const auto ownerId = m_pPlayer->GetID();
    const auto* transferWorld = m_pPlayer->roster ? &m_pPlayer->roster->player.world : nullptr;
    CityDisposition result{0};
    if (transferWorld && transferWorld->CanRaze(*capturedCity, ownerId)) {
        const auto* cities = m_pPlayer->GetCities();
        if (cities && cities->GetList().size() >= 3) {
            const auto loyalty = FixedPoint::FromRaw(City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
                transferWorld->pressure, ownerId, capturedCity->GetLocation(), true));
            if (loyalty < FixedPoint{-10}) {
                result = CityDisposition{3};
            } else {
                const auto* plot = game.map ? capturedCity->GetPlot(*game.map) : nullptr;
                const bool freshWater = plot && game.map_instance
                    && game.map_instance->View(plot->index).IsFreshWater();
                if (!freshWater && plot && !transferWorld->cities.IsCoastalLand(*plot, -1))
                    result = CityDisposition{3};
            }
        }
    }

    const auto liberateAction = GlobalAi::IsInstanced()
        ? GlobalAi::Get().indices.DIPLOACTION_LIBERATE_CITY : DiplomaticActions{-1};
    const auto desirability = GetActionDesirability(liberateAction);
    if (desirability != DiplomaticPreference::DISFAVORED) {
        int justConqueredFrom = -1;
        if (transferWorld) {
            const auto& cityStates = transferWorld->states.at(capturedCity->GetOwner());
            if (const auto it = cityStates.find(capturedCity->GetID()); it != cityStates.end())
                justConqueredFrom = it->second.activation.GetJustConqueredFrom();
        }
        const auto allied = [&](int player) {
            const auto* diplomacy = m_pPlayer->GetDiplomacy();
            const auto* relations = DiplomaticRelationsFor(*m_pPlayer);
            return diplomacy && relations && diplomacy->HasAllied(player, *relations);
        };
        const auto founder = Simulation::CityTransfer::GetOriginalOwner(*capturedCity);
        if (founder != justConqueredFrom &&
            (desirability == DiplomaticPreference::FAVORED || !game.IsMajor(founder) || allied(founder)))
            return CityDisposition{2};
        const auto previous = Simulation::CityTransfer::GetOwnerBeforeOccupation(*capturedCity);
        if (previous != justConqueredFrom &&
            (desirability == DiplomaticPreference::FAVORED || allied(previous)))
            return CityDisposition{1};
    }
    return result;
}

// Linux XP2 RVA 0x2063bc0
void Diplomatic::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    InitArchive();
    m_pPlayer = owner;
}

// Linux XP2 RVA 0x2063c40
void Diplomatic::InitializePostLoad() {
    for (auto& handle : Research::contracts(m_managedContracts)) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x2063c90
void Diplomatic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& alliances = Context::Globals::GetGame()->GetGlobalAi().GetAllianceHandler();
    auto& actions = Context::Globals::GetGame()->GetGlobalAi().GetDiploActionHandler();
    Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
    alliances.ExecuteAgendaQuery(m_favoredAlliances.edit(), agenda, HandicapTypes{m_pPlayer->difficulty});
    actions.ExecuteAgendaQuery(m_actionPreference.edit(), agenda, HandicapTypes{m_pPlayer->difficulty});
}

// Linux XP2 RVA 0x2063d50
GameCore::AI::DiplomaticActions Diplomatic::ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes action) {
    if (!GlobalAi::IsInstanced()) return DiplomaticActions{-1};
    const auto& indices = GlobalAi::Get().indices;
    switch (static_cast<std::uint32_t>(action)) {
    case 0xb4f62da2u: return indices.DIPLOACTION_THIRD_PARTY_WAR;
    case 0xd836ccfcu: return indices.DIPLOACTION_RESIDENT_EMBASSY;
    case 0xf18dfd9au: return indices.DIPLOACTION_OPEN_BORDERS;
    case 0x209afa81u: return indices.DIPLOACTION_MAKE_PEACE;
    case 0x236dda8au: return indices.DIPLOACTION_JOINT_WAR;
    case 0x580f9d64u: return indices.DIPLOACTION_DEFENSIVE_PACT;
    case 0x607fb415u: return indices.DIPLOACTION_RESEARCH_AGREEMENT;
    case 0x6932036bu: return indices.DIPLOACTION_ALLIANCE;
    default: return DiplomaticActions{-1};
    }
}

// XP2 pending 0x2063e00
GameCore::AI::DiplomaticActions Diplomatic::GetBestAction(const std::vector<GameCore::AI::DiplomaticActions> & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const {
    /* XP2 assembly
    0x2063e00: push   rbp
    0x2063e01: push   r15
    0x2063e03: push   r14
    0x2063e05: push   r13
    0x2063e07: push   r12
    0x2063e09: push   rbx
    0x2063e0a: sub    rsp,0x18
    0x2063e0e: mov    r13,r9
    0x2063e11: mov    DWORD PTR [rsp],r8d
    0x2063e15: mov    DWORD PTR [rsp+0x4],ecx
    0x2063e19: mov    r15d,edx
    0x2063e1c: mov    r14,rsi
    0x2063e1f: mov    rbx,rdi
    0x2063e22: lea    rbp,[rsp+0x10]
    0x2063e27: xor    esi,esi
    0x2063e29: mov    rdi,rbp
    0x2063e2c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2063e31: test   r13,r13
    0x2063e34: cmove  r13,rbp
    0x2063e38: mov    rsi,QWORD PTR [rip+0x1aa8549]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2063e3f: mov    rdi,r13
    0x2063e42: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2063e47: add    rbx,0xad0
    0x2063e4e: mov    rdi,rbx
    0x2063e51: mov    esi,r15d
    0x2063e54: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2063e59: mov    r12,rax
    0x2063e5c: mov    rdi,r12
    0x2063e5f: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x2063e64: mov    r15d,0xffffffff
    0x2063e6a: test   al,al
    0x2063e6c: je     2063efb
    0x2063e72: mov    rdi,r14
    0x2063e75: call   1ede570 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2063e7a: mov    rbp,rax
    0x2063e7d: mov    rdi,r14
    0x2063e80: call   1fa3770 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2063e85: mov    rbx,rax
    0x2063e88: cmp    rbp,rbx
    0x2063e8b: je     2063efb
    0x2063e8d: mov    r15d,0xffffffff
    0x2063e93: lea    r14,[rsp+0x8]
    0x2063e98: movzx  eax,BYTE PTR [rsp]
    0x2063e9c: mov    DWORD PTR [rsp],eax
    0x2063e9f: nop
    0x2063ea0: mov    edx,DWORD PTR [rbp+0x0]
    0x2063ea3: cmp    edx,0xffffffff
    0x2063ea6: je     2063ef2
    0x2063ea8: xor    ecx,ecx
    0x2063eaa: xor    r8d,r8d
    0x2063ead: xor    r9d,r9d
    0x2063eb0: mov    rdi,r14
    0x2063eb3: mov    rsi,r12
    0x2063eb6: call   1e417d0 <GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions, int*, unsigned int*, GameCore::AI::DealDirection) const@plt>
    0x2063ebb: mov    rdi,r14
    0x2063ebe: mov    rsi,r13
    0x2063ec1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2063ec6: test   al,al
    0x2063ec8: je     2063ef2
    0x2063eca: cmp    BYTE PTR [rsp+0x4],0x0
    0x2063ecf: je     2063ee3
    0x2063ed1: mov    esi,DWORD PTR [rbp+0x0]
    0x2063ed4: mov    rdi,r12
    0x2063ed7: mov    edx,DWORD PTR [rsp]
    0x2063eda: call   1f30390 <GameCore::AI::DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions, bool) const@plt>
    0x2063edf: test   al,al
    0x2063ee1: je     2063ef2
    0x2063ee3: mov    rdi,r13
    0x2063ee6: mov    rsi,r14
    0x2063ee9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2063eee: mov    r15d,DWORD PTR [rbp+0x0]
    0x2063ef2: add    rbp,0x4
    0x2063ef6: cmp    rbx,rbp
    0x2063ef9: jne    2063ea0
    0x2063efb: mov    eax,r15d
    0x2063efe: add    rsp,0x18
    0x2063f02: pop    rbx
    0x2063f03: pop    r12
    0x2063f05: pop    r13
    0x2063f07: pop    r14
    0x2063f09: pop    r15
    0x2063f0b: pop    rbp
    0x2063f0c: ret
    */
    ::xp2::unimplemented(0x2063e00);
}

namespace {
// Some proposal streams bind participants directly before turn upkeep exists.
const Player::Treasury& dealTreasury(const Player::Instance& player, const Simulation::Deals::Context& context) {
    if (auto* treasury = player.GetTreasury()) return *treasury;
    return context.players.at(player.GetID()).treasury;
}

const Player::Resources& dealResources(const Player::Instance& player, const Simulation::Deals::Context& context) {
    if (auto* resources = player.GetResources()) return *resources;
    return context.players.at(player.GetID()).resources;
}
} // namespace

// Linux XP2 RVA 0x2063f10
GameCore::FixedPoint Diplomatic::EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, eastl::vector<int> * invalidDealItems) const {
    const int owner = m_pPlayer->GetID();
    const int opponent = m_pPlayer->game->GetPlayer(deal.GetOtherPlayer(owner))->GetID();
    bool emergency = false;
    const auto* world = DiplomaticRelationsFor(*m_pPlayer);
    if (world && world->IsAtWar(owner, opponent)) {
        const auto score = m_pPlayer->GetTargets().GetKnowledgeBase().GetWarKnowledge(PlayerTypes{opponent}).CurrentWarScore();
        const auto& handler = m_diploActionEvaluator.m_value[opponent];
        if (handler.IsInitialized()) {
            const auto worth = handler.Desirability(GlobalAi::Get().indices.DIPLOACTION_MAKE_PEACE,
                                                    nullptr, nullptr, DealDirection{0});
            emergency = score < 0 && worth > 0 && score.Abs() > worth / FixedPoint{2};
        }
    }
    FixedPoint total;
    bool invalid = false;
    const auto& items = deal.GetItems();
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (!*it) continue;
        auto value = EvaluateDealItem(**it, emergency);
        total += value;
        if (invalidDealItems && value.raw == Simulation::AICities::invalid_value) {
            invalidDealItems->push_back(int(it - items.begin()));
            invalid = true;
        }
    }
    return invalid ? FixedPoint::FromRaw(Simulation::AICities::invalid_value) : total;
}

// Linux XP2 RVA 0x20641a0
GameCore::FixedPoint Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance & item, bool isEmergency) const {
    using Diplomacy::Deal::Item::Agreements;
    int value = item.GetValueType().AsInt();
    unsigned second = ~0u;
    const auto& parameters = item.EditParameters();
    if (auto it = parameters.find(Agreements::war_type_key); it != parameters.end())
        second = it->second.AsUnsigned();
    const auto score = EvaluateDealItemConst(item, value, second, isEmergency);
    if (item.GetType() == Agreements::type) {
        item.SetValueType({2, unsigned(value)});
        if (second != ~0u) item.EditParameters()[Agreements::war_type_key] = {3, second};
    }
    return score;
}

// Linux XP2 RVA 0x20642b0
GameCore::FixedPoint Diplomatic::EvaluateDealItemConst(const GameCore::Diplomacy::Deal::Item::Instance & item, int & dealValueItem, unsigned int & dealSecondParam, bool isEmergency) const {
    namespace Item = Diplomacy::Deal::Item;
    const int owner = m_pPlayer->GetID();
    const PlayerTypes opponent{item.GetOtherPlayer(owner)};
    const auto tradeDiscount = GetTradeDiscountValue(opponent);
    const auto discount = m_pPlayer->grand_strategic_ai
        ? m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount() : GlobalAi::Get().GetDefaultAiDiscount();
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    const auto type = item.GetType();
    const bool outgoing = item.GetFromPlayer() == owner;
    switch (type) {
    case Item::Favor::type: {
        if (outgoing) {
            if (int(unsigned(item.GetAmount()) + unsigned(GetFavorTradedThisTurn())) > 20) return invalid;
            const int points = m_pPlayer->game->GetPlayer(int(opponent))->GetStats()->GetDiplomaticVictoryPoints().Value().AsInt();
            auto* world = Context::Globals::GetContext()->GetStream().elimination;
            const Simulation::Victory::DiplomaticPoints defaults{};
            const auto& rules = world ? world->diplomatic_points : defaults;
            if (points > rules.DiplomaticVictoryPointsRequired() / 2) return invalid;
        }
        const PseudoYieldTypes favor{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_FAVOR")};
        auto value = ValueManager::NormalizePseudoYields(FixedPoint{item.GetAmount()}, favor, m_pPlayer, PlayerTypes{-1});
        return outgoing ? -(value * FixedPoint{10}) : value * FixedPoint{5};
    }
    case Item::Gold::type: {
        if (outgoing && !isEmergency && item.GetDuration() > 0 &&
            item.GetAmount() > FixedPoint::FromRaw(dealTreasury(*m_pPlayer, item.context).GetLastIncomeExcludingTrade()).AsInt())
            return invalid;
        const auto gold = YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD")};
        const auto normalized = ValueManager::NormalizeYields(item.GetAmount(), gold, m_pPlayer);
        const auto pv = ValueManager::DiscountTimedIncomeStream(normalized, outgoing ? discount : tradeDiscount,
                                                               0, item.GetDuration());
        return outgoing ? -pv : pv;
    }
    case Item::Agreements::type: {
        auto action = ConvertDealActionToDiplomaticAction(Item::ActionTypes(int(item.GetSubType())));
        if (action == DiplomaticActions{-1}) return {};
        if (action == GlobalAi::Get().indices.DIPLOACTION_ALLIANCE) {
            const auto* alliance = Definitions::GetAllianceDefinitions().Find(unsigned(dealValueItem));
            if (alliance && alliance->GetActionCollection().GetCount() == 1)
                action = DiplomaticActions(int((*alliance->GetActionCollection().begin())->GetCollectionIndex()));
        }
        const auto& handler = m_diploActionEvaluator.m_value[int(opponent)];
        auto value = outgoing ? -handler.Cost(action, &dealValueItem, &dealSecondParam, DealDirection{0})
                              : handler.Desirability(action, &dealValueItem, &dealSecondParam, DealDirection{1});
        if (item.IsBidirectional()) value *= FixedPoint{0.5f};
        return value;
    }
    case Item::Captive::type: {
        const auto& prison = *item.context.players.at(item.GetFromPlayer()).captivity;
        const auto* spy = prison.GetCapturedSpy(item.GetToPlayer(), item.GetValueType().AsInt());
        if (!spy) return {};
        const PseudoYieldTypes yield{ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_SPY")};
        auto value = ValueManager::NormalizePseudoYields(1, yield, m_pPlayer, PlayerTypes{-1}) * FixedPoint{7.5f};
        value += FixedPoint{int(unsigned(spy->m_iLevel) * 100u)};
        return outgoing ? -value : value;
    }
    case Item::GreatWork::type: {
        const auto work = GreatWorkListIndex{item.GetValueType().AsInt()};
        const auto& culture = m_pPlayer->GetCultureAI();
        if (outgoing && IsMajorThreat(opponent) && !isEmergency) return invalid;
        const auto value = culture.GetGreatWorkValue(work, outgoing);
        return outgoing ? -value : value;
    }
    case Item::Resources::type: {
        const int resource = int(item.GetValueType().AsUnsigned());
        const auto& stock = dealResources(*m_pPlayer, item.context);
        auto* world = Context::Globals::GetContext()->GetStream().turns.world;
        int start = world && world->congress.manager ?
            world->congress.manager->GetTurnsUntilNextNormalSession(world->congress) : 0;
        if (!stock.IsBannedResource(resource)) start = 0;
        const int duration = item.GetDuration();
        if (!outgoing) {
            if (duration && stock.GetAvailableResourceAmount(resource, true) && !stock.IsNoCapResource(resource) &&
                m_pPlayer->GetGrandStrategicAI().PseudoYieldBonus(
                    PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_RESOURCE_LUXURY")}) <= 0) return {};
            return ValueManager::GainResourceValue(*m_pPlayer, ResourceTypes{resource}, item.GetAmount(),
                                                   tradeDiscount, start, duration);
        }
        auto value = ValueManager::GainResourceValue(*m_pPlayer, ResourceTypes{resource},
            int(0u - unsigned(item.GetAmount())), discount, start, duration);
        value = std::min(value, FixedPoint{duration ? -25 : -5});
        if (duration > 0 && !isEmergency &&
            stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned, true) == item.GetAmount())
            return invalid;
        return value;
    }
    case Item::Cities::type: {
        const int cityOwner = item.GetSubType() == 1 ? item.GetToPlayer() : item.GetFromPlayer();
        const auto& knowledge = m_pPlayer->GetTargets().GetKnowledgeBase();
        const Player::CityID id(PlayerTypes{cityOwner}, item.GetValueType().AsUnsigned());
        const auto* known = knowledge.GetKnownCity(id);
        if (!known) {
            const auto* source = m_pPlayer->game->GetPlayer(cityOwner)->GetCities();
            if (source) {
                const auto& list = source->GetList();
                const auto found = list.find(id.GetID());
                if (found != list.end()) {
                    for (auto district : found->second.GetDistricts()) {
                        auto& targets = *m_pPlayer->EditTargets();
                        const Player::ComponentID key(PlayerTypes{cityOwner}, district, Player::ComponentID::DISTRICT);
                        targets.EditKnowledgeBase().UpdateCity(key, *targets.sites_, *targets.strength_);
                    }
                }
            }
            known = knowledge.GetKnownCity(id);
            if (!known) return {};
        }
        if (outgoing ? cityOwner != owner : item.GetSubType() == 1) return {};
        const bool occupied = outgoing && known->IsOccupied();
        if (outgoing && !occupied && !isEmergency) return invalid;
        const auto& cities = m_pPlayer->GetCities()->GetList();
        const auto* production = cities.empty() ? nullptr : cities.begin()->second.GetBuildQueue().effects.buildings;
        const auto& definitions = m_pPlayer->game->map_instance->GetImprovementBuilder().yields.defs;
        auto value = definitions.CityValue(*known, m_pPlayer, production ? production->definitions :
            std::span<const Simulation::BuildingDefinition>{}, m_pPlayer->roster->player.world.pressure);
        if (!outgoing) return value;
        if (!occupied) return -(value * FixedPoint{10});
        value = std::max(value, FixedPoint{});
        auto cost = -(value * FixedPoint{2});
        if (knowledge.GetWarKnowledge(opponent).CurrentWarScore() > 0) cost -= value;
        return cost;
    }
    default:
        return {};
    }
}

// Linux XP2 RVA 0x2064fb0
GameCore::AI::TradeItemDesirability Diplomatic::EvaluateDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & item) const {
    namespace Item = Diplomacy::Deal::Item;
    const auto owner = m_pPlayer->GetID();
    GetTradeDiscountValue(PlayerTypes{item.GetOtherPlayer(owner)});
    const auto discount = m_pPlayer->grand_strategic_ai
        ? m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount() : GlobalAi::Get().GetDefaultAiDiscount();
    const auto pseudo = [](const char* name) {
        return Definitions::GetPseudoYieldDefinitions().At(ValueManager::PseudoYieldIndex(name))->GetDefaultValue();
    };
    const auto yield = [](const char* name) {
        const auto& rows = Definitions::GetYieldDefinitions();
        return FixedPoint{rows.At(rows.FindIndex(name))->GetDefaultValue()};
    };
    FixedPoint base{1};
    switch (item.GetType()) {
    case Item::Gold::type:
        base = ValueManager::DiscountTimedIncomeStream(yield("YIELD_GOLD") * FixedPoint{item.GetAmount()},
                                                      discount, 0, item.GetDuration());
        break;
    case Item::Favor::type: base = FixedPoint{pseudo("PSEUDOYIELD_DIPLOMATIC_FAVOR")}; break;
    case Item::Resources::type:
        base = ValueManager::DiscountTimedIncomeStream(5, discount, 0, item.GetDuration());
        break;
    case Item::Cities::type: base = 1000; break;
    case Item::Agreements::type: base = 100; break;
    case Item::Captive::type: base = FixedPoint{pseudo("PSEUDOYIELD_UNIT_SPY") * 7.5f} + 100; break;
    case Item::GreatWork::type: {
        const auto culture = yield("YIELD_CULTURE");
        const FixedPoint tourism{pseudo("PSEUDOYIELD_TOURISM")};
        const auto& works = item.context.players.at(item.GetFromPlayer()).culture->culture.works;
        const auto* row = Definitions::GetGreatWorkDefinitions().At(works.at(item.GetValueType().AsInt()).type);
        base = tourism * FixedPoint{row->GetTourism()};
        for (auto* change : row->GetYieldChanges()) base += culture * FixedPoint{change->GetYieldChange()};
        base = ValueManager::DiscountTimedIncomeStream(base, discount, 0, GlobalAi::Get().GetHorizon(ValueHorizon{1}));
        break;
    }
    }
    if (item.GetFromPlayer() == owner) base *= FixedPoint{-1};
    if (base.Abs() < 1) base = 1;
    // XP2 passes scratch slots here. Seed them from the agreement so an
    // alliance can resolve its specific action without writing back to the item.
    int extra = item.GetValueType().AsInt();
    unsigned second = ~0u;
    if (auto it = item.GetParameters().find(Item::Agreements::war_type_key); it != item.GetParameters().end())
        second = it->second.AsUnsigned();
    const auto value = EvaluateDealItemConst(item, extra, second, false);
    const auto invalid = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    using enum TradeItemDesirability;
    if (value == invalid || value == -invalid) return FORBIDDEN;
    if (value < 0) return POOR;
    const auto ratio = value / base;
    if (ratio >= FixedPoint{1.3f}) return DESIRED;
    return ratio < FixedPoint{0.7f} ? DISFAVORED : NEUTRAL;
}

// Linux XP2 RVA 0x2065630
GameCore::Diplomacy::Deal::ItemArray Diplomatic::GetGoldToBalance(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, GameCore::Diplomacy::Deal::Instance & currentDeal, GameCore::FixedPoint goldNeeded, bool requireItem, bool isEmergency) const {
    namespace Deal = Diplomacy::Deal;
    auto discount = m_pPlayer->grand_strategic_ai ? m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount()
                                                 : GlobalAi::Get().GetDefaultAiDiscount();
    bool mine = false, theirs = false, timed = false;
    for (const auto& item : currentDeal.GetItems()) {
        if (item->GetType() == Deal::Item::Gold::type) {
            goldNeeded += EvaluateDealItem(*item, isEmergency);
            continue;
        }
        if (item->GetFromPlayer() == int(owner)) mine = true;
        else if (item->GetFromPlayer() == int(opponent)) theirs = true;
        timed |= item->GetDuration() > 0;
    }
    Simulation::Deals::Items possible;
    const auto generate = [&](PlayerTypes from, PlayerTypes to) {
        Simulation::Deals::ProposalManager(*m_pPlayer).GetPossibleDealItems(
            &currentDeal, int(from), int(to), Deal::Item::Gold::type, possible);
    };
    if (theirs && !mine) {
        generate(owner, opponent);
        goldNeeded = std::min(goldNeeded, FixedPoint{1}).Abs();
    } else if (mine && !theirs) {
        generate(opponent, owner);
        goldNeeded = std::max(goldNeeded, FixedPoint{1});
    } else if (goldNeeded < 0) {
        generate(owner, opponent);
        goldNeeded *= FixedPoint{-1};
    } else if (goldNeeded > 0) {
        generate(opponent, owner);
        discount = GetTradeDiscountValue(opponent);
    }
    goldNeeded = std::max(goldNeeded, FixedPoint{1});
    const auto& treasury = dealTreasury(*m_pPlayer, currentDeal.context);
    const int income = std::max(0, FixedPoint::FromRaw(treasury.GetLastIncomeExcludingTrade()).AsInt());
    FixedPoint available;
    for (const auto& item : possible) {
        if (!isEmergency && item->GetDuration() >= 2 && item->GetAmount() > income) item->SetAmount(income);
        available += EvaluateDealItem(*item, false);
    }
    if (available.Abs() < goldNeeded && !isEmergency) return {};

    // Price the stream first, then fit the remaining value with lump gold.
    bool adjusted = false;
    for (bool stream : {true, false}) {
        FixedPoint otherValue;
        for (const auto& item : possible) {
            if (stream == (item->GetDuration() == 0)) {
                otherValue = EvaluateDealItem(*item, false).Abs();
                continue;
            }
            if ((goldNeeded <= 5 && item->GetDuration() > 0) || (goldNeeded <= 0 && !requireItem)) {
                item->SetAmount(0);
                continue;
            }
            auto value = EvaluateDealItem(*item, false).Abs();
            if (value > goldNeeded) {
                const auto gold = YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD")};
                const auto unit = ValueManager::DiscountTimedIncomeStream(
                    ValueManager::NormalizeYields(1, gold, m_pPlayer), discount, 0, item->GetDuration());
                const auto amount = goldNeeded / (unit == 0 ? FixedPoint{1} : unit);
                if ((unit > goldNeeded && (!timed || otherValue > goldNeeded) && item->GetDuration() > 0) ||
                    (amount.Round() <= 0 && (adjusted || !requireItem))) {
                    item->SetAmount(0);
                    value = 0;
                } else {
                    if (amount < FixedPoint{item->GetAmount()}) item->SetAmount(std::max(1, amount.Round()));
                    value = EvaluateDealItem(*item, false).Abs();
                    adjusted = true;
                }
            }
            goldNeeded -= value;
        }
    }
    Deal::ItemArray result;
    for (auto& item : possible) result.push_back(std::move(item));
    return result;
}

// Linux XP2 RVA 0x2065eb0
bool Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> & requestedItems, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) const {
    namespace Item = Diplomacy::Deal::Item;
    using Definition::Utility;
    using BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack;
    using Evaluations = ::Types::Vector<DealItemEval, ::Types::LinearAlloc::Default<1, 0>>;
    const int owner = m_pPlayer->GetID();
    const int other = deal.GetOtherPlayer(owner);
    if (deal.GetPlayer1() != owner && deal.GetPlayer2() != owner) return false;

    const auto initial = EvaluateDeal(deal, nullptr) + baseWorth;
    const auto& terms = deal.GetItems();
    Simulation::Deals::Items offers, requests;
    Evaluations incoming, outgoing;
    FixedPoint received, given;
    const auto room = [&](int recipient, int resource) {
        const int limit = m_pPlayer->game->grants->AdjustForGameSpeed(20);
        const auto& player = recipient == owner ? *m_pPlayer : *m_pPlayer->game->GetPlayer(recipient);
        const auto& stock = dealResources(player, deal.context);
        const int cap = stock.GetResourceStockpileCap(resource);
        const int amount = stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned, true);
        return std::min(limit, std::max(0, int(unsigned(cap) - unsigned(amount))));
    };
    // The first pass has three unit-weight slots. It writes the request log
    // before the second pass or either proposal rejection.
    if (other != int(noChange) && !goldChangeOnly) {
        Simulation::Deals::ProposalManager(*m_pPlayer).GetPossibleDealItems(&deal, other, owner, deal.any_type, requests);
        incoming.reserve(requests.size());
        requestedItems.reserve(requests.size());
        if (initial <= 0) {
            for (int i = 0; i < int(requests.size()); ++i) {
                const auto& item = requests[i];
                if (!item) continue;
                // Linux XP2 RVA 0x2069ca0
                if (std::any_of(terms.begin(), terms.end(), [&](const auto& term) {
                    return term->IsEquivalent(*item) || term->IsMutuallyExclusiveWith(*item);
                })) continue;
                const auto& history = m_requestedItems.m_value;
                // Linux XP2 RVA 0x2069cf0
                if (std::any_of(history.begin(), history.end(), [&](const TradeItem& old) {
                    return int(old.OtherPlayer) == other && old.ItemType == item->GetType() &&
                           old.ItemSubType == item->GetSubType() && old.ItemValue == item->GetValueType().AsUnsigned();
                })) continue;
                const auto& excluded = m_excludedItems.m_value;
                // Linux XP2 RVA 0x2069d60
                if (std::any_of(excluded.begin(), excluded.end(), [&](const TradeItem& old) {
                    return int(old.OtherPlayer) == other && old.ItemType == item->GetType() &&
                           old.ItemSubType == item->GetSubType();
                })) continue;
                const auto type = item->GetType();
                FixedPoint value;
                switch (type) {
                case Item::Gold::type:
                case Item::Cities::type:
                    continue;
                case Item::Resources::type: {
                    const int id = int(item->GetValueType().AsUnsigned());
                    const auto& stock = dealResources(*m_pPlayer->game->GetPlayer(other), deal.context);
                    if (stock.GetResourceAmount(id, Simulation::ResourceOwnership::Owned, true) < 2) continue;
                    const int limit = room(owner, id);
                    item->SetAmount(item->GetDuration() ? 1 : std::min(limit, item->GetAmount()));
                    const FixedPoint cap{Utility::IsResourceStrategic(ResourceTypes{id}) ? 750 : 200};
                    value = std::min(EvaluateDealItem(*item, false), cap);
                    break;
                }
                case Item::GreatWork::type:
                    if (!m_pPlayer->game->player_lifecycle.diplomacy->tourism[owner]->HasSlotForGreatWork(
                            item->GetValueType().AsInt())) continue;
                    break;
                case Item::Favor::type:
                    item->SetAmount(std::min(item->GetAmount(), 30));
                    break;
                case Item::Agreements::type:
                    // Linux XP2 RVA 0x2069db0
                    if (std::any_of(terms.begin(), terms.end(), [&](const auto& term) {
                        return term->GetType() == item->GetType() &&
                               term->GetValueType().AsUnsigned() == item->GetValueType().AsUnsigned() &&
                               term->GetFromPlayer() == item->GetFromPlayer();
                    })) continue;
                    // Linux XP2 RVA 0x2069e30
                    if (item->IsBidirectional() && std::any_of(terms.begin(), terms.end(), [&](const auto& term) {
                        return term->GetType() == item->GetType() &&
                               term->GetValueType().AsUnsigned() == item->GetValueType().AsUnsigned() &&
                               term->GetToPlayer() == item->GetFromPlayer();
                    })) continue;
                    break;
                }
                if (type != Item::Resources::type) value = EvaluateDealItem(*item, false);
                if (value > 25) incoming.push_back(DealItemEval(i, value));
            }
            // Linux XP2 RVA 0x206a000
            const auto prefer = [](const DealItemEval& a, const DealItemEval& b) {
                if (a.DealItemValue <= 100) return a > b;
                if (a.NumItems != b.NumItems) return a.NumItems < b.NumItems;
                return a.DealItemValue > b.DealItemValue;
            };
            const auto end = bounded_knapsack(incoming.begin(), incoming.end(), 3, prefer);
            for (auto it = incoming.begin(); it != end; ++it) {
                const auto& item = requests.at(it->DealItemIndex);
                received += it->DealItemValue;
                requestedItems.push_back(TradeItem{});
                auto& record = requestedItems.back();
                record.OtherPlayer = PlayerTypes{other};
                record.GameTurn = m_pPlayer->game->GetCurrentGameTurn();
                record.ItemType = item->GetType();
                record.ItemSubType = item->GetSubType();
                record.ItemValue = item->GetValueType().AsUnsigned();
            }
            while (end != incoming.end()) incoming.erase(incoming.end() - 1);
        }
    }

    // Offers spend whole points, but compare their full Q8 scores against
    // the unrounded balance. The extra capacity comes from the treasury.
    if (owner != int(noChange) && !goldChangeOnly) {
        Simulation::Deals::ProposalManager(*m_pPlayer).GetPossibleDealItems(&deal, owner, other, deal.any_type, offers);
        outgoing.reserve(offers.size());
        if (initial + received > 0) {
            for (int i = 0; i < int(offers.size()); ++i) {
                const auto& item = offers[i];
                if (!item) continue;
                // Linux XP2 RVA 0x206aa40
                if (std::any_of(terms.begin(), terms.end(), [&](const auto& term) {
                    return term->IsEquivalent(*item) || term->IsMutuallyExclusiveWith(*item);
                })) continue;
                // Linux XP2 RVA 0x206aa90
                if (std::any_of(incoming.begin(), incoming.end(), [&](const DealItemEval& chosen) {
                    const auto& request = requests.at(chosen.DealItemIndex);
                    return request->IsEquivalent(*item) || request->IsMutuallyExclusiveWith(*item);
                })) continue;
                FixedPoint floor;
                bool strategic = false;
                switch (item->GetType()) {
                case Item::Gold::type: continue;
                case Item::Cities::type:
                    if (!isEmergencyDeal) continue;
                    break;
                case Item::Favor::type:
                    if (item->GetAmount() < 10) continue;
                    item->SetAmount(std::min(item->GetAmount(), 25));
                    break;
                case Item::GreatWork::type:
                    if (!m_pPlayer->game->player_lifecycle.diplomacy->tourism[other]->HasSlotForGreatWork(
                            item->GetValueType().AsInt())) continue;
                    break;
                case Item::Agreements::type:
                    // Linux XP2 RVA 0x206aaf0
                    if (std::any_of(terms.begin(), terms.end(), [&](const auto& term) {
                        return term->GetValueType().AsUnsigned() == item->GetValueType().AsUnsigned() &&
                               term->GetFromPlayer() == item->GetFromPlayer();
                    })) continue;
                    // Linux XP2 RVA 0x206ab50
                    if (item->IsBidirectional() && std::any_of(terms.begin(), terms.end(), [&](const auto& term) {
                        return term->GetValueType().AsUnsigned() == item->GetValueType().AsUnsigned() &&
                               term->GetToPlayer() == item->GetFromPlayer();
                    })) continue;
                    if (ConvertDealActionToDiplomaticAction(Item::ActionTypes(int(
                        static_cast<const Item::Agreements&>(*item).GetAgreementType()))) == DiplomaticActions{-1}) continue;
                    break;
                case Item::Resources::type: {
                    const int id = int(item->GetValueType().AsUnsigned());
                    if (Utility::IsResourceBonus(id, *deal.context.definitions)) break;
                    const auto& stock = dealResources(*m_pPlayer->game->GetPlayer(other), deal.context);
                    if (Utility::IsResourceLuxury(ResourceTypes{id}) && !stock.GetAvailableResourceAmount(id, true)) {
                        item->SetAmount(1);
                        floor = 100;
                    } else if (Utility::IsResourceStrategic(ResourceTypes{id}) &&
                               stock.GetResourceAmount(id, Simulation::ResourceOwnership::Owned, true) <= 1) {
                        item->SetAmount(std::min(room(other, id), item->GetAmount()));
                        strategic = true;
                        floor = 5;
                    } else continue;
                    break;
                }
                }
                auto value = EvaluateDealItem(*item, false);
                if (strategic && value.raw == Simulation::AICities::invalid_value) continue;
                value = std::max(-value, floor);
                if (value > 0) outgoing.push_back(DealItemEval(i, value));
            }
            const auto balance = (initial + received).AsInt();
            const auto cash = FixedPoint::FromRaw(dealTreasury(*m_pPlayer, deal.context).GetGoldBalance()).AsInt();
            // Linux XP2 RVA 0x206ad10
            const auto prefer = [limit = initial + received](const DealItemEval& a, const DealItemEval& b) {
                if ((a.DealItemValue > limit) != (b.DealItemValue > limit)) return a.DealItemValue <= limit;
                return a > b;
            };
            // Linux XP2 RVA 0x206acf0
            const auto weight = [](const DealItemEval& item) { return item.DealItemValue.AsInt(); };
            const auto end = bounded_knapsack(outgoing.begin(), outgoing.end(),
                unsigned(balance + std::min(100, cash >> 1)), prefer, weight);
            for (auto it = outgoing.begin(); it != end; ++it) given += it->DealItemValue;
            while (end != outgoing.end()) outgoing.erase(outgoing.end() - 1);
        }
    }

    const auto remainder = initial + received - given;
    auto target = remainder;
    bool balanceGold = true;
    if (remainder > 0 && owner == int(noChange)) {
        balanceGold = !deal.GetItemCount(other, owner, deal.any_type, ~0u);
        if (balanceGold) target = -0.5f;
    } else if (remainder < 0 && other == int(noChange)) {
        balanceGold = !deal.GetItemCount(owner, other, deal.any_type, ~0u);
        if (balanceGold) target = 0.5f;
    }
    if (isEmergencyDeal && remainder < 0) balanceGold = false;
    bool mine = !outgoing.empty(), theirs = !incoming.empty();
    for (const auto& term : terms) {
        mine |= term->GetFromPlayer() == owner;
        theirs |= term->GetFromPlayer() == other;
    }
    bool requireItem = goldChangeOnly;
    if (noChange == PlayerTypes{-1}) {
        if (!goldChangeOnly && baseWorth == 0 &&
            ((!theirs && initial + given <= allowedDelta) || (!mine && initial + received >= allowedDelta))) return false;
    } else {
        requireItem = (int(noChange) == other && !mine) || (int(noChange) == owner && !theirs);
    }
    // Price gold against the old proposal. The final tolerance check does
    // not roll back the subsequent ownership transfers.
    auto gold = balanceGold ? GetGoldToBalance(PlayerTypes{owner}, PlayerTypes{other}, deal, -target,
                                               requireItem, isEmergencyDeal) : Diplomacy::Deal::ItemArray{};
    for (const auto& term : incoming) deal.AddItem(requests.at(term.DealItemIndex));
    for (const auto& term : outgoing) deal.AddItem(offers.at(term.DealItemIndex));
    deal.ClearItemsByType(owner, other, Item::Gold::type, 0);
    deal.ClearItemsByType(other, owner, Item::Gold::type, 0);
    for (auto& item : gold)
        if (item->GetAmount()) deal.AddItem(item);
    const auto finalValue = EvaluateDeal(deal, nullptr);
    return isEmergencyDeal || (finalValue <= allowedDelta && finalValue >= -allowedDelta);
}

// Linux XP2 RVA 0x2067ec0
bool Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) {
    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> requested;
    const bool built = CanBuildDeal(deal, allowedDelta, requested, baseWorth, isEmergencyDeal, noChange, goldChangeOnly);
    if (built && noChange == PlayerTypes{-1} && !requested.empty()) {
        auto& history = m_requestedItems.edit();
        for (const auto& item : requested) history.push_back(item);
    }
    return built;
}

// Linux XP2 RVA 0x2067fd0
GameCore::Diplomacy::Deal::ProposalAction Diplomatic::ProcessDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, const GameCore::Diplomacy::Deal::Instance & kDeal, bool bIsEvaluation) {
    namespace Deal = Diplomacy::Deal;
    namespace Item = Deal::Item;
    using Simulation::DealMessages::Action;
    using Simulation::Deals::Direction;
    const Action action{int(eAction)};
    const int owner = m_pPlayer->GetID();
    const int opponent = kDeal.GetOtherPlayer(owner);
    auto& game = *m_pPlayer->game;
    const auto* other = game.GetPlayer(opponent);
    auto& manager = Simulation::Deals::ProposalManager(*m_pPlayer);
    int frozen = -1;
    bool mixed = false;
    for (const auto& item : kDeal.GetItems()) {
        if (!item) continue;
        if (frozen == -1) frozen = item->GetFromPlayer();
        else if (frozen != item->GetFromPlayer()) {
            mixed = true;
            frozen = -1;
            break;
        }
    }
    bool counter = false, goldFirst = false;
    auto reply = Action::accepted;
    FixedPoint base{}, total{};
    eastl::vector<int> invalid;
    if (action == Action::demanded) {
        bool threatened = false;
        for (const auto& [id, city] : m_pPlayer->GetCities()->GetList()) {
            if (!city.GetCityBuildAI().IsUnderThreat()) continue;
            CivKnowledge::ArmyInfo army;
            const int strength = m_pPlayer->GetTargets().GetKnowledgeBase().GetArmyAt(
                PlayerTypes{opponent}, city.GetLocation(), 5, army, 0, 2, false);
            const Simulation::AICities::CityDefenseAnalysis defense{city};
            if (!defense.center) throw std::logic_error("missing demanded city defenses");
            if (strength > FixedPoint::FromRaw(defense.center->GetBaseDefenseStrength()).AsInt()) {
                threatened = true;
                break;
            }
        }
        const auto enemyStrength = other->GetStats()->GetMilitaryStrength(-1, true);
        const auto ownStrength = m_pPlayer->GetStats()->GetMilitaryStrength(-1, true);
        FixedPoint budget{std::max(50, int(unsigned(enemyStrength) - unsigned(ownStrength)))};
        const auto forbidden = FixedPoint::FromRaw(Simulation::AICities::invalid_value);
        const auto stream = [&](FixedPoint amount, int duration) {
            const auto discount = m_pPlayer->grand_strategic_ai ? m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount()
                                                               : GlobalAi::Get().GetDefaultAiDiscount();
            return ValueManager::DiscountTimedIncomeStream(amount, discount, 0, duration);
        };
        bool blocked = false;
        const auto price = [&](Item::Instance& item, bool active) {
            if (item.GetType() == Item::Resources::type) {
                auto value = std::max(FixedPoint{10}, EvaluateDealItem(item, false));
                if (value > stream(FixedPoint{1.5f}, item.GetDuration())) {
                    if (active) return -forbidden;
                    blocked = true;
                    return forbidden;
                }
                return value;
            }
            if (active && item.GetType() == Item::Gold::type) {
                const auto gold = YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD")};
                return stream(ValueManager::NormalizeYields(item.GetAmount(), gold, m_pPlayer), item.GetDuration());
            }
            return EvaluateDealItem(item, false);
        };
        for (const auto* deal : manager.GetPlayerDeals(owner)) {
            if (deal->GetOtherPlayer(owner) != opponent) continue;
            for (const auto& item : deal->GetItems()) {
                if (!item->GetDuration()) budget = forbidden;
                else if (item->GetToPlayer() == opponent) budget -= price(*item, true);
            }
        }
        FixedPoint requested{};
        for (const auto& item : kDeal.GetItems()) {
            if (!item->GetDuration()) {
                requested = forbidden;
                blocked = true;
            } else if (item->GetToPlayer() == opponent) requested += price(*item, false);
        }
        if (!threatened || blocked || budget + requested <= 0) reply = Action::rejected;
    } else {
        const auto& indices = GlobalAi::Get().indices;
        const auto trade = kDeal.FindItemByType(owner, opponent, Item::Agreements::type, Item::Agreements::peace)
            ? indices.DIPLOACTION_MAKE_PEACE : indices.DIPLOACTION_PROPOSE_TRADE;
        base = kDeal.GetPlayer1() == owner ? DiploActions::GetActionWorth(*m_pPlayer, *other, this, trade)
                                          : -DiploActions::GetActionCost(*m_pPlayer, *other, this, trade);
        if (action == Action::accepted) {
            manager.EnactWorkingDeal(opponent, owner);
            return Deal::ProposalAction{int(Action::closed)};
        }
        total = base;
        switch (action) {
        case Action::rejected_permanent:
            for (const auto& item : kDeal.GetItems()) {
                if (item->GetFromPlayer() != owner && item->IsUnacceptable())
                    SetExcludedItem(item->GetFromPlayer(), item->GetType(), item->GetSubType());
            }
            [[fallthrough]];
        case Action::rejected:
            reply = Action::closed;
            break;
        case Action::adjusted:
            total += EvaluateDeal(kDeal, &invalid);
            if (total <= -5) reply = Action::rejected;
            break;
        case Action::inspect:
            total += EvaluateDeal(kDeal, &invalid);
            if (total < FixedPoint{-0.5f}) reply = Action::rejected;
            break;
        case Action::proposed:
            total += EvaluateDeal(kDeal, &invalid);
            for (const auto& item : kDeal.GetItems()) {
                if (item->GetFromPlayer() != owner)
                    ClearExcludedItem(PlayerTypes{item->GetFromPlayer()}, item->GetType(), item->GetSubType());
            }
            if (total < 0) {
                counter = total >= -50 && (mixed || (frozen == owner && !kDeal.IsDemand()));
                if (!counter) reply = Action::rejected;
            }
            break;
        case Action::equalize:
            total += EvaluateDeal(kDeal, &invalid);
            counter = true;
            frozen = -1;
            for (const auto& item : kDeal.GetItems())
                if (item->GetType() != Item::Gold::type) { goldFirst = true; break; }
            break;
        default: break;
        }
    }
    manager.CopyIncomingToOutgoingWorkingDeal(owner, opponent);
    const auto outgoing = [&] { return manager.GetWorkingDeal(Direction::outgoing, owner, opponent); };
    auto* working = outgoing();
    if (working) {
        working->SetIsDemand(kDeal.IsDemand() && !counter);
        working->SetIsGift(kDeal.IsGift() && !counter);
    }
    const auto send = [&](Action response) {
        auto* messages = manager.GetContext().messages;
        if (!messages) throw std::logic_error("missing deal message transport");
        auto& sessions = game.player_lifecycle.diplomacy->contacts.sessions;
        return Simulation::DealMessages::Requests{*messages, sessions, manager}.SendWorkingDeal(
            response, owner, opponent, action);
    };
    const auto signal = [&](Action response, const Deal::Instance* proposal) {
        if (!bIsEvaluation && proposal) game.GetSignals().deal_offered.Emit(m_pPlayer, other, int(response), *proposal);
    };
    if (counter) {
        if (!working) return Deal::ProposalAction{int(Action::closed)};
        if (!invalid.empty()) {
            working->SetUnacceptableItems({invalid.data(), invalid.size()});
            send(Action::rejected);
        } else {
            Deal::Instance original(working->context);
            original.Assign(*working);
            bool built = false;
            if (goldFirst) {
                built = TryBuildDeal(*working, 50, base, false, PlayerTypes{frozen}, true);
                if (!built) working->Assign(original);
            }
            if (!built) built = TryBuildDeal(*working, 50, base, false, PlayerTypes{frozen}, false);
            if (!built) {
                working->Assign(original);
                send(Action::equalize_failed);
            } else if (send(Action::adjusted) != 1) {
                signal(Action::closed, working);
                return Deal::ProposalAction{int(Action::closed)};
            }
        }
        reply = total >= 0 ? Action::adjusted : Action::rejected;
        signal(reply, working);
    } else if (reply == Action::rejected) {
        if (working) working->SetUnacceptableItems({invalid.data(), invalid.size()});
        send(reply);
        if (action != Action::inspect && !bIsEvaluation) signal(reply, outgoing());
    } else {
        if (action != Action::inspect && !bIsEvaluation) signal(reply, outgoing());
        if (reply == Action::accepted) send(reply);
    }
    return Deal::ProposalAction{int(reply)};
}

static DiplomaticActions bilateralAction(std::uint32_t type, const Simulation::AiIndices& indices) {
    switch (type) {
    case 0xb4f9542du: return indices.DIPLOACTION_OPEN_BORDERS;
    case 0xc08d3473u: return indices.DIPLOACTION_DIPLOMATIC_DELEGATION;
    case 0xc0b4a8bfu: return indices.DIPLOACTION_DECLARE_FRIENDSHIP;
    case 0xe7bac8f1u: return indices.DIPLOACTION_RESIDENT_EMBASSY;
    default: return DiplomaticActions{-1};
    }
}

// Linux XP2 RVA 0x20692e0
GameCore::Diplomacy::Deal::ProposalAction Diplomatic::ProcessAction(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer) {
    using GameCore::Diplomacy::Deal::ProposalAction;
    int result = 1;
    DiplomaticActions diploAction{-1};
    bool allowWithoutState = false;
    const auto& indices = GlobalAi::Get().indices;

    const auto type = static_cast<std::uint32_t>(kAction.GetType());
    switch (type) {
    case 0x0f46727fu: {
        const auto* relations = DiplomaticRelationsFor(*m_pPlayer);
        const int allianceType = relations ? relations->GetAllianceType(m_pPlayer->GetID(), static_cast<int>(eFromPlayer)) : -1;
        if (allianceType != -1) {
            allowWithoutState = true;
            if (const auto* alliance = Definitions::GetAllianceDefinitions().At(static_cast<std::uint32_t>(allianceType))) {
                for (const auto* row : alliance->GetActionCollection()) {
                    if (row) {
                        diploAction = static_cast<DiplomaticActions>(row->GetCollectionIndex());
                        break;
                    }
                }
            }
        }
        break;
    }
    case 0x7a5c1020u:
        switch (static_cast<std::uint32_t>(kAction.GetSubType())) {
        case 0x9c55a0d8u:
            result = 2;
            break;
        case 0xc298a89cu:
            diploAction = indices.DIPLOACTION_KEEP_PROMISE_DONT_SPY;
            break;
        case 0xef5ea8c1u:
            diploAction = indices.DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
            break;
        case 0xfadf5055u:
            diploAction = indices.DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
            break;
        case 0x1347b09fu:
            diploAction = indices.DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
            break;
        default:
            break;
        }
        break;
    default:
        diploAction = bilateralAction(type, indices);
        break;
    }

    const int actionFrom = kAction.GetFromPlayer();
    if (!m_diploActionEvaluator.m_value[actionFrom].IsInitialized()) {
        m_diploActionEvaluator.edit()[actionFrom].Initialize(
            PlayerTypes{m_pPlayer->GetID()}, PlayerTypes{actionFrom});
        if (!m_diplomaticStates.m_value[actionFrom].IsValid()) {
            if (m_diplomaticStates.m_value[actionFrom].GetStateIndex() == -1)
                m_diplomaticStates.edit()[actionFrom].Initialize(
                    PlayerTypes{m_pPlayer->GetID()}, PlayerTypes{actionFrom}, true);
            m_diplomaticStates.edit()[actionFrom].Activate(true);
        }
        return static_cast<ProposalAction>(2);
    }

    if (diploAction != DiplomaticActions{-1}) {
        const auto& state = m_diplomaticStates.m_value[actionFrom];
        const auto& allowed = state.GetAllowedActions();
        bool permitted = std::find(allowed.begin(), allowed.end(), diploAction) != allowed.end();
        if (!permitted) {
            const auto& responses = state.GetResponseActions();
            permitted = allowWithoutState || std::find(responses.begin(), responses.end(), diploAction) != responses.end();
        }
        if (!permitted ||
            m_diploActionEvaluator.m_value[actionFrom].Cost(diploAction, nullptr, nullptr, DealDirection{1}) > FixedPoint{0})
            result = 2;
        ChangePartnerActionClosed(eFromPlayer, diploAction, false);
    }
    return static_cast<ProposalAction>(result);
}

// Linux XP2 RVA 0x2069740
void Diplomatic::ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::ProposalAction eResult) {
    const auto diploAction = bilateralAction(static_cast<std::uint32_t>(kAction.GetType()), GlobalAi::Get().indices);
    const auto* def = Definitions::GetDiplomaticActionDefinitions().At(static_cast<std::uint32_t>(diploAction));
    if (static_cast<int>(eResult) != 1) {
        if (def && def->GetCost() > 0)
            m_pPlayer->GetEconomicAI().Spend(FixedPoint{-def->GetCost()}, Economic::SAVINGS_TYPE::EXPANSION_SAVING);
        if (static_cast<int>(eResult) == 12 && diploAction != DiplomaticActions{-1})
            ChangePartnerActionClosed(eToPlayer, diploAction, true);
    }
    if (diploAction != DiplomaticActions{-1})
        m_diploActionEvaluator.edit()[static_cast<int>(eToPlayer)].ClearAction(diploAction);
}

// Linux XP2 RVA 0x206d9b0
GameCore::AI::DiplomaticPreference Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions action) const {
    if (action == DiplomaticActions{-1}) return DiplomaticPreference::NEUTRAL;
    const int value = m_actionPreference.m_value.at(static_cast<int>(action));
    return value > 0 ? DiplomaticPreference::FAVORED :
           value < 0 ? DiplomaticPreference::DISFAVORED : DiplomaticPreference::NEUTRAL;
}

// Linux XP2 RVA 0x206dcd0
void Diplomatic::AdjustTrustValue(GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    m_playerTrusts.m_value[int(opponent)] += value;
}

// Linux XP2 RVA 0x206de90
const GameCore::AI::ActionEvalVector & Diplomatic::GetDiploActionEvaluators() const {
    return m_diploActionEvaluator.m_value;
}

// Linux XP2 RVA 0x206e1c0
GameCore::FixedPoint Diplomatic::GetTrustValue(GameCore::PlayerTypes opponent) const {
    return m_playerTrusts.m_value[int(opponent)];
}

// Linux XP2 RVA 0x206e300
const GameCore::Player::Instance * Diplomatic::GetPlayer() const {
    return m_pPlayer;
}

// Linux XP2 RVA 0x206f310
int Diplomatic::GetFavorTradedThisTurn() const {
    return m_favorTradedThisTurn.m_value;
}

// Linux XP2 RVA 0x206f370
bool Diplomatic::IsMajorThreat(GameCore::PlayerTypes opponent) const {
    return m_playerMajorThreats.m_value[int(opponent)];
}

// Linux XP2 RVA 0x206f9a0
int Diplomatic::GetKnownDiplomaticScore(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes vis) const {
    return m_visibleScores.m_value[int(vis)][int(player)].AsInt();
}

// Linux XP2 RVA 0x206f9d0
bool Diplomatic::WantsToBefriend(GameCore::PlayerTypes player) const {
    return m_bestPotentialFriend.m_value == player;
}

// Linux XP2 RVA 0x206f9e0
GameCore::FixedPoint Diplomatic::GetMinimalForceStrengthToWatch() const {
    return m_minForceToNotice.m_value;
}

// Linux XP2 RVA 0x206fa00
GameCore::FixedPoint Diplomatic::GetMinimalForceStrengthToWorry() const {
    return m_minTroublingForce.m_value;
}

// Linux XP2 RVA 0x206fa20
int Diplomatic::GetDiplomaticScore(GameCore::PlayerTypes player) const {
    return m_diplomaticScores.m_value[int(player)].AsInt();
}

// Linux XP2 RVA 0x208c510
GameCore::FixedPoint Diplomatic::GetThreatValue(GameCore::PlayerTypes opponent) const {
    return m_playerThreats.m_value[int(opponent)];
}

// Linux XP2 RVA 0x208c540
int Diplomatic::GetNumMajorsMet() const {
    return m_numMajorsMet.m_value;
}

// Linux XP2 RVA 0x208ea70
void Diplomatic::SetTradeWithHuman(bool trade) {
    m_tradeWithHuman = trade;
}

// Linux XP2 RVA 0x208eb70
GameCore::AI::DiplomaticPreference Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes alliance) const {
    return alliance == AllianceTypes{-1} ? DiplomaticPreference::NEUTRAL : m_favoredAlliances[int(alliance)];
}

// Linux XP2 RVA 0x208ebe0
bool Diplomatic::GetTradeWithHuman() const {
    return m_tradeWithHuman;
}

// Linux XP2 RVA 0x208ec00
void Diplomatic::ClearRequestedItems() {
    m_requestedItems.edit().clear();
}

// Linux XP2 RVA 0x208ec30
const TreeModifierList& Diplomatic::GetInfluenceModifiers() const {
    return m_influenceModifiers;
}

// Linux XP2 RVA 0x20a09a0
GameCore::AI::ActionEvalVector & Diplomatic::EditDiploActionEvaluators() {
    return m_diploActionEvaluator.edit();
}

// Linux XP2 RVA 0x2112e60
AllianceIndexType<DiplomaticPreference> & Diplomatic::EditAlliancePreferences() {
    return m_favoredAlliances;
}

// Linux XP2 RVA 0x2112ed0
Diplomatic::Preferences& Diplomatic::EditDiplomaticPreferences() {
    return m_actionPreference.edit();
}

// Linux XP2 RVA 0x2c70430
void Diplomatic::TrackTradedFavor(int favorAmt) {
    m_favorTradedThisTurn.edit() = int(unsigned(m_favorTradedThisTurn.m_value) + unsigned(favorAmt));
}

} // namespace GameCore::AI

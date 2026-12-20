#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "Serialization/GlobalAiStream.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Lists/Functions.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"

#include <bit>
#include <exception>
#include <stdexcept>
#include <string>
#include <utility>

namespace GameCore::AI {

// Linux XP2 RVA 0x2667960
bool GlobalAi::IsProcessingAi() const noexcept {
    return work_count > 0;
}

// Linux XP2 RVA 0x1fcc340
Lists::Handler<BoostSupport>& GlobalAi::GetTechBoostHandler() {
    return m_techBoostSupportQuery;
}

// Linux XP2 RVA 0x1fcc610
BoostSupportFunctions& GlobalAi::GetBoostSupport() {
    return m_boostSupport;
}

// Linux XP2 RVA 0x1fcc8e0
int GlobalAi::GetHorizon(GameCore::AI::ValueHorizon horizon) const {
    return m_valueHorizons.at(static_cast<unsigned>(horizon));
}

// Linux XP2 RVA 0x1fe2740
const GlobalAi::ProjectModifiers& GlobalAi::GetProjectModifierAnalyzers() const {
    return m_projectModifiers;
}

// Linux XP2 RVA 0x1fe4270
Lists::Handler<String::Basic>& GlobalAi::GetCityEventHandler() {
    return m_cityTriggersQuery;
}

// Linux XP2 RVA 0x1fe5720
unsigned int GlobalAi::GetNumStartingCities() const {
    return m_numStartingCities.m_value;
}

// Linux XP2 RVA 0x201cd20
Control::Factory& GlobalAi::GetControlFactory() {
    return m_controlFactory.edit();
}

// Linux XP2 RVA 0x2020cb0
void GlobalAi::ProcessAi() {
    m_processingAis.edit() = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(work_count) + 1u);
}

// Linux XP2 RVA 0x2020e80
void GlobalAi::EndAiProcessing() {
    m_processingAis.edit() = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(work_count) - 1u);
}

// Linux XP2 RVA 0x2037ae0
const GameCore::AI::CongressSupport & GlobalAi::GetCongressSupport() const {
    return m_congressSupport;
}

// Linux XP2 RVA 0x203a900
Lists::Handler<bool>& GlobalAi::GetCivicsHandler() {
    return m_favoredCivicQuery;
}

// Linux XP2 RVA 0x203a910
Lists::Handler<bool>& GlobalAi::GetPoliciesHandler() {
    return m_favoredPolicyQuery;
}

// Linux XP2 RVA 0x203a920
Lists::Handler<int>& GlobalAi::GetResolutionHandler() {
    return m_favoredResolutionQuery;
}

// Linux XP2 RVA 0x203a930
Lists::Handler<int>& GlobalAi::GetDiscussionHandler() {
    return m_favoredDiscussionQuery;
}

// Linux XP2 RVA 0x203af60
GameCore::AI::GameEffectAnalyzer & GlobalAi::GetEffectAnalyzer() {
    return m_effectAnalyzer;
}

// Linux XP2 RVA 0x206e310
Lists::Handler<DiplomaticPreference>& GlobalAi::GetAllianceHandler() {
    return m_favoredAllianceQuery;
}

// Linux XP2 RVA 0x206e320
Lists::Handler<int>& GlobalAi::GetDiploActionHandler() {
    return m_favoredDiploActionQuery;
}

// Linux XP2 RVA 0x208e540
GameCore::AI::DiplomaticActionEvaluators & GlobalAi::GetDiplomaticActionEvaluators() {
    return *m_diplomaticActionEvaluators;
}

// Linux XP2 RVA 0x208ebb0
const TreeModifierLists& GlobalAi::GetAllianceModifierAnalyzers(int allianceLevel) const {
    return m_allianceModifiers[allianceLevel];
}

// Linux XP2 RVA 0x2096830
const GameCore::AI::DiplomaticSupport & GlobalAi::GetDiplomaticSupport() const {
    return m_diplomaticSupport;
}

// Linux XP2 RVA 0x20a8a90
Lists::Handler<int>& GlobalAi::GetSavingsHandler() {
    return m_savingsQuery;
}

// Linux XP2 RVA 0x20b9ee0
GameCore::AI::EspionageManager & GlobalAi::GetEspionageManager() {
    return m_espionageManager;
}

// Linux XP2 RVA 0x20f41d0
void GlobalAi::Write(Serialization::OStream& stream) const {
    using Simulation::MessageStream::Write;
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        throw std::logic_error("missing global AI definitions");
    auto& out = stream.bytes;
    Write(out, 4u);
    Write(out, m_numStartingCities.m_value);
    stream << m_mayhemTracker.m_value << m_controlFactory.m_value << m_espionageManager << m_religiousManager;
    Serialization::Write(out, m_defaultAiDiscount);
    Write(out, unsigned(m_valueHorizons.size()));
    for (int horizon : m_valueHorizons) Write(out, horizon);
    const auto& yields = Definitions::GetYieldDefinitions();
    if (m_yieldAdvantage.m_value.size() != yields.GetCount() || m_yieldError.m_value.size() != yields.GetCount())
        throw std::logic_error("missing global AI yield data");
    Serialization::WriteIndexHashArray(out, m_yieldAdvantage.m_value.data(), yields);
    Serialization::WriteIndexHashArray(out, m_yieldError.m_value.data(), yields);
}

// Linux XP2 RVA 0x20f42d0
void GlobalAi::Read(Serialization::IStream& stream) {
    using Simulation::MessageStream::Read;
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        throw std::logic_error("missing global AI definitions");
    InitializeAnalyzers();
    auto& in = stream.bytes;
    unsigned version;
    Read(in, version);
    if (version != 4) throw std::invalid_argument("unsupported global AI version");
    Read(in, m_numStartingCities.edit());
    stream >> m_mayhemTracker.edit() >> m_controlFactory.edit() >> m_espionageManager >> m_religiousManager;
    Serialization::Read(in, discount.edit());
    unsigned count;
    Read(in, count);
    horizons.edit().clear();
    for (unsigned i = 0; i < count; ++i) Read(in, m_valueHorizons.emplace_back());
    m_processingAis.edit() = 0;
    const auto& yields = Definitions::GetYieldDefinitions();
    for (auto* field : {&m_yieldAdvantage, &m_yieldError}) {
        auto& values = field->edit();
        values.assign(yields.GetCount(), FixedPoint{});
        Serialization::ReadIndexHashArray(in, values.data(), yields);
    }
    InitArchive();
}

// Linux XP2 RVA 0x20f59a0
GlobalAi::GlobalAi() = default;

// Linux XP2 RVA 0x20f6760
GlobalAi::~GlobalAi() = default;

void GlobalAi::SubscribeEvents() {
    auto* components = Context::Globals::GetGame()->components;
    auto& game = components && components->state ? components->state->game : Context::Globals::GetContext()->GetStream().game;
    if (!game.signals) return;
    auto& signals = game.GetSignals();
    combat = signals.combat_occurred.SubscribeHandle(
        // Linux XP2 RVA 0x20fc870
        [this](const Combat::Results& results) { m_mayhemTracker.edit().LogCombatEvent(results); }, &endpoints[0]);
    // Linux XP2 RVA 0x20fc960
    auto war = [this](const Player::Instance* a, const Player::Instance* b, WarTypes type, bool) {
        m_mayhemTracker.edit().LogWarDeclaration(a, b, type);
    };
    warDeclaration = signals.war_declared.SubscribeHandle(
        [&game, war](int a, int b, unsigned type, bool flag) {
            auto* attacker = game.GetPlayer(a);
            auto* defender = game.GetPlayer(b);
            if (attacker && defender) war(attacker, defender, WarTypes(type), flag);
        }, &endpoints[1]);
    denouncement = signals.player_denounced.SubscribeHandle(
        // Linux XP2 RVA 0x20fca70
        [this](const Player::Instance* a, const Player::Instance* b) {
            m_mayhemTracker.edit().LogDenouncement(a, b);
        }, &endpoints[2]);
    // Linux XP2 RVA 0x20fcb70
    auto building = [this](const City::Instance* city, BuildingTypes type, bool pillaged) {
        if (pillaged) m_mayhemTracker.edit().LogBuildingPillageEvent(city, type);
    };
    buildingPillage = signals.building_pillage_changed.SubscribeHandle(
        [building](const City::Instance* city, int type, bool pillaged) {
            building(city, BuildingTypes(type), pillaged);
        }, &endpoints[3]);
    // Linux XP2 RVA 0x20fcc80
    auto district = [this](District::Instance* site) { m_mayhemTracker.edit().LogDistrictPillageEvent(site); };
    districtPillage = signals.district_pillaged.SubscribeHandle(
        [district](const Simulation::DistrictWork* site) { district(site ? site->native : nullptr); }, &endpoints[4]);
    // Linux XP2 RVA 0x20fcd70
    auto improvement = [this](Map::Plot::Instance* plot, ImprovementTypes type) {
        m_mayhemTracker.edit().LogPillageEvent(plot, type);
    };
    improvementPillage = signals.improvement_pillaged.SubscribeHandle(
        [&game, improvement](const Map::IInstance::Plot* plot, int type) {
            if (plot && game.map_instance) {
                auto view = game.map_instance->View(plot->index);
                improvement(&view, ImprovementTypes(type));
            } else improvement(nullptr, ImprovementTypes(type));
        }, &endpoints[5]);
    // Linux XP2 RVA 0x20fce70
    auto destroyed = [this](Player::Instance* player) { m_mayhemTracker.edit().LogPlayerDestruction(player); };
    playerDestruction = signals.player_destroyed.SubscribeHandle(
        [&game, destroyed](int id) { if (auto* player = game.GetPlayer(id)) destroyed(player); }, &endpoints[6]);
    // Linux XP2 RVA 0x20fcf60
    auto launch = [this](Unit::Instance* unit, const Map::Plot::Instance* plot, WMDTypes type) {
        m_mayhemTracker.edit().LogNuclearLaunch(unit, plot, type);
    };
    nuclearLaunch = signals.unit_wmd_strike.SubscribeHandle(
        [&game, launch](Unit::Instance* unit, const Map::IInstance::Plot* plot, int type) {
            launch(unit, plot && game.map_instance ? game.map_instance->BorrowPlot(plot->index) : nullptr, WMDTypes(type));
        }, &endpoints[7]);
    playerIntroduction = signals.player_introduced.SubscribeHandle(
        [this](const Player::Instance* player, int reason) {
            OnPlayerIntroduced(player, PlayerIntroductionTypes(reason));
        }, &endpoints[8]);
}

void GlobalAi::UnsubscribeEvents() {
    for (auto* handle : {&combat, &warDeclaration, &denouncement, &buildingPillage, &districtPillage,
                         &improvementPillage, &playerDestruction, &nuclearLaunch, &playerIntroduction})
        handle->Unsubscribe();
    for (auto& endpoint : endpoints) endpoint.reset();
}

// Linux XP2 RVA 0x20f6b10
void GlobalAi::Initialize() {
    /* XP2 assembly
    0x20f6b10: push   rbp
    0x20f6b11: push   r15
    0x20f6b13: push   r14
    0x20f6b15: push   r12
    0x20f6b17: push   rbx
    0x20f6b18: sub    rsp,0x500
    0x20f6b1f: mov    r15,rdi
    0x20f6b22: mov    DWORD PTR [r15+0x2e70],0x1
    0x20f6b2d: mov    rax,QWORD PTR [rip+0x1a170fc]        # 3b0dc30 <GameCore::AI::GlobalAi::s_barbarianLeader-0xf2028>
    0x20f6b34: mov    DWORD PTR [rax],0xffffffff
    0x20f6b3a: call   1f1e040 <GameCore::AI::InitializeIndices()@plt>
    0x20f6b3f: call   1ee1e00 <GameCore::AI::BehaviorTree::InitializeBehaviorTreeNodeIndices()@plt>
    0x20f6b44: call   1f7ad50 <GameCore::AI::Operation::OperationEvaluator::StartupGame()@plt>
    0x20f6b49: call   1e61b80 <Platform::JobManager::CreateJobList()@plt>
    0x20f6b4e: mov    QWORD PTR [r15+0x438],rax
    0x20f6b55: lea    rdi,[r15+0x170]
    0x20f6b5c: call   1e8a5c0 <FAutoVariable<GameCore::AI::Control::Factory, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6b61: mov    rdi,rax
    0x20f6b64: call   1e15100 <GameCore::AI::Control::Factory::Initialize()@plt>
    0x20f6b69: lea    rdi,[r15+0x188]
    0x20f6b70: call   1e86c70 <GameCore::AI::UnitEfficiencyManager::Initialize()@plt>
    0x20f6b75: lea    rdi,[r15+0x2f0]
    0x20f6b7c: call   1ee55a0 <GameCore::AI::BoostSupportFunctions::Initialize()@plt>
    0x20f6b81: lea    rdi,[r15+0x368]
    0x20f6b88: call   1eca720 <GameCore::AI::CongressSupport::Initialize()@plt>
    0x20f6b8d: lea    rdi,[r15+0x318]
    0x20f6b94: call   1e47940 <GameCore::AI::DiplomaticSupport::Initialize()@plt>
    0x20f6b99: lea    rdi,[r15+0x390]
    0x20f6ba0: call   1ed0670 <GameCore::AI::Operation::OperationConditionFunctions::Initialize()@plt>
    0x20f6ba5: lea    rdi,[r15+0x3b8]
    0x20f6bac: call   1e1bae0 <GameCore::AI::VictorySupportFunctions::Initialize()@plt>
    0x20f6bb1: lea    rdi,[r15+0x158]
    0x20f6bb8: call   1e81460 <FAutoVariable<GameCore::AI::MayhemTracker, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6bbd: mov    rdi,rax
    0x20f6bc0: call   1f36620 <GameCore::AI::MayhemTracker::Reset(GameCore::AI::GlobalAi&)@plt>
    0x20f6bc5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f6bca: mov    ebp,eax
    0x20f6bcc: lea    rdx,[rip+0xd20156]        # 2e16d29 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x2b9>
    0x20f6bd3: mov    edi,0xe8
    0x20f6bd8: mov    ecx,0x216
    0x20f6bdd: mov    r8d,0x33
    0x20f6be3: xor    r9d,r9d
    0x20f6be6: mov    esi,ebp
    0x20f6be8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f6bed: mov    rbx,rax
    0x20f6bf0: mov    rdi,rbx
    0x20f6bf3: call   1ee28c0 <GameCore::AI::DiplomaticActionEvaluators::DiplomaticActionEvaluators()@plt>
    0x20f6bf8: mov    rbp,QWORD PTR [r15+0x3e0]
    0x20f6bff: mov    QWORD PTR [r15+0x3e0],rbx
    0x20f6c06: test   rbp,rbp
    0x20f6c09: je     20f6c1b
    0x20f6c0b: mov    rdi,rbp
    0x20f6c0e: call   1f94ad0 <GameCore::AI::DiplomaticActionEvaluators::~DiplomaticActionEvaluators()@plt>
    0x20f6c13: mov    rdi,rbp
    0x20f6c16: call   1e79f60 <operator delete(void*)@plt>
    0x20f6c1b: mov    rdi,QWORD PTR [r15+0x3e0]
    0x20f6c22: call   1ebfd10 <GameCore::AI::DiplomaticActionEvaluators::Initialize()@plt>
    0x20f6c27: mov    DWORD PTR [rsp+0x20],0x0
    0x20f6c2f: lea    rdi,[r15+0x100]
    0x20f6c36: lea    rsi,[rsp+0x20]
    0x20f6c3b: call   1e8d600 <FAutoVariable<int, GameCore::AI::GlobalAi>::operator=(int&&)@plt>
    0x20f6c40: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20f6c45: mov    rbx,rax
    0x20f6c48: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20f6c4d: mov    rdi,rax
    0x20f6c50: call   1e81d10 <GameCore::Game::GlobalParameters::AI_DISCOUNT_RATE() const@plt>
    0x20f6c55: lea    rbp,[rsp+0xa8]
    0x20f6c5d: mov    rdi,rbp
    0x20f6c60: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20f6c65: lea    r14,[rsp+0x20]
    0x20f6c6a: mov    rdi,r14
    0x20f6c6d: mov    rsi,rbx
    0x20f6c70: mov    rdx,rbp
    0x20f6c73: call   1e93e50 <GameCore::Rules::Economic::Instance::AdjustForGameSpeedInverted(FixedPointT<8u>)@plt>
    0x20f6c78: lea    rdi,[r15+0x118]
    0x20f6c7f: mov    rsi,r14
    0x20f6c82: call   1eb19b0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::GlobalAi>::operator=(FixedPointT<8u>&&)@plt>
    0x20f6c87: lea    rbx,[r15+0x130]
    0x20f6c8e: mov    rdi,rbx
    0x20f6c91: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6c96: mov    DWORD PTR [rsp+0x20],0x0
    0x20f6c9e: lea    rdx,[rsp+0x20]
    0x20f6ca3: mov    esi,0x4
    0x20f6ca8: mov    rdi,rax
    0x20f6cab: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x20f6cb0: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20f6cb5: mov    esi,0x32
    0x20f6cba: mov    rdi,rax
    0x20f6cbd: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x20f6cc2: mov    ebp,eax
    0x20f6cc4: mov    rdi,rbx
    0x20f6cc7: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6ccc: xor    esi,esi
    0x20f6cce: mov    rdi,rax
    0x20f6cd1: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f6cd6: mov    DWORD PTR [rax],ebp
    0x20f6cd8: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20f6cdd: mov    esi,0x64
    0x20f6ce2: mov    rdi,rax
    0x20f6ce5: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x20f6cea: mov    ebp,eax
    0x20f6cec: mov    rdi,rbx
    0x20f6cef: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6cf4: mov    esi,0x1
    0x20f6cf9: mov    rdi,rax
    0x20f6cfc: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f6d01: mov    DWORD PTR [rax],ebp
    0x20f6d03: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20f6d08: mov    esi,0xc8
    0x20f6d0d: mov    rdi,rax
    0x20f6d10: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x20f6d15: mov    ebp,eax
    0x20f6d17: mov    rdi,rbx
    0x20f6d1a: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6d1f: mov    esi,0x2
    0x20f6d24: mov    rdi,rax
    0x20f6d27: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f6d2c: mov    DWORD PTR [rax],ebp
    0x20f6d2e: mov    rdi,rbx
    0x20f6d31: call   1f3a300 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6d36: mov    esi,0x3
    0x20f6d3b: mov    rdi,rax
    0x20f6d3e: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20f6d43: mov    DWORD PTR [rax],0x32
    0x20f6d49: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f6d4e: mov    rdi,rax
    0x20f6d51: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x20f6d56: mov    ebx,eax
    0x20f6d58: lea    rdi,[r15+0x98]
    0x20f6d5f: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6d64: mov    rbp,rax
    0x20f6d67: lea    r14,[rsp+0x20]
    0x20f6d6c: xorps  xmm0,xmm0
    0x20f6d6f: mov    rdi,r14
    0x20f6d72: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20f6d77: mov    rdi,rbp
    0x20f6d7a: mov    esi,ebx
    0x20f6d7c: mov    rdx,r14
    0x20f6d7f: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20f6d84: lea    rdi,[r15+0xc0]
    0x20f6d8b: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20f6d90: mov    rbp,rax
    0x20f6d93: lea    r14,[rsp+0x20]
    0x20f6d98: xorps  xmm0,xmm0
    0x20f6d9b: mov    rdi,r14
    0x20f6d9e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20f6da3: mov    rdi,rbp
    0x20f6da6: mov    esi,ebx
    0x20f6da8: mov    rdx,r14
    0x20f6dab: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20f6db0: lea    rbx,[r15+0x1f40]
    0x20f6db7: mov    DWORD PTR [rsp+0x10],0x0
    0x20f6dbf: call   1e54af0 <GameCore::Definitions::GetSettlementPreferenceDefinitions()@plt>
    0x20f6dc4: mov    rbp,rax
    0x20f6dc7: lea    r14,[rsp+0x20]
    0x20f6dcc: mov    rdi,r14
    0x20f6dcf: call   20f7e80 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_0, void>(GameCore::AI::GlobalAi::Initialize()::$_0)>
    0x20f6dd4: lea    rsi,[rip+0xd4a862]        # 2e4163d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xba1d>
    0x20f6ddb: lea    rdx,[rip+0xd1ff8e]        # 2e16d70 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x300>
    0x20f6de2: lea    rcx,[rsp+0x10]
    0x20f6de7: mov    rdi,rbx
    0x20f6dea: mov    r8,rbp
    0x20f6ded: mov    r9,r14
    0x20f6df0: call   1e43920 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6df5: lea    rdi,[rsp+0x20]
    0x20f6dfa: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6dff: lea    rbx,[r15+0x2090]
    0x20f6e06: mov    DWORD PTR [rsp+0x10],0x0
    0x20f6e0e: call   1ea2f30 <GameCore::Definitions::GetAiBuildSpecializationDefinitions()@plt>
    0x20f6e13: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6e1c: lea    rsi,[rip+0xd3f2b5]        # 2e360d8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4b8>
    0x20f6e23: lea    rdx,[rip+0xd1ff55]        # 2e16d7f <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x30f>
    0x20f6e2a: lea    rcx,[rsp+0x10]
    0x20f6e2f: lea    r9,[rsp+0x20]
    0x20f6e34: mov    rdi,rbx
    0x20f6e37: mov    r8,rax
    0x20f6e3a: call   1e4a990 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollection<GameCore::Definition::AiBuildSpecialization> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6e3f: lea    rdi,[rsp+0x20]
    0x20f6e44: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6e49: lea    rbx,[r15+0x440]
    0x20f6e50: mov    DWORD PTR [rsp+0x10],0x0
    0x20f6e58: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x20f6e5d: mov    rbp,rax
    0x20f6e60: lea    r14,[rsp+0x20]
    0x20f6e65: mov    rdi,r14
    0x20f6e68: call   20f7e90 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_1, void>(GameCore::AI::GlobalAi::Initialize()::$_1)>
    0x20f6e6d: lea    rsi,[rip+0xd3f0a0]        # 2e35f14 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2f4>
    0x20f6e74: lea    rdx,[rip+0xd1ff17]        # 2e16d92 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x322>
    0x20f6e7b: lea    rcx,[rsp+0x10]
    0x20f6e80: mov    rdi,rbx
    0x20f6e83: mov    r8,rbp
    0x20f6e86: mov    r9,r14
    0x20f6e89: call   1e013d0 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6e8e: lea    rdi,[rsp+0x20]
    0x20f6e93: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6e98: lea    rbx,[r15+0x590]
    0x20f6e9f: mov    BYTE PTR [rsp+0x10],0x0
    0x20f6ea4: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20f6ea9: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6eb2: lea    rsi,[rip+0xd40fdd]        # 2e37e96 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2276>
    0x20f6eb9: lea    rdx,[rip+0xd1fedd]        # 2e16d9d <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x32d>
    0x20f6ec0: lea    rcx,[rsp+0x10]
    0x20f6ec5: lea    r9,[rsp+0x20]
    0x20f6eca: mov    rdi,rbx
    0x20f6ecd: mov    r8,rax
    0x20f6ed0: call   1f60690 <void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6ed5: lea    rdi,[rsp+0x20]
    0x20f6eda: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6edf: lea    rbx,[r15+0x6e0]
    0x20f6ee6: mov    BYTE PTR [rsp+0x10],0x0
    0x20f6eeb: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20f6ef0: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6ef9: lea    rsi,[rip+0xd47f35]        # 2e3ee35 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9215>
    0x20f6f00: lea    rdx,[rip+0xd1fea0]        # 2e16da7 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x337>
    0x20f6f07: lea    rcx,[rsp+0x10]
    0x20f6f0c: lea    r9,[rsp+0x20]
    0x20f6f11: mov    rdi,rbx
    0x20f6f14: mov    r8,rax
    0x20f6f17: call   1e599f0 <void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6f1c: lea    rdi,[rsp+0x20]
    0x20f6f21: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6f26: lea    rbx,[r15+0xc20]
    0x20f6f2d: mov    BYTE PTR [rsp+0x10],0x0
    0x20f6f32: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x20f6f37: mov    rbp,rax
    0x20f6f3a: lea    r14,[rsp+0x20]
    0x20f6f3f: mov    rdi,r14
    0x20f6f42: call   20f7ea0 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_2, void>(GameCore::AI::GlobalAi::Initialize()::$_2)>
    0x20f6f47: lea    rsi,[rip+0xd4b0a6]        # 2e41ff4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc3d4>
    0x20f6f4e: lea    rdx,[rip+0xd1fe5d]        # 2e16db2 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x342>
    0x20f6f55: lea    rcx,[rsp+0x10]
    0x20f6f5a: mov    rdi,rbx
    0x20f6f5d: mov    r8,rbp
    0x20f6f60: mov    r9,r14
    0x20f6f63: call   1f2b010 <void GameCore::AI::Lists::Handler<bool>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(char const*, char const*, bool const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6f68: lea    rdi,[rsp+0x20]
    0x20f6f6d: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6f72: lea    rbx,[r15+0x2330]
    0x20f6f79: mov    DWORD PTR [rsp+0x10],0x0
    0x20f6f81: call   1f81190 <GameCore::Definitions::GetSavingTypeDefinitions()@plt>
    0x20f6f86: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6f8f: lea    rsi,[rip+0xd4a23e]        # 2e411d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb5b4>
    0x20f6f96: lea    rdx,[rip+0xd1fe24]        # 2e16dc1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x351>
    0x20f6f9d: lea    rcx,[rsp+0x10]
    0x20f6fa2: lea    r9,[rsp+0x20]
    0x20f6fa7: mov    rdi,rbx
    0x20f6faa: mov    r8,rax
    0x20f6fad: call   1f5ddc0 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6fb2: lea    rdi,[rsp+0x20]
    0x20f6fb7: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f6fbc: lea    rdi,[rsp+0x10]
    0x20f6fc1: xor    esi,esi
    0x20f6fc3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x20f6fc8: call   1eb3630 <GameCore::Definitions::GetCityEventDefinitions()@plt>
    0x20f6fcd: lea    rdi,[r15+0x2b10]
    0x20f6fd4: mov    QWORD PTR [rsp+0x40],0x0
    0x20f6fdd: lea    rsi,[rip+0xd40dcb]        # 2e37daf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x218f>
    0x20f6fe4: lea    rdx,[rip+0xdac2d5]        # 2ea32c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb90>
    0x20f6feb: lea    rcx,[rsp+0x10]
    0x20f6ff0: lea    r9,[rsp+0x20]
    0x20f6ff5: mov    r8,rax
    0x20f6ff8: call   1e4adc0 <void GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> >(char const*, char const*, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CityEvent> const&, std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f6ffd: lea    rdi,[rsp+0x20]
    0x20f7002: call   1e25300 <std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7007: lea    rdi,[rsp+0x10]
    0x20f700c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f7011: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20f7016: lea    rbx,[r15+0x830]
    0x20f701d: mov    DWORD PTR [rsp+0x18],0x0
    0x20f7025: mov    QWORD PTR [rsp+0x20],rax
    0x20f702a: mov    QWORD PTR [rsp+0x10],rax
    0x20f702f: lea    rbp,[rsp+0x4d0]
    0x20f7037: mov    rdi,rbp
    0x20f703a: call   20f8070 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_7, void>(GameCore::AI::GlobalAi::Initialize()::$_7)>
    0x20f703f: lea    rsi,[rsp+0x18]
    0x20f7044: lea    rdx,[rsp+0x20]
    0x20f7049: lea    rcx,[rsp+0x10]
    0x20f704e: mov    rdi,rbx
    0x20f7051: mov    r8,rbp
    0x20f7054: call   20f7eb0 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_3, GameCore::AI::GlobalAi::Initialize()::$_4, GameCore::AI::GlobalAi::Initialize()::$_5, GameCore::AI::GlobalAi::Initialize()::$_6>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_3&&, GameCore::AI::GlobalAi::Initialize()::$_4&&, GameCore::AI::GlobalAi::Initialize()::$_5&&, GameCore::AI::GlobalAi::Initialize()::$_6&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7059: lea    rdi,[rsp+0x4d0]
    0x20f7061: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7066: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x20f706b: lea    rbx,[r15+0x980]
    0x20f7072: mov    DWORD PTR [rsp+0x18],0x0
    0x20f707a: mov    QWORD PTR [rsp+0x20],rax
    0x20f707f: mov    QWORD PTR [rsp+0x10],rax
    0x20f7084: lea    rbp,[rsp+0x4a0]
    0x20f708c: mov    rdi,rbp
    0x20f708f: call   20f8240 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_12, void>(GameCore::AI::GlobalAi::Initialize()::$_12)>
    0x20f7094: lea    rsi,[rsp+0x18]
    0x20f7099: lea    rdx,[rsp+0x20]
    0x20f709e: lea    rcx,[rsp+0x10]
    0x20f70a3: mov    rdi,rbx
    0x20f70a6: mov    r8,rbp
    0x20f70a9: call   20f8080 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_8, GameCore::AI::GlobalAi::Initialize()::$_9, GameCore::AI::GlobalAi::Initialize()::$_10, GameCore::AI::GlobalAi::Initialize()::$_11>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_8&&, GameCore::AI::GlobalAi::Initialize()::$_9&&, GameCore::AI::GlobalAi::Initialize()::$_10&&, GameCore::AI::GlobalAi::Initialize()::$_11&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f70ae: lea    rdi,[rsp+0x4a0]
    0x20f70b6: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f70bb: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x20f70c0: lea    rbx,[r15+0xad0]
    0x20f70c7: mov    DWORD PTR [rsp+0x18],0x0
    0x20f70cf: mov    QWORD PTR [rsp+0x20],rax
    0x20f70d4: mov    QWORD PTR [rsp+0x10],rax
    0x20f70d9: lea    rbp,[rsp+0x470]
    0x20f70e1: mov    rdi,rbp
    0x20f70e4: call   20f8410 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_17, void>(GameCore::AI::GlobalAi::Initialize()::$_17)>
    0x20f70e9: lea    rsi,[rsp+0x18]
    0x20f70ee: lea    rdx,[rsp+0x20]
    0x20f70f3: lea    rcx,[rsp+0x10]
    0x20f70f8: mov    rdi,rbx
    0x20f70fb: mov    r8,rbp
    0x20f70fe: call   20f8250 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_13, GameCore::AI::GlobalAi::Initialize()::$_14, GameCore::AI::GlobalAi::Initialize()::$_15, GameCore::AI::GlobalAi::Initialize()::$_16>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_13&&, GameCore::AI::GlobalAi::Initialize()::$_14&&, GameCore::AI::GlobalAi::Initialize()::$_15&&, GameCore::AI::GlobalAi::Initialize()::$_16&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7103: lea    rdi,[rsp+0x470]
    0x20f710b: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7110: lea    rbx,[r15+0x18b0]
    0x20f7117: lea    r14,[rsp+0x10]
    0x20f711c: xor    esi,esi
    0x20f711e: mov    rdi,r14
    0x20f7121: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f7126: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x20f712b: mov    rbp,rax
    0x20f712e: lea    r12,[rsp+0x20]
    0x20f7133: mov    rdi,r12
    0x20f7136: call   20f8420 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_18, void>(GameCore::AI::GlobalAi::Initialize()::$_18)>
    0x20f713b: lea    rsi,[rip+0xd48767]        # 2e3f8a9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9c89>
    0x20f7142: lea    rdx,[rip+0xd1fca1]        # 2e16dea <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x37a>
    0x20f7149: mov    rdi,rbx
    0x20f714c: mov    rcx,r14
    0x20f714f: mov    r8,rbp
    0x20f7152: mov    r9,r12
    0x20f7155: call   1e5f440 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f715a: lea    rdi,[rsp+0x20]
    0x20f715f: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7164: lea    rbx,[r15+0x1a00]
    0x20f716b: lea    r14,[rsp+0x10]
    0x20f7170: xor    esi,esi
    0x20f7172: mov    rdi,r14
    0x20f7175: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f717a: call   1f32a70 <GameCore::Definitions::GetAiScoutUseDefinitions()@plt>
    0x20f717f: mov    rbp,rax
    0x20f7182: lea    r12,[rsp+0x20]
    0x20f7187: mov    rdi,r12
    0x20f718a: call   20f8430 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_19, void>(GameCore::AI::GlobalAi::Initialize()::$_19)>
    0x20f718f: lea    rsi,[rip+0xd3f189]        # 2e3631f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6ff>
    0x20f7196: lea    rdx,[rip+0xd1fc5d]        # 2e16dfa <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x38a>
    0x20f719d: mov    rdi,rbx
    0x20f71a0: mov    rcx,r14
    0x20f71a3: mov    r8,rbp
    0x20f71a6: mov    r9,r12
    0x20f71a9: call   1ec4060 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f71ae: lea    rdi,[rsp+0x20]
    0x20f71b3: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f71b8: lea    rbx,[r15+0x1b50]
    0x20f71bf: lea    r14,[rsp+0x10]
    0x20f71c4: xor    esi,esi
    0x20f71c6: mov    rdi,r14
    0x20f71c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f71ce: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f71d3: mov    rbp,rax
    0x20f71d6: lea    r12,[rsp+0x20]
    0x20f71db: mov    rdi,r12
    0x20f71de: call   20f8440 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_20, void>(GameCore::AI::GlobalAi::Initialize()::$_20)>
    0x20f71e3: lea    rsi,[rip+0xd4c98f]        # 2e43b79 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf59>
    0x20f71ea: lea    rdx,[rip+0xd9ff23]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20f71f1: mov    rdi,rbx
    0x20f71f4: mov    rcx,r14
    0x20f71f7: mov    r8,rbp
    0x20f71fa: mov    r9,r12
    0x20f71fd: call   1eba660 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7202: lea    rdi,[rsp+0x20]
    0x20f7207: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f720c: lea    rbx,[r15+0x1df0]
    0x20f7213: lea    rbp,[rsp+0x10]
    0x20f7218: mov    esi,0x1
    0x20f721d: mov    rdi,rbp
    0x20f7220: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f7225: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x20f722a: mov    QWORD PTR [rsp+0x40],0x0
    0x20f7233: lea    rsi,[rip+0xd4bfb6]        # 2e431f0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd5d0>
    0x20f723a: lea    rdx,[rip+0xda3d2a]        # 2e9af6b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x583b>
    0x20f7241: lea    r9,[rsp+0x20]
    0x20f7246: mov    rdi,rbx
    0x20f7249: mov    rcx,rbp
    0x20f724c: mov    r8,rax
    0x20f724f: call   1eef830 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7254: lea    r12,[rsp+0x20]
    0x20f7259: mov    rdi,r12
    0x20f725c: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7261: lea    rbp,[r15+0x1ca0]
    0x20f7268: lea    r14,[rsp+0x10]
    0x20f726d: xor    esi,esi
    0x20f726f: mov    rdi,r14
    0x20f7272: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f7277: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20f727c: mov    rbx,rax
    0x20f727f: mov    rdi,r12
    0x20f7282: call   20f8450 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_21, void>(GameCore::AI::GlobalAi::Initialize()::$_21)>
    0x20f7287: mov    QWORD PTR [rsp],r12
    0x20f728b: lea    rsi,[rip+0xd4c8e7]        # 2e43b79 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf59>
    0x20f7292: lea    rdx,[rip+0xd9fe7b]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20f7299: lea    rcx,[rip+0xd1fb67]        # 2e16e07 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x397>
    0x20f72a0: mov    rdi,rbp
    0x20f72a3: mov    r8,r14
    0x20f72a6: mov    r9,rbx
    0x20f72a9: call   1f45330 <void GameCore::AI::Lists::Handler<FixedPointT<8u> >::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(char const*, char const*, char const*, FixedPointT<8u> const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f72ae: lea    rdi,[rsp+0x20]
    0x20f72b3: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f72b8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f72bd: test   rax,rax
    0x20f72c0: je     20f763f
    0x20f72c6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20f72cb: mov    rdi,rax
    0x20f72ce: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x20f72d3: mov    r14,rax
    0x20f72d6: lea    rbp,[r14+0x4c8]
    0x20f72dd: lea    rbx,[r15+0x2de0]
    0x20f72e4: mov    rdi,rbp
    0x20f72e7: mov    rsi,rbx
    0x20f72ea: call   1f5db00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f72ef: lea    r12,[rsp+0x440]
    0x20f72f7: mov    rdi,r12
    0x20f72fa: mov    rsi,r15
    0x20f72fd: call   20f8460 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameCore::AI::GlobalAi::Initialize()::$_22, void>(GameCore::AI::GlobalAi::Initialize()::$_22)>
    0x20f7302: lea    rdi,[rsp+0x20]
    0x20f7307: mov    rsi,rbp
    0x20f730a: mov    rdx,r12
    0x20f730d: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x20f7312: lea    rsi,[rsp+0x20]
    0x20f7317: mov    rdi,rbx
    0x20f731a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f731f: lea    rdi,[rsp+0x20]
    0x20f7324: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7329: lea    rdi,[rsp+0x440]
    0x20f7331: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x20f7336: lea    rbp,[r14+0xcc0]
    0x20f733d: lea    rbx,[r15+0x2e50]
    0x20f7344: mov    rdi,rbp
    0x20f7347: mov    rsi,rbx
    0x20f734a: call   1f96ce0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f734f: lea    r12,[rsp+0x410]
    0x20f7357: mov    rdi,r12
    0x20f735a: mov    rsi,r15
    0x20f735d: call   20f8480 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::function<GameCore::AI::GlobalAi::Initialize()::$_23, void>(GameCore::AI::GlobalAi::Initialize()::$_23)>
    0x20f7362: lea    rdi,[rsp+0x20]
    0x20f7367: mov    rsi,rbp
    0x20f736a: mov    rdx,r12
    0x20f736d: call   1f86770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>)@plt>
    0x20f7372: lea    rsi,[rsp+0x20]
    0x20f7377: mov    rdi,rbx
    0x20f737a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f737f: lea    rdi,[rsp+0x20]
    0x20f7384: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7389: lea    rdi,[rsp+0x410]
    0x20f7391: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x20f7396: lea    rbp,[r14+0xcf0]
    0x20f739d: lea    rbx,[r15+0x2df0]
    0x20f73a4: mov    rdi,rbp
    0x20f73a7: mov    rsi,rbx
    0x20f73aa: call   1f26e50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f73af: lea    r12,[rsp+0x3e0]
    0x20f73b7: mov    rdi,r12
    0x20f73ba: mov    rsi,r15
    0x20f73bd: call   20f84a0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::function<GameCore::AI::GlobalAi::Initialize()::$_24, void>(GameCore::AI::GlobalAi::Initialize()::$_24)>
    0x20f73c2: lea    rdi,[rsp+0x20]
    0x20f73c7: mov    rsi,rbp
    0x20f73ca: mov    rdx,r12
    0x20f73cd: call   1fb2d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>)@plt>
    0x20f73d2: lea    rsi,[rsp+0x20]
    0x20f73d7: mov    rdi,rbx
    0x20f73da: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f73df: lea    rdi,[rsp+0x20]
    0x20f73e4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f73e9: lea    rdi,[rsp+0x3e0]
    0x20f73f1: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x20f73f6: lea    rbp,[r14+0x228]
    0x20f73fd: lea    rbx,[r15+0x2e10]
    0x20f7404: mov    rdi,rbp
    0x20f7407: mov    rsi,rbx
    0x20f740a: call   1e9fca0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f740f: lea    r12,[rsp+0x3b0]
    0x20f7417: mov    rdi,r12
    0x20f741a: mov    rsi,r15
    0x20f741d: call   20f84c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::function<GameCore::AI::GlobalAi::Initialize()::$_25, void>(GameCore::AI::GlobalAi::Initialize()::$_25)>
    0x20f7422: lea    rdi,[rsp+0x20]
    0x20f7427: mov    rsi,rbp
    0x20f742a: mov    rdx,r12
    0x20f742d: call   1f97610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>)@plt>
    0x20f7432: lea    rsi,[rsp+0x20]
    0x20f7437: mov    rdi,rbx
    0x20f743a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f743f: lea    rdi,[rsp+0x20]
    0x20f7444: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7449: lea    rdi,[rsp+0x3b0]
    0x20f7451: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x20f7456: lea    rbp,[r14+0x540]
    0x20f745d: lea    rbx,[r15+0x2e20]
    0x20f7464: mov    rdi,rbp
    0x20f7467: mov    rsi,rbx
    0x20f746a: call   1f321b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f746f: lea    r12,[rsp+0x380]
    0x20f7477: mov    rdi,r12
    0x20f747a: mov    rsi,r15
    0x20f747d: call   20f84e0 <std::__1::function<void (GameCore::District::Instance*)>::function<GameCore::AI::GlobalAi::Initialize()::$_26, void>(GameCore::AI::GlobalAi::Initialize()::$_26)>
    0x20f7482: lea    rdi,[rsp+0x20]
    0x20f7487: mov    rsi,rbp
    0x20f748a: mov    rdx,r12
    0x20f748d: call   1e87170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::District::Instance*)>)@plt>
    0x20f7492: lea    rsi,[rsp+0x20]
    0x20f7497: mov    rdi,rbx
    0x20f749a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f749f: lea    rdi,[rsp+0x20]
    0x20f74a4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f74a9: lea    rdi,[rsp+0x380]
    0x20f74b1: call   1e49020 <std::__1::function<void (GameCore::District::Instance*)>::~function()@plt>
    0x20f74b6: lea    rbp,[r14+0x810]
    0x20f74bd: lea    rbx,[r15+0x2e30]
    0x20f74c4: mov    rdi,rbp
    0x20f74c7: mov    rsi,rbx
    0x20f74ca: call   1f079c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f74cf: lea    r12,[rsp+0x350]
    0x20f74d7: mov    rdi,r12
    0x20f74da: mov    rsi,r15
    0x20f74dd: call   20f8500 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameCore::AI::GlobalAi::Initialize()::$_27, void>(GameCore::AI::GlobalAi::Initialize()::$_27)>
    0x20f74e2: lea    rdi,[rsp+0x20]
    0x20f74e7: mov    rsi,rbp
    0x20f74ea: mov    rdx,r12
    0x20f74ed: call   1f40640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>)@plt>
    0x20f74f2: lea    rsi,[rsp+0x20]
    0x20f74f7: mov    rdi,rbx
    0x20f74fa: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f74ff: lea    rdi,[rsp+0x20]
    0x20f7504: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7509: lea    rdi,[rsp+0x350]
    0x20f7511: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x20f7516: lea    rbp,[r14+0x900]
    0x20f751d: lea    rbx,[r15+0x2e40]
    0x20f7524: mov    rdi,rbp
    0x20f7527: mov    rsi,rbx
    0x20f752a: call   1f0cb50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f752f: lea    r12,[rsp+0x320]
    0x20f7537: mov    rdi,r12
    0x20f753a: mov    rsi,r15
    0x20f753d: call   20f8520 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::AI::GlobalAi::Initialize()::$_28, void>(GameCore::AI::GlobalAi::Initialize()::$_28)>
    0x20f7542: lea    rdi,[rsp+0x20]
    0x20f7547: mov    rsi,rbp
    0x20f754a: mov    rdx,r12
    0x20f754d: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x20f7552: lea    rsi,[rsp+0x20]
    0x20f7557: mov    rdi,rbx
    0x20f755a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f755f: lea    rdi,[rsp+0x20]
    0x20f7564: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7569: lea    rdi,[rsp+0x320]
    0x20f7571: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x20f7576: lea    rbp,[r14+0x15c0]
    0x20f757d: lea    rbx,[r15+0x2e00]
    0x20f7584: mov    rdi,rbp
    0x20f7587: mov    rsi,rbx
    0x20f758a: call   1e93730 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f758f: lea    r12,[rsp+0x2f0]
    0x20f7597: mov    rdi,r12
    0x20f759a: mov    rsi,r15
    0x20f759d: call   20f8540 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::function<GameCore::AI::GlobalAi::Initialize()::$_29, void>(GameCore::AI::GlobalAi::Initialize()::$_29)>
    0x20f75a2: lea    rdi,[rsp+0x20]
    0x20f75a7: mov    rsi,rbp
    0x20f75aa: mov    rdx,r12
    0x20f75ad: call   1f60360 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>)@plt>
    0x20f75b2: lea    rsi,[rsp+0x20]
    0x20f75b7: mov    rdi,rbx
    0x20f75ba: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f75bf: lea    rdi,[rsp+0x20]
    0x20f75c4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f75c9: lea    rdi,[rsp+0x2f0]
    0x20f75d1: call   1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x20f75d6: add    r14,0x930
    0x20f75dd: lea    rbx,[r15+0x2e60]
    0x20f75e4: mov    rdi,r14
    0x20f75e7: mov    rsi,rbx
    0x20f75ea: call   1eb5dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x20f75ef: mov    rdx,QWORD PTR [rip+0x1a289ca]        # 3b1ffc0 <GameCore::AI::GlobalAi::OnPlayerIntroduced(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)+0x1a27a60>
    0x20f75f6: lea    rbp,[rsp+0x2c0]
    0x20f75fe: xor    ecx,ecx
    0x20f7600: mov    rdi,rbp
    0x20f7603: mov    rsi,r15
    0x20f7606: call   1e53ae0 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)> GameCore::Message::Slot<GameCore::AI::GlobalAi, void, GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes>(GameCore::AI::GlobalAi*, void (GameCore::AI::GlobalAi::*)(GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes))@plt>
    0x20f760b: lea    rdi,[rsp+0x20]
    0x20f7610: mov    rsi,r14
    0x20f7613: mov    rdx,rbp
    0x20f7616: call   1e6d960 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>)@plt>
    0x20f761b: lea    rsi,[rsp+0x20]
    0x20f7620: mov    rdi,rbx
    0x20f7623: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20f7628: lea    rdi,[rsp+0x20]
    0x20f762d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7632: lea    rdi,[rsp+0x2c0]
    0x20f763a: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x20f763f: call   1f07010 <GameCore::Definitions::GetAiEventDefinitions()@plt>
    0x20f7644: mov    rbx,rax
    0x20f7647: call   1e3a6b0 <GameCore::Definitions::GetTriggeredBehaviorTreeDefinitions()@plt>
    0x20f764c: mov    rbp,rax
    0x20f764f: lea    r14,[rsp+0x20]
    0x20f7654: mov    rdi,r14
    0x20f7657: call   1f2f500 <GameCore::AI::TriggeredTreeInfo::TriggeredTreeInfo()@plt>
    0x20f765c: mov    QWORD PTR [rsp+0x10],rbx
    0x20f7661: mov    QWORD PTR [rsp+0x18],rbp
    0x20f7666: mov    QWORD PTR [rsp+0xa0],rbp
    0x20f766e: lea    rbx,[rsp+0x290]
    0x20f7676: mov    rdi,rbx
    0x20f7679: call   20f8780 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_34, void>(GameCore::AI::GlobalAi::Initialize()::$_34)>
    0x20f767e: lea    rdi,[r15+0xd70]
    0x20f7685: lea    rdx,[rsp+0x10]
    0x20f768a: lea    rcx,[rsp+0x18]
    0x20f768f: lea    r8,[rsp+0xa0]
    0x20f7697: mov    rsi,r14
    0x20f769a: mov    r9,rbx
    0x20f769d: call   20f85b0 <void GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_30, GameCore::AI::GlobalAi::Initialize()::$_31, GameCore::AI::GlobalAi::Initialize()::$_32, GameCore::AI::GlobalAi::Initialize()::$_33>(char const*, char const*, char const*, GameCore::AI::TriggeredTreeInfo const&&, GameCore::AI::GlobalAi::Initialize()::$_30&&, GameCore::AI::GlobalAi::Initialize()::$_31&&, GameCore::AI::GlobalAi::Initialize()::$_32&&, GameCore::AI::GlobalAi::Initialize()::$_33&&, std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f76a2: lea    rdi,[rsp+0x290]
    0x20f76aa: call   1e87490 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f76af: lea    rdi,[rsp+0x20]
    0x20f76b4: call   1fa1330 <GameCore::AI::TriggeredTreeInfo::~TriggeredTreeInfo()@plt>
    0x20f76b9: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20f76be: lea    rdi,[r15+0xed0]
    0x20f76c5: mov    QWORD PTR [rsp+0x20],rax
    0x20f76ca: mov    DWORD PTR [rsp+0x18],0x0
    0x20f76d2: mov    QWORD PTR [rsp+0x10],rax
    0x20f76d7: mov    QWORD PTR [rsp+0x190],0x0
    0x20f76e3: lea    rsi,[rsp+0x18]
    0x20f76e8: lea    rdx,[rsp+0x20]
    0x20f76ed: lea    rcx,[rsp+0x10]
    0x20f76f2: lea    r8,[rsp+0x170]
    0x20f76fa: call   20f8790 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_35, GameCore::AI::GlobalAi::Initialize()::$_36, GameCore::AI::GlobalAi::Initialize()::$_37, GameCore::AI::GlobalAi::Initialize()::$_38>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_35&&, GameCore::AI::GlobalAi::Initialize()::$_36&&, GameCore::AI::GlobalAi::Initialize()::$_37&&, GameCore::AI::GlobalAi::Initialize()::$_38&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f76ff: lea    rdi,[rsp+0x170]
    0x20f7707: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f770c: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f7711: lea    rbx,[r15+0x1020]
    0x20f7718: mov    DWORD PTR [rsp+0x18],0x0
    0x20f7720: mov    QWORD PTR [rsp+0x20],rax
    0x20f7725: mov    QWORD PTR [rsp+0x10],rax
    0x20f772a: lea    rbp,[rsp+0x260]
    0x20f7732: mov    rdi,rbp
    0x20f7735: call   20f8b10 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_43, void>(GameCore::AI::GlobalAi::Initialize()::$_43)>
    0x20f773a: lea    rsi,[rsp+0x18]
    0x20f773f: lea    rdx,[rsp+0x20]
    0x20f7744: lea    rcx,[rsp+0x10]
    0x20f7749: mov    rdi,rbx
    0x20f774c: mov    r8,rbp
    0x20f774f: call   20f8950 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_39, GameCore::AI::GlobalAi::Initialize()::$_40, GameCore::AI::GlobalAi::Initialize()::$_41, GameCore::AI::GlobalAi::Initialize()::$_42>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_39&&, GameCore::AI::GlobalAi::Initialize()::$_40&&, GameCore::AI::GlobalAi::Initialize()::$_41&&, GameCore::AI::GlobalAi::Initialize()::$_42&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7754: lea    rdi,[rsp+0x260]
    0x20f775c: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7761: call   1faa020 <GameCore::Definitions::GetCommemorationTypeDefinitions()@plt>
    0x20f7766: lea    rbx,[r15+0x1170]
    0x20f776d: mov    DWORD PTR [rsp+0x18],0x0
    0x20f7775: mov    QWORD PTR [rsp+0x20],rax
    0x20f777a: mov    QWORD PTR [rsp+0x10],rax
    0x20f777f: lea    rbp,[rsp+0x230]
    0x20f7787: mov    rdi,rbp
    0x20f778a: call   20f8cf0 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_48, void>(GameCore::AI::GlobalAi::Initialize()::$_48)>
    0x20f778f: lea    rsi,[rsp+0x18]
    0x20f7794: lea    rdx,[rsp+0x20]
    0x20f7799: lea    rcx,[rsp+0x10]
    0x20f779e: mov    rdi,rbx
    0x20f77a1: mov    r8,rbp
    0x20f77a4: call   20f8b20 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_44, GameCore::AI::GlobalAi::Initialize()::$_45, GameCore::AI::GlobalAi::Initialize()::$_46, GameCore::AI::GlobalAi::Initialize()::$_47>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_44&&, GameCore::AI::GlobalAi::Initialize()::$_45&&, GameCore::AI::GlobalAi::Initialize()::$_46&&, GameCore::AI::GlobalAi::Initialize()::$_47&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f77a9: lea    rdi,[rsp+0x230]
    0x20f77b1: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f77b6: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x20f77bb: lea    rbx,[r15+0x1450]
    0x20f77c2: mov    DWORD PTR [rsp+0x18],0x0
    0x20f77ca: mov    QWORD PTR [rsp+0x20],rax
    0x20f77cf: mov    QWORD PTR [rsp+0x10],rax
    0x20f77d4: lea    rbp,[rsp+0x200]
    0x20f77dc: mov    rdi,rbp
    0x20f77df: call   20f8ec0 <std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_53, void>(GameCore::AI::GlobalAi::Initialize()::$_53)>
    0x20f77e4: lea    rsi,[rsp+0x18]
    0x20f77e9: lea    rdx,[rsp+0x20]
    0x20f77ee: lea    rcx,[rsp+0x10]
    0x20f77f3: mov    rdi,rbx
    0x20f77f6: mov    r8,rbp
    0x20f77f9: call   20f8d00 <void GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_49, GameCore::AI::GlobalAi::Initialize()::$_50, GameCore::AI::GlobalAi::Initialize()::$_51, GameCore::AI::GlobalAi::Initialize()::$_52>(char const*, char const*, char const*, GameCore::AI::DiplomaticPreference const&&, GameCore::AI::GlobalAi::Initialize()::$_49&&, GameCore::AI::GlobalAi::Initialize()::$_50&&, GameCore::AI::GlobalAi::Initialize()::$_51&&, GameCore::AI::GlobalAi::Initialize()::$_52&&, std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f77fe: lea    rdi,[rsp+0x200]
    0x20f7806: call   1e779a0 <std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f780b: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x20f7810: lea    rbx,[r15+0x15a0]
    0x20f7817: mov    DWORD PTR [rsp+0x18],0x0
    0x20f781f: mov    QWORD PTR [rsp+0x20],rax
    0x20f7824: mov    QWORD PTR [rsp+0x10],rax
    0x20f7829: lea    rbp,[rsp+0x1d0]
    0x20f7831: mov    rdi,rbp
    0x20f7834: call   20f9090 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_58, void>(GameCore::AI::GlobalAi::Initialize()::$_58)>
    0x20f7839: lea    rsi,[rsp+0x18]
    0x20f783e: lea    rdx,[rsp+0x20]
    0x20f7843: lea    rcx,[rsp+0x10]
    0x20f7848: mov    rdi,rbx
    0x20f784b: mov    r8,rbp
    0x20f784e: call   20f8ed0 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_54, GameCore::AI::GlobalAi::Initialize()::$_55, GameCore::AI::GlobalAi::Initialize()::$_56, GameCore::AI::GlobalAi::Initialize()::$_57>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_54&&, GameCore::AI::GlobalAi::Initialize()::$_55&&, GameCore::AI::GlobalAi::Initialize()::$_56&&, GameCore::AI::GlobalAi::Initialize()::$_57&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7853: lea    rdi,[rsp+0x1d0]
    0x20f785b: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7860: call   1e4e520 <GameCore::Definitions::GetPlotEvalConditionDefinitions()@plt>
    0x20f7865: mov    rbx,rax
    0x20f7868: lea    rbp,[rsp+0x20]
    0x20f786d: mov    rdi,rbp
    0x20f7870: call   1f921b0 <GameCore::AI::CitySiteEvaluation::CitySiteEvaluation()@plt>
    0x20f7875: mov    QWORD PTR [rsp+0x10],rbx
    0x20f787a: mov    QWORD PTR [rsp+0x18],rbx
    0x20f787f: mov    QWORD PTR [rsp+0xa0],rbx
    0x20f7887: lea    rbx,[rsp+0x1a0]
    0x20f788f: mov    rdi,rbx
    0x20f7892: call   20f9270 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_63, void>(GameCore::AI::GlobalAi::Initialize()::$_63)>
    0x20f7897: lea    rdi,[r15+0x16f0]
    0x20f789e: lea    rdx,[rsp+0x10]
    0x20f78a3: lea    rcx,[rsp+0x18]
    0x20f78a8: lea    r8,[rsp+0xa0]
    0x20f78b0: mov    rsi,rbp
    0x20f78b3: mov    r9,rbx
    0x20f78b6: call   20f90a0 <void GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_59, GameCore::AI::GlobalAi::Initialize()::$_60, GameCore::AI::GlobalAi::Initialize()::$_61, GameCore::AI::GlobalAi::Initialize()::$_62>(char const*, char const*, char const*, GameCore::AI::CitySiteEvaluation const&&, GameCore::AI::GlobalAi::Initialize()::$_59&&, GameCore::AI::GlobalAi::Initialize()::$_60&&, GameCore::AI::GlobalAi::Initialize()::$_61&&, GameCore::AI::GlobalAi::Initialize()::$_62&&, std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f78bb: lea    rdi,[rsp+0x1a0]
    0x20f78c3: call   1e34ec0 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f78c8: lea    rdi,[rsp+0x20]
    0x20f78cd: call   1e81b20 <GameCore::AI::CitySiteEvaluation::~CitySiteEvaluation()@plt>
    0x20f78d2: call   1ed96d0 <GameCore::Definitions::GetBoostNameDefinitions()@plt>
    0x20f78d7: mov    rbx,rax
    0x20f78da: call   1e38170 <GameCore::Definitions::GetBoostHandlerDefinitions()@plt>
    0x20f78df: mov    rbp,rax
    0x20f78e2: lea    r14,[r15+0x12c0]
    0x20f78e9: lea    r12,[rsp+0x20]
    0x20f78ee: mov    rdi,r12
    0x20f78f1: call   1f7b6d0 <GameCore::AI::BoostSupport::BoostSupport()@plt>
    0x20f78f6: mov    QWORD PTR [rsp+0x10],rbx
    0x20f78fb: mov    QWORD PTR [rsp+0x18],rbp
    0x20f7900: mov    QWORD PTR [rsp+0xa0],rbp
    0x20f7908: mov    QWORD PTR [rsp+0x160],0x0
    0x20f7914: lea    rdx,[rsp+0x10]
    0x20f7919: lea    rcx,[rsp+0x18]
    0x20f791e: lea    r8,[rsp+0xa0]
    0x20f7926: lea    r9,[rsp+0x140]
    0x20f792e: mov    rdi,r14
    0x20f7931: mov    rsi,r12
    0x20f7934: call   20f9280 <void GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_64, GameCore::AI::GlobalAi::Initialize()::$_65, GameCore::AI::GlobalAi::Initialize()::$_66, GameCore::AI::GlobalAi::Initialize()::$_67>(char const*, char const*, char const*, GameCore::AI::BoostSupport const&&, GameCore::AI::GlobalAi::Initialize()::$_64&&, GameCore::AI::GlobalAi::Initialize()::$_65&&, GameCore::AI::GlobalAi::Initialize()::$_66&&, GameCore::AI::GlobalAi::Initialize()::$_67&&, std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7939: lea    rdi,[rsp+0x140]
    0x20f7941: call   1eabf30 <std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7946: lea    rdi,[rsp+0x20]
    0x20f794b: call   1f65cd0 <GameCore::AI::BoostSupport::~BoostSupport()@plt>
    0x20f7950: call   1f00ba0 <GameCore::Definitions::GetAllowedMoveDefinitions()@plt>
    0x20f7955: mov    rbx,rax
    0x20f7958: lea    rdi,[r15+0x21e0]
    0x20f795f: mov    QWORD PTR [rsp+0x20],rbx
    0x20f7964: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x20f796c: mov    QWORD PTR [rsp+0x10],rbx
    0x20f7971: mov    QWORD PTR [rsp+0x130],0x0
    0x20f797d: lea    rsi,[rsp+0x18]
    0x20f7982: lea    rdx,[rsp+0x20]
    0x20f7987: lea    rcx,[rsp+0x10]
    0x20f798c: lea    r8,[rsp+0x110]
    0x20f7994: call   20f9450 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_68, GameCore::AI::GlobalAi::Initialize()::$_69, GameCore::AI::GlobalAi::Initialize()::$_70, GameCore::AI::GlobalAi::Initialize()::$_71>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_68&&, GameCore::AI::GlobalAi::Initialize()::$_69&&, GameCore::AI::GlobalAi::Initialize()::$_70&&, GameCore::AI::GlobalAi::Initialize()::$_71&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7999: lea    rdi,[rsp+0x110]
    0x20f79a1: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f79a6: lea    rdi,[r15+0x2480]
    0x20f79ad: mov    QWORD PTR [rsp+0x20],rbx
    0x20f79b2: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x20f79ba: mov    QWORD PTR [rsp+0x10],rbx
    0x20f79bf: mov    QWORD PTR [rsp+0x100],0x0
    0x20f79cb: lea    rsi,[rsp+0x18]
    0x20f79d0: lea    rdx,[rsp+0x20]
    0x20f79d5: lea    rcx,[rsp+0x10]
    0x20f79da: lea    r8,[rsp+0xe0]
    0x20f79e2: call   20f9620 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_72, GameCore::AI::GlobalAi::Initialize()::$_73, GameCore::AI::GlobalAi::Initialize()::$_74, GameCore::AI::GlobalAi::Initialize()::$_75>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_72&&, GameCore::AI::GlobalAi::Initialize()::$_73&&, GameCore::AI::GlobalAi::Initialize()::$_74&&, GameCore::AI::GlobalAi::Initialize()::$_75&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f79e7: lea    rdi,[rsp+0xe0]
    0x20f79ef: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f79f4: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x20f79f9: mov    r14,rax
    0x20f79fc: lea    rbp,[r15+0x25d0]
    0x20f7a03: mov    DWORD PTR [rsp+0x10],0x0
    0x20f7a0b: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x20f7a10: mov    rbx,rax
    0x20f7a13: lea    r12,[rsp+0x20]
    0x20f7a18: mov    rdi,r12
    0x20f7a1b: call   20f97f0 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::function<GameCore::AI::GlobalAi::Initialize()::$_76, void>(GameCore::AI::GlobalAi::Initialize()::$_76)>
    0x20f7a20: lea    rsi,[rip+0xd3e88a]        # 2e362b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x691>
    0x20f7a27: lea    rdx,[rip+0xe8b0f6]        # 2f82b24 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x224>
    0x20f7a2e: lea    rcx,[rsp+0x10]
    0x20f7a33: mov    rdi,rbp
    0x20f7a36: mov    r8,rbx
    0x20f7a39: mov    r9,r12
    0x20f7a3c: call   1ef4000 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7a41: lea    rdi,[rsp+0x20]
    0x20f7a46: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7a4b: lea    rdi,[r15+0x2720]
    0x20f7a52: mov    QWORD PTR [rsp+0x20],r14
    0x20f7a57: mov    DWORD PTR [rsp+0x18],0x0
    0x20f7a5f: mov    QWORD PTR [rsp+0x10],r14
    0x20f7a64: mov    QWORD PTR [rsp+0xd0],0x0
    0x20f7a70: lea    rsi,[rsp+0x18]
    0x20f7a75: lea    rdx,[rsp+0x20]
    0x20f7a7a: lea    rcx,[rsp+0x10]
    0x20f7a7f: lea    r8,[rsp+0xb0]
    0x20f7a87: call   20f9800 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::AI::GlobalAi::Initialize()::$_77, GameCore::AI::GlobalAi::Initialize()::$_78, GameCore::AI::GlobalAi::Initialize()::$_79, GameCore::AI::GlobalAi::Initialize()::$_80>(char const*, char const*, char const*, int const&&, GameCore::AI::GlobalAi::Initialize()::$_77&&, GameCore::AI::GlobalAi::Initialize()::$_78&&, GameCore::AI::GlobalAi::Initialize()::$_79&&, GameCore::AI::GlobalAi::Initialize()::$_80&&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>)>
    0x20f7a8c: lea    rdi,[rsp+0xb0]
    0x20f7a94: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7a99: lea    rbx,[r15+0x2870]
    0x20f7aa0: mov    DWORD PTR [rsp+0x10],0x0
    0x20f7aa8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f7aad: mov    QWORD PTR [rsp+0x40],0x0
    0x20f7ab6: lea    rsi,[rip+0xe0cce9]        # 2f047a6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x266>
    0x20f7abd: lea    rdx,[rip+0xe11fb6]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20f7ac4: lea    rcx,[rsp+0x10]
    0x20f7ac9: lea    r9,[rsp+0x20]
    0x20f7ace: mov    rdi,rbx
    0x20f7ad1: mov    r8,rax
    0x20f7ad4: call   1e05110 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7ad9: lea    rdi,[rsp+0x20]
    0x20f7ade: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7ae3: lea    rbx,[r15+0x29c0]
    0x20f7aea: mov    DWORD PTR [rsp+0x10],0x0
    0x20f7af2: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x20f7af7: mov    QWORD PTR [rsp+0x40],0x0
    0x20f7b00: lea    rsi,[rip+0xd4a240]        # 2e41d47 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc127>
    0x20f7b07: lea    rdx,[rip+0xd1f3a3]        # 2e16eb1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x441>
    0x20f7b0e: lea    rcx,[rsp+0x10]
    0x20f7b13: lea    r9,[rsp+0x20]
    0x20f7b18: mov    rdi,rbx
    0x20f7b1b: mov    r8,rax
    0x20f7b1e: call   1ea6d50 <void GameCore::AI::Lists::Handler<int>::Initialize<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> >(char const*, char const*, int const&&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> const&, std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>&&)@plt>
    0x20f7b23: lea    rdi,[rsp+0x20]
    0x20f7b28: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7b2d: mov    rdi,r15
    0x20f7b30: call   1e46660 <GameCore::AI::GlobalAi::InitArchive()@plt>
    0x20f7b35: mov    DWORD PTR [r15+0x2e70],0x2
    0x20f7b40: add    rsp,0x500
    0x20f7b47: pop    rbx
    0x20f7b48: pop    r12
    0x20f7b4a: pop    r14
    0x20f7b4c: pop    r15
    0x20f7b4e: pop    rbp
    0x20f7b4f: ret
    0x20f7b50: mov    r14,rax
    0x20f7b53: lea    rdi,[rsp+0x20]
    0x20f7b58: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7b5d: jmp    20f7b62
    0x20f7b5f: mov    r14,rax
    0x20f7b62: lea    rdi,[rsp+0x2c0]
    0x20f7b6a: call   1e18300 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes)>::~function()@plt>
    0x20f7b6f: mov    rdi,r14
    0x20f7b72: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7b77: mov    r14,rax
    0x20f7b7a: lea    rdi,[rsp+0x20]
    0x20f7b7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7b84: jmp    20f7b89
    0x20f7b86: mov    r14,rax
    0x20f7b89: lea    rdi,[rsp+0x2f0]
    0x20f7b91: call   1e85ac0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)>::~function()@plt>
    0x20f7b96: mov    rdi,r14
    0x20f7b99: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7b9e: mov    r14,rax
    0x20f7ba1: lea    rdi,[rsp+0x20]
    0x20f7ba6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7bab: jmp    20f7bb0
    0x20f7bad: mov    r14,rax
    0x20f7bb0: lea    rdi,[rsp+0x320]
    0x20f7bb8: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x20f7bbd: mov    rdi,r14
    0x20f7bc0: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7bc5: mov    r14,rax
    0x20f7bc8: lea    rdi,[rsp+0x20]
    0x20f7bcd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7bd2: jmp    20f7bd7
    0x20f7bd4: mov    r14,rax
    0x20f7bd7: lea    rdi,[rsp+0x350]
    0x20f7bdf: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x20f7be4: mov    rdi,r14
    0x20f7be7: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7bec: mov    r14,rax
    0x20f7bef: lea    rdi,[rsp+0x20]
    0x20f7bf4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7bf9: jmp    20f7bfe
    0x20f7bfb: mov    r14,rax
    0x20f7bfe: lea    rdi,[rsp+0x380]
    0x20f7c06: call   1e49020 <std::__1::function<void (GameCore::District::Instance*)>::~function()@plt>
    0x20f7c0b: mov    rdi,r14
    0x20f7c0e: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7c13: mov    r14,rax
    0x20f7c16: lea    rdi,[rsp+0x20]
    0x20f7c1b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7c20: jmp    20f7c25
    0x20f7c22: mov    r14,rax
    0x20f7c25: lea    rdi,[rsp+0x3b0]
    0x20f7c2d: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x20f7c32: mov    rdi,r14
    0x20f7c35: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7c3a: mov    r14,rax
    0x20f7c3d: lea    rdi,[rsp+0x20]
    0x20f7c42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7c47: jmp    20f7c4c
    0x20f7c49: mov    r14,rax
    0x20f7c4c: lea    rdi,[rsp+0x3e0]
    0x20f7c54: call   1e2a160 <std::__1::function<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*)>::~function()@plt>
    0x20f7c59: mov    rdi,r14
    0x20f7c5c: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7c61: mov    r14,rax
    0x20f7c64: lea    rdi,[rsp+0x20]
    0x20f7c69: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7c6e: jmp    20f7c73
    0x20f7c70: mov    r14,rax
    0x20f7c73: lea    rdi,[rsp+0x410]
    0x20f7c7b: call   1e34520 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)>::~function()@plt>
    0x20f7c80: mov    rdi,r14
    0x20f7c83: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7c88: mov    r14,rax
    0x20f7c8b: lea    rdi,[rsp+0x20]
    0x20f7c90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20f7c95: jmp    20f7c9a
    0x20f7c97: mov    r14,rax
    0x20f7c9a: lea    rdi,[rsp+0x440]
    0x20f7ca2: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x20f7ca7: mov    rdi,r14
    0x20f7caa: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7caf: jmp    20f7e33
    0x20f7cb4: jmp    20f7e33
    0x20f7cb9: mov    r14,rax
    0x20f7cbc: lea    rdi,[rsp+0xb0]
    0x20f7cc4: jmp    20f7e3b
    0x20f7cc9: jmp    20f7e33
    0x20f7cce: mov    r14,rax
    0x20f7cd1: lea    rdi,[rsp+0xe0]
    0x20f7cd9: jmp    20f7e3b
    0x20f7cde: mov    r14,rax
    0x20f7ce1: lea    rdi,[rsp+0x110]
    0x20f7ce9: jmp    20f7e3b
    0x20f7cee: mov    r14,rax
    0x20f7cf1: lea    rdi,[rsp+0x140]
    0x20f7cf9: call   1eabf30 <std::__1::function<Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7cfe: lea    rdi,[rsp+0x20]
    0x20f7d03: call   1f65cd0 <GameCore::AI::BoostSupport::~BoostSupport()@plt>
    0x20f7d08: mov    rdi,r14
    0x20f7d0b: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7d10: mov    r14,rax
    0x20f7d13: lea    rdi,[rsp+0x1a0]
    0x20f7d1b: call   1e34ec0 <std::__1::function<Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7d20: lea    rdi,[rsp+0x20]
    0x20f7d25: call   1e81b20 <GameCore::AI::CitySiteEvaluation::~CitySiteEvaluation()@plt>
    0x20f7d2a: mov    rdi,r14
    0x20f7d2d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7d32: mov    r14,rax
    0x20f7d35: lea    rdi,[rsp+0x1d0]
    0x20f7d3d: jmp    20f7e3b
    0x20f7d42: mov    r14,rax
    0x20f7d45: lea    rdi,[rsp+0x200]
    0x20f7d4d: call   1e779a0 <std::__1::function<Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7d52: mov    rdi,r14
    0x20f7d55: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7d5a: mov    r14,rax
    0x20f7d5d: lea    rdi,[rsp+0x230]
    0x20f7d65: jmp    20f7e3b
    0x20f7d6a: mov    r14,rax
    0x20f7d6d: lea    rdi,[rsp+0x260]
    0x20f7d75: jmp    20f7e3b
    0x20f7d7a: mov    r14,rax
    0x20f7d7d: lea    rdi,[rsp+0x170]
    0x20f7d85: jmp    20f7e3b
    0x20f7d8a: mov    r14,rax
    0x20f7d8d: lea    rdi,[rsp+0x290]
    0x20f7d95: call   1e87490 <std::__1::function<Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7d9a: lea    rdi,[rsp+0x20]
    0x20f7d9f: call   1fa1330 <GameCore::AI::TriggeredTreeInfo::~TriggeredTreeInfo()@plt>
    0x20f7da4: mov    rdi,r14
    0x20f7da7: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7dac: jmp    20f7db4
    0x20f7dae: jmp    20f7db4
    0x20f7db0: jmp    20f7db4
    0x20f7db2: jmp    20f7db4
    0x20f7db4: mov    r14,rax
    0x20f7db7: lea    rdi,[rsp+0x20]
    0x20f7dbc: call   1f47570 <std::__1::function<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7dc1: mov    rdi,r14
    0x20f7dc4: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7dc9: mov    r14,rax
    0x20f7dcc: lea    rdi,[rsp+0x470]
    0x20f7dd4: jmp    20f7e3b
    0x20f7dd6: mov    r14,rax
    0x20f7dd9: lea    rdi,[rsp+0x4a0]
    0x20f7de1: jmp    20f7e3b
    0x20f7de3: mov    r14,rax
    0x20f7de6: lea    rdi,[rsp+0x4d0]
    0x20f7dee: jmp    20f7e3b
    0x20f7df0: mov    r14,rax
    0x20f7df3: lea    rdi,[rsp+0x20]
    0x20f7df8: call   1e25300 <std::__1::function<Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7dfd: jmp    20f7e02
    0x20f7dff: mov    r14,rax
    0x20f7e02: lea    rdi,[rsp+0x10]
    0x20f7e07: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f7e0c: mov    rdi,r14
    0x20f7e0f: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7e14: jmp    20f7e33
    0x20f7e16: jmp    20f7e1a
    0x20f7e18: jmp    20f7e1a
    0x20f7e1a: mov    r14,rax
    0x20f7e1d: lea    rdi,[rsp+0x20]
    0x20f7e22: call   1e06020 <std::__1::function<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7e27: mov    rdi,r14
    0x20f7e2a: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7e2f: jmp    20f7e33
    0x20f7e31: jmp    20f7e33
    0x20f7e33: mov    r14,rax
    0x20f7e36: lea    rdi,[rsp+0x20]
    0x20f7e3b: call   1f0bb00 <std::__1::function<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >& (GameCore::Player::Instance&)>::~function()@plt>
    0x20f7e40: mov    rdi,r14
    0x20f7e43: call   1f76d40 <_Unwind_Resume@plt>
    0x20f7e48: mov    r14,rax
    0x20f7e4b: lea    rdx,[rip+0xd1eed7]        # 2e16d29 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x2b9>
    0x20f7e52: mov    ecx,0x216
    0x20f7e57: mov    r8d,0x33
    0x20f7e5d: xor    r9d,r9d
    0x20f7e60: mov    rdi,rbx
    0x20f7e63: mov    esi,ebp
    0x20f7e65: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f7e6a: mov    rdi,r14
    0x20f7e6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (IsInitialized() || !IsInstanced() || &Get() != this || !Context::Globals::GetContext() ||
        !Context::Globals::GetDefinitions()) return;
    m_eState = InitializationState::INITIALIZING;
    m_barbarianLeader = -1;
    try {
        InitializeIndices();
        Operation::OperationEvaluator::StartupGame();
        // TurnEffects may predate the active game and its definition repository.
        m_citySiteQuery.m_defaultValue.ResetDefinitionValues();
        m_controlFactory.edit().Initialize();
        m_unitEfficiencies.Initialize();
        m_boostSupport.Initialize();
        m_congressSupport.Initialize();
        m_diplomaticSupport.Initialize();
        m_operationsSupport.Initialize();
        m_victorySupport.Initialize();
        m_mayhemTracker.edit().Reset(*this);
        m_diplomaticActionEvaluators = std::make_unique<DiplomaticActionEvaluators>();
        m_diplomaticActionEvaluators->Initialize();
        m_processingAis.edit() = 0;
        // Subset catalogs without an economic speed row keep their host valuation inputs.
        const auto* config = Context::Globals::GetConfiguration();
        if (!config) config = &Context::Globals::GetContext()->GetStream().game.config;
        const auto speedIndex = Types::GetIndex(GameSpeedTypes(config->GetGameSpeedType()));
        if (const auto* speed = Definitions::GetGameSpeedDefinitions().At(unsigned(speedIndex))) {
            const auto* params = Context::Globals::GetParameters();
            if (!params) params = &Context::Globals::GetGame()->GetParameters();
            const FixedPoint rate{params->AI_DISCOUNT_RATE()};
            const int percent = speed->GetCostMultiplier();
            discount.edit() = percent > 0 ? rate.ScaleByPercentageInvertedClamped(FixedPoint{percent}, nullptr) : rate;
            auto& values = horizons.edit();
            values.assign(4, 0);
            for (unsigned i = 0; i < 3; ++i)
                values[i] = FixedPoint{int(50u << i)}.ScaleByPercentageClamped(FixedPoint{percent}, nullptr).AsInt();
            values[3] = 50;
        }
        const auto yields = Definitions::GetYieldDefinitions().GetCount();
        m_yieldAdvantage.edit().assign(yields, FixedPoint{});
        m_yieldError.edit().assign(yields, FixedPoint{});
        if (Context::Globals::GetGameplayDatabase()) {
            m_citySettlementQuery.Initialize("SettlementPreferences", "PreferenceType", 0,
                Definitions::GetSettlementPreferenceDefinitions(),
                // Linux XP2 RVA 0x20fb320
                [](Player::Instance& player) -> auto& { return player.GetGrandStrategicAI().EditSettlementValues(); });
            m_citySpecializationQuery.Initialize("AiBuildSpecializations", "SpecializationType", 0,
                Definitions::GetAiBuildSpecializationDefinitions(), {});
            m_favoredAgendaQuery.Initialize("Agendas", "AgendaType", 0, Definitions::GetAgendaDefinitions(),
                // Linux XP2 RVA 0x20fb3e0
                [](Player::Instance& player) -> auto& { return player.GetGrandStrategicAI().EditFavoredAgendas(); });
            m_favoredCivicQuery.Initialize("Civics", "CivicType", false, Definitions::GetCivicDefinitions(), {});
            m_favoredPolicyQuery.Initialize("Policies", "PolicyType", false, Definitions::GetPolicyDefinitions(), {});
            m_favoredTechQuery.Initialize("Technologies", "TechnologyType", false,
                Definitions::GetTechnologyDefinitions(),
                // Linux XP2 RVA 0x20fb4a0
                [](Player::Instance& player) -> auto& { return player.GetResearchAI().EditFavoredTechs(); });
            m_savingsQuery.Initialize("SavingTypes", "SavingType", 0, Definitions::GetSavingTypeDefinitions(), {});
            m_cityTriggersQuery.Initialize("CityEvents", "EventType", String::Basic{},
                Definitions::GetCityEventDefinitions(), {});

            using Preferences = Lists::Handler<int>;
            auto preferences = [](Preferences& handler, const auto& rows, const char* table, const char* column,
                                  Preferences::LISTFUNC retrieve, const char* system = nullptr) {
                handler.Initialize(table, column, system ? system : table, 0,
                    // Linux XP2 RVA 0x20fd760 0x20fdbf0 0x20fec00 0x20fb680 0x20fbbd0 0x20fc120 0x20fe150
                    [&rows] { return rows.GetCount(); },
                    // Linux XP2 RVA 0x20fd860 0x20fdcf0 0x20fed00 0x20fb780 0x20fbcd0 0x20fc220 0x20fe250
                    [&rows](int row) { return rows.AtRow(row)->GetCollectionIndex(); },
                    [](Preferences::LIST&) {},
                    // Linux XP2 RVA 0x20fd9f0 0x20fde80 0x20fee90 0x20fb910 0x20fbe60 0x20fc3b0 0x20fe3e0
                    [](Database::IDatabaseQuery1* query, int& value, bool remove) {
                        value = static_cast<int>(static_cast<unsigned>(value) +
                            (Lists::GetQueryVal<bool>(query) != remove ? 1u : -1u));
                    }, std::move(retrieve));
            };
            preferences(m_favoredProjectQuery, Definitions::GetProjectDefinitions(), "Projects", "ProjectType",
                // Linux XP2 RVA 0x20fb9f0
                [](Player::Instance& player) -> auto& { return player.GetGrandStrategicAI().EditFavoredProjects(); });
            preferences(m_favoredResolutionQuery, Definitions::GetResolutionDefinitions(), "Resolutions", "ResolutionType",
                // Linux XP2 RVA 0x20fbf40
                [](Player::Instance& player) -> auto& { return player.GetCultureAI().EditFavoredResolutions(); });
            preferences(m_favoredDiscussionQuery, Definitions::GetDiscussionDefinitions(), "Discussions", "DiscussionType",
                // Linux XP2 RVA 0x20fc490
                [](Player::Instance& player) -> auto& { return player.GetCultureAI().EditFavoredDiscussions(); });
            m_playerPseudoYieldBonusQuery.Initialize("PseudoYields", "PseudoYieldType", FixedPointT<8>{},
                Definitions::GetPseudoYieldDefinitions(),
                // Linux XP2 RVA 0x20fc550
                [](Player::Instance& player) -> auto& {
                    return player.GetGrandStrategicAI().GetPseudoyieldPriorityBoosts();
                });
            m_scoutUseQuery.Initialize("AiScoutUses", "ScoutUseType", FixedPointT<8>{0},
                Definitions::GetAiScoutUseDefinitions(),
                // Linux XP2 RVA 0x20fc610
                [](Player::Instance& player) -> auto& { return player.GetMilitaryAI().GetScoutUses(); });
            m_playerYieldBonusQuery.Initialize("Yields", "YieldType", FixedPointT<8>{},
                Definitions::GetYieldDefinitions(),
                // Linux XP2 RVA 0x20fc6d0
                [](Player::Instance& player) -> auto& { return player.GetGrandStrategicAI().GetYieldPriorityBoosts(); });
            m_unitPreferenceQuery.Initialize("UnitPromotionClasses", "PromotionClassType", FixedPointT<8>{1},
                                            Definitions::GetUnitPromotionClassDefinitions(), {});

            m_playerYieldSensitivityQuery.Initialize("Yields", "YieldType", "YieldSensitivities", FixedPointT<8>{},
                Definitions::GetYieldDefinitions(),
                // Linux XP2 RVA 0x20fc790
                [](Player::Instance& player) -> auto& { return player.GetGrandStrategicAI().GetYieldSensitivities(); });
            SubscribeEvents();
            const auto& events = Definitions::GetAiEventDefinitions();
            const auto& triggers = Definitions::GetTriggeredBehaviorTreeDefinitions();
            m_triggeredBehaviorTreesQuery.Initialize("TriggeredBehaviorTrees", "TriggerType", "TriggeredTrees",
                TriggeredTreeInfo{},
                // Linux XP2 RVA 0x20fd160
                [&events] { return events.GetCount(); },
                // Linux XP2 RVA 0x20fd260
                [&triggers](int row) { return triggers.AtRow(row)->GetEventReference()->GetCollectionIndex(); },
                [](Lists::Handler<TriggeredTreeInfo>::LIST&) {},
                // Linux XP2 RVA 0x20fd420
                [&triggers](Database::IDatabaseQuery1* query, TriggeredTreeInfo& info, bool remove) {
                    if (remove) {
                        info.TreeName.clear();
                        info.OpName.clear();
                    } else if (info.TreeName.empty() && info.OpName.empty()) {
                        const auto* row = triggers.AtRow(Lists::Handler<TriggeredTreeInfo>::GetIndexRow(query));
                        const auto* tree = row->GetTreeName();
                        const auto* operation = row->GetOperationName();
                        info.TreeName = tree ? tree : "";
                        info.OpName = operation ? operation : "";
                        info.Priority = row->GetPriority();
                    }
                },
                // Linux XP2 RVA 0x20fd580
                [](Player::Instance& player) -> auto& { return player.GetBehaviorTreeManager().EditTriggeredTrees(); });

            preferences(m_favoredWonderQuery, Definitions::GetBuildingDefinitions(), "Buildings", "BuildingType", {});
            preferences(m_favoredDistrictQuery, Definitions::GetDistrictDefinitions(), "Districts", "DistrictType",
                // Linux XP2 RVA 0x20fdf60
                [](Player::Instance& player) -> auto& {
                    return player.GetGrandStrategicAI().GetCityPlanner().EditDistrictPreferences();
                });

            preferences(m_favoredCommemorationsQuery, Definitions::GetCommemorationTypeDefinitions(),
                "CommemorationTypes", "CommemorationType",
                // Linux XP2 RVA 0x20fe4c0
                [](Player::Instance& player) -> auto& {
                    return player.GetGrandStrategicAI().EditFavoredCommemorations();
                }, "Commemorations");

            const auto& alliances = Definitions::GetAllianceDefinitions();
            m_favoredAllianceQuery.Initialize("Alliances", "AllianceType", "Alliances", DiplomaticPreference::NEUTRAL,
                // Linux XP2 RVA 0x20fe6a0
                [&alliances] { return alliances.GetCount(); },
                // Linux XP2 RVA 0x20fe7a0
                [&alliances](int row) { return alliances.AtRow(row)->GetCollectionIndex(); },
                [](Lists::Handler<DiplomaticPreference>::LIST&) {},
                // Linux XP2 RVA 0x20fe930
                [](Database::IDatabaseQuery1* query, DiplomaticPreference& value, bool remove) {
                    value = Lists::GetQueryVal<bool>(query) != remove
                        ? DiplomaticPreference::FAVORED : DiplomaticPreference::DISFAVORED;
                },
                // Linux XP2 RVA 0x20fea10
                [](Player::Instance& player) -> auto& {
                    return player.GetDiplomaticAI().EditAlliancePreferences().edit();
                });

            preferences(m_favoredDiploActionQuery, Definitions::GetDiplomaticActionDefinitions(),
                "DiplomaticActions", "DiplomaticActionType",
                // Linux XP2 RVA 0x20fef70
                [](Player::Instance& player) -> auto& { return player.GetDiplomaticAI().EditDiplomaticPreferences(); });

            const auto& conditions = Definitions::GetPlotEvalConditionDefinitions();
            m_citySiteQuery.Initialize("PlotEvalConditions", "ConditionType", "PlotEvaluations", CitySiteEvaluation{},
                // Linux XP2 RVA 0x20ff160
                [&conditions] { return conditions.GetCount(); },
                // Linux XP2 RVA 0x20ff260
                [&conditions](int row) { return conditions.AtRow(row)->GetCollectionIndex(); },
                // Linux XP2 RVA 0x20ff370
                [&conditions](CityPlanner::CityEvaluation& list) {
                    for (unsigned i = 0; i < conditions.GetCount(); ++i) list[i].Initialize(i);
                },
                // Linux XP2 RVA 0x20ff480
                [](Database::IDatabaseQuery1* query, CitySiteEvaluation& site, bool remove) {
                    const unsigned value = Lists::GetQueryVal<int>(query);
                    const unsigned delta = remove ? 0u - value : value;
                    auto& total = Lists::GetQueryVal<bool>(query) ? site.ThresholdValue : site.Value;
                    total = static_cast<int>(total + delta);
                    site.AddSubValue(static_cast<int>(delta), Lists::GetQueryVal<String::Basic>(query));
                    if (!Lists::GetTooltipString(query).IsEmpty())
                        site.TooltipString = Lists::GetTooltipString(query).c_str();
                },
                // Linux XP2 RVA 0x20ff630
                [](Player::Instance& player) -> auto& {
                    return player.GetGrandStrategicAI().GetCityPlanner().GetSettlePreferences();
                });

            const auto& names = Definitions::GetBoostNameDefinitions();
            const auto& handlers = Definitions::GetBoostHandlerDefinitions();
            m_techBoostSupportQuery.Initialize("BoostHandlers", "HandlerId", "TechBoosts", BoostSupport{},
                // Linux XP2 RVA 0x20ff830
                [&names] { return names.GetCount(); },
                // Linux XP2 RVA 0x20ff930
                [&handlers](int row) { return handlers.AtRow(row)->GetBoostTypeReference()->GetBoostValue(); },
                [](Lists::Handler<BoostSupport>::LIST&) {},
                // Linux XP2 RVA 0x20ffaf0
                [&handlers](Database::IDatabaseQuery1* query, BoostSupport& support, bool) {
                    const auto* handler = handlers.AtRow(Lists::Handler<BoostSupport>::GetIndexRow(query));
                    const char* tree = handler->GetBehaviorTree();
                    support.BehaviorTreeName = tree ? tree : "";
                    support.OperationNameHash = handler->GetOperationNameHash();
                    support.UniquenessHash = handler->GetUniquenessTagHash();
                    support.TestFunctionHash = handler->GetWinnowFunctionHash();
                }, {});

            const auto& moves = Definitions::GetAllowedMoveDefinitions();
            auto initialize = [&](Lists::Handler<int>& handler, const char* system) {
                handler.Initialize("AllowedMoves", "AllowedMoveType", system, -1,
                    // Linux XP2 RVA 0x20ffd20 0x21001b0
                    [&moves] { return moves.GetCount(); },
                    // Linux XP2 RVA 0x20ffe20 0x21002b0
                    [&moves](int row) { return moves.AtRow(row)->GetCollectionIndex(); },
                    [](Lists::Handler<int>::LIST&) {},
                    // Linux XP2 RVA 0x20fffb0 0x2100440
                    [](Database::IDatabaseQuery1* query, int& priority, bool) {
                        const int value = Lists::GetQueryVal<int>(query) > 0
                            ? Lists::GetQueryVal<int>(query) : Lists::Handler<int>::GetRow(query);
                        priority = static_cast<int>(static_cast<unsigned>(priority) + value);
                    }, {});
                if (!handler.m_leaderQuery || !handler.m_civilizationQuery ||
                    !handler.m_agendaQuery || !handler.m_listQuery)
                    throw std::runtime_error("Failed to prepare AI move queries");
            };
            initialize(m_homelandMoveQuery, "Homeland");
            initialize(m_tacticalMoveQuery, "Tactics");

            const auto& types = Definitions::GetAiOperationTypeDefinitions();
            m_operationsQuery.Initialize("AiOperationTypes", "OperationType", 0, types,
                // Linux XP2 RVA 0x2100520
                [](Player::Instance& player) -> auto& { return player.GetMilitaryAI().GetAllowedOperationTypes(); });
            m_perWarOperationsQuery.Initialize("AiOperationTypes", "OperationType", "PerWarOperationTypes", 0,
                // Linux XP2 RVA 0x2100700
                [&types] { return types.GetCount(); },
                // Linux XP2 RVA 0x2100800
                [&types](int row) { return types.AtRow(row)->GetCollectionIndex(); },
                [](Lists::Handler<int>::LIST&) {},
                // Linux XP2 RVA 0x2100990
                [](Database::IDatabaseQuery1* query, int& current, bool remove) {
                    const unsigned delta = Lists::GetQueryVal<int>(query);
                    current = static_cast<int>(current + (remove ? -delta : delta));
                }, {});
            m_unitPriorityQuery.Initialize("Units", "UnitType", 0, Definitions::GetUnitDefinitions(), {});
            m_victoryStrategyQuery.Initialize("Strategies", "StrategyType", 0,
                Definitions::GetStrategyDefinitions(), {});
        } else {
            SubscribeEvents();
        }
        InitArchive();
    } catch (...) {
        UnsubscribeEvents();
        m_unitEfficiencies.Uninitialize();
        m_boostSupport.Uninitialize();
        m_techBoostSupportQuery = {};
        m_triggeredBehaviorTreesQuery = {};
        m_victorySupport.Uninitialize();
        m_operationsSupport.Uninitialize();
        m_congressSupport.Uninitialize();
        m_diplomaticSupport.Uninitialize();
        m_diplomaticActionEvaluators.reset();
        indices = {};
        m_citySettlementQuery = {};
        m_favoredAgendaQuery = {};
        m_favoredProjectQuery = {};
        m_favoredCommemorationsQuery = {};
        m_playerYieldBonusQuery = {};
        m_playerYieldSensitivityQuery = {};
        m_unitPriorityQuery = {};
        m_favoredCivicQuery = {};
        m_favoredPolicyQuery = {};
        m_favoredResolutionQuery = {};
        m_favoredDiscussionQuery = {};
        m_favoredTechQuery = {};
        m_savingsQuery = {};
        m_playerPseudoYieldBonusQuery = {};
        m_victoryStrategyQuery = {};
        m_citySpecializationQuery = {};
        m_cityTriggersQuery = {};
        m_favoredDiploActionQuery = {};
        m_favoredWonderQuery = {};
        m_favoredDistrictQuery = {};
        m_favoredAllianceQuery = {};
        m_citySiteQuery = {};
        m_homelandMoveQuery = {};
        m_tacticalMoveQuery = {};
        m_scoutUseQuery = {};
        m_unitPreferenceQuery = {};
        m_operationsQuery = {};
        m_perWarOperationsQuery = {};
        m_eState = InitializationState::UNINITIALIZED;
        throw;
    }
    m_eState = InitializationState::INITIALIZED;
}

// Linux XP2 RVA 0x20f8560
void GlobalAi::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (!pkPlayer) return;
    m_espionageManager.OnPlayerIntroduced(PlayerTypes{pkPlayer->GetID()});
    m_religiousManager.OnPlayerIntroduced(PlayerTypes{pkPlayer->GetID()});
}

// Linux XP2 RVA 0x20f99d0
void GlobalAi::InitArchive() {
    m_syncArchive.SetID(Player::ComponentID{PlayerTypes{-1}, 0, Player::ComponentID::AI_GLOBALAI}.GetBits());
}

// Linux XP2 RVA 0x20f9a10
void GlobalAi::InitializeAiSystems() {
    m_espionageManager.Initialize();
    m_religiousManager.Initialize();
}

// Linux XP2 RVA 0x20f9a30
void GlobalAi::InitializeAnalyzers() {
    InitializeModifierAnalyzers();
}

// Linux XP2 RVA 0x20f9a40
void GlobalAi::InitializeModifierAnalyzers() {
    const auto* game = Context::Globals::GetGame();
    if (!game) return;
    using Database = GameEffects::DatabaseUtility;
    const auto* database = game->effects ? &game->effects->GetDatabaseUtility() : nullptr;
    const auto append = [&](TreeModifierLists& lists, const char* query, const char* type, const char* level = nullptr) {
        if (!database) {
            lists.emplace_back();
            return;
        }
        const auto rows = level ? database->GetModifierDefinitions(query, type, level)
                                : database->GetModifierDefinitions(query, type);
        auto& list = lists.emplace_back();
        list.reserve(rows.size());
        for (const auto& row : rows) {
            auto& entry = list.emplace_back();
            if (m_effectAnalyzer.HasPendingRegistration(*row)) {
                // Keep the ordinal and ID so valuation can reject this candidate.
                entry.ModifierId = row->GetId();
                continue;
            }
            m_effectAnalyzer.InitializeModifierAnalysis(std::make_shared<Simulation::Modifiers::DefinitionRef>(row), entry);
        }
    };
    const auto& alliances = Definitions::GetAllianceDefinitions();
    for (auto& level : m_allianceModifiers) {
        level.clear();
        level.reserve(alliances.GetCount());
    }
    const auto* query = Database::GetAllianceModifiersSql();
    for (const auto& alliance : alliances) {
        for (int level = 0; level < 4; ++level) {
            const auto requirement = std::to_string(level + 1);
            append(m_allianceModifiers[level], query, alliance->GetAllianceType(), requirement.c_str());
        }
    }
    const auto initialize = [&](TreeModifierLists& lists, const auto& definitions, auto sql, auto type) {
        lists.clear();
        lists.reserve(definitions.GetCount());
        const auto* statement = sql();
        for (const auto& row : definitions) append(lists, statement, ((*row).*type)());
    };
    initialize(m_buildingModifiers, Definitions::GetBuildingDefinitions(),
               Database::GetBuildingModifiersSql, &Definition::Building::GetBuildingType);
    initialize(m_commemorationModifiers, Definitions::GetCommemorationTypeDefinitions(),
               Database::GetCommemorationModifiersSql, &Definition::CommemorationType::GetCommemorationType);
    const auto& resolutions = Definitions::GetResolutionDefinitions();
    auto& first = m_congressResolutionOptOneModifiers;
    auto& second = m_congressResolutionOptTwoModifiers;
    first.clear();
    second.clear();
    first.reserve(resolutions.GetCount());
    second.reserve(resolutions.GetCount());
    const auto* resolutionQuery = Database::GetCongressResolutionModifiersSql();
    for (const auto& row : resolutions) {
        append(first, resolutionQuery, row->GetResolutionType(), "1");
        append(second, resolutionQuery, row->GetResolutionType(), "2");
    }
    initialize(m_districtModifiers, Definitions::GetDistrictDefinitions(),
               Database::GetDistrictModifiersSql, &Definition::District::GetDistrictType);
    initialize(m_governorModifiers, Definitions::GetGovernorDefinitions(),
               Database::GetGovernorModifiersSql, &Definition::Governor::GetGovernorType);
    initialize(m_governorPromotionModifiers, Definitions::GetGovernorPromotionDefinitions(),
               Database::GetGovernorPromotionsModifiersSql, &Definition::GovernorPromotion::GetGovernorPromotionType);
    initialize(m_improvementModifiers, Definitions::GetImprovementDefinitions(),
               Database::GetImprovementModifiersSql, &Definition::Improvement::GetImprovementType);
    const auto& leaders = Definitions::GetLeaderDefinitions();
    m_playerModifiers.clear();
    m_playerModifiers.reserve(leaders.GetCount());
    const auto* traits = Database::GetPlayerTraitModifiersSql();
    for (const auto& leader : leaders) {
        // XP2 stops after the first civilization, even if its query returns no links.
        const auto& civilizations = leader->GetCivilizationCollection();
        if (civilizations.begin() == civilizations.end()) m_playerModifiers.emplace_back();
        else append(m_playerModifiers, traits, leader->GetLeaderType(), (*civilizations.begin())->GetCivilizationType());
    }
    initialize(m_projectModifiers, Definitions::GetProjectDefinitions(),
               Database::GetProjectModifiersSql, &Definition::Project::GetProjectType);
    initialize(m_policyModifiers, Definitions::GetPolicyDefinitions(),
               Database::GetPolicyModifiersSql, &Definition::Policy::GetPolicyType);
    initialize(m_unitAbilityModifiers, Definitions::GetUnitDefinitions(),
               Database::GetUnitAbilityModifiersForUnitSql, &Definition::Unit::GetUnitType);
}

// Linux XP2 RVA 0x20fa820
void GlobalAi::Uninitialize() {
    /* XP2 assembly
    0x20fa820: push   r14
    0x20fa822: push   rbx
    0x20fa823: push   rax
    0x20fa824: mov    rbx,rdi
    0x20fa827: mov    DWORD PTR [rbx+0x2e70],0x3
    0x20fa831: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x20fa836: lea    rdi,[rbx+0x188]
    0x20fa83d: call   1eff370 <GameCore::AI::UnitEfficiencyManager::Uninitialize()@plt>
    0x20fa842: lea    rdi,[rbx+0x2f0]
    0x20fa849: call   1eaadc0 <GameCore::AI::BoostSupportFunctions::Uninitialize()@plt>
    0x20fa84e: lea    rdi,[rbx+0x390]
    0x20fa855: call   1f93550 <GameCore::AI::Operation::OperationConditionFunctions::Uninitialize()@plt>
    0x20fa85a: lea    rdi,[rbx+0x3b8]
    0x20fa861: call   1f1aaa0 <GameCore::AI::VictorySupportFunctions::Uninitialize()@plt>
    0x20fa866: lea    rdi,[rbx+0x368]
    0x20fa86d: call   1e66c40 <GameCore::AI::CongressSupport::Uninitialize()@plt>
    0x20fa872: lea    rdi,[rbx+0x318]
    0x20fa879: call   1e7d460 <GameCore::AI::DiplomaticSupport::Uninitialize()@plt>
    0x20fa87e: mov    rdi,QWORD PTR [rbx+0x438]
    0x20fa885: call   1e93fc0 <Platform::JobManager::FreeJobList(unsigned long)@plt>
    0x20fa88a: mov    QWORD PTR [rbx+0x438],0x0
    0x20fa895: mov    rdi,QWORD PTR [rbx+0x3e0]
    0x20fa89c: test   rdi,rdi
    0x20fa89f: je     20fa8cd
    0x20fa8a1: call   1e1f740 <GameCore::AI::DiplomaticActionEvaluators::Uninitialize()@plt>
    0x20fa8a6: mov    r14,QWORD PTR [rbx+0x3e0]
    0x20fa8ad: mov    QWORD PTR [rbx+0x3e0],0x0
    0x20fa8b8: test   r14,r14
    0x20fa8bb: je     20fa8cd
    0x20fa8bd: mov    rdi,r14
    0x20fa8c0: call   1f94ad0 <GameCore::AI::DiplomaticActionEvaluators::~DiplomaticActionEvaluators()@plt>
    0x20fa8c5: mov    rdi,r14
    0x20fa8c8: call   1e79f60 <operator delete(void*)@plt>
    0x20fa8cd: lea    rdi,[rbx+0x3e8]
    0x20fa8d4: call   1e8c100 <GameCore::AI::EspionageManager::Destroy()@plt>
    0x20fa8d9: lea    rdi,[rbx+0x408]
    0x20fa8e0: call   1e59ab0 <GameCore::AI::ReligiousManager::Destroy()@plt>
    0x20fa8e5: lea    rdi,[rbx+0x98]
    0x20fa8ec: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20fa8f1: mov    rdi,rax
    0x20fa8f4: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20fa8f9: lea    rdi,[rbx+0xc0]
    0x20fa900: call   1f60ad0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GlobalAi>::edit()@plt>
    0x20fa905: mov    rdi,rax
    0x20fa908: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20fa90d: lea    rdi,[rbx+0x590]
    0x20fa914: call   1f7e320 <GameCore::AI::Lists::Handler<bool>::Uninitialize()@plt>
    0x20fa919: lea    rdi,[rbx+0x6e0]
    0x20fa920: call   1f7e320 <GameCore::AI::Lists::Handler<bool>::Uninitialize()@plt>
    0x20fa925: lea    rdi,[rbx+0xc20]
    0x20fa92c: call   1f7e320 <GameCore::AI::Lists::Handler<bool>::Uninitialize()@plt>
    0x20fa931: lea    rdi,[rbx+0xed0]
    0x20fa938: call   1e3eaa0 <GameCore::AI::Lists::Handler<int>::Uninitialize()@plt>
    0x20fa93d: lea    rdi,[rbx+0xd70]
    0x20fa944: call   1e77c50 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::Uninitialize()@plt>
    0x20fa949: lea    rdi,[rbx+0x21e0]
    0x20fa950: call   1e3eaa0 <GameCore::AI::Lists::Handler<int>::Uninitialize()@plt>
    0x20fa955: lea    rdi,[rbx+0x2330]
    0x20fa95c: call   1e3eaa0 <GameCore::AI::Lists::Handler<int>::Uninitialize()@plt>
    0x20fa961: lea    rdi,[rbx+0x2480]
    0x20fa968: call   1e3eaa0 <GameCore::AI::Lists::Handler<int>::Uninitialize()@plt>
    0x20fa96d: lea    rdi,[rbx+0x12c0]
    0x20fa974: call   1e22330 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::Uninitialize()@plt>
    0x20fa979: lea    rdi,[rbx+0x2b10]
    0x20fa980: call   1ef9230 <GameCore::AI::Lists::Handler<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Uninitialize()@plt>
    0x20fa985: lea    rdi,[rbx+0x1b50]
    0x20fa98c: call   1f955e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Uninitialize()@plt>
    0x20fa991: lea    rdi,[rbx+0x1ca0]
    0x20fa998: call   1f955e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Uninitialize()@plt>
    0x20fa99d: lea    rdi,[rbx+0x1df0]
    0x20fa9a4: call   1f955e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::Uninitialize()@plt>
    0x20fa9a9: call   1f2a520 <GameCore::AI::Operation::OperationEvaluator::ShutdownGame()@plt>
    0x20fa9ae: lea    rdi,[rbx+0x2de0]
    0x20fa9b5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9ba: lea    rdi,[rbx+0x2e50]
    0x20fa9c1: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9c6: lea    rdi,[rbx+0x2df0]
    0x20fa9cd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9d2: lea    rdi,[rbx+0x2e10]
    0x20fa9d9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9de: lea    rdi,[rbx+0x2e20]
    0x20fa9e5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9ea: lea    rdi,[rbx+0x2e30]
    0x20fa9f1: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20fa9f6: lea    rdi,[rbx+0x2e40]
    0x20fa9fd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20faa02: lea    rdi,[rbx+0x2e00]
    0x20faa09: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20faa0e: lea    rdi,[rbx+0x2e60]
    0x20faa15: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20faa1a: mov    DWORD PTR [rbx+0x2e70],0x0
    0x20faa24: add    rsp,0x8
    0x20faa28: pop    rbx
    0x20faa29: pop    r14
    0x20faa2b: ret
    */
    m_eState = InitializationState::UNINITIALIZING;
    std::exception_ptr failure;
    try {
        WaitForJobs();
    } catch (...) {
        // The host propagates worker failures only after joining the set.
        failure = std::current_exception();
    }
    m_unitEfficiencies.Uninitialize();
    m_boostSupport.Uninitialize();
    m_operationsSupport.Uninitialize();
    m_victorySupport.Uninitialize();
    m_congressSupport.Uninitialize();
    m_diplomaticSupport.Uninitialize();
    job_list.clear();
    if (m_diplomaticActionEvaluators) {
        m_diplomaticActionEvaluators->Uninitialize();
        m_diplomaticActionEvaluators.reset();
    }
    m_espionageManager.Destroy();
    m_religiousManager.Destroy();
    m_yieldAdvantage.edit().clear();
    m_yieldError.edit().clear();
    // XP2 resets only this subset, leaving list queries alive until destruction.
    m_favoredCivicQuery.Uninitialize();
    m_favoredPolicyQuery.Uninitialize();
    m_favoredTechQuery.Uninitialize();
    m_favoredWonderQuery.Uninitialize();
    m_triggeredBehaviorTreesQuery.Uninitialize();
    m_homelandMoveQuery.Uninitialize();
    m_savingsQuery.Uninitialize();
    m_tacticalMoveQuery.Uninitialize();
    m_techBoostSupportQuery.Uninitialize();
    m_cityTriggersQuery.Uninitialize();
    m_playerYieldBonusQuery.Uninitialize();
    m_playerYieldSensitivityQuery.Uninitialize();
    m_unitPreferenceQuery.Uninitialize();
    UnsubscribeEvents();
    indices = {};
    m_eState = InitializationState::UNINITIALIZED;
    if (failure) std::rethrow_exception(failure);
}

// Linux XP2 RVA 0x20faa30
void GlobalAi::WaitForJobs() {
    std::exception_ptr failure;
    try {
        m_aiJobs.Wait(nullptr, 0);
    } catch (...) {
        failure = std::current_exception();
    }
    m_bJobsRunning = false;
    if (m_bJobsReleasedGameCoreLock)
        Context::Globals::GetEngineUtility()->GetGameCoreLock();
    m_bJobsReleasedGameCoreLock = false;
    if (failure) std::rethrow_exception(failure);
}

// Linux XP2 RVA 0x20faa70
void GlobalAi::InitializeFromStartPositions() {
    const unsigned count = Definitions::GetYieldDefinitions().GetCount();
    const auto* map = Context::Globals::GetMap();
    if (!map || m_yieldAdvantage.m_value.size() != count || m_yieldError.m_value.size() != count)
        throw std::logic_error("starting yields require the live map and initialized yield lists");
    const auto& game = map->game;
    const auto& rules = map->GetImprovementYields();
    m_numStartingCities.edit() = 0;
    int samples = 0;
    for (int id : game.GetAlive()) {
        if (game.IsBarbarian(id)) continue;
        ++m_numStartingCities.edit();
        const auto& player = game.players.at(id);
        const auto owner = player.GetID();
        const auto start = player.GetStartingValues().GetLocation();
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                const auto* plot = map->grid.GetPlotFromDeltaWithRangeCheck(start, dx, dy, 1);
                if (!plot) continue;
                ++samples;
                for (unsigned i = 0; i < count; ++i) {
                    const FixedPoint amount{rules.GetYield(*plot, i, owner, false)};
                    m_yieldAdvantage.edit()[i] += amount;
                }
            }
        }
    }
    if (samples > 0)
        for (auto& mean : m_yieldAdvantage.edit()) mean.raw /= samples;

    // XP2 changes coordinate systems here. The second pass adds the offsets
    // directly to the starting coordinates and calls GetPlotAtHex (0x20fadfc).
    for (int id : game.GetAlive()) {
        if (game.IsBarbarian(id)) continue;
        const auto& player = game.players.at(id);
        const auto owner = player.GetID();
        const auto start = player.GetStartingValues().GetLocation();
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                if (dx && dx == dy) continue;
                const auto* plot = map->grid.GetPlotAtHex(int(unsigned(start.x) + dx), int(unsigned(start.y) + dy));
                if (!plot) continue;
                for (unsigned i = 0; i < count; ++i) {
                    const auto mean = m_yieldAdvantage.edit()[i];
                    const FixedPoint amount{rules.GetYield(*plot, i, owner, false)};
                    auto delta = FixedPoint::FromRaw(int(unsigned(amount.raw) - mean.raw));
                    delta *= delta;
                    m_yieldError.edit()[i] += delta;
                }
            }
        }
    }
    if (samples > 1)
        for (auto& error : m_yieldError.edit())
            error = std::sqrt((float(error.raw) / 256.0f) / float(samples - 1));
}

// Linux XP2 RVA 0x20fafb0
void GlobalAi::InitializePostLoad() {}

// Linux XP2 RVA 0x20fafc0
GameCore::FixedPoint GlobalAi::GetAverageYield(GameCore::YieldTypes yield) const {
    if (unsigned(yield) >= m_yieldAdvantage.m_value.size()) throw std::out_of_range("global yield index");
    return m_yieldAdvantage.m_value[unsigned(yield)];
}

// Linux XP2 RVA 0x20faff0
GameCore::FixedPoint GlobalAi::GetAverageYieldError(GameCore::YieldTypes yield) const {
    if (unsigned(yield) >= m_yieldError.m_value.size()) throw std::out_of_range("global yield error index");
    return m_yieldError.m_value[unsigned(yield)];
}

// Linux XP2 RVA 0x20fb020
void GlobalAi::SubmitJob(Platform::Job & job, const char * jobName) {
    Platform::JobManager::PushJobOntoList(m_aiJobList, &job, &m_aiJobs, Platform::JobID(jobName, 31));
}

// Linux XP2 RVA 0x20fb070
void GlobalAi::RunJobs() {
    if (!m_bJobsRunning) {
        auto* engine = Context::Globals::GetEngineUtility();
        m_bJobsReleasedGameCoreLock = engine && engine->HasGameCoreLock();
        if (m_bJobsReleasedGameCoreLock)
            Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        m_bJobsRunning = true;
    }
    try {
        Platform::JobManager::SpawnList(m_aiJobList);
    } catch (...) {
        // A host launch failure must not let a caller unwind its borrowed jobs
        // while an earlier worker still uses them.
        WaitForJobs();
        throw;
    }
}

// Linux XP2 RVA 0x20fb0c0
bool GlobalAi::AreJobsRunning() const {
    return m_bJobsRunning;
}

// Linux XP2 RVA 0x20fb0d0
bool GlobalAi::HasAiPersonality(const Player::Instance* player) {
    return player->GetLevel(player->game->config) == Simulation::Initialization::barbarian || player->WasEverAlive();
}

// Linux XP2 RVA 0x20fb0f0
LeaderTypes GlobalAi::GetLeaderType(const Player::Instance* player) {
    if (player->GetLevel(player->game->config) != Simulation::Initialization::barbarian) {
        const auto* config = Context::Globals::GetConfiguration();
        const auto& slot = (config ? *config : player->game->config).GetPlayerConfiguration(player->GetID());
        return Types::GetIndex(static_cast<LeaderTypes>(slot.GetLeaderTypeID()));
    }
    // Each active game owns its definition indices, including on nested turns.
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return LeaderTypes{-1};
    auto* game = Context::Globals::GetGame();
    int uncached = -1;
    int& index = game && game->HasGlobalAi() ? game->GetGlobalAi().m_barbarianLeader : uncached;
    if (index < 0) {
        for (const auto& leader : Definitions::GetLeaderDefinitions()) {
            if (leader->IsIsBarbarianLeader()) {
                index = static_cast<int>(leader->GetCollectionIndex());
                break;
            }
        }
    }
    return LeaderTypes{index};
}

// Linux XP2 RVA 0x20fb190
AgendaTypes GlobalAi::GetHistoricalAgenda(const Player::Instance* player) {
    if (player->GetLevel(player->game->config) == Simulation::Initialization::barbarian)
        return AgendaTypes{-1};
    const auto* config = Context::Globals::GetConfiguration();
    const auto hash = (config ? *config : player->game->config).GetPlayerConfiguration(player->GetID()).GetAgendaTypeID();
    if (hash == 0 || hash == UINT32_MAX) return AgendaTypes{-1};
    const auto* agenda = Definitions::GetAgendaDefinitions().Find(hash);
    return agenda ? AgendaTypes(int(agenda->GetCollectionIndex())) : AgendaTypes{-1};
}

// Linux XP2 RVA 0x20fb200
const GameCore::AI::GlobalAi & GlobalAi::Get() {
    const auto* game = Context::Globals::GetGame();
    return game->GetGlobalAi();
}

// Linux XP2 RVA 0x20fb210
const GameCore::AI::GlobalAi& GlobalAi::Get(const GameCore::Game::IInstance* parent) {
    const auto* game = Context::Globals::GetGame();
    if (!parent || !game || game->components != parent || !game->HasGlobalAi())
        throw std::logic_error("missing global AI for game");
    return game->GetGlobalAi();
}

// XP2 pending 0x20fb220
GameCore::AI::GlobalAi & GlobalAi::Edit() {
    /* XP2 assembly
    0x20fb220: push   rax
    0x20fb221: call   1f88190 <GameCore::Game::Instance::Edit()@plt>
    0x20fb226: mov    rdi,rax
    0x20fb229: call   1f3a860 <GameCore::Game::Instance::EditGlobalAi()@plt>
    0x20fb22e: pop    rcx
    0x20fb22f: ret
    */
    ::xp2::unimplemented(0x20fb220);
}

// XP2 pending 0x20fb230
GameCore::AI::GlobalAi & GlobalAi::Edit(GameCore::Game::IInstance * pkGame) {
    /* XP2 assembly
    0x20fb230: push   rax
    0x20fb231: call   1f3a860 <GameCore::Game::Instance::EditGlobalAi()@plt>
    0x20fb236: pop    rcx
    0x20fb237: ret
    */
    ::xp2::unimplemented(0x20fb230);
}

// Linux XP2 RVA 0x20fb240
bool GlobalAi::IsInstanced() {
    const auto* game = Context::Globals::GetGame();
    return game && game->HasGlobalAi();
}

// Linux XP2 RVA 0x20fb260
bool GlobalAi::IsInstanced(const GameCore::Game::IInstance* parent) {
    const auto* game = Context::Globals::GetGame();
    return parent && game && game->components == parent && game->HasGlobalAi();
}

// Linux XP2 RVA 0x2118e40
const TreeModifierLists& GlobalAi::GetGovernorModifierAnalyzers() const {
    return m_governorModifiers;
}

// Linux XP2 RVA 0x2118f90
const TreeModifierLists& GlobalAi::GetGovernorPromotionModifierAnalyzers() const {
    return m_governorPromotionModifiers;
}

// Linux XP2 RVA 0x2126540
Lists::Handler<int>& GlobalAi::GetWondersHandler() {
    return m_favoredWonderQuery;
}

// Linux XP2 RVA 0x2126550
Lists::Handler<int>& GlobalAi::GetDistrictsHandler() {
    return m_favoredDistrictQuery;
}

// Linux XP2 RVA 0x2126560
Lists::Handler<int>& GlobalAi::GetCitySpecializationHandler() {
    return m_citySpecializationQuery;
}

// Linux XP2 RVA 0x2126570
Lists::Handler<CitySiteEvaluation>& GlobalAi::GetCitySiteHandler() {
    return m_citySiteQuery;
}

// Linux XP2 RVA 0x21272d0
Lists::Handler<int>& GlobalAi::GetAgendaHandler() {
    return m_favoredAgendaQuery;
}

// Linux XP2 RVA 0x21272e0
Lists::Handler<int>& GlobalAi::GetCommemorationsHandler() {
    return m_favoredCommemorationsQuery;
}

// Linux XP2 RVA 0x21272f0
Lists::Handler<int>& GlobalAi::GetCitySettlementHandler() {
    return m_citySettlementQuery;
}

// Linux XP2 RVA 0x2127300
Lists::Handler<int>& GlobalAi::GetUnitPriorityHandler() {
    return m_unitPriorityQuery;
}

// Linux XP2 RVA 0x2127310
Lists::Handler<FixedPointT<8>>& GlobalAi::GetYieldBonusHandler() {
    return m_playerYieldBonusQuery;
}

// Linux XP2 RVA 0x2127320
Lists::Handler<FixedPointT<8>>& GlobalAi::GetYieldSensitivityHandler() {
    return m_playerYieldSensitivityQuery;
}

// Linux XP2 RVA 0x2127330
Lists::Handler<FixedPointT<8>>& GlobalAi::GetPseudoYieldBonusHandler() {
    return m_playerPseudoYieldBonusQuery;
}

// Linux XP2 RVA 0x2127340
Lists::Handler<int>& GlobalAi::GetProjectsHandler() {
    return m_favoredProjectQuery;
}

// Linux XP2 RVA 0x2127d20
const TreeModifierLists& GlobalAi::GetCommemorationModifierAnalyzers() const {
    return m_commemorationModifiers;
}

// Linux XP2 RVA 0x2127fd0
FixedPointT<8> GlobalAi::GetDefaultAiDiscount() const {
    return m_defaultAiDiscount;
}

// Linux XP2 RVA 0x214f620
Lists::Handler<int>& GlobalAi::GetOperationsHandler() {
    return m_operationsQuery;
}

// Linux XP2 RVA 0x214f630
Lists::Handler<int>& GlobalAi::GetPerWarOperationsHandler() {
    return m_perWarOperationsQuery;
}

// Linux XP2 RVA 0x214f640
Lists::Handler<FixedPointT<8>>& GlobalAi::GetUnitPreferenceHandler() {
    return m_unitPreferenceQuery;
}

// Linux XP2 RVA 0x214f650
Lists::Handler<FixedPointT<8>>& GlobalAi::GetScoutUseHandler() {
    return m_scoutUseQuery;
}

// Linux XP2 RVA 0x215a9f0
Lists::Handler<int>& GlobalAi::GetTacticsMoveHandler() {
    return m_tacticalMoveQuery;
}

// Linux XP2 RVA 0x215aa00
Lists::Handler<int>& GlobalAi::GetHomelandMoveHandler() {
    return m_homelandMoveQuery;
}

// Linux XP2 RVA 0x21664a0
Operation::OperationConditionFunctions& GlobalAi::GetOperationsSupport() {
    return m_operationsSupport;
}

// Linux XP2 RVA 0x2183450
GameCore::AI::ReligiousManager & GlobalAi::GetReligiousManager() {
    return m_religiousManager;
}

// Linux XP2 RVA 0x218a100
Lists::Handler<bool>& GlobalAi::GetTechsHandler() {
    return m_favoredTechQuery;
}

// Linux XP2 RVA 0x21c1230
const GameCore::AI::UnitEfficiencyManager & GlobalAi::GetUnitEfficiencyManager() const {
    return m_unitEfficiencies;
}

// Linux XP2 RVA 0x21c14b0
bool GlobalAi::IsInitialized() const {
    return m_eState == InitializationState::INITIALIZED;
}

// Linux XP2 RVA 0x21d5230
const GlobalAi::BuildingModifiers& GlobalAi::GetBuildingModifierAnalyzers() const {
    return m_buildingModifiers;
}

// Linux XP2 RVA 0x21d5700
const GlobalAi::DistrictModifiers& GlobalAi::GetDistrictModifierAnalyzers() const {
    return m_districtModifiers;
}

// Linux XP2 RVA 0x21d5d60
const GlobalAi::ImprovementModifiers& GlobalAi::GetImprovementModifierAnalyzers() const {
    return m_improvementModifiers;
}

// Linux XP2 RVA 0x21d6210
const TreeModifierLists& GlobalAi::GetCongressResolutionOptionOneModifierAnalyzers() const {
    return m_congressResolutionOptOneModifiers;
}

// Linux XP2 RVA 0x21d6220
const TreeModifierLists& GlobalAi::GetCongressResolutionOptionTwoModifierAnalyzers() const {
    return m_congressResolutionOptTwoModifiers;
}

// Linux XP2 RVA 0x21d6310
const TreeModifierLists& GlobalAi::GetPolicyModifierAnalyzers() const {
    return m_policyModifiers;
}

// Linux XP2 RVA 0x21d63b0
const GlobalAi::UnitAbilityModifiers& GlobalAi::GetUnitAbilityModifierAnalyzers() const {
    return m_unitAbilityModifiers;
}

// Linux XP2 RVA 0x21dd450
GameCore::AI::VictorySupportFunctions & GlobalAi::GetVictorySupport() {
    return m_victorySupport;
}

// Linux XP2 RVA 0x21dd530
Lists::Handler<int>& GlobalAi::GetVictoryStrategyHandler() {
    return m_victoryStrategyQuery;
}

// Linux XP2 RVA 0x21ddad0
Lists::Handler<TriggeredTreeInfo>& GlobalAi::GetTriggeredTreesHandler() {
    return m_triggeredBehaviorTreesQuery;
}

// Linux XP2 RVA 0x28e1440
GameCore::AI::MayhemTracker & GlobalAi::GetMayhemTracker() {
    return m_mayhemTracker.edit();
}

} // namespace GameCore::AI

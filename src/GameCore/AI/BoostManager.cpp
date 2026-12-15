#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc9700
void BoostManager::Initialize(Player::Instance* player, unsigned allowedActiveBoosts) {
    m_player = player;
    m_allowedActiveBoosts = allowedActiveBoosts;
    m_managedBoosts.reserve(allowedActiveBoosts);
    if (!GlobalAi::HasAiPersonality(player)) return;
    const auto leader = GlobalAi::GetLeaderType(player);
    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    if (leader != LeaderTypes{-1}) {
        const auto* name = Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader))->GetLeaderType();
        global.GetTechBoostHandler().ExecuteLeaderQuery(m_supportFunctions, name,
            CivilizationTypes{player->GetCivilizationType(player->game->config)}, HandicapTypes{player->difficulty});
    }
    global.GetBoostSupport().SetUpFunctions(m_supportFunctions);
}

// XP2 pending 0x1fc9820
AutoVariableString BoostManager::toString() const {
    /* XP2 assembly
    0x1fc9820: push   r14
    0x1fc9822: push   rbx
    0x1fc9823: push   rax
    0x1fc9824: mov    rbx,rsi
    0x1fc9827: mov    r14,rdi
    0x1fc982a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1fc982f: lea    rdi,[rbx+0x8]
    0x1fc9833: call   1f860f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fc9838: mov    DWORD PTR [rsp+0x4],eax
    0x1fc983c: lea    rsi,[rsp+0x4]
    0x1fc9841: mov    rdi,r14
    0x1fc9844: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x1fc9849: lea    rsi,[rip+0xe31420]        # 2dfac70 <_fini+0xc9c>
    0x1fc9850: mov    rdi,r14
    0x1fc9853: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x1fc9858: add    rbx,0x38
    0x1fc985c: mov    rdi,r14
    0x1fc985f: mov    rsi,rbx
    0x1fc9862: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x1fc9867: lea    rsi,[rip+0xe31407]        # 2dfac75 <_fini+0xca1>
    0x1fc986e: mov    rdi,r14
    0x1fc9871: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x1fc9876: mov    rax,r14
    0x1fc9879: add    rsp,0x8
    0x1fc987d: pop    rbx
    0x1fc987e: pop    r14
    0x1fc9880: ret
    0x1fc9881: jmp    1fc9883
    0x1fc9883: mov    rbx,rax
    0x1fc9886: mov    rdi,r14
    0x1fc9889: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fc988e: mov    rdi,rbx
    0x1fc9891: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fc9820);
}

// Linux XP2 RVA 0x1fc98a0
BoostManager::BoostManager() : m_allowedActiveBoosts(0) {}

bool BoostManager::boundTo(const Player::Instance& player) const { return m_player == &player; }

// Linux XP2 RVA 0x1fc9940
void BoostManager::Uninitialize() {
    m_managedBoosts.clear();
    m_supportFunctions.clear();
    m_allowedActiveBoosts = 0;
    m_player = nullptr;
}

// XP2 pending 0x1fc9970
void BoostManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x1fc9970: push   rbp
    0x1fc9971: push   r14
    0x1fc9973: push   rbx
    0x1fc9974: mov    r14d,esi
    0x1fc9977: mov    rbx,rdi
    0x1fc997a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc997f: mov    rdi,rax
    0x1fc9982: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc9987: mov    rdi,rax
    0x1fc998a: call   1e20b40 <GameCore::AI::GlobalAi::GetTechBoostHandler()@plt>
    0x1fc998f: mov    rbp,rax
    0x1fc9992: mov    rdi,QWORD PTR [rbx]
    0x1fc9995: lea    rbx,[rbx+0x20]
    0x1fc9999: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x1fc999e: mov    rdi,rbp
    0x1fc99a1: mov    rsi,rbx
    0x1fc99a4: mov    edx,r14d
    0x1fc99a7: mov    ecx,eax
    0x1fc99a9: pop    rbx
    0x1fc99aa: pop    r14
    0x1fc99ac: pop    rbp
    0x1fc99ad: jmp    1ea6c60 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::ExecuteAgendaQuery(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    xp2::unimplemented(0x1fc9970);
}

namespace {
FixedPoint boostEraValue(Player::Instance& player, int points) {
    const auto golden = Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_GOLDENAGE_POINT");
    const auto income = ValueManager::NormalizePseudoYields(points, PseudoYieldTypes{golden}, &player, PlayerTypes{-1});
    const auto discount = player.GetGrandStrategicAI().GetPlayerDiscount();
    const auto horizon = Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD);
    return ValueManager::DiscountTimedIncomeStream(income, discount, 0, horizon);
}

const Definition::Boost* firstBoost(const std::optional<std::vector<int>>& indices) {
    return indices && !indices->empty() ? Definitions::GetBoostDefinitions().At(indices->front()) : nullptr;
}
} // namespace

// Linux XP2 RVA 0x1fc99c0
void BoostManager::ManageBoosts(const ::Types::Vector<CivicTypes, ::Types::LinearAlloc::Default<1, 0>>& desiredCivics,
                                const char* systemName) {
    ::Types::Vector<const Definition::Boost*, ::Types::LinearAlloc::Default<1, 0>> boosts;
    boosts.reserve(2u * desiredCivics.size());
    for (const auto goal : desiredCivics)
        if (const auto* boost = GetBoostPtr(goal)) boosts.push_back(boost);
    const auto* eras = m_player->GetEras();
    const auto era = boostEraValue(*m_player, eras ? eras->world.GetPlayerEraScorePerCivicBoost(m_player->GetID()) : 0);
    ManageBoosts(boosts,
        // Linux XP2 RVA 0x1fcb340
        [this, era](int id) {
            auto value = m_player->GetCultureAI().CivicValue(CivicTypes{id});
            value *= FixedPoint{0.25f};
            value += era;
            return value;
        },
        // Linux XP2 RVA 0x1fcb4a0
        [systemName](int id) {
            const auto* type = Definitions::GetCivicDefinitions().At(id)->GetCivicType();
            return String::Basic((std::string(systemName) + " " + type).c_str());
        });
}

// Linux XP2 RVA 0x1fc9ba0
const Definition::Boost* BoostManager::GetBoostPtr(CivicTypes goal) {
    return firstBoost(Definitions::GetCivicDefinitions().At(static_cast<unsigned>(goal))->GetBoostCollectionRef());
}

// Linux XP2 RVA 0x1fca2b0
void BoostManager::ManageBoosts(const ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>>& desiredTechs,
                                const char* systemName) {
    ::Types::Vector<const Definition::Boost*, ::Types::LinearAlloc::Default<1, 0>> boosts;
    boosts.reserve(2u * desiredTechs.size());
    for (const auto goal : desiredTechs)
        if (const auto* boost = GetBoostPtr(goal)) boosts.push_back(boost);
    const auto* eras = m_player->GetEras();
    const auto era = boostEraValue(*m_player, eras ? eras->world.GetPlayerEraScorePerTechBoost(m_player->GetID()) : 0);
    ManageBoosts(boosts,
        // Linux XP2 RVA 0x1fcb650
        [this, era](int id) {
            auto value = m_player->GetResearchAI().TechValue(TechTypes{id});
            value *= FixedPoint{0.25f};
            value += era;
            return value;
        },
        // Linux XP2 RVA 0x1fcb7b0
        [systemName](int id) {
            const auto* type = Definitions::GetTechnologyDefinitions().At(id)->GetTechnologyType();
            return String::Basic((std::string(systemName) + " " + type).c_str());
        });
}

// Linux XP2 RVA 0x1fca490
const Definition::Boost* BoostManager::GetBoostPtr(TechTypes goal) {
    return firstBoost(Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(goal))->GetBoostCollectionReference());
}

// Linux XP2 RVA 0x1fc9be0
void BoostManager::ManageBoosts(
    const ::Types::Vector<const Definition::Boost*, ::Types::LinearAlloc::Default<1, 0>>& desiredBoosts,
    BoostPresentValue valueFcn, TreeSystemName nameFcn) {
    if (!m_player || m_player->game->config.GetPlayerConfiguration(m_player->GetID()).IsHuman()) return;
    for (auto& managed : m_managedBoosts)
        if (!m_player->GetAiControlManager().Find(managed.BehaviorTreeControlId))
            managed.BehaviorTreeControlId = UINT32_MAX;
    auto* tail = std::remove_if(m_managedBoosts.begin(), m_managedBoosts.end(),
        // Linux XP2 RVA 0x1fcb820
        [](const BoostManagement& row) { return row.BehaviorTreeControlId == UINT32_MAX; });
    while (m_managedBoosts.end() != tail) m_managedBoosts.erase(m_managedBoosts.end() - 1);
    if (m_managedBoosts.size() >= m_allowedActiveBoosts) return;

    for (const auto* boost : desiredBoosts) {
        const auto* name = Definitions::GetBoostNameDefinitions().At(boost->GetBoostReference());
        if (!name) continue;
        const auto kind = static_cast<unsigned>(name->GetBoostValue());
        // A subset gameplay database can omit the support query.
        if (kind >= m_supportFunctions.size()) continue;
        const auto& support = m_supportFunctions[kind];
        if (support.BehaviorTreeName.empty() && support.OperationNameHash == UINT32_MAX) continue;
        if (support.BoostTestFunction && support.BoostTestFunction(*boost, *m_player)) continue;
        const int hash = static_cast<int>(support.UniquenessHash);
        if (hash != -1 && std::ranges::find(m_managedBoosts, hash, &BoostManagement::BoostUniquenessHash)
                              != m_managedBoosts.end()) continue;

        GameModifierAnalysis trigger;
        trigger.TimeHorizon = 50;
        if (const int building = boost->GetBuildingReference(); building != -1)
            trigger.Building = BuildingTypes{m_player->GetCities()->production->GetBuildBuilding(building)};
        trigger.Unit1 = UnitTypes{m_player->GetUnits()->GetBuildUnit(boost->GetUnit1Reference())};
        trigger.Unit2 = UnitTypes{m_player->GetUnits()->GetBuildUnit(boost->GetUnit2Reference())};
        if (const int district = boost->GetDistrictReference(); district != -1)
            trigger.District = DistrictTypes{m_player->GetDistricts()->GetBuildDistrict(district)};
        trigger.Improvement = ImprovementTypes{boost->GetImprovementReference()};
        trigger.Technology = TechTypes{boost->GetBoostingTechReference()};
        int goal = boost->GetTechnologyReference();
        if (goal == -1) goal = boost->GetCivicReference();
        if (goal != -1) trigger.ExpectedBonusValue = valueFcn(goal).AsInt() >> 1;
        if (!support.BehaviorTreeName.empty()) {
            auto& trees = m_player->GetBehaviorTreeManager();
            const auto owner = goal < 0 ? String::Basic{"UNKNOWN"} : nameFcn(goal);
            if (auto* tree = trees.CreateOneUseBehaviorTree(support.BehaviorTreeName.c_str(), owner)) {
                tree->AddToAiControl(*m_player, Control::ControlPriority{2});
                if (kind == 12) trigger.BestImprovement = true;
                tree->AssignTrigger(trigger);
                m_managedBoosts.push_back({tree->GetControlId(), hash});
            }
        } else if (auto* operation = m_player->GetMilitaryAI().StartMilitaryOperation(
                       support.OperationNameHash, GameCore::PlotCoord::Default(), true)) {
            m_managedBoosts.push_back({operation->GetTreeControlId(), hash});
            if (auto* tree = m_player->GetBehaviorTreeManager().FindById(operation->GetTreeManagerId()))
                tree->AssignTrigger(trigger);
        }
        if (m_managedBoosts.size() >= m_allowedActiveBoosts) break;
    }
}

// Linux XP2 RVA 0x2043a50
BoostManager::~BoostManager() = default;

// XP2 pending 0x2043ab0
GameCore::AI::BoostManager & BoostManager::operator=(GameCore::AI::BoostManager &&) {
    /* XP2 assembly
    0x2043ab0: push   r14
    0x2043ab2: push   rbx
    0x2043ab3: push   rax
    0x2043ab4: mov    r14,rsi
    0x2043ab7: mov    rbx,rdi
    0x2043aba: mov    rax,QWORD PTR [r14]
    0x2043abd: mov    QWORD PTR [rbx],rax
    0x2043ac0: lea    rdi,[rbx+0x8]
    0x2043ac4: lea    rsi,[r14+0x8]
    0x2043ac8: call   1f38190 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2043acd: lea    rdi,[rbx+0x20]
    0x2043ad1: lea    rsi,[r14+0x20]
    0x2043ad5: call   1f97ce0 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2043ada: mov    eax,DWORD PTR [r14+0x38]
    0x2043ade: mov    DWORD PTR [rbx+0x38],eax
    0x2043ae1: mov    rax,rbx
    0x2043ae4: add    rsp,0x8
    0x2043ae8: pop    rbx
    0x2043ae9: pop    r14
    0x2043aeb: ret
    */
    xp2::unimplemented(0x2043ab0);
}

} // namespace GameCore::AI

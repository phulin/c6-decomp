#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/Components/Game.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <algorithm>
#include <ranges>
#include <stdexcept>

namespace Simulation::SecretSocieties {
namespace {

const Definition* find(const GameCore::Game::SecretSocietyManager& manager, Id type) {
    const auto& rows = manager.definitions;
    return Hash(type) < rows.size() && rows[type] ? &*rows[type] : nullptr;
}

bool contains(const std::vector<Id>& list, Id player) {
    return std::ranges::find(list, player) != list.end();
}

Id continent(const GameCore::Map::Improvement::Yields* rules, PlotCoord where) {
    if (!rules || !where.IsValid()) return -1;
    const auto* plot = rules->map.GetPlot(where);
    return plot ? rules->plots.at(plot->index).GetContinentType() : -1;
}

bool can_see(const GameCore::Game::DiplomaticRelations& relations, Id viewer, Id target) {
    const auto& player = relations.player(viewer);
    return player.HasMet(target, relations) && player.GetVisibilityOn(target) >= 3;
}

// Read the location for each eligible row. A discovery listener can move a
// unit or change a capital before the next definition gets its turn.
void attempt(GameCore::Game::SecretSocietyManager& manager, Id Definition::* chance, const Id& player, auto location) {
    for (Id type = 0; type < std::ssize(manager.definitions); ++type) {
        const auto& row = manager.definitions[type];
        if (!row) continue;
        const Id base = (*row).*chance;
        if (base > 0 && !manager.IsAware(player, type))
            manager.AttemptDiscoverSociety(player, type, location(), base);
    }
}

} // namespace

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2dcbe30
SecretSociety::SecretSociety() = default;

// Linux XP2 RVA 0x2dcbea0
SecretSociety::SecretSociety(Simulation::SecretSocieties::Id index) : type(index) {}

// Linux XP2 RVA 0x2dcbd00
const SecretSocietyManager* SecretSocietyManager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const SecretSocietyManager*>(game.GetComponentByIndex(game.society_index));
}

// Linux XP2 RVA 0x2dcbd20
SecretSocietyManager* SecretSocietyManager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<SecretSocietyManager*>(game.EditComponentByIndex(game.society_index));
}

// Linux XP2 RVA 0x2dcbd40
void SecretSocietyManager::RegisterComponent(Simulation::Components::Game& game, const char* name, Simulation::Components::Factory factory) {
    game.society_index = game.RegisterComponent(name, std::move(factory));
    game.society_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2dcbdc0
std::unique_ptr<SecretSocietyManager> SecretSocietyManager::CreateComponent() { return std::make_unique<SecretSocietyManager>(); }

// Linux XP2 RVA 0x2dcbfb0
SecretSocietyManager::SecretSocietyManager() : archive_id(GameCore::Player::ComponentID{-1, 0x59, 0}.GetBits()) {}

// Linux XP2 RVA 0x2dcc1b0
SecretSocietyManager::~SecretSocietyManager() {
    for (auto& release : handles_ | std::views::reverse)
        if (release) release();
}

// The component factory supplies parent. Logging stays outside the simulation.
// Linux XP2 RVA 0x2dcc260
void SecretSocietyManager::Initialize() {
    Reset();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2dcc280
void SecretSocietyManager::Reset() { societies.clear(); }

// Linux XP2 RVA 0x2dcc2a0
void SecretSocietyManager::SubscribeToSignals() {
    if (!GetParent() || !IsActive()) return;
    auto& game = EditParent()->GetSignals();
    std::size_t index = 0;
    auto listen = [&](auto& signal, auto method) {
        auto next = signal.Subscribe([this, method](auto... args) { (this->*method)(args...); });
        auto& handle = handles_.at(index++);
        if (handle) handle();
        handle = std::move(next);
    };
    listen(game.governor_appointed, &SecretSocietyManager::OnGovernorAppointed);
    listen(game.game_era_changed, &SecretSocietyManager::OnGameEraChanged);
    listen(game.find_wonder, &SecretSocietyManager::OnFindWonder);
    listen(game.improvement_destroyed_by_unit, &SecretSocietyManager::OnImprovementDestroyedByUnit);
    listen(game.gave_influence_token, &SecretSocietyManager::OnPlayerGaveInfluenceToken);
    listen(game.unit_trigger_goody_hut, &SecretSocietyManager::OnUnitTriggerGoodyHut);
    listen(game.diplomatic_visibility_changed, &SecretSocietyManager::OnDiplomaticVisibilityChanged);
}

// Linux XP2 RVA 0x2dcc720
void SecretSocietyManager::Uninitialize() {
    Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2dcc740
void SecretSocietyManager::UnsubscribeFromSignals() {
    for (auto& handle : handles_)
        if (auto release = std::exchange(handle, {})) release();
}

// Linux XP2 RVA 0x2dcc7a0
const Simulation::Initialization::Initializer* SecretSocietyManager::GetParent() const { return parent; }

// Linux XP2 RVA 0x2dcc7b0
Simulation::Initialization::Initializer* SecretSocietyManager::EditParent() { return parent; }

// Linux XP2 RVA 0x2dcd950
bool SecretSocietyManager::IsActive() const {
    return parent && parent->capability_manager && parent->capability_manager->HasCapability(Simulation::SecretSocieties::capability);
}

// Linux XP2 RVA 0x2dcc830
bool SecretSocietyManager::IsAllowedToUse(Simulation::SecretSocieties::Id player) const {
    if (!IsActive()) return false;
    const auto& capabilities = *parent->capability_manager;
    if (parent->config.IsAnyMultiplayer()) {
        if (!parent->IsHuman(player)) return true;
        const auto allowance = capabilities.GetAllowance(player, Simulation::SecretSocieties::capability);
        return allowance == 1 || allowance == 2;
    }
    return parent->GetLocalPlayer() == -1 || capabilities.GetAllowance(player, Simulation::SecretSocieties::capability) == 1;
}

// Linux XP2 RVA 0x2dcc8c0
const SecretSociety* SecretSocietyManager::GetSociety(Simulation::SecretSocieties::Id type) const {
    if (type == -1) return nullptr;
    const auto it = std::ranges::find(societies, type, &SecretSociety::type);
    return it == societies.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2dcca80
SecretSociety* SecretSocietyManager::EditSociety(Simulation::SecretSocieties::Id type) {
    if (type == -1) return nullptr;
    const auto it = std::ranges::find(societies, type, &SecretSociety::type);
    return it == societies.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2dccaf0
void SecretSocietyManager::CreateSociety(Simulation::SecretSocieties::Id type, Simulation::PlotCoord location) {
    if (GetSociety(type) || !GetParent()) return;
    SecretSociety row(type);
    row.turn = GetParent()->GetCurrentGameTurn();
    row.location = location;
    societies.push_back(std::move(row));
}

// Linux XP2 RVA 0x2dcc7c0
bool SecretSocietyManager::IsMember(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type) const {
    if (type == -1 || !IsAllowedToUse(player)) return false;
    const auto* row = GetSociety(type);
    return row && Simulation::SecretSocieties::contains(row->members, player);
}

// Linux XP2 RVA 0x2dcc920
Simulation::SecretSocieties::Id SecretSocietyManager::GetSocietyMembership(Simulation::SecretSocieties::Id player) const {
    for (const auto& row : societies)
        if (IsMember(player, row.type)) return row.type;
    return -1;
}

// Linux XP2 RVA 0x2dcc9a0
bool SecretSocietyManager::IsMemberOfAnySociety(Simulation::SecretSocieties::Id player) const { return GetSocietyMembership(player) != -1; }

// Linux XP2 RVA 0x2dcc9b0
bool SecretSocietyManager::IsAware(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type) const {
    const auto* row = GetSociety(type);
    return row && Simulation::SecretSocieties::contains(row->aware, player);
}

// Linux XP2 RVA 0x2dcca10
bool SecretSocietyManager::IsAwareOfAnySociety(Simulation::SecretSocieties::Id player) const {
    for (const auto& row : societies)
        if (IsAware(player, row.type)) return true;
    return false;
}

// Linux XP2 RVA 0x2dce2b0
Simulation::SecretSocieties::Id SecretSocietyManager::AreMembersOfSameSociety(Simulation::SecretSocieties::Id first, Simulation::SecretSocieties::Id second) const {
    for (const auto& row : societies) {
        const bool a = IsMember(first, row.type);
        const bool b = IsMember(second, row.type);
        if (a && b) return row.type;
    }
    return -1;
}

// Linux XP2 RVA 0x2dce350
bool SecretSocietyManager::IsKnownMemberOfDifferentSociety(Simulation::SecretSocieties::Id first, Simulation::SecretSocieties::Id second) const {
    if (!IsMemberOfAnySociety(first) || !IsMemberOfAnySociety(second)) return false;
    for (const auto& row : societies)
        if (!IsMember(first, row.type) && IsAware(first, row.type) && IsMember(second, row.type))
            return true;
    return false;
}

// Linux XP2 RVA 0x2dce430
Simulation::SecretSocieties::Id SecretSocietyManager::GetNumPlayersInSociety(Simulation::SecretSocieties::Id type) const {
    const auto* row = GetSociety(type);
    return row ? static_cast<Simulation::SecretSocieties::Id>(row->members.size()) : 0;
}

// Linux XP2 RVA 0x2dccb90
void SecretSocietyManager::AttemptDiscoverSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type, Simulation::PlotCoord location, Simulation::SecretSocieties::Id base_chance) {
    if (!parent || !parent->IsMajor(player) || type == -1 || !IsAllowedToUse(player)) return;
    Simulation::SecretSocieties::Id geography = 50, awareness = 50;
    const Simulation::SecretSocieties::Id here = Simulation::SecretSocieties::continent(plots, location);
    if (here != -1) {
        for (const auto& other : societies)
            if (other.type != type && Simulation::SecretSocieties::continent(plots, other.location) == here) geography -= 20;
        geography = std::clamp(geography, 10, 50);
    }
    if (const auto* row = GetSociety(type)) {
        const Simulation::SecretSocieties::Id aware = static_cast<Simulation::SecretSocieties::Id>(row->aware.size());
        const Simulation::SecretSocieties::Id majors = static_cast<Simulation::SecretSocieties::Id>(parent->GetWasEverAliveMajorsCount());
        if (majors > 0 && aware <= majors) {
            const Simulation::SecretSocieties::Id fraction_q8 = (aware * 256) / majors;
            awareness = std::clamp(((256 - fraction_q8) * 50) >> 8, 10, 50);
        }
    }
    const Simulation::SecretSocieties::Id base_q8 = static_cast<Simulation::SecretSocieties::Id>(Simulation::SecretSocieties::Hash(base_chance) << 8);
    const Simulation::SecretSocieties::Id scaled_q8 = static_cast<Simulation::SecretSocieties::Id>(std::int64_t{base_q8} * (geography + awareness) / 100);
    const Simulation::SecretSocieties::Id chance = std::clamp(scaled_q8 >> 8, 0, 100);
    if (EditParent()->GetRandNum(100) < chance) DiscoverSociety(player, type, location);
}

// Linux XP2 RVA 0x2dcd090
void SecretSocietyManager::DiscoverSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type, Simulation::PlotCoord location) {
    if (!parent || !parent->IsMajor(player) || type == -1 || !IsAllowedToUse(player)) return;
    const bool first = !IsAwareOfAnySociety(player);
    if (!GetSociety(type)) CreateSociety(type, location);
    auto* row = EditSociety(type);
    if (!row || IsAware(player, type)) return;
    row->aware.push_back(player);
    if (first) {
        auto* titles = governors.at(player);
        if (!titles) {
            if (auto* active = parent->GetPlayer(player)->active_upkeep()) titles = active->governors;
        }
        if (!titles) throw std::logic_error("society discovery requires player governors");
        titles->ChangeGovernorPoints(1);
    }
    if (report) report(0xeace7288, player, type);
    if (notify) notify({0xc9d2ed78, player, type, -1, first});
    EditParent()->GetSignals().society_discovered.Emit(player, type);
}

// Linux XP2 RVA 0x2dcd310
void SecretSocietyManager::JoinSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type) {
    if (!parent || !parent->IsMajor(player) || !IsAllowedToUse(player)) return;
    auto* row = EditSociety(type);
    if (!row || !Simulation::SecretSocieties::find(*this, type) || !IsAware(player, type) ||
        IsMember(player, type) || IsMemberOfAnySociety(player)) return;
    row->members.push_back(player);
    if (report) report(0x83d6ba74, player, type);
    if (notify) notify({0x5edb214e, player, type});
    EditParent()->GetSignals().society_joined.Emit(player, type);

    // A synchronous listener may have created another society and moved the vector.
    const auto* joined = GetSociety(type);
    if (!joined) return;
    const auto members = joined->members;
    for (Simulation::SecretSocieties::Id other : members) {
        if (other == player || !parent->turn_state(player).IsAlive() ||
            !parent->turn_state(other).IsAlive()) continue;
        if (!relations) throw std::logic_error("society membership requires player diplomacy");
        if (relations->player(player).HasMet(other, *relations) &&
            relations->player(other).HasMet(player, *relations) && notify)
            notify({0x918e668a, other, type, player});
    }
    for (Simulation::SecretSocieties::Id viewer : parent->GetWasEverAliveMajors()) {
        if (viewer == -1 || viewer == player || !parent->GetPlayer(viewer)) continue;
        if (!relations) throw std::logic_error("society observation requires player diplomacy");
        if (Simulation::SecretSocieties::can_see(*relations, viewer, player) && !IsAware(viewer, type))
            DiscoverSociety(viewer, type, Simulation::PlotCoord::Default());
    }
}

// Linux XP2 RVA 0x2dcd7f0
void SecretSocietyManager::LeaveSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type) {
    if (!parent || !parent->IsMajor(player)) return;
    auto* row = EditSociety(type);
    if (!row || !IsAware(player, type) || !IsMember(player, type)) return;
    // XP2 discards the end returned by eastl::remove (0x2dce910). The
    // compacted prefix overwrites earlier entries and the tail stays intact.
    auto out = row->members.begin();
    for (Simulation::SecretSocieties::Id id : row->members)
        if (id != player) *out++ = id;
    if (report) report(0x6de27f3d, player, type);
    EditParent()->GetSignals().society_left.Emit(player, type);
}

// Linux XP2 RVA 0x2dcd970
void SecretSocietyManager::OnGovernorAppointed(const GameCore::Governor::Instance* governor) {
    if (!governor) return;
    for (Simulation::SecretSocieties::Id type = 0; type < std::ssize(definitions); ++type) {
        const auto& row = definitions[type];
        if (row && row->governor != -1 && row->governor == governor->GetType())
            JoinSociety(governor->GetOwner(), type);
    }
}

// Linux XP2 RVA 0x2dcda30
void SecretSocietyManager::OnGameEraChanged(Simulation::SecretSocieties::Id, Simulation::SecretSocieties::Id next) {
    if (!rules) return;
    for (const auto& society : societies) {
        const auto* row = Simulation::SecretSocieties::find(*this, society.type);
        if (!row || row->governor == -1) continue;
        const auto* governor = rules->FindGovernor(static_cast<Simulation::SecretSocieties::Hash>(row->governor));
        if (!governor) continue;
        for (Simulation::SecretSocieties::Id promotion : governor->promotions) {
            const auto& conditions = rules->promotions.at(promotion).earliest_eras;
            // The promotion hash resolves to one condition via Find.
            if (conditions.empty() || conditions.front() == -1 || conditions.front() != next) continue;
            for (Simulation::SecretSocieties::Id player : society.members)
                if (notify) notify({0x04000066, player, society.type});
        }
    }
}

// Linux XP2 RVA 0x2dcdca0
void SecretSocietyManager::OnFindWonder(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id feature, Simulation::PlotCoord location) {
    if (parent && parent->IsMajor(player) && feature != -1)
        Simulation::SecretSocieties::attempt(*this, &Simulation::SecretSocieties::Definition::natural_wonder, player, [=] { return location; });
}

// Linux XP2 RVA 0x2dcdda0
void SecretSocietyManager::OnImprovementDestroyedByUnit(Simulation::SecretSocieties::Id improvement, const GameCore::Unit::Instance* unit) {
    if (!unit || !parent || !parent->IsMajor(unit->GetOwner())) return;
    auto& signals = parent->GetSignals();
    const auto camp = signals.build ? signals.build->GetBarbarianCampImprovement() : signals.camp;
    if (improvement == camp)
        Simulation::SecretSocieties::attempt(*this, &Simulation::SecretSocieties::Definition::camp, unit->owner, [=] { return unit->GetLocation(); });
}

// Linux XP2 RVA 0x2dcded0
void SecretSocietyManager::OnPlayerGaveInfluenceToken(Simulation::SecretSocieties::Id sender, Simulation::SecretSocieties::Id recipient, Simulation::SecretSocieties::Id delta, Simulation::SecretSocieties::Id, bool) {
    if (!parent || !parent->IsMajor(sender) || !parent->IsMinor(recipient) || delta <= 0) return;
    const auto* envoys = parent->GetSignals().envoys;
    if (!envoys) throw std::logic_error("society discovery requires recipient influence");
    if (envoys->GetTokensReceived(recipient, sender) != delta) return;
    const auto& capital = parent->GetPlayer(recipient)->capital;
    Simulation::SecretSocieties::attempt(*this, &Simulation::SecretSocieties::Definition::city_state, sender, [&] { return capital.value_or(Simulation::PlotCoord::Default()); });
}

// Linux XP2 RVA 0x2dce070
void SecretSocietyManager::OnUnitTriggerGoodyHut(const GameCore::Unit::Instance* unit, Simulation::SecretSocieties::Id hut) {
    if (unit && parent && parent->IsMajor(unit->GetOwner()) && hut != -1)
        Simulation::SecretSocieties::attempt(*this, &Simulation::SecretSocieties::Definition::village, unit->owner, [=] { return unit->GetLocation(); });
}

// Linux XP2 RVA 0x2dce190
void SecretSocietyManager::OnDiplomaticVisibilityChanged(const GameCore::Player::Instance* viewer,
                                          const GameCore::Player::Instance* target) {
    if (!viewer || !target) return;
    if (!relations) throw std::logic_error("society visibility requires player diplomacy");
    const Simulation::SecretSocieties::Id player = viewer->GetID(), other = target->GetID();
    if (!Simulation::SecretSocieties::can_see(*relations, player, other)) return;
    for (Simulation::SecretSocieties::Id type = 0; type < std::ssize(definitions); ++type)
        if (definitions[type] && !IsAware(player, type) && IsMember(other, type))
            DiscoverSociety(player, type, Simulation::PlotCoord::Default());
}

// XP2 pending 0x2dcbf10
AutoVariableString SecretSociety::toString() const {
    /* XP2 assembly
    0x2dcbf10: push   r14
    0x2dcbf12: push   rbx
    0x2dcbf13: push   rax
    0x2dcbf14: mov    rbx,rsi
    0x2dcbf17: mov    r14,rdi
    0x2dcbf1a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dcbf1f: mov    esi,0x200
    0x2dcbf24: mov    rdi,r14
    0x2dcbf27: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dcbf2c: mov    edx,DWORD PTR [rbx]
    0x2dcbf2e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2dcbf31: mov    r8d,DWORD PTR [rbx+0x8]
    0x2dcbf35: mov    r9d,DWORD PTR [rbx+0xc]
    0x2dcbf39: mov    eax,DWORD PTR [rbx+0x10]
    0x2dcbf3c: mov    DWORD PTR [rsp],eax
    0x2dcbf3f: lea    rsi,[rip+0x1cf236]        # 2f9b17c <typeinfo name for GameCore::Game::SecretSocietyManager+0x7c>
    0x2dcbf46: xor    eax,eax
    0x2dcbf48: mov    rdi,r14
    0x2dcbf4b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dcbf50: lea    rsi,[rip+0x1cf274]        # 2f9b1cb <typeinfo name for GameCore::Game::SecretSocietyManager+0xcb>
    0x2dcbf57: mov    rdi,r14
    0x2dcbf5a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2dcbf5f: lea    rsi,[rbx+0x18]
    0x2dcbf63: mov    rdi,r14
    0x2dcbf66: call   1e400e0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::PlayerTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dcbf6b: lea    rsi,[rip+0x1cf26f]        # 2f9b1e1 <typeinfo name for GameCore::Game::SecretSocietyManager+0xe1>
    0x2dcbf72: mov    rdi,r14
    0x2dcbf75: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2dcbf7a: add    rbx,0x38
    0x2dcbf7e: mov    rdi,r14
    0x2dcbf81: mov    rsi,rbx
    0x2dcbf84: call   1e400e0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::PlayerTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dcbf89: mov    rax,r14
    0x2dcbf8c: add    rsp,0x8
    0x2dcbf90: pop    rbx
    0x2dcbf91: pop    r14
    0x2dcbf93: ret
    0x2dcbf94: mov    rbx,rax
    0x2dcbf97: mov    rdi,r14
    0x2dcbf9a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dcbf9f: mov    rdi,rbx
    0x2dcbfa2: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dcbf10);
}

// XP2 pending 0x2dce850
void SecretSociety::Destruct() {
    /* XP2 assembly
    0x2dce850: push   rbx
    0x2dce851: mov    rbx,rdi
    0x2dce854: lea    rdi,[rbx+0x38]
    0x2dce858: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x2dce85d: add    rbx,0x18
    0x2dce861: mov    rdi,rbx
    0x2dce864: pop    rbx
    0x2dce865: jmp    1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2dce850);
}

// XP2 pending 0x2dcf2c0
void SecretSociety::Construct(GameCore::Game::SecretSociety &&) {
    /* XP2 assembly
    0x2dcf2c0: push   r15
    0x2dcf2c2: push   r14
    0x2dcf2c4: push   rbx
    0x2dcf2c5: mov    r15,rsi
    0x2dcf2c8: mov    rbx,rdi
    0x2dcf2cb: mov    eax,DWORD PTR [r15+0x8]
    0x2dcf2cf: mov    DWORD PTR [rbx+0x8],eax
    0x2dcf2d2: mov    rax,QWORD PTR [r15]
    0x2dcf2d5: mov    QWORD PTR [rbx],rax
    0x2dcf2d8: lea    rdi,[rbx+0xc]
    0x2dcf2dc: lea    rsi,[r15+0xc]
    0x2dcf2e0: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2dcf2e5: lea    r14,[rbx+0x18]
    0x2dcf2e9: lea    rsi,[r15+0x18]
    0x2dcf2ed: mov    rdi,r14
    0x2dcf2f0: call   1e2b270 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector(eastl::vector<GameCore::PlayerTypes, eastl::allocator>&&)@plt>
    0x2dcf2f5: add    rbx,0x38
    0x2dcf2f9: add    r15,0x38
    0x2dcf2fd: mov    rdi,rbx
    0x2dcf300: mov    rsi,r15
    0x2dcf303: call   1e2b270 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector(eastl::vector<GameCore::PlayerTypes, eastl::allocator>&&)@plt>
    0x2dcf308: pop    rbx
    0x2dcf309: pop    r14
    0x2dcf30b: pop    r15
    0x2dcf30d: ret
    0x2dcf30e: mov    rbx,rax
    0x2dcf311: mov    rdi,r14
    0x2dcf314: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x2dcf319: mov    rdi,rbx
    0x2dcf31c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dcf2c0);
}

// XP2 pending 0x2dcf4b0
GameCore::Game::SecretSociety & SecretSociety::Assign(GameCore::Game::SecretSociety &&) {
    /* XP2 assembly
    0x2dcf4b0: push   r14
    0x2dcf4b2: push   rbx
    0x2dcf4b3: push   rax
    0x2dcf4b4: mov    rbx,rsi
    0x2dcf4b7: mov    r14,rdi
    0x2dcf4ba: mov    eax,DWORD PTR [rbx+0x8]
    0x2dcf4bd: mov    DWORD PTR [r14+0x8],eax
    0x2dcf4c1: mov    rax,QWORD PTR [rbx]
    0x2dcf4c4: mov    QWORD PTR [r14],rax
    0x2dcf4c7: mov    rax,QWORD PTR [rbx+0xc]
    0x2dcf4cb: mov    QWORD PTR [r14+0xc],rax
    0x2dcf4cf: lea    rdi,[r14+0x18]
    0x2dcf4d3: lea    rsi,[rbx+0x18]
    0x2dcf4d7: call   1f7d0a0 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::operator=(eastl::vector<GameCore::PlayerTypes, eastl::allocator>&&)@plt>
    0x2dcf4dc: lea    rdi,[r14+0x38]
    0x2dcf4e0: add    rbx,0x38
    0x2dcf4e4: mov    rsi,rbx
    0x2dcf4e7: call   1f7d0a0 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::operator=(eastl::vector<GameCore::PlayerTypes, eastl::allocator>&&)@plt>
    0x2dcf4ec: mov    rax,r14
    0x2dcf4ef: add    rsp,0x8
    0x2dcf4f3: pop    rbx
    0x2dcf4f4: pop    r14
    0x2dcf4f6: ret
    */
    ::xp2::unimplemented(0x2dcf4b0);
}

// XP2 pending 0x2dd0610
void SecretSociety::Construct(const GameCore::Game::SecretSociety &) {
    /* XP2 assembly
    0x2dd0610: push   r15
    0x2dd0612: push   r14
    0x2dd0614: push   rbx
    0x2dd0615: mov    r15,rsi
    0x2dd0618: mov    rbx,rdi
    0x2dd061b: mov    eax,DWORD PTR [r15+0x8]
    0x2dd061f: mov    DWORD PTR [rbx+0x8],eax
    0x2dd0622: mov    rax,QWORD PTR [r15]
    0x2dd0625: mov    QWORD PTR [rbx],rax
    0x2dd0628: lea    rdi,[rbx+0xc]
    0x2dd062c: lea    rsi,[r15+0xc]
    0x2dd0630: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2dd0635: lea    r14,[rbx+0x18]
    0x2dd0639: lea    rsi,[r15+0x18]
    0x2dd063d: mov    rdi,r14
    0x2dd0640: call   1e29340 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector(eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dd0645: add    rbx,0x38
    0x2dd0649: add    r15,0x38
    0x2dd064d: mov    rdi,rbx
    0x2dd0650: mov    rsi,r15
    0x2dd0653: call   1e29340 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector(eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dd0658: pop    rbx
    0x2dd0659: pop    r14
    0x2dd065b: pop    r15
    0x2dd065d: ret
    0x2dd065e: mov    rbx,rax
    0x2dd0661: mov    rdi,r14
    0x2dd0664: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x2dd0669: mov    rdi,rbx
    0x2dd066c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd0610);
}

// XP2 pending 0x2dd0940
GameCore::Game::SecretSociety & SecretSociety::Assign(const GameCore::Game::SecretSociety &) {
    /* XP2 assembly
    0x2dd0940: push   r14
    0x2dd0942: push   rbx
    0x2dd0943: push   rax
    0x2dd0944: mov    rbx,rsi
    0x2dd0947: mov    r14,rdi
    0x2dd094a: mov    eax,DWORD PTR [rbx+0x10]
    0x2dd094d: mov    DWORD PTR [r14+0x10],eax
    0x2dd0951: movups xmm0,XMMWORD PTR [rbx]
    0x2dd0954: movups XMMWORD PTR [r14],xmm0
    0x2dd0958: lea    rdi,[r14+0x18]
    0x2dd095c: lea    rsi,[rbx+0x18]
    0x2dd0960: call   1f114d0 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::operator=(eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dd0965: lea    rdi,[r14+0x38]
    0x2dd0969: add    rbx,0x38
    0x2dd096d: mov    rsi,rbx
    0x2dd0970: call   1f114d0 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::operator=(eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&)@plt>
    0x2dd0975: mov    rax,r14
    0x2dd0978: add    rsp,0x8
    0x2dd097c: pop    rbx
    0x2dd097d: pop    r14
    0x2dd097f: ret
    */
    ::xp2::unimplemented(0x2dd0940);
}

// XP2 pending 0x2dcc240
void SecretSocietyManager::Destruct() {
    /* XP2 assembly
    0x2dcc240: push   rbx
    0x2dcc241: mov    rbx,rdi
    0x2dcc244: call   1f6cf90 <GameCore::Game::SecretSocietyManager::~SecretSocietyManager()@plt>
    0x2dcc249: mov    rdi,rbx
    0x2dcc24c: pop    rbx
    0x2dcc24d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dcc240);
}

// XP2 pending 0x2dcc690
void SecretSocietyManager::InitializeLogging() {
    /* XP2 assembly
    0x2dcc690: push   r15
    0x2dcc692: push   r14
    0x2dcc694: push   rbx
    0x2dcc695: sub    rsp,0x10
    0x2dcc699: lea    rsi,[rip+0x1cecf0]        # 2f9b390 <typeinfo name for GameCore::Game::SecretSocietyManager+0x290>
    0x2dcc6a0: lea    r14,[rsp+0x8]
    0x2dcc6a5: mov    rdi,r14
    0x2dcc6a8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2dcc6ad: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dcc6b2: mov    rbx,rax
    0x2dcc6b5: mov    rax,QWORD PTR [rbx]
    0x2dcc6b8: mov    r15,QWORD PTR [rax+0x40]
    0x2dcc6bc: mov    rdi,r14
    0x2dcc6bf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dcc6c4: lea    rdx,[rip+0x1cece1]        # 2f9b3ac <typeinfo name for GameCore::Game::SecretSocietyManager+0x2ac>
    0x2dcc6cb: mov    esi,0x92bed9bc
    0x2dcc6d0: xor    ecx,ecx
    0x2dcc6d2: mov    rdi,rbx
    0x2dcc6d5: mov    r8,rax
    0x2dcc6d8: call   r15
    0x2dcc6db: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dcc6e0: mov    rcx,QWORD PTR [rax]
    0x2dcc6e3: mov    esi,0x92bed9bc
    0x2dcc6e8: mov    edx,0x1
    0x2dcc6ed: mov    rdi,rax
    0x2dcc6f0: call   QWORD PTR [rcx+0x28]
    0x2dcc6f3: lea    rdi,[rsp+0x8]
    0x2dcc6f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dcc6fd: add    rsp,0x10
    0x2dcc701: pop    rbx
    0x2dcc702: pop    r14
    0x2dcc704: pop    r15
    0x2dcc706: ret
    0x2dcc707: mov    rbx,rax
    0x2dcc70a: lea    rdi,[rsp+0x8]
    0x2dcc70f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dcc714: mov    rdi,rbx
    0x2dcc717: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dcc690);
}

// XP2 pending 0x2dccf70
void SecretSocietyManager::LogEvent(GameCore::SecretSocietyTypes eSociety, String::Basic sEvent) {
    /* XP2 assembly
    0x2dccf70: push   rbp
    0x2dccf71: push   r15
    0x2dccf73: push   r14
    0x2dccf75: push   r12
    0x2dccf77: push   rbx
    0x2dccf78: sub    rsp,0x10
    0x2dccf7c: mov    r14,rdx
    0x2dccf7f: mov    ebp,esi
    0x2dccf81: mov    r15,rdi
    0x2dccf84: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dccf89: mov    rcx,QWORD PTR [rax]
    0x2dccf8c: mov    esi,0x92bed9bc
    0x2dccf91: mov    rdi,rax
    0x2dccf94: call   QWORD PTR [rcx+0x48]
    0x2dccf97: mov    rbx,rax
    0x2dccf9a: test   rbx,rbx
    0x2dccf9d: je     2dcd060
    0x2dccfa3: mov    rax,QWORD PTR [rbx]
    0x2dccfa6: mov    rdi,rbx
    0x2dccfa9: call   QWORD PTR [rax+0x38]
    0x2dccfac: test   al,al
    0x2dccfae: je     2dcd060
    0x2dccfb4: mov    rdi,r15
    0x2dccfb7: call   1eaf790 <GameCore::Game::SecretSocietyManager::GetParent() const@plt>
    0x2dccfbc: test   rax,rax
    0x2dccfbf: je     2dcd060
    0x2dccfc5: call   1e87d90 <GameCore::Definitions::GetSecretSocietyDefinitions()@plt>
    0x2dccfca: mov    rdi,rax
    0x2dccfcd: mov    esi,ebp
    0x2dccfcf: call   1f076a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::Find(unsigned int) const@plt>
    0x2dccfd4: test   rax,rax
    0x2dccfd7: je     2dccfe6
    0x2dccfd9: mov    rdi,rax
    0x2dccfdc: call   1f70190 <GameCore::Definition::SecretSociety::GetName() const@plt>
    0x2dccfe1: mov    r12,rax
    0x2dccfe4: jmp    2dccfed
    0x2dccfe6: lea    r12,[rip+0x1b380f]        # 2f807fc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3c>
    0x2dccfed: mov    rdi,r15
    0x2dccff0: call   1eaf790 <GameCore::Game::SecretSocietyManager::GetParent() const@plt>
    0x2dccff5: mov    rdi,rax
    0x2dccff8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2dccffd: mov    r15d,eax
    0x2dcd000: lea    rsi,[rip+0x2fd4b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2dcd007: lea    rdi,[rsp+0x8]
    0x2dcd00c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2dcd011: mov    rdi,r14
    0x2dcd014: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dcd019: mov    rbp,rax
    0x2dcd01c: lea    rsi,[rip+0x1905d8]        # 2f5d5fb <Serialization::CurrentVersion+0xff>
    0x2dcd023: lea    rdi,[rsp+0x8]
    0x2dcd028: xor    eax,eax
    0x2dcd02a: mov    edx,r15d
    0x2dcd02d: mov    rcx,r12
    0x2dcd030: mov    r8,rbp
    0x2dcd033: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2dcd038: mov    rax,QWORD PTR [rbx]
    0x2dcd03b: mov    rbp,QWORD PTR [rax+0x10]
    0x2dcd03f: lea    rdi,[rsp+0x8]
    0x2dcd044: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dcd049: mov    rcx,rax
    0x2dcd04c: xor    eax,eax
    0x2dcd04e: mov    rdi,rbx
    0x2dcd051: mov    rsi,rcx
    0x2dcd054: call   rbp
    0x2dcd056: lea    rdi,[rsp+0x8]
    0x2dcd05b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dcd060: add    rsp,0x10
    0x2dcd064: pop    rbx
    0x2dcd065: pop    r12
    0x2dcd067: pop    r14
    0x2dcd069: pop    r15
    0x2dcd06b: pop    rbp
    0x2dcd06c: ret
    0x2dcd06d: mov    rbx,rax
    0x2dcd070: lea    rdi,[rsp+0x8]
    0x2dcd075: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dcd07a: mov    rdi,rbx
    0x2dcd07d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dccf70);
}

} // namespace GameCore::Game

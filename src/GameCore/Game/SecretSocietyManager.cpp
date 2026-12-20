#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/SavedText.hpp"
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

bool contains(const eastl::vector<GameCore::PlayerTypes>& list, Id player) {
    return std::ranges::find(list, GameCore::PlayerTypes(player)) != list.end();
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

static bool active_society_game(const Simulation::Initialization::Initializer* session) {
    const auto* context = Context::Globals::GetContext();
    return context && &context->GetStream().game == session;
}

// Linux XP2 RVA 0x2dcbe30
SecretSociety::SecretSociety() = default;

// Linux XP2 RVA 0x2dcbea0
SecretSociety::SecretSociety(SecretSocietyTypes index) : type(index) {}

// Linux XP2 RVA 0x2dce850
SecretSociety::~SecretSociety() = default;

// Linux XP2 RVA 0x2dcf2c0
SecretSociety::SecretSociety(SecretSociety&&) = default;

// Linux XP2 RVA 0x2dcf4b0
SecretSociety& SecretSociety::operator=(SecretSociety&&) = default;

// Linux XP2 RVA 0x2dd0610
SecretSociety::SecretSociety(const SecretSociety&) = default;

// Linux XP2 RVA 0x2dd0940
SecretSociety& SecretSociety::operator=(const SecretSociety&) = default;

// Linux XP2 RVA 0x2dcbd00
const SecretSocietyManager* SecretSocietyManager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const SecretSocietyManager*>(game.GetComponentByIndex(game.society_index));
}

// Linux XP2 RVA 0x2dcbd20
SecretSocietyManager* SecretSocietyManager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<SecretSocietyManager*>(game.EditComponentByIndex(game.society_index));
}

// Linux XP2 RVA 0x2dcbd40
void SecretSocietyManager::RegisterComponent(Simulation::Components::Game& game, const char* name, GameCore::Game::CreateComponentFunc factory) {
    game.society_index = game.RegisterComponent(name, std::move(factory));
    game.society_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2dcbdc0
std::unique_ptr<SecretSocietyManager> SecretSocietyManager::CreateComponent() { return std::make_unique<SecretSocietyManager>(); }

// Linux XP2 RVA 0x2dcbfb0
SecretSocietyManager::SecretSocietyManager() : archive_id(GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_SECRETSOCIETIESMANAGER}.GetBits()) {}

// Linux XP2 RVA 0x2dcc1b0
// Linux XP2 RVA 0x2dcc240
SecretSocietyManager::~SecretSocietyManager() {
    for (auto& release : handles_ | std::views::reverse)
        if (release) release();
}

// Linux XP2 RVA 0x2dcc260
void SecretSocietyManager::Initialize(GameCore::Game::IInstance* owner) {
    parent = owner;
    if (auto* registry = static_cast<Simulation::Components::Game*>(owner); registry && registry->state) {
        session = &registry->state->game;
        relations = DiplomaticRelations::Get(*registry);
    }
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
const Simulation::Initialization::Initializer* SecretSocietyManager::GetParent() const { return session; }

// Linux XP2 RVA 0x2dcc7b0
Simulation::Initialization::Initializer* SecretSocietyManager::EditParent() { return session; }

// Linux XP2 RVA 0x2dcd950
bool SecretSocietyManager::IsActive() const {
    return session && session->capability_manager && session->capability_manager->HasCapability(Simulation::SecretSocieties::capability);
}

// Linux XP2 RVA 0x2dcc830
bool SecretSocietyManager::IsAllowedToUse(Simulation::SecretSocieties::Id player) const {
    if (!IsActive()) return false;
    const auto& capabilities = *session->capability_manager;
    if (session->config.IsAnyMultiplayer()) {
        if (!session->IsHuman(player)) return true;
        const auto allowance = capabilities.GetAllowance(player, Simulation::SecretSocieties::capability);
        return allowance == 1 || allowance == 2;
    }
    return session->GetLocalPlayer() == -1 || capabilities.GetAllowance(player, Simulation::SecretSocieties::capability) == 1;
}

// Linux XP2 RVA 0x2dcc8c0
const SecretSociety* SecretSocietyManager::GetSociety(Simulation::SecretSocieties::Id type) const {
    if (type == -1) return nullptr;
    const auto it = std::ranges::find(societies, SecretSocietyTypes(type), &SecretSociety::type);
    return it == societies.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2dcca80
SecretSociety* SecretSocietyManager::EditSociety(Simulation::SecretSocieties::Id type) {
    if (type == -1) return nullptr;
    const auto it = std::ranges::find(societies, SecretSocietyTypes(type), &SecretSociety::type);
    return it == societies.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2dccaf0
void SecretSocietyManager::CreateSociety(Simulation::SecretSocieties::Id type, Simulation::PlotCoord location) {
    if (GetSociety(type) || !GetParent()) return;
    SecretSociety row{SecretSocietyTypes(type)};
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
        if (IsMember(player, int(row.type))) return int(row.type);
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
        if (IsAware(player, int(row.type))) return true;
    return false;
}

// Linux XP2 RVA 0x2dce2b0
Simulation::SecretSocieties::Id SecretSocietyManager::AreMembersOfSameSociety(Simulation::SecretSocieties::Id first, Simulation::SecretSocieties::Id second) const {
    for (const auto& row : societies) {
        const bool a = IsMember(first, int(row.type));
        const bool b = IsMember(second, int(row.type));
        if (a && b) return int(row.type);
    }
    return -1;
}

// Linux XP2 RVA 0x2dce350
bool SecretSocietyManager::IsKnownMemberOfDifferentSociety(Simulation::SecretSocieties::Id first, Simulation::SecretSocieties::Id second) const {
    if (!IsMemberOfAnySociety(first) || !IsMemberOfAnySociety(second)) return false;
    for (const auto& row : societies)
        if (!IsMember(first, int(row.type)) && IsAware(first, int(row.type)) && IsMember(second, int(row.type)))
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
    if (!session || !session->IsMajor(player) || type == -1 || !IsAllowedToUse(player)) return;
    Simulation::SecretSocieties::Id geography = 50, awareness = 50;
    const Simulation::SecretSocieties::Id here = Simulation::SecretSocieties::continent(plots, location);
    if (here != -1) {
        for (const auto& other : societies)
            if (other.type != SecretSocietyTypes(type) && Simulation::SecretSocieties::continent(plots, other.location) == here) geography -= 20;
        geography = std::clamp(geography, 10, 50);
    }
    if (const auto* row = GetSociety(type)) {
        const Simulation::SecretSocieties::Id aware = static_cast<Simulation::SecretSocieties::Id>(row->aware.size());
        const Simulation::SecretSocieties::Id majors = static_cast<Simulation::SecretSocieties::Id>(session->GetWasEverAliveMajorsCount());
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
    if (!session || !session->IsMajor(player) || type == -1 || !IsAllowedToUse(player)) return;
    const bool first = !IsAwareOfAnySociety(player);
    if (!GetSociety(type)) CreateSociety(type, location);
    auto* row = EditSociety(type);
    if (!row || IsAware(player, type)) return;
    row->aware.push_back(PlayerTypes(player));
    if (first) {
        auto* titles = governors.at(player);
        if (!titles) {
            if (auto* active = session->GetPlayer(player)->active_upkeep()) titles = active->governors;
        }
        if (!titles) throw std::logic_error("society discovery requires player governors");
        titles->ChangeGovernorPoints(1);
    }
    Reporting::Event::Send({0xeace7288}, player, type);
    if (report) report(0xeace7288, player, type);
    if (active_society_game(session))
        Reporting::Notification::Send(PlayerTypes(player), {0xc9d2ed78}, {0xd6fcf3e4, player}, {0xa1fbc372, type},
                                     {0x38f292c8, first});
    if (notify) notify({0xc9d2ed78, player, type, -1, first});
    EditParent()->GetSignals().society_discovered.Emit(player, type);
}

// Linux XP2 RVA 0x2dcd310
void SecretSocietyManager::JoinSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type) {
    if (!session || !session->IsMajor(player) || !IsAllowedToUse(player)) return;
    auto* row = EditSociety(type);
    if (!row || !Simulation::SecretSocieties::find(*this, type) || !IsAware(player, type) ||
        IsMember(player, type) || IsMemberOfAnySociety(player)) return;
    row->members.push_back(PlayerTypes(player));
    Reporting::Event::Send({0x83d6ba74}, player, type);
    if (report) report(0x83d6ba74, player, type);
    if (active_society_game(session))
        Reporting::Notification::Send(PlayerTypes(player), {0x5edb214e}, {0xd6fcf3e4, player}, {0xa1fbc372, type});
    if (notify) notify({0x5edb214e, player, type});
    EditParent()->GetSignals().society_joined.Emit(player, type);

    // A synchronous listener may have created another society and moved the vector.
    const auto* joined = GetSociety(type);
    if (!joined) return;
    const auto members = joined->members;
    for (PlayerTypes member : members) {
        const int other = int(member);
        if (other == player || !session->turn_state(player).IsAlive() ||
            !session->turn_state(other).IsAlive()) continue;
        if (!relations) throw std::logic_error("society membership requires player diplomacy");
        if (!relations->player(player).HasMet(other, *relations) ||
            !relations->player(other).HasMet(player, *relations)) continue;
        if (active_society_game(session)) {
            const auto name = session->config.GetPlayerConfiguration(player).GetPlayerName(session->config);
            const std::vector<Simulation::SavedText::Argument> args{
                {Simulation::SavedText{std::string(name), {}}}, {Simulation::SavedText{definitions.at(type)->name, {}}}};
            Reporting::Notification::Send(member, {0x918e668a}, PlotCoord::Default(),
                {"LOC_NOTIFICATION_SECRETSOCIETY_LEADER_JOINED_MESSAGE", args},
                {"LOC_NOTIFICATION_SECRETSOCIETY_LEADER_JOINED_SUMMARY", args});
        }
        if (notify) notify({0x918e668a, other, type, player});
    }
    for (Simulation::SecretSocieties::Id viewer : session->GetWasEverAliveMajors()) {
        if (viewer == -1 || viewer == player || !session->GetPlayer(viewer)) continue;
        if (!relations) throw std::logic_error("society observation requires player diplomacy");
        if (Simulation::SecretSocieties::can_see(*relations, viewer, player) && !IsAware(viewer, type))
            DiscoverSociety(viewer, type, Simulation::PlotCoord::Default());
    }
}

// Linux XP2 RVA 0x2dcd7f0
void SecretSocietyManager::LeaveSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type) {
    if (!session || !session->IsMajor(player)) return;
    auto* row = EditSociety(type);
    if (!row || !IsAware(player, type) || !IsMember(player, type)) return;
    // XP2 discards the end returned by eastl::remove (0x2dce910). The
    // compacted prefix overwrites earlier entries and the tail stays intact.
    auto out = row->members.begin();
    for (PlayerTypes id : row->members)
        if (id != PlayerTypes(player)) *out++ = id;
    Reporting::Event::Send({0x6de27f3d}, player, type);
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
        const auto* row = Simulation::SecretSocieties::find(*this, int(society.type));
        if (!row || row->governor == -1) continue;
        const auto* governor = rules->FindGovernor(static_cast<Simulation::SecretSocieties::Hash>(row->governor));
        if (!governor) continue;
        for (Simulation::SecretSocieties::Id promotion : governor->promotions) {
            const auto& conditions = rules->promotions.at(promotion).earliest_eras;
            // The promotion hash resolves to one condition via Find.
            if (conditions.empty() || conditions.front() == -1 || conditions.front() != next) continue;
            for (PlayerTypes player : society.members) {
                if (active_society_game(session))
                    Reporting::Notification::Send(player, {0x04000066}, PlotCoord::Default(),
                        {"LOC_NOTIFICATION_SECRETSOCIETY_LEVEL_UP_MESSAGE", {}},
                        {"LOC_NOTIFICATION_SECRETSOCIETY_LEVEL_UP_SUMMARY", {{Simulation::SavedText{row->name, {}}}}});
                if (notify) notify({0x04000066, int(player), int(society.type)});
            }
        }
    }
}

// Linux XP2 RVA 0x2dcdca0
void SecretSocietyManager::OnFindWonder(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id feature, Simulation::PlotCoord location) {
    if (session && session->IsMajor(player) && feature != -1)
        Simulation::SecretSocieties::attempt(*this, &Simulation::SecretSocieties::Definition::natural_wonder, player, [=] { return location; });
}

// Linux XP2 RVA 0x2dcdda0
void SecretSocietyManager::OnImprovementDestroyedByUnit(Simulation::SecretSocieties::Id improvement, const GameCore::Unit::Instance* unit) {
    if (!unit || !session || !session->IsMajor(unit->GetOwner())) return;
    auto& signals = session->GetSignals();
    const auto camp = signals.build ? signals.build->GetBarbarianCampImprovement() : signals.camp;
    if (improvement == camp)
        Simulation::SecretSocieties::attempt(*this, &Simulation::SecretSocieties::Definition::camp, unit->owner, [=] { return unit->GetLocation(); });
}

// Linux XP2 RVA 0x2dcded0
void SecretSocietyManager::OnPlayerGaveInfluenceToken(Simulation::SecretSocieties::Id sender, Simulation::SecretSocieties::Id recipient, Simulation::SecretSocieties::Id delta, Simulation::SecretSocieties::Id, bool) {
    if (!session || !session->IsMajor(sender) || !session->IsMinor(recipient) || delta <= 0) return;
    const auto* envoys = session->GetSignals().envoys;
    if (!envoys) throw std::logic_error("society discovery requires recipient influence");
    if (envoys->GetTokensReceived(recipient, sender) != delta) return;
    const auto& capital = session->GetPlayer(recipient)->capital;
    Simulation::SecretSocieties::attempt(*this, &Simulation::SecretSocieties::Definition::city_state, sender, [&] { return capital.value_or(Simulation::PlotCoord::Default()); });
}

// Linux XP2 RVA 0x2dce070
void SecretSocietyManager::OnUnitTriggerGoodyHut(const GameCore::Unit::Instance* unit, Simulation::SecretSocieties::Id hut) {
    if (unit && session && session->IsMajor(unit->GetOwner()) && hut != -1)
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

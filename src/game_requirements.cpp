#include "c6/requirements/game_effects_requirements_player_era_at_least.hpp"
#include "c6/game_requirements.hpp"

#include "c6/eras.hpp"
#include "c6/modifier_arguments.hpp"

#include <bit>
#include "c6/requirement_system.hpp"
#include "c6/starting_grants.hpp"

#include <cstring>

namespace c6::requirements {

GameArguments GameConditions::Arguments(const Parameters& p) const {
    return arguments ? arguments(p) : GameArguments{};
}

std::optional<std::int32_t> GameConditions::Chronology(std::int32_t era) const {
    const auto& rows = eras.people.eras;
    if (era < 0 || std::size_t(era) >= rows.size()) return {};
    return rows[era].chronology;
}

bool GameConditions::HasTrait(std::int32_t player, const std::string& trait, bool stop_on_match) const {
    const auto* row = plots.players.GetValidPlayer(player);
    if (!row) return false;
    const auto it = trait_indices.find(initialization::MakeHash(trait.c_str()));
    if (it == trait_indices.end()) return false;
    const auto contains = [&](const auto& entries) {
        return entries && std::ranges::find(*entries, it->second) != entries->end();
    };
    const bool civilization = contains(row->civilization_traits);
    if (civilization && stop_on_match) return true;
    return contains(row->leader_traits) || civilization;
}

// Linux XP2 RVA 0x237a100
bool GameEraAtLeast::OnInitialize(const Parameters& p) {
    m_eraDefIndex = data_->Arguments(p).era;
    if (m_eraDefIndex == -1) return false;
    if (auto chronology = data_->Chronology(m_eraDefIndex)) m_minGameEraChronIndex = *chronology;
    if (m_OnPlayerChangeEraEventHandle) m_OnPlayerChangeEraEventHandle();
    m_OnPlayerChangeEraEventHandle = data_->player_era_changed.Subscribe(
        [this](auto player, auto previous, auto next) { OnPlayerChangeEra(player, previous, next); });
    return true;
}

// Linux XP2 RVA 0x237a050
bool GameEraAtLeast::IsEraReached() const {
    const auto* world = data_->players.game ? data_->players.game(GetSubject()) : nullptr;
    if (!world) return false;
    for (auto id : world->game.GetAliveMajors()) {
        const auto* player = world->game.GetPlayer(id);
        if (!player) continue;
        auto index = data_->Chronology(player->GetEra());
        if (index && *index >= m_minGameEraChronIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x237a2c0
State GameEraAtLeast::Test() {
    return IsEraReached() ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x237a2d0
void GameEraAtLeast::OnPlayerChangeEra(std::int32_t, std::int32_t, std::int32_t next) {
    const auto index = data_->Chronology(next);
    if (index && *index >= m_minGameEraChronIndex) Invalidate();
}

// Linux XP2 RVA 0x237a500
bool GameTurnAtLeast::OnInitialize(const Parameters& p) {
    modifiers::ArgumentProcessor args(p.definition->GetArguments(), {});
    m_MinGameTurn = args.GetNumericValue("MinGameTurn", 0) >> 8;
    m_AdjustForGameSpeed = args.GetBooleanValue("AdjustForGameSpeed", false);
    if (m_AdjustForGameSpeed)
        m_MinGameTurn = data_->eras.rules.speed.AdjustForGameSpeed(m_MinGameTurn, 0xafc894aau);
    if (m_OnGameTurnIncrementedEventHandle) m_OnGameTurnIncrementedEventHandle();
    m_OnGameTurnIncrementedEventHandle = data_->turn_incremented.Subscribe([this] { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x237a4a0
bool GameTurnAtLeast::IsTurnAtLeast() const {
    const auto* world = data_->players.game ? data_->players.game(GetSubject()) : nullptr;
    if (!world) return false;
    const auto current = static_cast<std::uint32_t>(world->game.GetCurrentGameTurn());
    const auto start = static_cast<std::uint32_t>(world->game.GetGameStartTurn());
    return std::bit_cast<std::int32_t>(current - start) >= m_MinGameTurn;
}

// Linux XP2 RVA 0x237a700
State GameTurnAtLeast::Test() {
    return IsTurnAtLeast() ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x237a710
void GameTurnAtLeast::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x23f2540
bool GameClimateLevelAtLeast::OnInitialize(const Parameters& p) {
    modifiers::ArgumentProcessor args(p.definition->GetArguments(), {});
    // INT_MAX shifted into signed Q8 is -256. AsInt() then returns -1.
    m_iClimateLevel = args.GetNumericValue("Amount", -256) >> 8;
    if (!data_->climate_level) return false;
    if (m_OnGameTurnStarted) m_OnGameTurnStarted();
    m_OnGameTurnStarted = data_->turn_started.Subscribe([this] { OnTurnStarted(); });
    return true;
}

// Linux XP2 RVA 0x23f2700
State GameClimateLevelAtLeast::Test() {
    return data_->climate_level() >= m_iClimateLevel ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23f2730
void GameClimateLevelAtLeast::OnTurnStarted() {
    if (data_->climate_level() >= m_iClimateLevel) Invalidate();
}

// Linux XP2 RVA 0x2377b40
std::string_view CivilizationLevel::GetTypeName() { return "REQUIREMENT_CIVILIZATION_LEVEL"; }

// Linux XP2 RVA 0x2377b60
bool CivilizationLevel::OnInitialize(const Parameters& p) {
    const auto args = data_.Arguments(p);
    owner_ = initialization::MakeHash(args.owner_level.c_str());
    opponent_ = initialization::MakeHash(args.opponent_level.c_str());
    return true;
}

// Linux XP2 RVA 0x2377c60
State CivilizationLevel::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || !queries_.configuration) return NeverMet;
    const auto& config = *queries_.configuration;
    if (owner_ != UINT32_MAX && context->player.GetLevel(config) != owner_) return NeverMet;
    if (opponent_ != UINT32_MAX && subject->player.GetLevel(config) != opponent_) return NeverMet;
    return AlwaysMet;
}

// Linux XP2 RVA 0x237ad20
std::string_view MapHasFeature::GetTypeName() { return "REQUIREMENT_MAP_HAS_FEATURE"; }

// Linux XP2 RVA 0x237ad40
bool MapHasFeature::OnInitialize(const Parameters& p) {
    const auto feature = data_.Arguments(p).feature;
    State state = NeverMet;
    if (feature != -1 && data_.players.game && data_.players.game(GetSubject())) {
        const auto& map = data_.plots.map;
        const auto count = static_cast<std::int32_t>(map.GetPlotCount());
        for (std::int32_t i = 0; i < count; ++i) {
            if (map.GetPlot(i) && data_.plots.plots.at(i).feature == feature) {
                state = AlwaysMet;
                break;
            }
        }
    }
    SetState(state);
    return true;
}

// Linux XP2 RVA 0x2380270
std::string_view PlayerHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x2380290
bool PlayerHasCivilizationOrLeaderTrait::OnInitialize(const Parameters& p) {
    trait_ = data_.Arguments(p).trait;
    return true;
}

// Linux XP2 RVA 0x2380340
State PlayerHasCivilizationOrLeaderTrait::Test() {
    if (!queries_.game || !queries_.game(GetContext())) return NotMet;
    const auto* subject = ResolvePlayer(GetSubject());
    // XP2 calls Contains on both rows and discards both return values.
    if (subject) data_.HasTrait(subject->player.GetID(), trait_, false);
    return NotMet;
}

// Linux XP2 RVA 0x23b4dd0
std::string_view GameEraAtLeastExpansion::GetTypeName() { return "REQUIREMENT_GAME_ERA_ATLEAST_EXPANSION"; }

// Linux XP2 RVA 0x23b4df0
bool GameEraAtLeastExpansion::OnInitialize(const Parameters& p) {
    const auto era = data_.Arguments(p).era;
    if (era == -1) return false;
    if (const auto index = data_.Chronology(era)) target_ = *index;
    Disconnect();
    handles_[0] = data_.era_changed.Subscribe(
        // Linux XP2 RVA 0x2411220
        [this](Int previous, Int next) { OnGameEraChanged(previous, next); });
    return true;
}

// Linux XP2 RVA 0x23b4fb0
State GameEraAtLeastExpansion::Test() {
    const auto current = data_.Chronology(data_.eras.GetCurrentEra());
    return current && *current >= target_ ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23b5000
void GameEraAtLeastExpansion::OnGameEraChanged(Int, Int next) {
    const auto index = data_.Chronology(next);
    if (index && *index >= target_) Invalidate();
}

// Linux XP2 RVA 0x23b5050
std::string_view GameEraAtMostExpansion::GetTypeName() { return "REQUIREMENT_GAME_ERA_ATMOST_EXPANSION"; }

// Linux XP2 RVA 0x23b5070
bool GameEraAtMostExpansion::OnInitialize(const Parameters& p) {
    const auto era = data_.Arguments(p).era;
    if (era == -1) return false;
    if (const auto index = data_.Chronology(era)) target_ = *index;
    Disconnect();
    handles_[0] = data_.era_changed.Subscribe(
        // Linux XP2 RVA 0x2411300
        [this](Int previous, Int next) { OnGameEraChanged(previous, next); });
    return true;
}

// Linux XP2 RVA 0x23b5230
State GameEraAtMostExpansion::Test() {
    const auto current = data_.Chronology(data_.eras.GetCurrentEra());
    return current && *current <= target_ ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23b5280
void GameEraAtMostExpansion::OnGameEraChanged(Int, Int next) {
    const auto index = data_.Chronology(next);
    if (index && *index <= target_) Invalidate();
}

// Linux XP2 RVA 0x23b52d0
std::string_view GameEraIs::GetTypeName() { return "REQUIREMENT_GAME_ERA_IS"; }

// Linux XP2 RVA 0x23b52f0
bool GameEraIs::OnInitialize(const Parameters& p) {
    const auto era = data_.Arguments(p).era;
    if (era == -1) return false;
    if (const auto index = data_.Chronology(era)) target_ = *index;
    Disconnect();
    handles_[0] = data_.era_changed.Subscribe(
        // Linux XP2 RVA 0x24113e0
        [this](Int previous, Int next) { OnGameEraChanged(previous, next); });
    return true;
}

// Linux XP2 RVA 0x23b54b0
State GameEraIs::Test() {
    const auto current = data_.Chronology(data_.eras.GetCurrentEra());
    return current && *current == target_ ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23b5500
void GameEraIs::OnGameEraChanged(Int, Int next) {
    const auto index = data_.Chronology(next);
    if (index && *index == target_) Invalidate();
}

// Linux XP2 RVA 0x23b5550
std::string_view GameHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_GAME_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x23b5580
bool GameHasCivilizationOrLeaderTrait::OnInitialize(const Parameters& p) {
    trait_ = data_.Arguments(p).trait;
    return true;
}

// Linux XP2 RVA 0x23b5630
State GameHasCivilizationOrLeaderTrait::Test() {
    const auto* world = queries_.game ? queries_.game(GetSubject()) : nullptr;
    if (!world) return NotMet;
    for (const auto id : world->game.GetAliveMajors())
        if (data_.HasTrait(id, trait_, true)) return Met;
    return NotMet;
}

// Linux XP2 RVA 0x23bfd00
std::string_view PlayerIsSameSex::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_SEX"; }

// Linux XP2 RVA 0x23bfd20
bool PlayerIsSameSex::OnInitialize(const Parameters&) {
    return true;
}

// Linux XP2 RVA 0x23bfd30
State PlayerIsSameSex::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || !queries_.configuration) return NeverMet;
    const auto find = [&](const PlayerView& player) {
        return data_.leader_sex.find(queries_.configuration->GetPlayerConfiguration(player.player.GetID()).leader);
    };
    const auto a = find(*context), b = find(*subject);
    if (a == data_.leader_sex.end() || b == data_.leader_sex.end()) return NeverMet;
    return std::strcmp(a->second.c_str(), b->second.c_str()) == 0 ? AlwaysMet : NeverMet;
}

bool GameConditions::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == CivilizationLevel::GetTypeName())
        factory.create = [this] { return std::make_shared<CivilizationLevel>(*this); };
    else if (name == PlayerEraAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerEraAtLeast>(*this); };
    else if (name == GameEraAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEraAtLeast>(*this); };
    else if (name == GameTurnAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameTurnAtLeast>(*this); };
    else if (name == GameClimateLevelAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameClimateLevelAtLeast>(*this); };
    else if (name == MapHasFeature::GetTypeName())
        factory.create = [this] { return std::make_shared<MapHasFeature>(*this); };
    else if (name == PlayerHasCivilizationOrLeaderTrait::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerHasCivilizationOrLeaderTrait>(*this); };
    else if (name == GameEraAtLeastExpansion::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEraAtLeastExpansion>(*this); };
    else if (name == GameEraAtMostExpansion::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEraAtMostExpansion>(*this); };
    else if (name == GameEraIs::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEraIs>(*this); };
    else if (name == GameHasCivilizationOrLeaderTrait::GetTypeName())
        factory.create = [this] { return std::make_shared<GameHasCivilizationOrLeaderTrait>(*this); };
    else if (name == PlayerIsSameSex::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerIsSameSex>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

// Linux XP2 RVA 0x237dfb0
bool PlayerEraAtLeast::OnInitialize(const Parameters& p) {
    const auto era = data_.Arguments(p).era;
    m_EraChronologyIndex = era == -1 ? era : data_.Chronology(era).value_or(era);
    Disconnect();
    handles_[0] = data_.player_era_changed.Subscribe(
        // Linux XP2 RVA 0x2400890
        [this](Int player, Int old, Int next) { OnPlayerChangeEra(player, old, next); });
    return true;
}

// Linux XP2 RVA 0x237e170
State PlayerEraAtLeast::Test() {
    const auto* player = ResolvePlayer(GetContext());
    if (!player) return NotMet;
    const auto current = data_.Chronology(player->player.GetEra());
    return current && *current >= m_EraChronologyIndex ? Met : NotMet;
}

// Linux XP2 RVA 0x237e1e0
void PlayerEraAtLeast::OnPlayerChangeEra(Int id, Int, Int) {
    const auto* player = ResolvePlayer(GetContext());
    if (player && player->player.id == id) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CivilizationLevel
// XP2 pending 0x2435020
c6::requirements::CivilizationLevel::~CivilizationLevel() {
    /* XP2 assembly
    0x2435020: push   rbx
    0x2435021: mov    rbx,rdi
    0x2435024: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2435029: mov    rdi,rbx
    0x243502c: pop    rbx
    0x243502d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435020";
}
// XP2 pending 0x2506140
c6::requirements::CivilizationLevel::CivilizationLevel() {
    /* XP2 assembly
    0x2506140: push   rbx
    0x2506141: mov    rbx,rdi
    0x2506144: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x2506149: mov    rax,QWORD PTR [rip+0x1613bc8]        # 3b19d18 <vtable for GameEffects::Requirements::CivilizationLevel+0xce9c0>
    0x2506150: add    rax,0x10
    0x2506154: mov    QWORD PTR [rbx],rax
    0x2506157: pop    rbx
    0x2506158: ret
    */
    throw "TODO: reconstruct 0x2506140";
}
// XP2 pending 0x2377b50
void c6::requirements::CivilizationLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2377b50: ret
    */
    throw "TODO: reconstruct 0x2377b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtLeastExpansion
// XP2 pending 0x23b4f30
c6::requirements::GameEraAtLeastExpansion::~GameEraAtLeastExpansion() {
    /* XP2 assembly
    0x23b4f30: push   r15
    0x23b4f32: push   r14
    0x23b4f34: push   rbx
    0x23b4f35: mov    rbx,rdi
    0x23b4f38: mov    rax,QWORD PTR [rip+0x1761be9]        # 3b16b28 <vtable for GameEffects::Requirements::GameEraAtLeastExpansion+0xe4548>
    0x23b4f3f: add    rax,0x10
    0x23b4f43: mov    QWORD PTR [rbx],rax
    0x23b4f46: lea    r14,[rbx+0x88]
    0x23b4f4d: mov    rdi,r14
    0x23b4f50: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b4f55: mov    rdi,r14
    0x23b4f58: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4f5d: mov    rdi,rbx
    0x23b4f60: pop    rbx
    0x23b4f61: pop    r14
    0x23b4f63: pop    r15
    0x23b4f65: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b4f6a: mov    r15,rax
    0x23b4f6d: mov    rdi,r14
    0x23b4f70: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4f75: mov    rdi,rbx
    0x23b4f78: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b4f7d: mov    rdi,r15
    0x23b4f80: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b4f30";
}
// XP2 pending 0x23b4f90
c6::requirements::GameEraAtLeastExpansion::~GameEraAtLeastExpansion() {
    /* XP2 assembly
    0x23b4f90: push   rbx
    0x23b4f91: mov    rbx,rdi
    0x23b4f94: call   1e62b20 <GameEffects::Requirements::GameEraAtLeastExpansion::~GameEraAtLeastExpansion()@plt>
    0x23b4f99: mov    rdi,rbx
    0x23b4f9c: pop    rbx
    0x23b4f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b4f90";
}
// XP2 pending 0x23b4de0
void c6::requirements::GameEraAtLeastExpansion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4de0: ret
    */
    throw "TODO: reconstruct 0x23b4de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtMostExpansion
// XP2 pending 0x23b51b0
c6::requirements::GameEraAtMostExpansion::~GameEraAtMostExpansion() {
    /* XP2 assembly
    0x23b51b0: push   r15
    0x23b51b2: push   r14
    0x23b51b4: push   rbx
    0x23b51b5: mov    rbx,rdi
    0x23b51b8: mov    rax,QWORD PTR [rip+0x1766bd1]        # 3b1bd90 <vtable for GameEffects::Requirements::GameEraAtMostExpansion+0xe96e0>
    0x23b51bf: add    rax,0x10
    0x23b51c3: mov    QWORD PTR [rbx],rax
    0x23b51c6: lea    r14,[rbx+0x88]
    0x23b51cd: mov    rdi,r14
    0x23b51d0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b51d5: mov    rdi,r14
    0x23b51d8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b51dd: mov    rdi,rbx
    0x23b51e0: pop    rbx
    0x23b51e1: pop    r14
    0x23b51e3: pop    r15
    0x23b51e5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b51ea: mov    r15,rax
    0x23b51ed: mov    rdi,r14
    0x23b51f0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b51f5: mov    rdi,rbx
    0x23b51f8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b51fd: mov    rdi,r15
    0x23b5200: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b51b0";
}
// XP2 pending 0x23b5210
c6::requirements::GameEraAtMostExpansion::~GameEraAtMostExpansion() {
    /* XP2 assembly
    0x23b5210: push   rbx
    0x23b5211: mov    rbx,rdi
    0x23b5214: call   1ecb9e0 <GameEffects::Requirements::GameEraAtMostExpansion::~GameEraAtMostExpansion()@plt>
    0x23b5219: mov    rdi,rbx
    0x23b521c: pop    rbx
    0x23b521d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b5210";
}
// XP2 pending 0x23b5060
void c6::requirements::GameEraAtMostExpansion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b5060: ret
    */
    throw "TODO: reconstruct 0x23b5060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraIs
// XP2 pending 0x23b5430
c6::requirements::GameEraIs::~GameEraIs() {
    /* XP2 assembly
    0x23b5430: push   r15
    0x23b5432: push   r14
    0x23b5434: push   rbx
    0x23b5435: mov    rbx,rdi
    0x23b5438: mov    rax,QWORD PTR [rip+0x17690f9]        # 3b1e538 <vtable for GameEffects::Requirements::GameEraIs+0xebdb8>
    0x23b543f: add    rax,0x10
    0x23b5443: mov    QWORD PTR [rbx],rax
    0x23b5446: lea    r14,[rbx+0x88]
    0x23b544d: mov    rdi,r14
    0x23b5450: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b5455: mov    rdi,r14
    0x23b5458: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b545d: mov    rdi,rbx
    0x23b5460: pop    rbx
    0x23b5461: pop    r14
    0x23b5463: pop    r15
    0x23b5465: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b546a: mov    r15,rax
    0x23b546d: mov    rdi,r14
    0x23b5470: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b5475: mov    rdi,rbx
    0x23b5478: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b547d: mov    rdi,r15
    0x23b5480: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b5430";
}
// XP2 pending 0x23b5490
c6::requirements::GameEraIs::~GameEraIs() {
    /* XP2 assembly
    0x23b5490: push   rbx
    0x23b5491: mov    rbx,rdi
    0x23b5494: call   1f93880 <GameEffects::Requirements::GameEraIs::~GameEraIs()@plt>
    0x23b5499: mov    rdi,rbx
    0x23b549c: pop    rbx
    0x23b549d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b5490";
}
// XP2 pending 0x23b52e0
void c6::requirements::GameEraIs::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b52e0: ret
    */
    throw "TODO: reconstruct 0x23b52e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameHasCivilizationOrLeaderTrait
// XP2 pending 0x25b3d50
c6::requirements::GameHasCivilizationOrLeaderTrait::GameHasCivilizationOrLeaderTrait() {
    /* XP2 assembly
    0x25b3d50: push   rbx
    0x25b3d51: mov    rbx,rdi
    0x25b3d54: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25b3d59: mov    rax,QWORD PTR [rip+0x1560ec0]        # 3b14c20 <vtable for GameEffects::Requirements::GameHasCivilizationOrLeaderTrait+0xbe858>
    0x25b3d60: add    rax,0x10
    0x25b3d64: mov    QWORD PTR [rbx],rax
    0x25b3d67: pop    rbx
    0x25b3d68: ret
    */
    throw "TODO: reconstruct 0x25b3d50";
}
// XP2 pending 0x23b5610
c6::requirements::GameHasCivilizationOrLeaderTrait::~GameHasCivilizationOrLeaderTrait() {
    /* XP2 assembly
    0x23b5610: push   rbx
    0x23b5611: mov    rbx,rdi
    0x23b5614: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b5619: mov    rdi,rbx
    0x23b561c: pop    rbx
    0x23b561d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b5610";
}
// XP2 pending 0x23b5560
void c6::requirements::GameHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b5560: ret
    */
    throw "TODO: reconstruct 0x23b5560";
}
// XP2 pending 0x23b5570
void c6::requirements::GameHasCivilizationOrLeaderTrait::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23b5570: ret
    */
    throw "TODO: reconstruct 0x23b5570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::MapHasFeature
// XP2 pending 0x24350e0
c6::requirements::MapHasFeature::~MapHasFeature() {
    /* XP2 assembly
    0x24350e0: push   rbx
    0x24350e1: mov    rbx,rdi
    0x24350e4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24350e9: mov    rdi,rbx
    0x24350ec: pop    rbx
    0x24350ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24350e0";
}
// XP2 pending 0x2511de0
c6::requirements::MapHasFeature::MapHasFeature() {
    /* XP2 assembly
    0x2511de0: push   rbx
    0x2511de1: mov    rbx,rdi
    0x2511de4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2511de9: mov    rax,QWORD PTR [rip+0x1608ce8]        # 3b1aad8 <vtable for GameEffects::Requirements::MapHasFeature+0xcee70>
    0x2511df0: add    rax,0x10
    0x2511df4: mov    QWORD PTR [rbx],rax
    0x2511df7: pop    rbx
    0x2511df8: ret
    */
    throw "TODO: reconstruct 0x2511de0";
}
// XP2 pending 0x237ad30
void c6::requirements::MapHasFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237ad30: ret
    */
    throw "TODO: reconstruct 0x237ad30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait
// XP2 pending 0x25210d0
c6::requirements::PlayerHasCivilizationOrLeaderTrait::PlayerHasCivilizationOrLeaderTrait() {
    /* XP2 assembly
    0x25210d0: push   rbx
    0x25210d1: mov    rbx,rdi
    0x25210d4: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25210d9: mov    rax,QWORD PTR [rip+0x15f8a58]        # 3b19b38 <vtable for GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait+0xcd300>
    0x25210e0: add    rax,0x10
    0x25210e4: mov    QWORD PTR [rbx],rax
    0x25210e7: pop    rbx
    0x25210e8: ret
    */
    throw "TODO: reconstruct 0x25210d0";
}
// XP2 pending 0x2380320
c6::requirements::PlayerHasCivilizationOrLeaderTrait::~PlayerHasCivilizationOrLeaderTrait() {
    /* XP2 assembly
    0x2380320: push   rbx
    0x2380321: mov    rbx,rdi
    0x2380324: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2380329: mov    rdi,rbx
    0x238032c: pop    rbx
    0x238032d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2380320";
}
// XP2 pending 0x2380280
void c6::requirements::PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2380280: ret
    */
    throw "TODO: reconstruct 0x2380280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSameSex
// XP2 pending 0x2437170
c6::requirements::PlayerIsSameSex::~PlayerIsSameSex() {
    /* XP2 assembly
    0x2437170: push   rbx
    0x2437171: mov    rbx,rdi
    0x2437174: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2437179: mov    rdi,rbx
    0x243717c: pop    rbx
    0x243717d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437170";
}
// XP2 pending 0x25cb650
c6::requirements::PlayerIsSameSex::PlayerIsSameSex() {
    /* XP2 assembly
    0x25cb650: push   rbx
    0x25cb651: mov    rbx,rdi
    0x25cb654: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25cb659: mov    rax,QWORD PTR [rip+0x1547760]        # 3b12dc0 <vtable for GameEffects::Requirements::PlayerIsSameSex+0xbbe48>
    0x25cb660: add    rax,0x10
    0x25cb664: mov    QWORD PTR [rbx],rax
    0x25cb667: pop    rbx
    0x25cb668: ret
    */
    throw "TODO: reconstruct 0x25cb650";
}
// XP2 pending 0x23bfd10
void c6::requirements::PlayerIsSameSex::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bfd10: ret
    */
    throw "TODO: reconstruct 0x23bfd10";
}
#endif // XP2 scaffold

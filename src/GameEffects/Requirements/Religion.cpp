#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Instance.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "Simulation/Requirements/Factory.hpp"
#include "GameEffects/Requirements/Religion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/Processor.hpp"

#include "GameCore/Game/Religion.hpp"
namespace Simulation::Requirements {

void RegisterReligionRequirements(GameEffects::RequirementLibrary& library) {
    NativeRequirements<GameEffects::Requirements::CityFollowsPantheon,
                       GameEffects::Requirements::CityFollowsReligion,
                       GameEffects::Requirements::PlayerIsReligionFounder>::Register(library);
}

ReligionRequirement::ReligionRequirement(ReligionQueries& queries) : queries_(queries) {}

namespace {
using Simulation::Religion::Id;
using Simulation::Religion::none;

bool owns(const ReligionCity* city, std::optional<Simulation::Religion::Id> player) {
    return city && city->faith && player && city->faith->parent->owner.id == *player;
}

bool received(const GameCore::Game::Religion& game, Simulation::Religion::Id player, Simulation::Religion::Id type) {
    for (const auto* city : game.ever_alive_cities) {
        if (city->parent->owner.id == player && city->GetMajorityReligion() == type) return true;
    }
    return false;
}
} // namespace

ReligionRequirement::~ReligionRequirement() {
    if (stop_) stop_();
}

void ReligionRequirement::Listen(Unsubscribe next) {
    if (stop_) stop_();
    stop_ = std::move(next);
}

const GameCore::Player::Religion* ReligionRequirement::Player(const Object& object) const {
    const auto id = queries_.player_id(object);
    return id ? queries_.player(*id) : nullptr;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2528cb0
PlayerHasPantheon::PlayerHasPantheon(Simulation::Requirements::ReligionQueries& queries)
    : Simulation::Requirements::ReligionRequirement(queries) {}

// Linux XP2 RVA 0x24fe310
CityFollowsPantheon::CityFollowsPantheon() = default;

// Linux XP2 RVA 0x24fed20
CityFollowsReligion::CityFollowsReligion() = default;

// Linux XP2 RVA 0x250dbb0
FoundedNoReligion::FoundedNoReligion(Simulation::Requirements::ReligionQueries& queries)
    : Simulation::Requirements::ReligionRequirement(queries) {}

// Linux XP2 RVA 0x25bf5f0
PlayerFoundedNoReligion::PlayerFoundedNoReligion(Simulation::Requirements::ReligionQueries& queries)
    : Simulation::Requirements::ReligionRequirement(queries) {}

// Linux XP2 RVA 0x251da50
PlayerFoundedReligionWithBelief::PlayerFoundedReligionWithBelief(
    Simulation::Requirements::ReligionQueries& queries, std::int32_t belief)
    : Simulation::Requirements::ReligionRequirement(queries), belief_(belief) {}

// Linux XP2 RVA 0x251d240
PlayerFoundedOurReligion::PlayerFoundedOurReligion(Simulation::Requirements::ReligionQueries& queries)
    : Simulation::Requirements::ReligionRequirement(queries) {}

// Linux XP2 RVA 0x2532f10
PlayerMajorityReligionIsOwner::PlayerMajorityReligionIsOwner(Simulation::Requirements::ReligionQueries& queries)
    : Simulation::Requirements::ReligionRequirement(queries) {}

// Linux XP2 RVA 0x2536790
PlayerReligionReceived::PlayerReligionReceived(Simulation::Requirements::ReligionQueries& queries)
    : Simulation::Requirements::ReligionRequirement(queries) {}

// Linux XP2 RVA 0x2535f80
PlayerReligionNotReceived::PlayerReligionNotReceived(
    Simulation::Requirements::ReligionQueries& queries, std::int32_t founding_delay_q8)
    : Simulation::Requirements::ReligionRequirement(queries), delay_(founding_delay_q8 >> 8) {}

// Linux XP2 RVA 0x2384cc0
bool PlayerHasPantheon::OnInitialize(const Simulation::Requirements::Parameters&) {
    Listen(queries_.signals.pantheon.Subscribe(
        // Linux XP2 RVA 0x2403950
        [this](const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id previous, Simulation::Religion::Id current) {
            OnCityChangedPantheon(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2384df0
GameEffects::RequirementState PlayerHasPantheon::Test() {
    const auto belief = queries_.belief(GetContext());
    const auto* player = Player(GetSubject());
    return belief && player && queries_.world.players.at(player->id).GetPantheon() == *belief
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2384e70
void PlayerHasPantheon::OnCityChangedPantheon(const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id, Simulation::Religion::Id) {
    if (Simulation::Requirements::owns(city, queries_.player_id(GetSubject()))) Invalidate();
}

namespace {
const GameCore::City::Instance* FaithSubject(const IRequirement::Object& subject) {
    auto object = std::const_pointer_cast<IModifierObject>(subject);
    const auto* view = object ? object->QueryInterface<ICityInterface>() : nullptr;
    return view ? view->GetCity() : nullptr;
}
}

// Linux XP2 RVA 0x2374b60
bool CityFollowsPantheon::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityChangesPantheonEventHandle.Unsubscribe();
    m_OnCityChangesPantheonEventHandle = signals.city_changes_pantheon.SubscribeHandle(
        // Linux XP2 RVA 0x23fd840
        [this](CityReference city, int before, int after) {
            OnCityChangedPantheon(city, GameCore::BeliefTypes(before), GameCore::BeliefTypes(after));
        }, &endpoint_);
    return true;
}

// Linux XP2 RVA 0x2374c10
// Linux XP2 RVA 0x2374c70
CityFollowsPantheon::~CityFollowsPantheon() {
    m_OnCityChangesPantheonEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2374c90
RequirementState CityFollowsPantheon::Test() {
    auto context = std::const_pointer_cast<IModifierObject>(GetContext());
    const auto* view = context ? context->QueryInterface<IBeliefInterface>() : nullptr;
    const auto* city = FaithSubject(GetSubject());
    if (!view || !city || !city->districts.world) return RequirementState::NotMet;
    const auto belief = std::get<0>(view->GetBelief());
    return city->GetReligion().GetActivePantheon(city->districts.world->grants.faith) == int(belief)
        ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x2374d10
void CityFollowsPantheon::OnCityChangedPantheon(
        const CityReference& city, const GameCore::BeliefTypes&, const GameCore::BeliefTypes&) {
    const auto* subject = FaithSubject(GetSubject());
    if (subject && city && subject->GetID() == city->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2374d90
bool CityFollowsReligion::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityChangesReligionEventHandle.Unsubscribe();
    m_OnCityChangesReligionEventHandle = signals.city_changes_religion.SubscribeHandle(
        // Linux XP2 RVA 0x23fd920
        [this](CityReference city, int before, int after) {
            OnCityChangedReligion(city, GameCore::ReligionTypes(before), GameCore::ReligionTypes(after));
        }, &endpoint_);
    return true;
}

// Linux XP2 RVA 0x2374e40
// Linux XP2 RVA 0x2374ea0
CityFollowsReligion::~CityFollowsReligion() {
    m_OnCityChangesReligionEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2374ec0
RequirementState CityFollowsReligion::Test() {
    const auto* city = FaithSubject(GetSubject());
    if (!city) return RequirementState::NotMet;
    auto context = std::const_pointer_cast<IModifierObject>(GetContext());
    if (!context) return RequirementState::NotMet;
    if (const auto* view = context->TryQueryInterface<IReligionInterface>()) {
        const auto type = int(std::get<1>(view->GetReligion()));
        if (city->GetReligion().GetMajorityReligion() == type) return RequirementState::Met;
        const auto& owner = city->GetReligion().GetPlayer();
        return owner.GainsAllFollowerBeliefs() && city->GetReligion().GetNumFollowers(type) > 0
            ? RequirementState::Met : RequirementState::NotMet;
    }
    const auto* view = context->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    const auto* world = city->districts.world;
    if (!player || !world) return RequirementState::NotMet;
    const auto* religion = player->GetReligion();
    if (!religion) {
        const auto it = world->grants.players.find(player->GetID());
        if (it == world->grants.players.end()) return RequirementState::NotMet;
        religion = &it->second.religion;
    }
    const auto* row = religion->GetReligionCreated(world->religions);
    return row && city->GetReligion().GetMajorityReligion() == row->type ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x2374fd0
void CityFollowsReligion::OnCityChangedReligion(
        const CityReference& city, const GameCore::ReligionTypes&, const GameCore::ReligionTypes&) {
    const auto* subject = FaithSubject(GetSubject());
    if (subject && city && subject->GetID() == city->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2379c30
bool FoundedNoReligion::OnInitialize(const Simulation::Requirements::Parameters&) {
    Listen(queries_.signals.founded.Subscribe(
        // Linux XP2 RVA 0x23ff910
        [this](Simulation::Religion::Id player, Simulation::Religion::Id type) {
            OnReligionFounded(player, type);
        }));
    return true;
}

// Linux XP2 RVA 0x2379d60
GameEffects::RequirementState FoundedNoReligion::Test() {
    const auto* player = Player(GetContext());
    return player && queries_.game && player->GetReligionTypeCreated(*queries_.game) != Simulation::Religion::none
        ? GameEffects::RequirementState::NeverMet : GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x2379db0
void FoundedNoReligion::OnReligionFounded(Simulation::Religion::Id, Simulation::Religion::Id) {
    Invalidate();
}

// Linux XP2 RVA 0x23baf10
bool PlayerFoundedNoReligion::OnInitialize(const Simulation::Requirements::Parameters&) {
    Listen(queries_.signals.founded.Subscribe(
        // Linux XP2 RVA 0x24131f0
        [this](Simulation::Religion::Id player, Simulation::Religion::Id type) {
            OnReligionFounded(player, type);
        }));
    return true;
}

// Linux XP2 RVA 0x23bb040
GameEffects::RequirementState PlayerFoundedNoReligion::Test() {
    const auto* player = Player(GetSubject());
    return player && queries_.game && player->GetReligionTypeCreated(*queries_.game) != Simulation::Religion::none
        ? GameEffects::RequirementState::NeverMet : GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23bb090
void PlayerFoundedNoReligion::OnReligionFounded(Simulation::Religion::Id, Simulation::Religion::Id) {
    Invalidate();
}

// Linux XP2 RVA 0x237f1f0
bool PlayerFoundedReligionWithBelief::OnInitialize(const Simulation::Requirements::Parameters&) {
    Listen(queries_.signals.belief_added.Subscribe(
        // Linux XP2 RVA 0x2400dd0
        [this](Simulation::Religion::Id player, Simulation::Religion::Id type, Simulation::Religion::Id belief) {
            OnBeliefAddedToReligion(player, type, belief);
        }));
    return true;
}

// Linux XP2 RVA 0x237f380
GameEffects::RequirementState PlayerFoundedReligionWithBelief::Test() {
    const auto* player = Player(GetSubject());
    if (!queries_.game || !player) return GameEffects::RequirementState::NotMet;
    const auto* row = queries_.game->GetReligionCreatedByPlayer(player->id);
    return row && std::ranges::find(row->beliefs, GameCore::BeliefTypes{belief_}) != row->beliefs.end() ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237f440
void PlayerFoundedReligionWithBelief::OnBeliefAddedToReligion(Simulation::Religion::Id, Simulation::Religion::Id, Simulation::Religion::Id belief) {
    if (belief == belief_) Invalidate();
}

// Linux XP2 RVA 0x237ef30
bool PlayerFoundedOurReligion::OnInitialize(const Simulation::Requirements::Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2400cf0
        [this](const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id previous, Simulation::Religion::Id current) {
            OnCityChangesReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x237f060
GameEffects::RequirementState PlayerFoundedOurReligion::Test() {
    const auto* context = Player(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return GameEffects::RequirementState::NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    return type != Simulation::Religion::none && context->GetReligionInMajorityOfCities(*queries_.game) == type
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237f100
void PlayerFoundedOurReligion::OnCityChangesReligion(const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id previous, Simulation::Religion::Id current) {
    const auto* context = Player(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game || !Simulation::Requirements::owns(city, context->id)) return;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (previous == type || current == type) Invalidate();
}

// Linux XP2 RVA 0x2387400
bool PlayerMajorityReligionIsOwner::OnInitialize(const Simulation::Requirements::Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404880
        [this](const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id previous, Simulation::Religion::Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2387530
GameEffects::RequirementState PlayerMajorityReligionIsOwner::Test() {
    const auto members = queries_.team(GetContext());
    if (members.empty() || !queries_.game) return GameEffects::RequirementState::NotMet;
    const auto* subject = Player(GetSubject());
    if (!subject) return GameEffects::RequirementState::NotMet;
    const auto type = subject->GetReligionInMajorityOfCities(*queries_.game);
    const auto* row = type == Simulation::Religion::none ? nullptr : queries_.game->GetReligion(type);
    if (!row || row->founder == Simulation::Religion::none) return GameEffects::RequirementState::NotMet;
    return std::ranges::find(members, row->founder) != members.end() ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2387620
void PlayerMajorityReligionIsOwner::OnCityChangedReligion(const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id, Simulation::Religion::Id) {
    if (city && Simulation::Requirements::owns(city, queries_.player_id(GetSubject()))) Invalidate();
}

// Linux XP2 RVA 0x2388b70
bool PlayerReligionReceived::OnInitialize(const Simulation::Requirements::Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404ec0
        [this](const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id previous, Simulation::Religion::Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2388ca0
GameEffects::RequirementState PlayerReligionReceived::Test() {
    const auto context = queries_.player_id(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return GameEffects::RequirementState::NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (type <= 0) return GameEffects::RequirementState::NotMet;
    return Simulation::Requirements::received(*queries_.game, *context, type) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2388db0
void PlayerReligionReceived::OnCityChangedReligion(const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id, Simulation::Religion::Id) {
    if (Simulation::Requirements::owns(city, queries_.player_id(GetContext()))) Invalidate();
}

// Linux XP2 RVA 0x2388800
bool PlayerReligionNotReceived::OnInitialize(const Simulation::Requirements::Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404de0
        [this](const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id previous, Simulation::Religion::Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x23889b0
GameEffects::RequirementState PlayerReligionNotReceived::Test() {
    const auto context = queries_.player_id(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return GameEffects::RequirementState::NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (type <= 0) return GameEffects::RequirementState::NotMet;
    const auto* row = queries_.game->GetReligion(type);
    if (!row) return GameEffects::RequirementState::Met;
    const auto age = Simulation::Religion::Id(std::uint32_t(queries_.turn) - std::uint32_t(row->founded_turn));
    if (age < delay_) return GameEffects::RequirementState::NotMet;
    return Simulation::Requirements::received(*queries_.game, *context, type) ? GameEffects::RequirementState::NotMet : GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x2388b00
void PlayerReligionNotReceived::OnCityChangedReligion(const Simulation::Requirements::ReligionCity* city, Simulation::Religion::Id, Simulation::Religion::Id) {
    if (Simulation::Requirements::owns(city, queries_.player_id(GetContext()))) Invalidate();
}

// Linux XP2 RVA 0x2386c00
GameEffects::RequirementState PlayerIsReligionFounder::Test() {
    const auto context = std::const_pointer_cast<IModifierObject>(GetContext());
    const auto subject = std::const_pointer_cast<IModifierObject>(GetSubject());
    const auto* view = context ? context->QueryInterface<IReligionInterface>() : nullptr;
    const auto* owner = subject ? subject->QueryInterface<IPlayerInterface>() : nullptr;
    const auto* player = owner ? owner->GetPlayer() : nullptr;
    const auto* belief = dynamic_cast<const Objects::Belief*>(view);
    if (!belief || !player) return RequirementState::NeverMet;
    const auto [founder, type] = view->GetReligion();
    const auto& world = belief->objects.world;
    const auto* religion = player->GetReligion();
    if (!religion) {
        const auto it = world.grants.players.find(player->GetID());
        if (it == world.grants.players.end()) return RequirementState::NeverMet;
        religion = &it->second.religion;
    }
    if (religion->IsReligionCreatedBy(int(type), int(founder), world.religions)) return RequirementState::AlwaysMet;
    return religion->GetReligionInMajorityOfCities(world.religions) == int(type) &&
           religion->GainsFounderBeliefOfMajorityReligion() ? RequirementState::AlwaysMet : RequirementState::NeverMet;
}

// Linux XP2 RVA 0x2374b40
const char* CityFollowsPantheon::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_PANTHEON"; }

// Linux XP2 RVA 0x2374b50
void CityFollowsPantheon::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2374d70
const char* CityFollowsReligion::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_RELIGION"; }

// Linux XP2 RVA 0x2374d80
void CityFollowsReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2379c10
const char* FoundedNoReligion::GetTypeName() { return "REQUIREMENT_FOUNDED_NO_RELIGION"; }

// Linux XP2 RVA 0x2379c20
void FoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23baef0
const char* PlayerFoundedNoReligion::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_NO_RELIGION"; }

// Linux XP2 RVA 0x23baf00
void PlayerFoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237ef10
const char* PlayerFoundedOurReligion::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_OUR_RELIGION"; }

// Linux XP2 RVA 0x237ef20
void PlayerFoundedOurReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237f1d0
const char* PlayerFoundedReligionWithBelief::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_RELIGION_WITH_BELIEF"; }

// Linux XP2 RVA 0x237f1e0
void PlayerFoundedReligionWithBelief::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2384c80
const char* PlayerHasPantheon::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_PANTHEON"; }

// Linux XP2 RVA 0x2384c90
void PlayerHasPantheon::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Player has Pantheon");
    info.Description("Does the player (subject) have the belief (context) as its pantheon?");
    info.ContextInterface<GameEffects::IBeliefInterface>();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x2386be0
const char* PlayerIsReligionFounder::GetTypeName() { return "REQUIREMENT_PLAYER_IS_RELIGION_FOUNDER"; }

// Linux XP2 RVA 0x2386bf0
void PlayerIsReligionFounder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2530550
PlayerIsReligionFounder::PlayerIsReligionFounder() = default;

// Linux XP2 RVA 0x23873e0
const char* PlayerMajorityReligionIsOwner::GetTypeName() { return "REQUIREMENT_PLAYER_MAJORITY_RELIGION_IS_OWNER"; }

// Linux XP2 RVA 0x23873f0
void PlayerMajorityReligionIsOwner::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23887e0
const char* PlayerReligionNotReceived::GetTypeName() { return "REQUIREMENT_PLAYER_RELIGION_NOT_RECEIVED"; }

// Linux XP2 RVA 0x23887f0
void PlayerReligionNotReceived::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2388b50
const char* PlayerReligionReceived::GetTypeName() { return "REQUIREMENT_PLAYER_RELIGION_RECEIVED"; }

// Linux XP2 RVA 0x2388b60
void PlayerReligionReceived::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements

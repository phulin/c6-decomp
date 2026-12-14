#include "GameEffects/Requirements/Religion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/Processor.hpp"

namespace c6::requirements {
namespace {
using religion::Id;
using religion::none;

bool owns(const ReligionCity* city, std::optional<Id> player) {
    return city && city->faith && player && city->faith->parent->owner.id == *player;
}

bool received(const religion::GameReligion& game, Id player, Id type) {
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

const religion::PlayerReligion* ReligionRequirement::Player(const Object& object) const {
    const auto id = queries_.player_id(object);
    return id ? queries_.player(*id) : nullptr;
}

// Linux XP2 RVA 0x2384cc0
bool PlayerHasPantheon::OnInitialize(const Parameters&) {
    Listen(queries_.signals.pantheon.Subscribe(
        // Linux XP2 RVA 0x2403950
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedPantheon(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2384df0
State PlayerHasPantheon::Test() {
    const auto belief = queries_.belief(GetContext());
    const auto* player = Player(GetSubject());
    return belief && player && queries_.world.players.at(player->id).GetPantheon() == *belief
        ? Met : NotMet;
}

// Linux XP2 RVA 0x2384e70
void PlayerHasPantheon::OnCityChangedPantheon(const ReligionCity* city, Id, Id) {
    if (owns(city, queries_.player_id(GetSubject()))) Invalidate();
}

// Linux XP2 RVA 0x2374b60
bool CityFollowsPantheon::OnInitialize(const Parameters&) {
    Listen(queries_.signals.pantheon.Subscribe(
        // Linux XP2 RVA 0x23fd840
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedPantheon(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2374c90
State CityFollowsPantheon::Test() {
    const auto belief = queries_.belief(GetContext());
    const auto* city = queries_.city(GetSubject());
    return belief && city && city->faith && city->faith->GetActivePantheon(queries_.world) == *belief
        ? Met : NotMet;
}

// Linux XP2 RVA 0x2374d10
void CityFollowsPantheon::OnCityChangedPantheon(const ReligionCity* city, Id, Id) {
    const auto* subject = queries_.city(GetSubject());
    if (subject && subject->faith && city && subject->id == city->id) Invalidate();
}

// Linux XP2 RVA 0x2374d90
bool CityFollowsReligion::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x23fd920
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2374ec0
State CityFollowsReligion::Test() {
    const auto* city = queries_.city(GetSubject());
    if (!city || !city->faith) return NotMet;
    const auto& faith = *city->faith;
    if (const auto key = queries_.religion(GetContext())) {
        if (faith.GetMajorityReligion() == key->type) return Met;
        return faith.parent->owner.GainsAllFollowerBeliefs() && faith.GetNumFollowers(key->type) > 0
            ? Met : NotMet;
    }
    const auto* player = Player(GetContext());
    if (!player || !queries_.game) return NotMet;
    const auto* row = queries_.game->GetReligionCreatedByPlayer(player->id);
    return row && faith.GetMajorityReligion() == row->type ? Met : NotMet;
}

// Linux XP2 RVA 0x2374fd0
void CityFollowsReligion::OnCityChangedReligion(const ReligionCity* city, Id, Id) {
    const auto* subject = queries_.city(GetSubject());
    if (subject && subject->faith && city && subject->id == city->id) Invalidate();
}

// Linux XP2 RVA 0x2379c30
bool FoundedNoReligion::OnInitialize(const Parameters&) {
    Listen(queries_.signals.founded.Subscribe(
        // Linux XP2 RVA 0x23ff910
        [this](Id player, Id type) {
            OnReligionFounded(player, type);
        }));
    return true;
}

// Linux XP2 RVA 0x2379d60
State FoundedNoReligion::Test() {
    const auto* player = Player(GetContext());
    return player && queries_.game && player->GetReligionTypeCreated(*queries_.game) != none
        ? NeverMet : Met;
}

// Linux XP2 RVA 0x2379db0
void FoundedNoReligion::OnReligionFounded(Id, Id) {
    Invalidate();
}

// Linux XP2 RVA 0x23baf10
bool PlayerFoundedNoReligion::OnInitialize(const Parameters&) {
    Listen(queries_.signals.founded.Subscribe(
        // Linux XP2 RVA 0x24131f0
        [this](Id player, Id type) {
            OnReligionFounded(player, type);
        }));
    return true;
}

// Linux XP2 RVA 0x23bb040
State PlayerFoundedNoReligion::Test() {
    const auto* player = Player(GetSubject());
    return player && queries_.game && player->GetReligionTypeCreated(*queries_.game) != none
        ? NeverMet : Met;
}

// Linux XP2 RVA 0x23bb090
void PlayerFoundedNoReligion::OnReligionFounded(Id, Id) {
    Invalidate();
}

// Linux XP2 RVA 0x237f1f0
bool PlayerFoundedReligionWithBelief::OnInitialize(const Parameters&) {
    Listen(queries_.signals.belief_added.Subscribe(
        // Linux XP2 RVA 0x2400dd0
        [this](Id player, Id type, Id belief) {
            OnBeliefAddedToReligion(player, type, belief);
        }));
    return true;
}

// Linux XP2 RVA 0x237f380
State PlayerFoundedReligionWithBelief::Test() {
    const auto* player = Player(GetSubject());
    if (!queries_.game || !player) return NotMet;
    const auto* row = queries_.game->GetReligionCreatedByPlayer(player->id);
    return row && std::ranges::find(row->beliefs, belief_) != row->beliefs.end() ? Met : NotMet;
}

// Linux XP2 RVA 0x237f440
void PlayerFoundedReligionWithBelief::OnBeliefAddedToReligion(Id, Id, Id belief) {
    if (belief == belief_) Invalidate();
}

// Linux XP2 RVA 0x237ef30
bool PlayerFoundedOurReligion::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2400cf0
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangesReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x237f060
State PlayerFoundedOurReligion::Test() {
    const auto* context = Player(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    return type != none && context->GetReligionInMajorityOfCities(*queries_.game) == type
        ? Met : NotMet;
}

// Linux XP2 RVA 0x237f100
void PlayerFoundedOurReligion::OnCityChangesReligion(const ReligionCity* city, Id previous, Id current) {
    const auto* context = Player(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game || !owns(city, context->id)) return;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (previous == type || current == type) Invalidate();
}

// Linux XP2 RVA 0x2387400
bool PlayerMajorityReligionIsOwner::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404880
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2387530
State PlayerMajorityReligionIsOwner::Test() {
    const auto members = queries_.team(GetContext());
    if (members.empty() || !queries_.game) return NotMet;
    const auto* subject = Player(GetSubject());
    if (!subject) return NotMet;
    const auto type = subject->GetReligionInMajorityOfCities(*queries_.game);
    const auto* row = type == none ? nullptr : queries_.game->GetReligion(type);
    if (!row || row->founder == none) return NotMet;
    return std::ranges::find(members, row->founder) != members.end() ? Met : NotMet;
}

// Linux XP2 RVA 0x2387620
void PlayerMajorityReligionIsOwner::OnCityChangedReligion(const ReligionCity* city, Id, Id) {
    if (city && owns(city, queries_.player_id(GetSubject()))) Invalidate();
}

// Linux XP2 RVA 0x2388b70
bool PlayerReligionReceived::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404ec0
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2388ca0
State PlayerReligionReceived::Test() {
    const auto context = queries_.player_id(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (type <= 0) return NotMet;
    return received(*queries_.game, *context, type) ? Met : NotMet;
}

// Linux XP2 RVA 0x2388db0
void PlayerReligionReceived::OnCityChangedReligion(const ReligionCity* city, Id, Id) {
    if (owns(city, queries_.player_id(GetContext()))) Invalidate();
}

// Linux XP2 RVA 0x2388800
bool PlayerReligionNotReceived::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404de0
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x23889b0
State PlayerReligionNotReceived::Test() {
    const auto context = queries_.player_id(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (type <= 0) return NotMet;
    const auto* row = queries_.game->GetReligion(type);
    if (!row) return Met;
    const auto age = Id(std::uint32_t(queries_.turn) - std::uint32_t(row->founded_turn));
    if (age < delay_) return NotMet;
    return received(*queries_.game, *context, type) ? NotMet : Met;
}

// Linux XP2 RVA 0x2388b00
void PlayerReligionNotReceived::OnCityChangedReligion(const ReligionCity* city, Id, Id) {
    if (owns(city, queries_.player_id(GetContext()))) Invalidate();
}

// Linux XP2 RVA 0x2386c00
State PlayerIsReligionFounder::Test() {
    const auto key = queries_.religion(GetContext());
    const auto* player = Player(GetSubject());
    if (!key || !player || !queries_.game) return NeverMet;
    if (player->IsReligionCreatedBy(key->type, key->founder, *queries_.game)) return AlwaysMet;
    return player->GetReligionInMajorityOfCities(*queries_.game) == key->type &&
           player->GainsFounderBeliefOfMajorityReligion() ? AlwaysMet : NeverMet;
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2374b40
const char* CityFollowsPantheon::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_PANTHEON"; }

// Linux XP2 RVA 0x2374b50
void CityFollowsPantheon::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2374d70
const char* CityFollowsReligion::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_RELIGION"; }

// Linux XP2 RVA 0x2374d80
void CityFollowsReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2379c10
const char* FoundedNoReligion::GetTypeName() { return "REQUIREMENT_FOUNDED_NO_RELIGION"; }

// Linux XP2 RVA 0x2379c20
void FoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23baef0
const char* PlayerFoundedNoReligion::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_NO_RELIGION"; }

// Linux XP2 RVA 0x23baf00
void PlayerFoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x237ef10
const char* PlayerFoundedOurReligion::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_OUR_RELIGION"; }

// Linux XP2 RVA 0x237ef20
void PlayerFoundedOurReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x237f1d0
const char* PlayerFoundedReligionWithBelief::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_RELIGION_WITH_BELIEF"; }

// Linux XP2 RVA 0x237f1e0
void PlayerFoundedReligionWithBelief::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2384c80
const char* PlayerHasPantheon::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_PANTHEON"; }

// Linux XP2 RVA 0x2384c90
void PlayerHasPantheon::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Player has Pantheon");
    info.Description("Does the player (subject) have the belief (context) as its pantheon?");
    info.ContextInterface<GameEffects::IBeliefInterface>();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2386be0
const char* PlayerIsReligionFounder::GetTypeName() { return "REQUIREMENT_PLAYER_IS_RELIGION_FOUNDER"; }

// Linux XP2 RVA 0x2386bf0
void PlayerIsReligionFounder::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2530550
void PlayerIsReligionFounder::Construct() {
    /* XP2 assembly
    0x2530550: push   rbx
    0x2530551: mov    rbx,rdi
    0x2530554: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x2530559: mov    rax,QWORD PTR [rip+0x15ec160]        # 3b1c6c0 <vtable for GameEffects::Requirements::PlayerIsReligionFounder+0xcf798>
    0x2530560: add    rax,0x10
    0x2530564: mov    QWORD PTR [rbx],rax
    0x2530567: pop    rbx
    0x2530568: ret
    */
    ::xp2::unimplemented(0x2530550);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23873e0
const char* PlayerMajorityReligionIsOwner::GetTypeName() { return "REQUIREMENT_PLAYER_MAJORITY_RELIGION_IS_OWNER"; }

// Linux XP2 RVA 0x23873f0
void PlayerMajorityReligionIsOwner::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23887e0
const char* PlayerReligionNotReceived::GetTypeName() { return "REQUIREMENT_PLAYER_RELIGION_NOT_RECEIVED"; }

// Linux XP2 RVA 0x23887f0
void PlayerReligionNotReceived::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2388b50
const char* PlayerReligionReceived::GetTypeName() { return "REQUIREMENT_PLAYER_RELIGION_RECEIVED"; }

// Linux XP2 RVA 0x2388b60
void PlayerReligionReceived::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

#include "c6/religion_requirements.hpp"
#include "c6/turn.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityFollowsPantheon
// XP2 pending 0x24fe310
c6::requirements::CityFollowsPantheon::CityFollowsPantheon() {
    throw "TODO: reconstruct 0x24fe310";
}
// XP2 pending 0x2374c10
c6::requirements::CityFollowsPantheon::~CityFollowsPantheon() {
    throw "TODO: reconstruct 0x2374c10";
}
// XP2 pending 0x2374c70
c6::requirements::CityFollowsPantheon::~CityFollowsPantheon() {
    throw "TODO: reconstruct 0x2374c70";
}
// XP2 pending 0x2374b40
const char * c6::requirements::CityFollowsPantheon::GetTypeName() {
    throw "TODO: reconstruct 0x2374b40";
}
// XP2 pending 0x2374b50
void c6::requirements::CityFollowsPantheon::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2374b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityFollowsReligion
// XP2 pending 0x24fed20
c6::requirements::CityFollowsReligion::CityFollowsReligion() {
    throw "TODO: reconstruct 0x24fed20";
}
// XP2 pending 0x2374e40
c6::requirements::CityFollowsReligion::~CityFollowsReligion() {
    throw "TODO: reconstruct 0x2374e40";
}
// XP2 pending 0x2374ea0
c6::requirements::CityFollowsReligion::~CityFollowsReligion() {
    throw "TODO: reconstruct 0x2374ea0";
}
// XP2 pending 0x2374d70
const char * c6::requirements::CityFollowsReligion::GetTypeName() {
    throw "TODO: reconstruct 0x2374d70";
}
// XP2 pending 0x2374d80
void c6::requirements::CityFollowsReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2374d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::FoundedNoReligion
// XP2 pending 0x250dbb0
c6::requirements::FoundedNoReligion::FoundedNoReligion() {
    throw "TODO: reconstruct 0x250dbb0";
}
// XP2 pending 0x2379ce0
c6::requirements::FoundedNoReligion::~FoundedNoReligion() {
    throw "TODO: reconstruct 0x2379ce0";
}
// XP2 pending 0x2379d40
c6::requirements::FoundedNoReligion::~FoundedNoReligion() {
    throw "TODO: reconstruct 0x2379d40";
}
// XP2 pending 0x2379c10
const char * c6::requirements::FoundedNoReligion::GetTypeName() {
    throw "TODO: reconstruct 0x2379c10";
}
// XP2 pending 0x2379c20
void c6::requirements::FoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2379c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedNoReligion
// XP2 pending 0x25bf5f0
c6::requirements::PlayerFoundedNoReligion::PlayerFoundedNoReligion() {
    throw "TODO: reconstruct 0x25bf5f0";
}
// XP2 pending 0x23bafc0
c6::requirements::PlayerFoundedNoReligion::~PlayerFoundedNoReligion() {
    throw "TODO: reconstruct 0x23bafc0";
}
// XP2 pending 0x23bb020
c6::requirements::PlayerFoundedNoReligion::~PlayerFoundedNoReligion() {
    throw "TODO: reconstruct 0x23bb020";
}
// XP2 pending 0x23baef0
const char * c6::requirements::PlayerFoundedNoReligion::GetTypeName() {
    throw "TODO: reconstruct 0x23baef0";
}
// XP2 pending 0x23baf00
void c6::requirements::PlayerFoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23baf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedOurReligion
// XP2 pending 0x251d240
c6::requirements::PlayerFoundedOurReligion::PlayerFoundedOurReligion() {
    throw "TODO: reconstruct 0x251d240";
}
// XP2 pending 0x237efe0
c6::requirements::PlayerFoundedOurReligion::~PlayerFoundedOurReligion() {
    throw "TODO: reconstruct 0x237efe0";
}
// XP2 pending 0x237f040
c6::requirements::PlayerFoundedOurReligion::~PlayerFoundedOurReligion() {
    throw "TODO: reconstruct 0x237f040";
}
// XP2 pending 0x237ef10
const char * c6::requirements::PlayerFoundedOurReligion::GetTypeName() {
    throw "TODO: reconstruct 0x237ef10";
}
// XP2 pending 0x237ef20
void c6::requirements::PlayerFoundedOurReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237ef20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedReligionWithBelief
// XP2 pending 0x251da50
c6::requirements::PlayerFoundedReligionWithBelief::PlayerFoundedReligionWithBelief() {
    throw "TODO: reconstruct 0x251da50";
}
// XP2 pending 0x237f300
c6::requirements::PlayerFoundedReligionWithBelief::~PlayerFoundedReligionWithBelief() {
    throw "TODO: reconstruct 0x237f300";
}
// XP2 pending 0x237f360
c6::requirements::PlayerFoundedReligionWithBelief::~PlayerFoundedReligionWithBelief() {
    throw "TODO: reconstruct 0x237f360";
}
// XP2 pending 0x237f1d0
const char * c6::requirements::PlayerFoundedReligionWithBelief::GetTypeName() {
    throw "TODO: reconstruct 0x237f1d0";
}
// XP2 pending 0x237f1e0
void c6::requirements::PlayerFoundedReligionWithBelief::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237f1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasPantheon
// XP2 pending 0x2528cb0
c6::requirements::PlayerHasPantheon::PlayerHasPantheon() {
    throw "TODO: reconstruct 0x2528cb0";
}
// XP2 pending 0x2384d70
c6::requirements::PlayerHasPantheon::~PlayerHasPantheon() {
    throw "TODO: reconstruct 0x2384d70";
}
// XP2 pending 0x2384dd0
c6::requirements::PlayerHasPantheon::~PlayerHasPantheon() {
    throw "TODO: reconstruct 0x2384dd0";
}
// XP2 pending 0x2384c80
const char * c6::requirements::PlayerHasPantheon::GetTypeName() {
    throw "TODO: reconstruct 0x2384c80";
}
// XP2 pending 0x2384c90
void c6::requirements::PlayerHasPantheon::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2384c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsReligionFounder
// XP2 pending 0x24352c0
c6::requirements::PlayerIsReligionFounder::~PlayerIsReligionFounder() {
    throw "TODO: reconstruct 0x24352c0";
}
// XP2 pending 0x2530550
c6::requirements::PlayerIsReligionFounder::PlayerIsReligionFounder() {
    throw "TODO: reconstruct 0x2530550";
}
// XP2 pending 0x2386be0
const char * c6::requirements::PlayerIsReligionFounder::GetTypeName() {
    throw "TODO: reconstruct 0x2386be0";
}
// XP2 pending 0x2386bf0
void c6::requirements::PlayerIsReligionFounder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2386bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMajorityReligionIsOwner
// XP2 pending 0x2532f10
c6::requirements::PlayerMajorityReligionIsOwner::PlayerMajorityReligionIsOwner() {
    throw "TODO: reconstruct 0x2532f10";
}
// XP2 pending 0x23874b0
c6::requirements::PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner() {
    throw "TODO: reconstruct 0x23874b0";
}
// XP2 pending 0x2387510
c6::requirements::PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner() {
    throw "TODO: reconstruct 0x2387510";
}
// XP2 pending 0x23873e0
const char * c6::requirements::PlayerMajorityReligionIsOwner::GetTypeName() {
    throw "TODO: reconstruct 0x23873e0";
}
// XP2 pending 0x23873f0
void c6::requirements::PlayerMajorityReligionIsOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23873f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerReligionNotReceived
// XP2 pending 0x2535f80
c6::requirements::PlayerReligionNotReceived::PlayerReligionNotReceived() {
    throw "TODO: reconstruct 0x2535f80";
}
// XP2 pending 0x2388930
c6::requirements::PlayerReligionNotReceived::~PlayerReligionNotReceived() {
    throw "TODO: reconstruct 0x2388930";
}
// XP2 pending 0x2388990
c6::requirements::PlayerReligionNotReceived::~PlayerReligionNotReceived() {
    throw "TODO: reconstruct 0x2388990";
}
// XP2 pending 0x23887e0
const char * c6::requirements::PlayerReligionNotReceived::GetTypeName() {
    throw "TODO: reconstruct 0x23887e0";
}
// XP2 pending 0x23887f0
void c6::requirements::PlayerReligionNotReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23887f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerReligionReceived
// XP2 pending 0x2536790
c6::requirements::PlayerReligionReceived::PlayerReligionReceived() {
    throw "TODO: reconstruct 0x2536790";
}
// XP2 pending 0x2388c20
c6::requirements::PlayerReligionReceived::~PlayerReligionReceived() {
    throw "TODO: reconstruct 0x2388c20";
}
// XP2 pending 0x2388c80
c6::requirements::PlayerReligionReceived::~PlayerReligionReceived() {
    throw "TODO: reconstruct 0x2388c80";
}
// XP2 pending 0x2388b50
const char * c6::requirements::PlayerReligionReceived::GetTypeName() {
    throw "TODO: reconstruct 0x2388b50";
}
// XP2 pending 0x2388b60
void c6::requirements::PlayerReligionReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2388b60";
}
#endif // XP2 scaffold

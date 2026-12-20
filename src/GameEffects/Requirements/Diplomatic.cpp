#include "Hex/EnumerateNeighborhood.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/Requirements/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameEffects/Requirements/CityEvent.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/Requirements/Treaty.hpp"

namespace Simulation::Requirements {

DiplomaticRequirement::DiplomaticRequirement(DiplomaticConditions& data)
    : RelationRequirement(data.cities.players, data.cities.world), data_(data) {}

DiplomaticArguments DiplomaticRequirement::Arguments(const Parameters& params) const {
    return data_.arguments ? data_.arguments(params) : DiplomaticArguments{};
}

bool DiplomaticConditions::Register(GameEffects::RequirementSystem& system, std::uint32_t type,
                                    std::string_view name) {
    GameEffects::RequirementSystem::Factory factory;
    if (name == GameEffects::Requirements::PlayerCivilized::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerCivilized>(*this); };
    else if (name == GameEffects::Requirements::PlayerIsNotWarmonger::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerIsNotWarmonger>(*this); };
    else if (name == GameEffects::Requirements::NearCultureBorder::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::NearCultureBorder>(*this); };
    else if (name == GameEffects::Requirements::PlayerIsSameReligion::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerIsSameReligion>(*this); };
    else if (name == GameEffects::Requirements::PlayerIsSharingInfo::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerIsSharingInfo>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2518530
PlayerCivilized::PlayerCivilized(Simulation::Requirements::DiplomaticConditions& events)
    : Simulation::Requirements::DiplomaticRequirement(events) {}

// Linux XP2 RVA 0x252fd00
PlayerIsNotWarmonger::PlayerIsNotWarmonger(Simulation::Requirements::DiplomaticConditions& events)
    : Simulation::Requirements::DiplomaticRequirement(events) {}

// Linux XP2 RVA 0x25b4f50
NearCultureBorder::NearCultureBorder(Simulation::Requirements::DiplomaticConditions& events)
    : Simulation::Requirements::DiplomaticRequirement(events) {}

// Linux XP2 RVA 0x25ca610
PlayerIsSameReligion::PlayerIsSameReligion(Simulation::Requirements::DiplomaticConditions& events)
    : Simulation::Requirements::DiplomaticRequirement(events) {}

// Linux XP2 RVA 0x25cbe10
PlayerIsSharingInfo::PlayerIsSharingInfo(Simulation::Requirements::DiplomaticConditions& events)
    : Simulation::Requirements::DiplomaticRequirement(events) {}

// Linux XP2 RVA 0x237c6f0
std::string_view PlayerCivilized::GetTypeName() { return "REQUIREMENT_PLAYER_CIVILIZED"; }

// Linux XP2 RVA 0x237c710
bool PlayerCivilized::OnInitialize(const Simulation::Requirements::Parameters& params) {
    Disconnect();
    const auto args = Arguments(params);
    cleared_ = args.cleared_camp_q8 >> 8;
    ignored_ = args.ignored_camp_q8 >> 8;
    distance_ = args.city_distance_q8 >> 8;
    threshold_ = args.threshold_q8 >> 8;
    below_ = args.below_threshold;
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2400270
        [this](const Simulation::Requirements::PlayerView* player) { OnTurnStarted(player); });
    return true;
}

// Linux XP2 RVA 0x237ca00
GameEffects::RequirementState PlayerCivilized::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || context->player.id == subject->player.id) return GameEffects::RequirementState::NotMet;
    const Int observer = context->player.id, other = subject->player.id;
    const auto cleared = data_.stats(observer).GetMetOtherPlayerClearedBanditCampCount(other);
    std::uint32_t ignored = 0;
    const auto& players = data_.settlements.players;
    if (const auto p = players.find(other); p != players.end()) {
        for (const auto& [id, city] : p->second.GetList())
            for (const auto& camp : data_.camps(observer))
                if (data_.plots.map.GetPlotDistance(city.GetLocation(), camp) <= distance_) ++ignored;
    }
    const Int score = static_cast<Int>(ignored) > 0
        ? static_cast<Int>((0u - ignored) * ignored_)
        : static_cast<Int>(std::uint32_t(cleared) * cleared_);
    return (below_ ? score < threshold_ : score > threshold_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237cc00
void PlayerCivilized::OnTurnStarted(const Simulation::Requirements::PlayerView* player) {
    const auto* observer = ResolvePlayer(GetContext());
    if (observer && player && observer->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x2386820
std::string_view PlayerIsNotWarmonger::GetTypeName() { return "REQUIREMENT_PLAYER_IS_NOT_WARMONGER"; }

// Linux XP2 RVA 0x2386840
bool PlayerIsNotWarmonger::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    const std::weak_ptr<PlayerIsNotWarmonger> weak = std::static_pointer_cast<PlayerIsNotWarmonger>(shared_from_this());
    // Linux XP2 RVA 0x23869b0
    // Linux XP2 RVA 0x2404640
    // Linux XP2 RVA 0x2386a00
    // Linux XP2 RVA 0x2404680
    auto started = [weak](const Simulation::Requirements::PlayerView* player) {
        if (auto self = weak.lock()) self->OnPlayerTurnStart(player);
    };
    handles_[0] = world_.started.Subscribe(std::move(started));
    return true;
}

// Linux XP2 RVA 0x2386a90
GameEffects::RequirementState PlayerIsNotWarmonger::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    const auto& observer = game.player(context->player.id);
    for (Int major : world_.majors)
        if (world_.alive(major) && observer.HasMet(major, game) &&
            game.player(major).GetWarmongerModifierWith(subject->player.id, game) != 0) return GameEffects::RequirementState::NotMet;
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x2386b70
void PlayerIsNotWarmonger::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && player && subject->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23b5ab0
std::string_view NearCultureBorder::GetTypeName() { return "REQUIREMENT_NEAR_CULTURE_BORDER"; }

// Linux XP2 RVA 0x23b5ad0
bool NearCultureBorder::OnInitialize(const Simulation::Requirements::Parameters& params) {
    Disconnect();
    const auto args = Arguments(params);
    distance_ = args.allowed_distance_q8 >> 8;
    units_ = args.units_q8 >> 8;
    lookback_ = args.lookback_q8 >> 8;
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24115a0
        [this](const Simulation::Requirements::PlayerView* player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x23b5d20
GameEffects::RequirementState NearCultureBorder::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    if (&context->player == &subject->player) return GameEffects::RequirementState::NeverMet;
    const Int observer = context->player.id, other = subject->player.id;
    const Int since = std::max(0, static_cast<Int>(std::uint32_t(world_.turn) - lookback_));
    auto& history = world_.relations.player(observer);
    if (history.GetIncursionsSince(other, 0x626c7a34, since) > 0) return GameEffects::RequirementState::NeverMet;
    if (distance_ < 0) return GameEffects::RequirementState::NotMet;
    const auto& plots = data_.plots;
    std::uint32_t domestic = 0, foreign = 0;
    for (const auto& type : data_.known_units(observer, other)) {
        if (type.trader || type.spy || type.formation == 2) continue;
        for (const auto& unit : type.observations) {
            if (unit.age > 2) continue;
            bool close = false;
            // Linux XP2 RVA 0x24115b0
            const auto visit = [&](const HEXVec_i& coord) {
                const auto* plot = plots.map.GetPlot(coord.i, coord.j);
                close |= plot && plots.plots.at(plot->index).GetOwner() == observer;
            };
            Hex::EnumerateNeighborhood({unit.location.x, unit.location.y}, unsigned(distance_), visit);
            if (!close) continue;
            const auto* plot = plots.map.GetPlot(unit.location);
            if (!plot) continue;
            if (plots.plots.at(plot->index).GetOwner() == other) ++domestic;
            else ++foreign;
        }
    }
    if (static_cast<Int>(foreign + static_cast<Int>(domestic) / 4) < units_) return GameEffects::RequirementState::NotMet;
    history.UpdatePromise(other, 0x9c55a0d8, data_.cities.promises);
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23b61d0
void NearCultureBorder::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && player && subject->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23bf730
std::string_view PlayerIsSameReligion::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_RELIGION"; }

// Linux XP2 RVA 0x23bf750
bool PlayerIsSameReligion::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = data_.cities.converted.Subscribe(
        // Linux XP2 RVA 0x2415040
        [this](View actor, View recipient, const Simulation::WorkerCityID&) { OnCityConverted(actor, recipient); });
    return true;
}

// Linux XP2 RVA 0x23bf880
GameEffects::RequirementState PlayerIsSameReligion::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && ArePlayersFollowingSameReligion(context->player.id, subject->player.id)
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bf900
bool PlayerIsSameReligion::ArePlayersFollowingSameReligion(Int first, Int second) const {
    const auto& game = data_.settlements.religions;
    auto faith = [&](Int player) {
        const auto& religion = data_.settlements.grants.players.at(player).religion;
        const auto founded = religion.GetReligionTypeCreated(game);
        return founded != -1 ? founded : religion.GetReligionInMajorityOfCities(game);
    };
    const auto a = faith(first);
    const auto b = faith(second);
    return a != -1 && b != -1 && a == b;
}

// Linux XP2 RVA 0x23bf990
void PlayerIsSameReligion::OnCityConverted(View, View recipient) {
    if (Involves(recipient.player.id)) Invalidate();
}

// Linux XP2 RVA 0x23bfe10
std::string_view PlayerIsSharingInfo::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SHARING_INFO"; }

// Linux XP2 RVA 0x23bfe30
bool PlayerIsSharingInfo::OnInitialize(const Simulation::Requirements::Parameters& params) {
    Disconnect();
    well_ = Arguments(params).sharing_well;
    // Linux XP2 RVA 0x2415200
    const auto changed = [this](View first, View second) { OnUpdate(first, second); };
    auto& t = data_.treaties;
    handles_[0] = t.borders.Subscribe(changed);
    handles_[1] = t.borders_ended.Subscribe(changed);
    handles_[2] = t.delegation.Subscribe(changed);
    handles_[3] = t.delegation_ended.Subscribe(changed);
    handles_[4] = t.embassy.Subscribe(changed);
    handles_[5] = t.embassy_ended.Subscribe(changed);
    handles_[6] = t.friendship.Subscribe(changed);
    handles_[7] = data_.friendship_ended.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23c03d0
GameEffects::RequirementState PlayerIsSharingInfo::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int a = context->player.id, b = subject->player.id;
    const auto& game = world_.relations;
    const auto& first = game.player(a);
    const auto& second = game.player(b);
    const bool borders = first.open_borders_from.at(b) || first.HasAllied(b, game) ||
                         first.HasPermanentAlliance(b, game);
    const Int count = first.HasDeclaredFriendship(b, game) + borders +
        first.HasDelegationAt(b) + first.HasEmbassyAt(b) +
        second.HasDelegationAt(a) + second.HasEmbassyAt(a);
    return (well_ ? count > 2 : count <= 1) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c0550
void PlayerIsSharingInfo::OnUpdate(View first, View second) {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return;
    const Int a = context->player.id, b = subject->player.id;
    if ((a == first.player.id && b == second.player.id) ||
        (a == second.player.id && b == first.player.id)) Invalidate();
}

// Linux XP2 RVA 0x23b5ac0
void NearCultureBorder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237c700
void PlayerCivilized::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2386830
void PlayerIsNotWarmonger::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bf740
void PlayerIsSameReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bfe20
void PlayerIsSharingInfo::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements

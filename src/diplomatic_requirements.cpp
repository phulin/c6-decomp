#include "c6/diplomatic_requirements.hpp"

#include "c6/city_event_requirements.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/found_city.hpp"
#include "c6/relations.hpp"
#include "c6/requirement_system.hpp"
#include "c6/stats.hpp"
#include "c6/treaty_requirements.hpp"

namespace c6::requirements {

DiplomaticRequirement::DiplomaticRequirement(DiplomaticConditions& data)
    : RelationRequirement(data.cities.players, data.cities.world), data_(data) {}

DiplomaticArguments DiplomaticRequirement::Arguments(const Parameters& params) const {
    return data_.arguments ? data_.arguments(params) : DiplomaticArguments{};
}

bool DiplomaticConditions::Register(modifiers::RequirementSystem& system, std::uint32_t type,
                                    std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == PlayerCivilized::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerCivilized>(*this); };
    else if (name == PlayerIsNotWarmonger::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerIsNotWarmonger>(*this); };
    else if (name == NearCultureBorder::GetTypeName())
        factory.create = [this] { return std::make_shared<NearCultureBorder>(*this); };
    else if (name == PlayerIsSameReligion::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerIsSameReligion>(*this); };
    else if (name == PlayerIsSharingInfo::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerIsSharingInfo>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

// Linux XP2 RVA 0x237c6f0
std::string_view PlayerCivilized::GetTypeName() { return "REQUIREMENT_PLAYER_CIVILIZED"; }

// Linux XP2 RVA 0x237c710
bool PlayerCivilized::OnInitialize(const Parameters& params) {
    Disconnect();
    const auto args = Arguments(params);
    cleared_ = args.cleared_camp_q8 >> 8;
    ignored_ = args.ignored_camp_q8 >> 8;
    distance_ = args.city_distance_q8 >> 8;
    threshold_ = args.threshold_q8 >> 8;
    below_ = args.below_threshold;
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2400270
        [this](const PlayerView* player) { OnTurnStarted(player); });
    return true;
}

// Linux XP2 RVA 0x237ca00
State PlayerCivilized::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || context->player.id == subject->player.id) return NotMet;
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
    return (below_ ? score < threshold_ : score > threshold_) ? Met : NotMet;
}

// Linux XP2 RVA 0x237cc00
void PlayerCivilized::OnTurnStarted(const PlayerView* player) {
    const auto* observer = ResolvePlayer(GetContext());
    if (observer && player && observer->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x2386820
std::string_view PlayerIsNotWarmonger::GetTypeName() { return "REQUIREMENT_PLAYER_IS_NOT_WARMONGER"; }

// Linux XP2 RVA 0x2386840
bool PlayerIsNotWarmonger::OnInitialize(const Parameters&) {
    Disconnect();
    const auto weak = weak_from_this();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2404680
        [weak](const PlayerView* player) {
            if (auto self = weak.lock()) static_cast<PlayerIsNotWarmonger&>(*self).OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x2386a90
State PlayerIsNotWarmonger::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    const auto& observer = game.player(context->player.id);
    for (Int major : world_.majors)
        if (world_.alive(major) && observer.HasMet(major, game) &&
            game.player(major).GetWarmongerModifierWith(subject->player.id, game) != 0) return NotMet;
    return Met;
}

// Linux XP2 RVA 0x2386b70
void PlayerIsNotWarmonger::OnPlayerTurnStart(const PlayerView* player) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && player && subject->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23b5ab0
std::string_view NearCultureBorder::GetTypeName() { return "REQUIREMENT_NEAR_CULTURE_BORDER"; }

// Linux XP2 RVA 0x23b5ad0
bool NearCultureBorder::OnInitialize(const Parameters& params) {
    Disconnect();
    const auto args = Arguments(params);
    distance_ = args.allowed_distance_q8 >> 8;
    units_ = args.units_q8 >> 8;
    lookback_ = args.lookback_q8 >> 8;
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24115a0
        [this](const PlayerView* player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x23b5d20
State NearCultureBorder::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    if (&context->player == &subject->player) return NeverMet;
    const Int observer = context->player.id, other = subject->player.id;
    const Int since = std::max(0, static_cast<Int>(std::uint32_t(world_.turn) - lookback_));
    auto& history = world_.relations.player(observer);
    if (history.GetIncursionsSince(other, 0x626c7a34, since) > 0) return NeverMet;
    if (distance_ < 0) return NotMet;
    const auto& plots = data_.plots;
    std::uint32_t domestic = 0, foreign = 0;
    for (const auto& type : data_.known_units(observer, other)) {
        if (type.trader || type.spy || type.formation == 2) continue;
        for (const auto& unit : type.observations) {
            if (unit.age > 2) continue;
            bool close = false;
            // Linux XP2 RVA 0x24115b0
            const auto visit = [&](PlotCoord coord) {
                const auto* plot = plots.map.GetPlot(coord);
                close |= plot && plots.plots.at(plot->index).GetOwner() == observer;
            };
            Hexspace::EnumerateNeighborhood(unit.location, distance_, visit);
            if (!close) continue;
            const auto* plot = plots.map.GetPlot(unit.location);
            if (!plot) continue;
            if (plots.plots.at(plot->index).GetOwner() == other) ++domestic;
            else ++foreign;
        }
    }
    if (static_cast<Int>(foreign + static_cast<Int>(domestic) / 4) < units_) return NotMet;
    history.UpdatePromise(other, 0x9c55a0d8, data_.cities.promises);
    return Met;
}

// Linux XP2 RVA 0x23b61d0
void NearCultureBorder::OnPlayerTurnStart(const PlayerView* player) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && player && subject->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23bf730
std::string_view PlayerIsSameReligion::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_RELIGION"; }

// Linux XP2 RVA 0x23bf750
bool PlayerIsSameReligion::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = data_.cities.converted.Subscribe(
        // Linux XP2 RVA 0x2415040
        [this](View actor, View recipient, const WorkerCityID&) { OnCityConverted(actor, recipient); });
    return true;
}

// Linux XP2 RVA 0x23bf880
State PlayerIsSameReligion::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && ArePlayersFollowingSameReligion(context->player.id, subject->player.id)
        ? Met : NotMet;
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
bool PlayerIsSharingInfo::OnInitialize(const Parameters& params) {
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
State PlayerIsSharingInfo::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int a = context->player.id, b = subject->player.id;
    const auto& game = world_.relations;
    const auto& first = game.player(a);
    const auto& second = game.player(b);
    const bool borders = first.open_borders_from.at(b) || first.HasAllied(b, game) ||
                         first.HasPermanentAlliance(b, game);
    const Int count = first.HasDeclaredFriendship(b, game) + borders +
        first.HasDelegationAt(b) + first.HasEmbassyAt(b) +
        second.HasDelegationAt(a) + second.HasEmbassyAt(a);
    return (well_ ? count > 2 : count <= 1) ? Met : NotMet;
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

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::NearCultureBorder
// XP2 pending 0x23b5ca0
c6::requirements::NearCultureBorder::~NearCultureBorder() {
    /* XP2 assembly
    0x23b5ca0: push   r15
    0x23b5ca2: push   r14
    0x23b5ca4: push   rbx
    0x23b5ca5: mov    rbx,rdi
    0x23b5ca8: mov    rax,QWORD PTR [rip+0x175bbb1]        # 3b11860 <vtable for GameEffects::Requirements::NearCultureBorder+0xdef40>
    0x23b5caf: add    rax,0x10
    0x23b5cb3: mov    QWORD PTR [rbx],rax
    0x23b5cb6: lea    r14,[rbx+0x88]
    0x23b5cbd: mov    rdi,r14
    0x23b5cc0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b5cc5: mov    rdi,r14
    0x23b5cc8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b5ccd: mov    rdi,rbx
    0x23b5cd0: pop    rbx
    0x23b5cd1: pop    r14
    0x23b5cd3: pop    r15
    0x23b5cd5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b5cda: mov    r15,rax
    0x23b5cdd: mov    rdi,r14
    0x23b5ce0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b5ce5: mov    rdi,rbx
    0x23b5ce8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b5ced: mov    rdi,r15
    0x23b5cf0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b5ca0";
}
// XP2 pending 0x23b5d00
c6::requirements::NearCultureBorder::~NearCultureBorder() {
    /* XP2 assembly
    0x23b5d00: push   rbx
    0x23b5d01: mov    rbx,rdi
    0x23b5d04: call   1e3ca60 <GameEffects::Requirements::NearCultureBorder::~NearCultureBorder()@plt>
    0x23b5d09: mov    rdi,rbx
    0x23b5d0c: pop    rbx
    0x23b5d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b5d00";
}
// XP2 pending 0x23b5ac0
void c6::requirements::NearCultureBorder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b5ac0: ret
    */
    throw "TODO: reconstruct 0x23b5ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCivilized
// XP2 pending 0x237c980
c6::requirements::PlayerCivilized::~PlayerCivilized() {
    /* XP2 assembly
    0x237c980: push   r15
    0x237c982: push   r14
    0x237c984: push   rbx
    0x237c985: mov    rbx,rdi
    0x237c988: mov    rax,QWORD PTR [rip+0x17a2f11]        # 3b1f8a0 <vtable for GameEffects::Requirements::PlayerCivilized+0xf3d90>
    0x237c98f: add    rax,0x10
    0x237c993: mov    QWORD PTR [rbx],rax
    0x237c996: lea    r14,[rbx+0xa0]
    0x237c99d: mov    rdi,r14
    0x237c9a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237c9a5: mov    rdi,r14
    0x237c9a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c9ad: mov    rdi,rbx
    0x237c9b0: pop    rbx
    0x237c9b1: pop    r14
    0x237c9b3: pop    r15
    0x237c9b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c9ba: mov    r15,rax
    0x237c9bd: mov    rdi,r14
    0x237c9c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c9c5: mov    rdi,rbx
    0x237c9c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c9cd: mov    rdi,r15
    0x237c9d0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237c980";
}
// XP2 pending 0x237c9e0
c6::requirements::PlayerCivilized::~PlayerCivilized() {
    /* XP2 assembly
    0x237c9e0: push   rbx
    0x237c9e1: mov    rbx,rdi
    0x237c9e4: call   1ea2020 <GameEffects::Requirements::PlayerCivilized::~PlayerCivilized()@plt>
    0x237c9e9: mov    rdi,rbx
    0x237c9ec: pop    rbx
    0x237c9ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237c9e0";
}
// XP2 pending 0x237c700
void c6::requirements::PlayerCivilized::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237c700: ret
    */
    throw "TODO: reconstruct 0x237c700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsNotWarmonger
// XP2 pending 0x2386a10
c6::requirements::PlayerIsNotWarmonger::~PlayerIsNotWarmonger() {
    /* XP2 assembly
    0x2386a10: push   r15
    0x2386a12: push   r14
    0x2386a14: push   rbx
    0x2386a15: mov    rbx,rdi
    0x2386a18: mov    rax,QWORD PTR [rip+0x17853b9]        # 3b0bdd8 <vtable for GameEffects::Requirements::PlayerIsNotWarmonger+0xde7f8>
    0x2386a1f: add    rax,0x10
    0x2386a23: mov    QWORD PTR [rbx],rax
    0x2386a26: lea    r14,[rbx+0x88]
    0x2386a2d: mov    rdi,r14
    0x2386a30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2386a35: mov    rdi,r14
    0x2386a38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386a3d: mov    rdi,rbx
    0x2386a40: pop    rbx
    0x2386a41: pop    r14
    0x2386a43: pop    r15
    0x2386a45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2386a4a: mov    r15,rax
    0x2386a4d: mov    rdi,r14
    0x2386a50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386a55: mov    rdi,rbx
    0x2386a58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2386a5d: mov    rdi,r15
    0x2386a60: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2386a10";
}
// XP2 pending 0x2386a70
c6::requirements::PlayerIsNotWarmonger::~PlayerIsNotWarmonger() {
    /* XP2 assembly
    0x2386a70: push   rbx
    0x2386a71: mov    rbx,rdi
    0x2386a74: call   1ef0390 <GameEffects::Requirements::PlayerIsNotWarmonger::~PlayerIsNotWarmonger()@plt>
    0x2386a79: mov    rdi,rbx
    0x2386a7c: pop    rbx
    0x2386a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2386a70";
}
// XP2 pending 0x2386830
void c6::requirements::PlayerIsNotWarmonger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386830: ret
    */
    throw "TODO: reconstruct 0x2386830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSameReligion
// XP2 pending 0x23bf800
c6::requirements::PlayerIsSameReligion::~PlayerIsSameReligion() {
    /* XP2 assembly
    0x23bf800: push   r15
    0x23bf802: push   r14
    0x23bf804: push   rbx
    0x23bf805: mov    rbx,rdi
    0x23bf808: mov    rax,QWORD PTR [rip+0x174fdd9]        # 3b0f5e8 <vtable for GameEffects::Requirements::PlayerIsSameReligion+0xdb128>
    0x23bf80f: add    rax,0x10
    0x23bf813: mov    QWORD PTR [rbx],rax
    0x23bf816: lea    r14,[rbx+0x88]
    0x23bf81d: mov    rdi,r14
    0x23bf820: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf825: mov    rdi,r14
    0x23bf828: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf82d: mov    rdi,rbx
    0x23bf830: pop    rbx
    0x23bf831: pop    r14
    0x23bf833: pop    r15
    0x23bf835: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf83a: mov    r15,rax
    0x23bf83d: mov    rdi,r14
    0x23bf840: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf845: mov    rdi,rbx
    0x23bf848: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf84d: mov    rdi,r15
    0x23bf850: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bf800";
}
// XP2 pending 0x23bf860
c6::requirements::PlayerIsSameReligion::~PlayerIsSameReligion() {
    /* XP2 assembly
    0x23bf860: push   rbx
    0x23bf861: mov    rbx,rdi
    0x23bf864: call   1e87190 <GameEffects::Requirements::PlayerIsSameReligion::~PlayerIsSameReligion()@plt>
    0x23bf869: mov    rdi,rbx
    0x23bf86c: pop    rbx
    0x23bf86d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bf860";
}
// XP2 pending 0x23bf740
void c6::requirements::PlayerIsSameReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bf740: ret
    */
    throw "TODO: reconstruct 0x23bf740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSharingInfo
// XP2 pending 0x23c0240
c6::requirements::PlayerIsSharingInfo::~PlayerIsSharingInfo() {
    /* XP2 assembly
    0x23c0240: push   rbp
    0x23c0241: push   r15
    0x23c0243: push   r14
    0x23c0245: push   r13
    0x23c0247: push   r12
    0x23c0249: push   rbx
    0x23c024a: sub    rsp,0x18
    0x23c024e: mov    rbx,rdi
    0x23c0251: mov    rax,QWORD PTR [rip+0x175a4e0]        # 3b1a738 <vtable for GameEffects::Requirements::PlayerIsSharingInfo+0xe60d8>
    0x23c0258: add    rax,0x10
    0x23c025c: mov    QWORD PTR [rbx],rax
    0x23c025f: lea    rdi,[rbx+0x88]
    0x23c0266: mov    QWORD PTR [rsp],rdi
    0x23c026a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c026f: lea    rdi,[rbx+0x98]
    0x23c0276: mov    QWORD PTR [rsp+0x10],rdi
    0x23c027b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c0280: lea    rdi,[rbx+0xa8]
    0x23c0287: mov    QWORD PTR [rsp+0x8],rdi
    0x23c028c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c0291: lea    r13,[rbx+0xb8]
    0x23c0298: mov    rdi,r13
    0x23c029b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02a0: lea    rbp,[rbx+0xc8]
    0x23c02a7: mov    rdi,rbp
    0x23c02aa: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02af: lea    r14,[rbx+0xd8]
    0x23c02b6: mov    rdi,r14
    0x23c02b9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02be: lea    r15,[rbx+0xe8]
    0x23c02c5: mov    rdi,r15
    0x23c02c8: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02cd: lea    r12,[rbx+0xf8]
    0x23c02d4: mov    rdi,r12
    0x23c02d7: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02dc: mov    rdi,r12
    0x23c02df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c02e4: mov    rdi,r15
    0x23c02e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c02ec: mov    rdi,r14
    0x23c02ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c02f4: mov    rdi,rbp
    0x23c02f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c02fc: mov    rdi,r13
    0x23c02ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0304: mov    rdi,QWORD PTR [rsp+0x8]
    0x23c0309: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c030e: mov    rdi,QWORD PTR [rsp+0x10]
    0x23c0313: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0318: mov    rdi,QWORD PTR [rsp]
    0x23c031c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0321: mov    rdi,rbx
    0x23c0324: add    rsp,0x18
    0x23c0328: pop    rbx
    0x23c0329: pop    r12
    0x23c032b: pop    r13
    0x23c032d: pop    r14
    0x23c032f: pop    r15
    0x23c0331: pop    rbp
    0x23c0332: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c0337: mov    rbp,rax
    0x23c033a: lea    rdi,[rbx+0xf8]
    0x23c0341: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0346: lea    rdi,[rbx+0xe8]
    0x23c034d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0352: lea    rdi,[rbx+0xd8]
    0x23c0359: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c035e: lea    rdi,[rbx+0xc8]
    0x23c0365: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c036a: lea    rdi,[rbx+0xb8]
    0x23c0371: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0376: lea    rdi,[rbx+0xa8]
    0x23c037d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0382: lea    rdi,[rbx+0x98]
    0x23c0389: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c038e: mov    rdi,QWORD PTR [rsp]
    0x23c0392: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0397: mov    rdi,rbx
    0x23c039a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c039f: mov    rdi,rbp
    0x23c03a2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c0240";
}
// XP2 pending 0x23c03b0
c6::requirements::PlayerIsSharingInfo::~PlayerIsSharingInfo() {
    /* XP2 assembly
    0x23c03b0: push   rbx
    0x23c03b1: mov    rbx,rdi
    0x23c03b4: call   1f9e600 <GameEffects::Requirements::PlayerIsSharingInfo::~PlayerIsSharingInfo()@plt>
    0x23c03b9: mov    rdi,rbx
    0x23c03bc: pop    rbx
    0x23c03bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c03b0";
}
// XP2 pending 0x23bfe20
void c6::requirements::PlayerIsSharingInfo::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bfe20: ret
    */
    throw "TODO: reconstruct 0x23bfe20";
}
#endif // XP2 scaffold

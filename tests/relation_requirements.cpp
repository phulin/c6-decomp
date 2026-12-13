#include "c6/relation_requirements.hpp"

#include "c6/congress.hpp"
#include "c6/relations.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
using Int = std::int32_t;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    diplomacy::DiplomaticRelations game{4};
    diplomacy::PlayerDiplomacy diplomacy[4];
    initialization::Player players[4];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]}, minor{players[3]};
    const PlayerView* views[4]{&a, &b, &c, &minor};
    Int turn = 19;
    Int majors[3]{0, 1, 2};
    bool living[4]{true, true, true, true};
    PlayerSignals signals;
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<Int> {
            if (o) return o->instance_id;
            return std::nullopt;
        },
        [this](Int id) { return id >= 0 && id < 4 ? views[id] : nullptr; }};
    RelationQueries r{game, turn, majors, [this](Int id) { return living[id]; }};
    Fixture() {
        for (Int i = 0; i < 4; ++i) {
            players[i].id = diplomacy[i].player = i;
            game.players[i] = &diplomacy[i];
        }
        game.level_two = 10;
        game.level_three = 20;
    }
    void war(Int a, Int b, Int type) {
        game.war_types[game.index(a,b)] = type;
        game.pairs[game.index(a,b)].war_turn = turn;
    }
    void alliance(Int a, Int b, Int type) { game.alliance_types[game.index(a,b)] = type; }
};

void contact_checks() {
    Fixture f;
    PlayerHasMet met(f.q, f.r);
    PlayerMetXTurnsAgo old(f.q, f.r), immediate(f.q, f.r, 255);
    check(met.Initialize(f.params) && old.Initialize(f.params) && immediate.Initialize(f.params) &&
          met.Test() == NotMet && old.Test() == NotMet, "unmet");
    f.r.started.Emit(&f.a);
    f.game.SetHasMet(0, 1, 10);
    f.r.met.Emit(f.a, f.c);
    check(!met.IsMet() && !immediate.IsMet(), "both players required");
    initialization::Player twin;
    twin.id = 1;
    PlayerView copy{twin};
    f.r.met.Emit(f.a, copy);
    check(!met.IsMet(), "meeting checks identity");
    f.r.met.Emit(f.b, f.a);
    check(met.GetState() == AlwaysMet && immediate.GetState() == AlwaysMet &&
          old.GetState() == NotMet, "reverse order and whole turns");
    ++f.turn;
    f.r.started.Emit(&f.b);
    check(!old.IsMet(), "subject turn ignored");
    f.r.started.Emit(&f.a);
    check(old.GetState() == AlwaysMet, "default ten turns inclusive");
    f.params.subject.reset();
    check(met.Initialize(f.params) && old.Initialize(f.params) && !met.IsMet() && !old.IsMet(),
          "missing subject interface");
}

void history() {
    Fixture f;
    PlayerAtWarAndHaveMet seen(f.q, f.r);
    f.war(1, 2, 5);
    check(seen.Initialize(f.params) && seen.Test() == NotMet && f.r.met_at_war.empty(),
          "contact required");
    f.war(1, 2, -1);
    f.war(1, 3, 0);
    f.game.SetHasMet(0, 1, f.turn);
    f.r.met.Emit(f.a, f.b);
    check(!seen.IsMet(), "minor excluded");
    f.war(1, 2, 0);
    f.r.war.Emit(f.a, f.c, 0, true);
    check(!seen.IsMet(), "only subject wars");
    f.r.war.Emit(f.c, f.b, 0, false);
    check(seen.GetState() == AlwaysMet && f.r.met_at_war.contains({0,1}),
          "meeting followed by war with third major");
    f.war(1, 2, -1);
    f.r.peace.Emit(f.b, f.c);
    PlayerAtWarAndHaveMet again(f.q, f.r);
    check(seen.Test() == AlwaysMet && again.Initialize(f.params) && again.IsMet(), "shared memory");
    std::swap(f.params.subject, f.params.context);
    check(again.Initialize(f.params) && !again.IsMet(), "directional memory");
    f.war(0, 2, 4);
    f.r.met.Emit(f.b, f.a);
    check(again.IsMet(), "war before meeting");
}

void peace() {
    Fixture f;
    PlayerIsAtPeace peace(f.q, f.r), delayed(f.q, f.r, 3 * 256 + 255);
    PlayerIsAtPeaceWithAllMajors all(f.q, f.r);
    PlayerIsAtWar war(f.q, f.r);
    check(peace.Initialize(f.params) && delayed.Initialize(f.params) && all.Initialize(f.params) &&
          war.Initialize(f.params) && !peace.IsMet() && all.IsMet() && !war.IsMet(), "initial peace");
    f.game.SetHasMet(0, 1, 19);
    f.r.met.Emit(f.a, f.b);
    check(peace.IsMet() && delayed.IsMet(), "initial date uses last war change");
    f.war(0, 1, 0);
    check(f.r.IsAtWarWith(0, 1) && !f.r.IsAtWarWith(0, -1) &&
          f.r.IsAtWarWithAnyMajorCiv(1), "war index zero");
    f.living[1] = false;
    check(!f.r.IsAtWarWith(0, 1) && all.Test() == Met, "defeated target");
    f.living[1] = true;
    f.r.war.Emit(f.c, f.minor, 2, false);
    check(all.IsMet() && peace.IsMet() && !war.IsMet(), "unrelated war");
    f.r.war.Emit(f.b, f.a, 0, true);
    check(!all.IsMet() && !peace.IsMet() && war.IsMet() && !delayed.IsMet(), "war signal");
    f.war(0, 1, -1);
    f.r.peace.Emit(f.a, f.b);
    check(all.IsMet() && peace.IsMet() && !delayed.IsMet() && !war.IsMet(), "peace signal");
    f.turn += 2;
    f.r.started.Emit(&f.a);
    check(!delayed.IsMet(), "before threshold");
    ++f.turn;
    f.r.started.Emit(&f.b);
    check(!delayed.IsMet(), "wait for context turn");
    f.r.started.Emit(&f.a);
    check(delayed.IsMet(), "minimum turns inclusive");
    f.war(0, 2, 1);
    f.r.war.Emit(f.c, f.a, 1, false);
    check(!all.IsMet() && peace.IsMet() && !war.IsMet(), "distinct context and subject wars");
    f.war(1, 3, 0);
    check(war.Test() == NotMet, "minor opponent");
    f.war(0, 2, -1);
    f.r.met.Emit(f.c, f.a);
    check(all.IsMet(), "contact can refresh all-major peace");
    f.war(0, 1, 1);
    f.r.started.Emit(&f.a);
    check(peace.IsMet() && !delayed.IsMet(), "only positive minimum subscribes to turns");
}

void alliances() {
    Fixture f;
    PlayerHasActiveAllianceOfAtLeastLevel active(f.q, f.r, 2 * 256 + 10);
    PlayerHasManyAlliances many(f.q, f.r), fewer(f.q, f.r, -256, true);
    check(active.Initialize(f.params) && many.Initialize(f.params) && fewer.Initialize(f.params) &&
          !active.IsMet() && !many.IsMet() && !fewer.IsMet(), "owner minimum");
    f.alliance(0, 3, 2);
    f.alliance(0, 2, 0);
    check(f.r.GetNumAlliances(0) == 1, "exclude minors, include type zero");
    f.r.started.Emit(nullptr);
    f.r.started.Emit(&f.b);
    check(!fewer.IsMet(), "no update on subject turn");
    f.r.started.Emit(&f.a);
    check(fewer.IsMet() && !many.IsMet(), "fewer alliances");
    f.diplomacy[1].alliance_points[2] = 10;
    check(active.Test() == NotMet, "level alone insufficient");
    f.alliance(1, 2, 1);
    f.r.allied.Emit(f.a, f.c, 1);
    check(!active.IsMet(), "unrelated alliance");
    f.r.allied.Emit(f.c, f.b, 1);
    f.r.started.Emit(&f.a);
    check(active.IsMet() && many.IsMet() && !fewer.IsMet(), "active alliance and tie");
    f.diplomacy[1].alliance_points[2] = 9;
    f.r.leveled.Emit(f.b, f.c, 3);
    check(!active.IsMet(), "use live points");
    f.diplomacy[1].alliance_points[2] = 20;
    f.r.leveled.Emit(f.c, f.b, 1);
    check(active.IsMet(), "level refresh");
    f.alliance(1, 2, -1);
    f.r.ended.Emit(f.b, f.c, 1);
    check(!active.IsMet(), "ended alliance");
}

void emergency_level() {
    Fixture f;
    congress::Emergency event;
    f.r.emergency = [&](const Object& o) { return o == f.params.context ? &event : nullptr; };
    PlayerAllianceLevelWithPlayer level(f.q, f.r, 3 * 256);
    event.data = {0, 2};
    f.diplomacy[1].alliance_points[2] = 20;
    check(level.Initialize(f.params) && !level.IsMet(), "wrong data kind");
    event.data_type = 1;
    f.r.leveled.Emit(f.b, f.a, 3);
    f.r.leveled.Emit(f.a, f.c, 3);
    check(!level.IsMet() && level.Test() == Met, "ordered pair required");
    f.r.leveled.Emit(f.a, f.b, 1);
    check(level.IsMet(), "second emergency member qualifies without active alliance");
    event.data.pop_back();
    level.OnAllianceLevelIncreased(0, 1, 2);
    check(!level.IsMet(), "roster updated");
}
} // namespace

int main() try {
    contact_checks();
    history();
    peace();
    alliances();
    emergency_level();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

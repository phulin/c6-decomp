#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Resources.hpp"

#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string_view>
#include <vector>

namespace Simulation {
struct CityTraining;
}

namespace GameCore::City { struct Districts; }

namespace Simulation {
struct UnitTraining;
}

namespace GameCore::Map::Improvement { struct Builder; }
namespace GameCore::Player { struct Congress; }
namespace GameCore::City { struct Instance; }
namespace Simulation::Harvest { struct World; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace Simulation::PlayerEffects { struct Bonuses; }
namespace Simulation::Relics { struct Player; }
namespace Simulation::Stats { struct Training; }
namespace GameCore::Trade { struct Manager; }
namespace GameCore::Unit { struct Manager; }

namespace Simulation::Village {

using Int = std::int32_t;
using Hash = std::uint32_t;
using Unit = GameCore::Unit::Instance;

struct Experience {
    GameCore::Unit::Experience& state;
    bool can_earn = true;
    std::optional<bool> xp2_can_earn{};
    Int& general_q8 = state.general_q8;
    Int& attacking_percent_q8 = state.attacking_q8;
    Int government_bonus = 0;
    const PlayerEffects::Bonuses* bonuses = nullptr;

    [[nodiscard]] bool CanEarnExperience() const;
    [[nodiscard]] Int GetExperienceModifier(bool attacking) const;
};

struct Plot {
    PlotCoord location;
    Int owner = -1;
    Hash city_id = Initialization::none;
};

}

namespace GameCore::Player { struct Goody_Hut; }

namespace Simulation::Village {
struct Subject {
    Int player;
    Unit* unit = nullptr;
    Hash city = Initialization::none;
    PlotCoord location = Initialization::invalid;
};

// One resolved modifier per entry, in definition order. Each attachment
// creates a fresh effect instance and discards its return value.
using Modifier = std::function<bool(GameCore::Player::Goody_Hut&, const Subject&)>;
}



namespace Simulation::Village {

struct AdjustUnitHeal {
    Int amount;
    bool operator()(GameCore::Player::Goody_Hut&, const Subject&) const;
};

}



namespace Simulation::Village {

struct AddFavor {
    GameCore::Player::Congress& player;
    Int amount;
    bool emergency = false;
    bool operator()(GameCore::Player::Goody_Hut&, const Subject&) const;
};

struct GrantPlayerRandomTechnology {
    Int count;
    bool operator()(GameCore::Player::Goody_Hut&, const Subject&) const;
};

}



namespace Simulation::Village {

struct Upgrade {
    GameCore::Map::Improvement::Builder& build;
    GameCore::Unit::Manager& lifetime;
    SkipTurn::Effects* operations = nullptr;
    std::function<void(Unit&, bool)> set_embarked{};
    std::function<void(Unit&)> processed{};
    Unit* GoodyHutUpgradeUnit(GameCore::Player::Goody_Hut&, Unit*) const;
};

}



namespace Simulation::Village {

using CityRecord = GameCore::City::Instance;
struct UnitNearestOwnerCity {
    Harvest::World& cities;
    std::function<bool(CityRecord&)> apply;
    bool GetItems(const Subject&, std::vector<CityRecord*>&) const;
    bool operator()(GameCore::Player::Goody_Hut&, const Subject&) const;
};

}



namespace Simulation::Village {

struct TrainingView {
    CityTraining& live;
    const UnitTraining* units;
    const GameCore::City::Districts* districts = nullptr;
};

}



namespace Simulation::Village {

struct SubType {
    Int index, weight; // Global collection index and weight within the parent.
    Int turn = 0, heal = 0;
    bool min_one_city = false, requires_unit = false, upgrade = false, experience = false;
    bool relic = false, trader = false;
    bool city_state = false, strategic_resources = false; // Resolved XP2 extension.
    Hash type_hash = 0, subtype_hash = 0;
    std::vector<Modifier> modifiers{};
};

struct Type {
    Int weight;
    Int improvement = -1; // Unresolved references apply to every improvement.
    std::vector<SubType> subtypes{};
};

struct Report {
    static constexpr Hash type = 0xc08fc0f9;
    Subject target;
    Hash type_hash, subtype_hash;
};

}

namespace GameCore::Player {

struct Goody_Hut {
    Goody_Hut(Simulation::Initialization::StartingGrants&, Instance* parent = nullptr);
    Instance* parent;
    Simulation::Initialization::StartingGrants& grants;
    std::vector<Simulation::Village::Type> types{}; // In GoodyHut collection order.
    std::vector<bool> ignore_turn{}; // StartEra flags by collection index.
    Simulation::Village::Int owner = -1;
    Simulation::Village::Hash archive_id = Simulation::Initialization::none;
    bool applying = false;
    std::vector<Simulation::Village::Int> player_goodies{};

    Simulation::Village::Int max_hit_points = 100, activation_experience = 5;
    std::set<Simulation::Village::Int> recon_types{}; // Types whose promotion class is PROMOTION_CLASS_RECON.
    Simulation::UnitStart* unit_start = nullptr;
    Simulation::Combat::HealthEffects* health_effects = nullptr;
    const Simulation::Relics::Player* relics = nullptr;
    const GameCore::Trade::Manager* trade = nullptr;
    const GameCore::Game::DiplomaticRelations* relations = nullptr;
    const GameCore::Map::Improvement::Yields* plots = nullptr;
    std::map<Simulation::Village::Int, Resources*> resources{};
    std::function<Simulation::Village::Experience&(const Simulation::Village::Unit&)> experience{};
    std::function<void(Simulation::Village::Unit&)> complete_movement{};
    std::function<void(Simulation::Village::Unit&, const Simulation::Village::SubType&)> unit_triggered{};
    std::function<void(const Simulation::Village::Plot&, const Simulation::Village::SubType&)> plot_triggered{};
    std::function<void(Simulation::Village::Report)> report{};

    // Supply the live participant flag if it differs from the configured slot.
    void Initialize(Simulation::Village::Int player, std::optional<bool> participant = {});
    void Reset();
    void Uninitialize();
    [[nodiscard]] bool GetIgnoreGoodyHutTurn() const;
    [[nodiscard]] Simulation::Village::Int GetUpgradeUnitTypeForGoodyHut(const Simulation::Village::Unit*) const;
    [[nodiscard]] bool CanUpgradeUnitWithGoodyHut(const Simulation::Village::Unit*) const;
    [[nodiscard]] bool IsValid(const Simulation::Village::SubType&, const Simulation::Village::Unit*, const Simulation::Village::Plot*) const;
    [[nodiscard]] const Simulation::Village::SubType* GetNewType(const Simulation::Village::Unit*, const Simulation::Village::Plot*, Simulation::Village::Int improvement);
    void OnUnitGoodyHutTriggered_AttachGameEffects(Simulation::Village::Unit*, const Simulation::Village::SubType*);
    void OnPlotGoodyHutTriggered_AttachGameEffects(const Simulation::Village::Plot*, const Simulation::Village::SubType*);
    void GrantRandomTechs(Simulation::Village::Int player, Simulation::Village::Int count);
    void ApplyGoodyHut(Simulation::Village::Unit*, const Simulation::Village::Plot*, Simulation::Village::Int improvement);

public:
    // XP2 declaration 0x2b06290
    void Destruct();
};

} // namespace GameCore::Player

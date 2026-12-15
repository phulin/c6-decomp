#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Simulation/Religion/Signals.hpp"
#include "Simulation/Religion/Store.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

#include <algorithm>
#include <limits>
#include <map>
#include <stdexcept>


namespace Simulation::Religion {
namespace {
using I32 = std::int32_t;
using I64 = std::int64_t;

I32 add(I32 a, I32 b) { return I32(I64{a} + b); }

Q8 whole(I32 n) { return Q8(I64{n} * 256); }

Id religion_for_stats(const ReligionStats& stats, bool founded_only) {
    const auto type = stats.owner.GetReligionTypeCreated(stats.game);
    if (type != none || founded_only) return type;
    return stats.owner.GetReligionInMajorityOfCities(stats.game);
}
}
}

namespace Simulation::Religion {

// Linux XP2 RVA 0x2956d30
Id BeliefDefinitions::GetTypeIndex(std::uint32_t index_or_hash) const {
    if (index_or_hash < hashes.size()) return Id(index_or_hash);
    if (index_or_hash <= 0x7ff) return none;
    const auto found = std::ranges::find(hashes, index_or_hash);
    return found == hashes.end() ? none : Id(found - hashes.begin());
}

Id BeliefDefinitions::GetIndex(std::uint32_t index_or_hash) const {
    return GetTypeIndex(index_or_hash);
}

}

namespace Simulation::Religion {

// Linux XP2 RVA 0x2b82e60
Id ReligionStats::GetNumBeliefsInReligion() const {
    const auto* founded = owner.GetReligionCreated(game);
    return founded ? Id(founded->beliefs.size()) : 0;
}

// Linux XP2 RVA 0x2b82780
I32 ReligionStats::GetNumCitiesFollowingReligion(bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() == type) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b829a0
I32 ReligionStats::GetNumFollowers(bool founded_only, bool include_minorities) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() == type || include_minorities) {
            count = add(count, city->GetNumFollowers(type));
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b82b40
I32 ReligionStats::GetNumForeignCitiesFollowingReligion(bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->parent->owner.id != owner.id && city->GetMajorityReligion() == type) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82cd0
I32 ReligionStats::GetNumForeignFollowers(bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->parent->owner.id != owner.id) count = add(count, city->GetNumFollowers(type));
    }
    return count;
}

// Linux XP2 RVA 0x2b82e90
I32 ReligionStats::GetNumDistrictsFollowingReligion(Id district, bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() != type) continue;
        const auto counts = city->parent->district_counts;
        if (district >= 0 && district < std::ssize(counts)) count = add(count, counts[district]);
    }
    return count;
}

// Linux XP2 RVA 0x2b82ff0
I32 ReligionStats::GetNumCitiesFollowingReligionWithWonder(bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() == type && city->parent->has_wonder) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b83140
I32 GetNumHolySitesFollowingReligion(const ReligionStats& stats, bool founded_only,
                                     std::span<const GameCore::Player::Religion* const> ever_alive) {
    const auto type = religion_for_stats(stats, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* player : ever_alive) {
        const auto* holy = player->GetHolyCity(stats.game);
        if (holy && holy->GetMajorityReligion() == type) count = add(count, 1);
    }
    return count;
}

}

namespace Simulation::Religion {

// Linux XP2 RVA 0x2be3af0
Q8 Rules::AdjustForGameSpeedInverted(Q8 amount) const {
    const auto divisor = whole(speed_percent);
    if (speed_percent <= 0 || !divisor) return amount;
    const auto scaled = (I64{amount} * whole(100)) / divisor;
    return Q8(std::clamp<I64>(scaled, std::numeric_limits<Q8>::min(), std::numeric_limits<Q8>::max()));
}

}

namespace Simulation::Religion {

ReligionStore::ReligionStore(std::span<const GameCore::Game::ReligionData> rows) : initial(rows) {}

ReligionStore::ReligionStore(const GameCore::Game::ReligionData* rows, std::size_t count) : initial(rows, count) {}

} // namespace Simulation::Religion

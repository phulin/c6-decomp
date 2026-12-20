#include "Simulation/Stats/Units.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Effects/GrantFreeUnitByDomain.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/City/Training.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b100
const char* GrantFreeUnitByDomain::GetTypeName() { return "EFFECT_GRANT_UNIT_BY_DOMAIN"; }

// Linux XP2 RVA 0x236b110
void GrantFreeUnitByDomain::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24e7b10
GrantFreeUnitByDomain::GrantFreeUnitByDomain() = default;

// Linux XP2 RVA 0x2434570
// Linux XP2 RVA 0x24345a0
GrantFreeUnitByDomain::~GrantFreeUnitByDomain() = default;

// Linux XP2 RVA 0x236b120
bool GrantFreeUnitByDomain::Initialize(const EffectParameters& parameters) {
    m_Domain = GameEffects::ArgumentProcessor(parameters).GetStringValue("UnitDomain", "");
    return true;
}

// Linux XP2 RVA 0x236b210
bool GrantFreeUnitByDomain::Apply(UnitReference object) {
    auto services = object->unit_services.lock();
    if (!services) return false;
    const auto owner = object->GetOwner();
    const auto& manager = Simulation::Initialization::UnitManager::ForPlayer(services->grants, owner);
    const auto& training = manager.training;
    const auto* live = training.creation;
    if (!live || live->owner != owner || &live->grants != &services->grants)
        throw std::logic_error("unbound unit creation for grant owner");

    auto& grants = live->grants;
    const auto domain = Simulation::NameToDomainType(GameCore::Utilities::MakeHash(m_Domain.c_str()));
    const auto type = live->stats.GetBestUnitOfDomain(domain, {grants.techs, grants.civics,
        [&training](int index) { return training.CanEverTrain(index); }});
    if (type == -1) return true;
    const auto* plot = object->GetPlot(*grants.game.map);
    if (!plot || !plot->GetLocation().IsValid()) return true;
    const auto* row = grants.At(type);
    if (!row) throw std::logic_error("missing selected unit definition");
    auto* unit = grants.InitUnit(owner, plot->GetLocation(), row->hash);
    if (!unit) return false;
    if (live->created) live->created(*unit, Simulation::Initialization::none);
    const auto& moving = manager.owner.movement.units.at(unit->id);
    live->stats.UnitConstructed({unit->health, unit->type, moving.domain, moving.ranged_combat,
                                moving.bombard_combat, 0, 0, unit->levied, unit->military_formation == -1});
    return true;
}

// Linux XP2 RVA 0x236b360
bool GrantFreeUnitByDomain::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x236b370
bool GrantFreeUnitByDomain::SupportsRemove() const {
    return false;
}

} // namespace GameEffects::Effects

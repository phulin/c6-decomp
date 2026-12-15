#include "GameEffects/Effects/Culture.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/ReferenceIndices.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Influence.hpp"
#include "Types/VectorErase.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Techs/Costs.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/City/Culture/TourismSort.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation::Civics {
namespace {

using Int = std::int32_t;

} // namespace
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343a00
bool AddCultureBombTrigger::Initialize(const GameCore::Player::CultureBombTrigger& arguments) {
    trigger = arguments;
    return true;
}

// Linux XP2 RVA 0x2343b30
bool AddCultureBombTrigger::Apply(GameCore::Player::Culture& culture) const {
    if (trigger.m_eBuilding != GameCore::BuildingTypes(-1))
        culture.AddBuildingCultureBombTrigger(int(trigger.m_eBuilding), trigger.m_bCapturesOwnedTerritory);
    else if (trigger.m_eDistrict != GameCore::DistrictTypes(-1))
        culture.AddDistrictCultureBombTrigger(int(trigger.m_eDistrict), trigger.m_bCapturesOwnedTerritory);
    else if (trigger.m_eImprovement != GameCore::ImprovementTypes(-1))
        culture.AddImprovementCultureBombTrigger(int(trigger.m_eImprovement), trigger.m_bCapturesOwnedTerritory);
    return true;
}

// Linux XP2 RVA 0x2343ba0
bool AddCultureBombTrigger::Remove(GameCore::Player::Culture&) const { return false; }

// Linux XP2 RVA 0x2343bb0
bool AddCultureBombTrigger::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23d8ae0
bool AllDistrictsCultureBomb::Initialize() { return true; }

// Linux XP2 RVA 0x23d8b00
bool AllDistrictsCultureBomb::Apply(GameCore::Player::Culture& culture, std::span<const Simulation::ZoningDefinition> rows) const {
    for (std::size_t i = 0; i < rows.size(); ++i)
        if (rows[i].present && !rows[i].internal && !rows[i].city_center)
            culture.AddDistrictCultureBombTrigger(static_cast<Simulation::Civics::Int>(i), true);
    return true;
}

// Linux XP2 RVA 0x23d8b80
bool AllDistrictsCultureBomb::Remove(GameCore::Player::Culture& culture, std::span<const Simulation::ZoningDefinition> rows) const {
    for (std::size_t i = 0; i < rows.size(); ++i)
        if (rows[i].present && !rows[i].internal && !rows[i].city_center)
            culture.RemoveDistrictCultureBombTrigger(static_cast<Simulation::Civics::Int>(i), true);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23439e0
const char* AddCultureBombTrigger::GetTypeName() { return "EFFECT_ADD_CULTURE_BOMB_TRIGGER"; }

// Linux XP2 RVA 0x23439f0
void AddCultureBombTrigger::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2468ff0
void AddCultureBombTrigger::Construct() {
    /* XP2 assembly
    0x2468ff0: push   rbx
    0x2468ff1: mov    rbx,rdi
    0x2468ff4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2468ff9: mov    rax,QWORD PTR [rip+0x16a2b88]        # 3b0bb88 <vtable for GameEffects::Effects::AddCultureBombTrigger+0xd21f0>
    0x2469000: add    rax,0x10
    0x2469004: mov    QWORD PTR [rbx],rax
    0x2469007: pop    rbx
    0x2469008: ret
    */
    ::xp2::unimplemented(0x2468ff0);
}

// Linux XP2 RVA 0x23d8ac0
const char* AllDistrictsCultureBomb::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_CULTURE_BOMB"; }

// Linux XP2 RVA 0x23d8ad0
void AllDistrictsCultureBomb::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2616910
void AllDistrictsCultureBomb::Construct() {
    /* XP2 assembly
    0x2616910: push   rbx
    0x2616911: mov    rbx,rdi
    0x2616914: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2616919: mov    rax,QWORD PTR [rip+0x14fafd0]        # 3b118f0 <vtable for GameEffects::Effects::AllDistrictsCultureBomb+0xb3c98>
    0x2616920: add    rax,0x10
    0x2616924: mov    QWORD PTR [rbx],rax
    0x2616927: pop    rbx
    0x2616928: ret
    */
    ::xp2::unimplemented(0x2616910);
}

} // namespace GameEffects::Effects

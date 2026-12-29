#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerSharesHomeContinent.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerOnNonHomeContinent.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

#include <cassert>

int main() {
    using namespace GameCore;
    using Player::ComponentID;
    using namespace GameEffects::Requirements;
    using GameEffects::RequirementState;

    // Inactive invalidations must preserve the cached result without resolving players.
    PlayerSharesHomeContinent shared;
    PlayerOnNonHomeContinent away;
    SimpleRequirement* requirements[] = {&shared, &away};
    for (auto* requirement : requirements) {
        assert(!requirement->IsActive());
        assert(requirement->GetState() == RequirementState::NotMet);
        requirement->ForceState(RequirementState::Met);
        requirement->Invalidate();
        assert(requirement->GetState() == RequirementState::Met);
    }

    const GameEffects::PlotYieldData plain(nullptr, nullptr, ImprovementTypes::NO_IMPROVEMENT);
    assert(plain.GetImprovementOverride() == ImprovementTypes::NO_IMPROVEMENT);
    assert(!plain.GetPlotLocation().IsValid());
    const auto improvement = static_cast<ImprovementTypes>(0);
    const GameEffects::PlotYieldData preview(nullptr, nullptr, improvement);
    assert(preview.GetImprovementOverride() == improvement);
    assert(!preview.GetPlotLocation().IsValid());

    const auto owner = static_cast<PlayerTypes>(0);
    Map::ComponentIDFixedVector occupants;
    occupants.push_back(ComponentID(PlayerTypes::NO_PLAYER, 1, ComponentID::UNIT));
    occupants.push_back(ComponentID(owner, ComponentID::INVALID_ID, ComponentID::UNIT));
    occupants.push_back(ComponentID(owner, 0, ComponentID::UNIT));
    const auto& ids = occupants;
    auto it = ids.begin();
    assert(it != ids.end() && !it->IsValid());
    ++it;
    assert(it != ids.end() && !it->IsValid());
    ++it;
    assert(it != ids.end() && it->IsValid() && it->GetOwner() == owner);
    assert(++it == ids.end());
}

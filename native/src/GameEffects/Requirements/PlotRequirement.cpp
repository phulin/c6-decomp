#include "GameEffects/Requirements/PlotRequirement.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238f1c0
bool PlotRequirement::PlotRequirement_OnInitialize(const GameEffects::RequirementParameters &) { return true; }

} // namespace GameEffects::Requirements

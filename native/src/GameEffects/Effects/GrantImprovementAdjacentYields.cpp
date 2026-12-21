#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantImprovementAdjacentYields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ae1f0
const char * GrantImprovementAdjacentYields::GetTypeName() { return "EFFECT_GRANT_IMPROVEMENT_ADJACENT_YIELDS"; }

// Linux XP2 RVA 0x23ae200
void GrantImprovementAdjacentYields::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ae210
bool GrantImprovementAdjacentYields::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iScalingFactor = args.GetNumericValue("ScalingFactor", 100).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/UnitTeleport.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371ca0
const char * UnitTeleport::GetTypeName() { return "EFFECT_UNIT_TELEPORT"; }

// Linux XP2 RVA 0x2371cb0
void UnitTeleport::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2371cc0
bool UnitTeleport::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iMinRange = args.GetNumericValue("MinRange", 0).AsInt();
    m_iMaxRange = args.GetNumericValue("MaxRange", 9999).AsInt();
    if (m_iMinRange < 0) m_iMinRange = 0;
    if (m_iMaxRange < 0) m_iMaxRange = 0;
    if (m_iMaxRange < m_iMinRange) m_iMaxRange = m_iMinRange;
    return true;
}

// Linux XP2 RVA 0x23720f0
bool UnitTeleport::Remove(GameEffects::UnitReference object) { return true; }

} // namespace GameEffects::Effects

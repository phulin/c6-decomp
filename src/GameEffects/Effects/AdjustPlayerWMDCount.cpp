#include "GameCore/Player/WMDs.hpp"
#include "GameEffects/Effects/AdjustPlayerWMDCount.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24a4490
AdjustPlayerWMDCount::AdjustPlayerWMDCount() = default;

// Linux XP2 RVA 0x23523d0
const char* AdjustPlayerWMDCount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WMD_COUNT"; }

// Linux XP2 RVA 0x23523e0
void AdjustPlayerWMDCount::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23523f0
bool AdjustPlayerWMDCount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eType = GameCore::WMDTypes(args.GetDefinitionIndex(
        "Type", GameCore::Definitions::GetWMDDefinitions(), UINT32_MAX));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23524b0
bool AdjustPlayerWMDCount::Apply(PlayerReference object) {
    object->EditWMDs().ChangeWeaponCount(m_eType, m_iAmount);
    object->game->GetSignals().wmd_built.Emit(object, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2352500
bool AdjustPlayerWMDCount::Remove(PlayerReference) {
    return false;
}

// Linux XP2 RVA 0x2352510
bool AdjustPlayerWMDCount::SupportsRemove() const {
    return false;
}

} // namespace GameEffects::Effects

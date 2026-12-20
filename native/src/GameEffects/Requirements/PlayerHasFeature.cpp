#include "GameEffects/Requirements/PlayerHasFeature.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2381a40
void PlayerHasFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2381cd0
// Linux XP2 RVA 0x2381d80
PlayerHasFeature::~PlayerHasFeature() {
    m_OnFeaturePlacedHandle.Unsubscribe();
    m_OnFeatureRemovedHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2381a30
const char* PlayerHasFeature::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_FEATURE";
}

} // namespace GameEffects::Requirements

#include "GameEffects/Requirements/EraIs.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379700
void EraIs::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379850
// Linux XP2 RVA 0x23798c0
EraIs::~EraIs() {
    m_OnGameEraChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23796f0
const char* EraIs::GetTypeName() {
    return "REQUIREMENT_ERA_IS";
}

} // namespace GameEffects::Requirements

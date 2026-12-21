#include "GameEffects/Requirements/PlayerBuiltWonder.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237c060
void PlayerBuiltWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237c1a0
// Linux XP2 RVA 0x237c200
PlayerBuiltWonder::~PlayerBuiltWonder() {
    m_OnBuildingConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237c050
const char* PlayerBuiltWonder::GetTypeName() {
    return "REQUIREMENT_PLAYER_BUILT_WONDER";
}

// Linux XP2 RVA 0x237c220
RequirementState PlayerBuiltWonder::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetNumWonders();
    const auto b = subject->GetStats().GetNumWonders();
    if (a > 0 || b > 0) {
        if (m_WonderRatio > 0) {
            if (b >= a * m_WonderRatio) return RequirementState::Met;
        } else {
            if (a >= -(b * m_WonderRatio)) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

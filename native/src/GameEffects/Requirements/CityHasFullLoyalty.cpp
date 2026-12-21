#include "GameEffects/Requirements/CityHasFullLoyalty.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "FixedPointT.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0950
const char * CityHasFullLoyalty::GetTypeName() { return "REQUIREMENT_CITY_HAS_FULL_LOYALTY"; }

// Linux XP2 RVA 0x23b0960
void CityHasFullLoyalty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b0b40
// Linux XP2 RVA 0x23b0ba0
CityHasFullLoyalty::~CityHasFullLoyalty() {
    m_OnCityLoyaltyScoreChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b0c50
void CityHasFullLoyalty::OnCityLoyaltyScoreChanged(const GameCore::City::Instance * city) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b0bc0
RequirementState CityHasFullLoyalty::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    if (!GameCore::Context::Globals::GetParameters()) return RequirementState::NotMet;
    const auto loyalty = city->GetCulturalIdentity().GetLoyalty();
    const auto maximum = GameCore::Context::Globals::GetParameters()->LOYALTY_MAXIMUM();
    return loyalty >= GameCore::FixedPoint(maximum)
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

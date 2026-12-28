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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/CityHasFullLoyalty.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0950
const char * CityHasFullLoyalty::GetTypeName() { return "REQUIREMENT_CITY_HAS_FULL_LOYALTY"; }

// Linux XP2 RVA 0x23b0960
void CityHasFullLoyalty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b0970
bool CityHasFullLoyalty::OnInitialize(const RequirementParameters& parameters) {
    std::weak_ptr<CityHasFullLoyalty> weak =
        std::static_pointer_cast<CityHasFullLoyalty>(shared_from_this());
    // Linux XP2 RVA 0x240f730
    auto changed = [weak](const GameCore::City::Instance* city) {
        if (const auto self = weak.lock()) self->OnCityLoyaltyScoreChanged(city);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityLoyaltyScoreChangedHandle = signals.OnCityLoyaltyScoreChanged.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23b0b40
// Linux XP2 RVA 0x23b0ba0
CityHasFullLoyalty::~CityHasFullLoyalty() {
    m_OnCityLoyaltyScoreChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b0c50
void CityHasFullLoyalty::OnCityLoyaltyScoreChanged(const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b0bc0
RequirementState CityHasFullLoyalty::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        const auto* city = view->GetCity();
        if (city && GameCore::Context::Globals::GetParameters()) {
            const auto loyalty = city->GetCulturalIdentity().GetLoyalty();
            const auto maximum = GameCore::Context::Globals::GetParameters()->LOYALTY_MAXIMUM();
            if (loyalty >= GameCore::FixedPoint(maximum)) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasFullLoyalty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasFullLoyalty>> autoregCityHasFullLoyalty;
}

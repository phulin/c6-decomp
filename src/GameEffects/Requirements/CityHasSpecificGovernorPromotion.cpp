#include "GameEffects/Requirements/CityHasSpecificGovernorPromotion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "au/GameEffects/Requirements/CityHasSpecificGovernorPromotion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1fb0
void CityHasSpecificGovernorPromotion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b2190
// Linux XP2 RVA 0x23b2210
CityHasSpecificGovernorPromotion::~CityHasSpecificGovernorPromotion() {
    m_OnGovernorEstablished.Unsubscribe();
    m_OnGovernorRemoved.Unsubscribe();
}

// Linux XP2 RVA 0x23b1fa0
const char* CityHasSpecificGovernorPromotion::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_SPECIFIC_GOVERNOR_PROMOTION_TYPE";
}

// Linux XP2 RVA 0x23b1fc0
bool CityHasSpecificGovernorPromotion::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Established = args.GetBooleanValue("Established", true);
    m_eGovernorPromotionType = GameCore::GovernorPromotionTypes(args.GetDefinitionIndex(
        "GovernorPromotionType", GameCore::Definitions::GetGovernorPromotionDefinitions(), UINT32_MAX));
    auto & signals = parameters.GameEffects.GetSignals();
    m_OnGovernorEstablished = signals.OnGovernorEstablished.Subscribe(
        // Linux XP2 RVA 0x2410030
        [this](const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city) {
            OnGovernorEstablished(governor, city);
        });
    m_OnGovernorRemoved = signals.OnGovernorRemovedFromCity.Subscribe(
        // Linux XP2 RVA 0x2410110
        [this](const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city) {
            OnGovernorRemoved(governor, city);
        });
    return true;
}

// Linux XP2 RVA 0x23b22e0
void CityHasSpecificGovernorPromotion::OnGovernorEstablished(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b2360
void CityHasSpecificGovernorPromotion::OnGovernorRemoved(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b2230
RequirementState CityHasSpecificGovernorPromotion::Test() {
    auto* view = GetSubject()->TryQueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    if (view) {
        auto* city = view->EditCity();
        if (city) {
            const auto& owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto* governor = GameCore::Player::Governors::Get(owner).GetAssignedGovernor(city);
            if (governor) {
                if (governor->IsEstablished() || !m_Established) {
                    if (governor->HasPromotion(m_eGovernorPromotionType))
                        return RequirementState::Met;
                }
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasSpecificGovernorPromotion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasSpecificGovernorPromotion>> autoregCityHasSpecificGovernorPromotion;
}

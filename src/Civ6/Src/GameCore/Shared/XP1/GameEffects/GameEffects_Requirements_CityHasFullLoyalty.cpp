#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasFullLoyalty.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasFullLoyalty>> autoregCityHasFullLoyalty;
}

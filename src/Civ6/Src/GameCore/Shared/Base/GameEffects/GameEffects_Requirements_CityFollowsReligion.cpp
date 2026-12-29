#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityFollowsReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/CityFollowsReligion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374d70
const char * CityFollowsReligion::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_RELIGION"; }

// Linux XP2 RVA 0x2374d80
void CityFollowsReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2374e40
// Linux XP2 RVA 0x2374ea0
CityFollowsReligion::~CityFollowsReligion() {
    m_OnCityChangesReligionEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2374fd0
void CityFollowsReligion::OnCityChangedReligion(
    const GameEffects::CityReference & city,
    const GameCore::ReligionTypes &,
    const GameCore::ReligionTypes &) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetID() == city->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2374d90
bool CityFollowsReligion::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityChangesReligionEventHandle = signals.OnCityChangesReligion.Subscribe(
        // Linux XP2 RVA 0x23fd920
        [this](GameCore::City::Instance* const& city, GameCore::ReligionTypes const& eBefore, GameCore::ReligionTypes const& eAfter) {
            OnCityChangedReligion(city, eBefore, eAfter);
        });
    return true;
}

// Linux XP2 RVA 0x2374ec0
RequirementState CityFollowsReligion::Test() {
    auto* cityInterface = GetSubject()->QueryInterface<ICityInterface>();
    if (cityInterface) {
        const auto* city = cityInterface->GetCity();
        if (city) {
            auto& kPlayer = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            auto* religionInterface = GetContext()->TryQueryInterface<IReligionInterface>();
            if (religionInterface) {
                auto religion = religionInterface->GetReligion();
                if (city->GetReligion().GetMajorityReligion() == std::get<1>(religion))
                    return RequirementState::Met;
                if (kPlayer.GetReligion().GainsAllFollowerBeliefs()) {
                    if (city->GetReligion().GetNumFollowers(std::get<1>(religion)) > 0)
                        return RequirementState::Met;
                }
            } else {
                auto* playerInterface = GetContext()->QueryInterface<IPlayerInterface>();
                if (playerInterface) {
                    auto* religion = playerInterface->GetPlayer()->GetReligion().GetReligionCreated();
                    if (religion && city->GetReligion().GetMajorityReligion() == religion->m_eReligion)
                        return RequirementState::Met;
                }
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityFollowsReligion>> autoregCityFollowsReligion;
}

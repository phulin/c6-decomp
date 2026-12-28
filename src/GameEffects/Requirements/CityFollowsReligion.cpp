#include "GameEffects/Requirements/CityFollowsReligion.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IReligionInterface.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityFollowsReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityFollowsReligion>> autoregCityFollowsReligion;
}

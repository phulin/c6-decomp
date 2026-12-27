#include "GameEffects/Requirements/PlayerPopulationLead.hpp"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerPopulationLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c2b20
const char * PlayerPopulationLead::GetTypeName() { return "REQUIREMENT_PLAYER_POPULATION_LEAD"; }

// Linux XP2 RVA 0x23c2b30
void PlayerPopulationLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c2b40
bool PlayerPopulationLead::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(5)).AsInt());
    m_PopulationRatio = args.GetNumericValue(
        "PopulationRatio", GameEffects::ArgumentNumeric(0)).AsFloat();

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityConstructedHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2416210
        [this](const GameCore::City::Instance* city, bool) {
            if (city) OnPopulationChanged();
        });
    m_OnCityPopulationChangedHandle = signals.OnCityPopulationChanged.Subscribe(
        // Linux XP2 RVA 0x24162f0
        [this](const GameCore::City::Instance* city, int) {
            if (city) OnPopulationChanged();
        });
    return true;
}

// Linux XP2 RVA 0x23c2ec0
void PlayerPopulationLead::OnPopulationChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x23c2d60
// Linux XP2 RVA 0x23c2de0
PlayerPopulationLead::~PlayerPopulationLead() {
    m_OnCityConstructedHandle.Unsubscribe();
    m_OnCityPopulationChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c2e00
RequirementState PlayerPopulationLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetPopulation();
    const auto b = subject->GetStats().GetPopulation();
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if (magnitude >= m_MinimumDelta) {
        if (m_PopulationRatio > 0) {
            if (b >= a * m_PopulationRatio) return RequirementState::Met;
        } else if (a >= -(b * m_PopulationRatio)) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerPopulationLead.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPopulationLead>> autoregPlayerPopulationLead;
}

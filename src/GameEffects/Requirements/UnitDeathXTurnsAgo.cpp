#include "GameEffects/Requirements/UnitDeathXTurnsAgo.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitDeathInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "au/GameEffects/Requirements/UnitDeathXTurnsAgo.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396530
void UnitDeathXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2396770
// Linux XP2 RVA 0x23967d0
UnitDeathXTurnsAgo::~UnitDeathXTurnsAgo() {
    m_OnTurnProgressed.Unsubscribe();
}

// Linux XP2 RVA 0x2396520
const char* UnitDeathXTurnsAgo::GetTypeName() {
    return "REQUIREMENT_UNITDEATH_X_TURNS_AGO";
}

// Linux XP2 RVA 0x2396540
bool UnitDeathXTurnsAgo::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_TurnDifference = arguments.GetNumericValue("Turns", FixedPointT<8>(0)).AsInt();
    m_bScale = arguments.GetBooleanValue("Scaling", false);
    const auto scalingType = arguments.GetStringValue("ScalingType", "");
    if (scalingType == "") {
        m_eScalingType = GameCore::GameSpeed_ScalingTypes::NO_SCALING;
    } else {
        m_eScalingType = static_cast<GameCore::GameSpeed_ScalingTypes>(
            GameCore::Utilities::MakeHash(scalingType.c_str()));
    }
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnTurnProgressed = signals.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2409830
        [this](unsigned int) {
            Invalidate();
        });
    return true;
}

// Linux XP2 RVA 0x23967f0
RequirementState UnitDeathXTurnsAgo::Test() {
    const auto* death = GetSubject()->QueryInterface<IUnitDeathInterface>();
    if (death) {
        const auto turn = static_cast<unsigned>(GameCore::Context::Globals::GetGame()->GetCurrentGameTurn());
        int delay = m_TurnDifference;
        if (m_bScale && m_eScalingType == GameCore::GameSpeed_ScalingTypes::NO_SCALING)
            delay = GameCore::Rules::Economic::Get().AdjustForGameSpeed(m_TurnDifference);
        if (m_bScale && m_eScalingType != GameCore::GameSpeed_ScalingTypes::NO_SCALING)
            delay = GameCore::Rules::Economic::Get().AdjustForGameSpeed(m_TurnDifference, m_eScalingType);
        if (static_cast<int>(turn - death->GetTurnOfDeath()) == delay) return RequirementState::Met;
        if (static_cast<int>(turn - death->GetTurnOfDeath()) > delay) return RequirementState::NeverMet;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitDeathXTurnsAgo.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>> autoregUnitDeathXTurnsAgo;
}

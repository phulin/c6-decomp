#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitDeathXTurnsAgo.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDeathXTurnsAgo>> autoregUnitDeathXTurnsAgo;
}

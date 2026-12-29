#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_SpecificLeaderEliminated.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/SpecificLeaderEliminated.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23917c0
void SpecificLeaderEliminated::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23918e0
// Linux XP2 RVA 0x2391940
SpecificLeaderEliminated::~SpecificLeaderEliminated() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23917b0
const char* SpecificLeaderEliminated::GetTypeName() {
    return "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED";
}

// Linux XP2 RVA 0x23917d0
bool SpecificLeaderEliminated::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eSpecificLeader = static_cast<GameCore::LeaderTypes>(arguments.GetDefinitionIndex(
        "LeaderType", GameCore::Definitions::GetLeaderDefinitions(), -1));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2407e80
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x2391a50
void SpecificLeaderEliminated::OnPlayerTurnStart(const GameEffects::PlayerReference &) {
    Invalidate();
}

// Linux XP2 RVA 0x2391960
RequirementState SpecificLeaderEliminated::Test() {
    const auto* view = GetContext()->QueryInterface<IGameInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* game = view->GetGame();
    if (!game || !game->IsInitialized()) return RequirementState::NotMet;
    for (const auto* player : game->GetPlayerManager().GetWasEverAlive()) {
        const auto id = player->GetConfiguration().GetLeaderTypeID();
        const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned>(id));
        if (static_cast<unsigned>(m_eSpecificLeader) == leader->GetCollectionIndex() && !player->IsAlive())
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::SpecificLeaderEliminated>> autoregSpecificLeaderEliminated;
}

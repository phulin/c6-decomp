#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_EraIs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/EraIs.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379700
void EraIs::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379850
// Linux XP2 RVA 0x23798c0
EraIs::~EraIs() {
    m_OnGameEraChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23796f0
const char* EraIs::GetTypeName() {
    return "REQUIREMENT_ERA_IS";
}

// Linux XP2 RVA 0x2379710
bool EraIs::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_EraChronologyIndex = args.GetDefinitionIndex(
        "EraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX);
    if (m_EraChronologyIndex != -1) {
        const auto* const pEraInfo = GameCore::Definitions::GetEraDefinitions().At(
            static_cast<unsigned>(m_EraChronologyIndex));
        if (pEraInfo) m_EraChronologyIndex = pEraInfo->GetChronologyIndex();
    }

    auto& kEvents = parameters.GameEffects.GetSignals();
    auto gameEraChangedListener =
        // Linux XP2 RVA 0x23ff750
        [this](GameCore::EraTypes oldEra, GameCore::EraTypes era) {
            OnGameEraChanged(oldEra, era);
        };
    m_OnGameEraChangedEventHandle = kEvents.OnGameEraChanged.Subscribe(gameEraChangedListener);
    return true;
}

// Linux XP2 RVA 0x23798e0
RequirementState EraIs::Test() {
    const auto eEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era) {
        const auto chronologyIndex = era->GetChronologyIndex();
        if (m_EraChronologyIndex == chronologyIndex)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2379980
void EraIs::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() == m_EraChronologyIndex) Invalidate();
}

// Linux XP2 RVA 0x2379930
void EraIs::OnPlayerChangeEra(GameCore::PlayerTypes playerID, GameCore::EraTypes, GameCore::EraTypes) {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (player && player->GetID() == playerID) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::EraIs>> autoregEraIs;
}

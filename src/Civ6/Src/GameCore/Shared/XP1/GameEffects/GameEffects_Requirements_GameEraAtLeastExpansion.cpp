#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_GameEraAtLeastExpansion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_AllianceSharesSecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerEraAtLeast.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/GameEraAtLeastExpansion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4de0
void GameEraAtLeastExpansion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4f30
// Linux XP2 RVA 0x23b4f90
GameEraAtLeastExpansion::~GameEraAtLeastExpansion() {
    m_OnGameEraChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b4dd0
const char* GameEraAtLeastExpansion::GetTypeName() {
    return "REQUIREMENT_GAME_ERA_ATLEAST_EXPANSION";
}

// Linux XP2 RVA 0x23b4df0
bool GameEraAtLeastExpansion::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_eraDefIndex = static_cast<GameCore::EraTypes>(args.GetDefinitionIndex(
        "EraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    if (m_eraDefIndex == static_cast<GameCore::EraTypes>(UINT32_MAX)) return false;

    const auto * era = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<unsigned>(m_eraDefIndex));
    if (era) m_minGameEraChronIndex = era->GetChronologyIndex();

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameEraChangedEventHandle = signals.OnGameEraChanged.Subscribe(
        [this](GameCore::EraTypes eOldEra, GameCore::EraTypes eEra) {
            OnGameEraChanged(eOldEra, eEra);
        });
    return true;
}

// Linux XP2 RVA 0x23b4fb0
RequirementState GameEraAtLeastExpansion::Test() {
    const auto eEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era) {
        const auto chronologyIndex = era->GetChronologyIndex();
        if (m_minGameEraChronIndex <= chronologyIndex)
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5000
void GameEraAtLeastExpansion::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() >= m_minGameEraChronIndex) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtLeastExpansion>> autoregGameEraAtLeastExpansion;
}

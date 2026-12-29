#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_GameEraIs.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_AllianceSharesSecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerEraAtLeast.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "au/GameEffects/Requirements/GameEraIs.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b52f0
bool GameEraIs::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_eraDefIndex = static_cast<GameCore::EraTypes>(args.GetDefinitionIndex(
        "EraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    if (static_cast<unsigned>(m_eraDefIndex) == UINT32_MAX) return false;

    const auto* era = GameCore::Definitions::GetEraDefinitions().Find(
        static_cast<unsigned>(m_eraDefIndex));
    if (era) m_iGameEraIs = era->GetChronologyIndex();

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameEraChangedEventHandle = signals.OnGameEraChanged.Subscribe(
        [this](GameCore::EraTypes oldEra, GameCore::EraTypes newEra) {
            OnGameEraChanged(oldEra, newEra);
        });
    return true;
}

// Linux XP2 RVA 0x23b52e0
void GameEraIs::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b5430
// Linux XP2 RVA 0x23b5490
GameEraIs::~GameEraIs() {
    m_OnGameEraChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b52d0
const char* GameEraIs::GetTypeName() {
    return "REQUIREMENT_GAME_ERA_IS";
}

// Linux XP2 RVA 0x23b54b0
RequirementState GameEraIs::Test() {
    const auto eEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era) {
        const auto chronology = era->GetChronologyIndex();
        if (m_iGameEraIs == chronology) return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5500
void GameEraIs::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() == m_iGameEraIs) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraIs>> autoregGameEraIs;
}

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerEraAtLeast.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/PlayerEraAtLeast.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237dfb0
bool PlayerEraAtLeast::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_EraChronologyIndex = args.GetDefinitionIndex(
        "EraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX);
    if (m_EraChronologyIndex != -1) {
        const auto* const pEraInfo = GameCore::Definitions::GetEraDefinitions().At(
            static_cast<unsigned>(m_EraChronologyIndex));
        if (pEraInfo) m_EraChronologyIndex = pEraInfo->GetChronologyIndex();
    }

    auto listener = [this](GameCore::PlayerTypes playerID, GameCore::EraTypes oldEra,
                           GameCore::EraTypes eraType) {
        // Linux XP2 RVA 0x2400890
        OnPlayerChangeEra(playerID, oldEra, eraType);
    };
    auto& e = parameters.GameEffects.GetSignals().OnPlayerChangeEra;
    m_OnPlayerChangedEraHandle = e.Subscribe(listener);
    return true;
}

// Linux XP2 RVA 0x237dfa0
void PlayerEraAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237e0f0
// Linux XP2 RVA 0x237e150
PlayerEraAtLeast::~PlayerEraAtLeast() {
    m_OnPlayerChangedEraHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237df90
const char* PlayerEraAtLeast::GetTypeName() {
    return "REQUIREMENT_PLAYER_ERA_AT_LEAST";
}

// Linux XP2 RVA 0x237e1e0
void PlayerEraAtLeast::OnPlayerChangeEra(GameCore::PlayerTypes playerID, GameCore::EraTypes, GameCore::EraTypes) {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (player && player->GetID() == playerID) Invalidate();
}

// Linux XP2 RVA 0x237e170
RequirementState PlayerEraAtLeast::Test() {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (const auto* player = view->GetPlayer()) {
            const auto eEra = player->GetEra();
            const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
            if (era && era->GetChronologyIndex() >= m_EraChronologyIndex)
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerEraAtLeast>> autoregPlayerEraAtLeast;
}

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_GameEraAtLeast.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Requirements/GameEraAtLeast.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a000
void GameEraAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a2c0
GameEffects::RequirementState GameEraAtLeast::Test() {
    return IsEraReached() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237a240
// Linux XP2 RVA 0x237a2a0
GameEraAtLeast::~GameEraAtLeast() {
    m_OnPlayerChangeEraEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237a100
bool GameEraAtLeast::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eraDefIndex = static_cast<GameCore::EraTypes>(arguments.GetDefinitionIndex(
        "MinGameEra", GameCore::Definitions::GetEraDefinitions(), 0xffffffff));
    if (m_eraDefIndex == static_cast<GameCore::EraTypes>(-1)) return false;

    const auto* era = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<unsigned>(m_eraDefIndex));
    if (era) m_minGameEraChronIndex = era->GetChronologyIndex();

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerChangeEraEventHandle = signals.OnPlayerChangeEra.Subscribe(
        // Linux XP2 RVA 0x23ffad0
        [this](GameCore::PlayerTypes player, GameCore::EraTypes oldEra, GameCore::EraTypes era) {
            OnPlayerChangeEra(player, oldEra, era);
        });
    return true;
}

// Linux XP2 RVA 0x2379ff0
const char* GameEraAtLeast::GetTypeName() {
    return "REQUIREMENT_GAME_ERA_ATLEAST";
}

// Linux XP2 RVA 0x237a2d0
void GameEraAtLeast::OnPlayerChangeEra(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes eEra) {
    const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
    if (era && era->GetChronologyIndex() >= m_minGameEraChronIndex) Invalidate();
}

// Linux XP2 RVA 0x237a050
bool GameEraAtLeast::IsEraReached() const {
    const auto* view = GetSubject()->QueryInterface<IGameInterface>();
    const auto* game = view ? view->GetGame() : nullptr;
    if (!game) return false;
    for (const auto* player : game->GetPlayerManager().GetAliveMajors()) {
        const auto eEra = player->GetEra();
        const auto* era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eEra));
        if (era && era->GetChronologyIndex() >= m_minGameEraChronIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x237a010
void GameEraAtLeast::PushTextArguments(LocalizedString& str) const {
    str.PushArgument(SubRequirementStateIcon(IsEraReached() ? SubRequirementState::Completed : SubRequirementState::InProgress));
    str.NameArgument(str.GetArgumentCount(), "StatusIcon");
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameEraAtLeast>> autoregGameEraAtLeast;
}

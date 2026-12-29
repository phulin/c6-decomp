#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasAtLeastNumCities.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerHasAtLeastNumCities.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bc000
const char * PlayerHasAtLeastNumCities::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUMBER_CITIES"; }

// Linux XP2 RVA 0x23bc010
void PlayerHasAtLeastNumCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bc020
bool PlayerHasAtLeastNumCities::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_iNumCities = arguments.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();

    // Linux XP2 RVA 0x2413a50
    const auto onCityOccupied = [this](GameCore::PlayerTypes oldOwner,
                                       const GameCore::City::Instance * city) {
        OnCityOccupied(oldOwner, city);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityOccupiedHandle = signals.OnCityOccupied.Subscribe(onCityOccupied);
    m_OnLastCityOccupiedHandle = signals.OnLastCityOccupied.Subscribe(onCityOccupied);
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2413b30
        [this](GameCore::City::Instance * city, bool) {
            OnCityBuilt(city);
        });
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2413c10
        [this](GameCore::City::Instance * city) {
            OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x23bc420
void PlayerHasAtLeastNumCities::OnCityOccupied(
    GameCore::PlayerTypes oldOwner, const GameCore::City::Instance * city) {
    auto * context = GetContext()->QueryInterface<IPlayerInterface>();
    auto * subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        auto * player = context->EditPlayer();
        player->GetDiplomacy();
        const auto subjectId = subject->GetPlayerId();
        const auto cityOwner = city->GetOwner();
        if ((subjectId == oldOwner || subjectId == cityOwner) &&
            player->GetID() == oldOwner) {
            Invalidate();
        }
    }
}

// Linux XP2 RVA 0x23bc4c0
void PlayerHasAtLeastNumCities::OnCityBuilt(GameCore::City::Instance * city) {
    auto * context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context) {
        auto * player = context->EditPlayer();
        player->GetDiplomacy();
        if (context->GetPlayerId() == city->GetOwner()) Invalidate();
    }
}

// Linux XP2 RVA 0x23bc520
void PlayerHasAtLeastNumCities::OnCityDestroyed(GameCore::City::Instance * city) {
    auto * subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (subject) {
        auto * context = GetContext()->QueryInterface<IPlayerInterface>();
        auto * player = context->EditPlayer();
        player->GetDiplomacy();
        if (subject->GetPlayerId() == city->GetOwner()) Invalidate();
    }
}

// Linux XP2 RVA 0x23bc2e0
// Linux XP2 RVA 0x23bc3b0
PlayerHasAtLeastNumCities::~PlayerHasAtLeastNumCities() {
    m_OnCityOccupiedHandle.Unsubscribe();
    m_OnLastCityOccupiedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bc3d0
RequirementState PlayerHasAtLeastNumCities::Test() {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (view->GetPlayer()->GetStats().GetNumCities() >= m_iNumCities)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumCities>> autoregPlayerHasAtLeastNumCities;
}

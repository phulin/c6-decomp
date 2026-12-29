#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerBuiltWonder.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerBuiltWonder.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237c060
void PlayerBuiltWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237c1a0
// Linux XP2 RVA 0x237c200
PlayerBuiltWonder::~PlayerBuiltWonder() {
    m_OnBuildingConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237c050
const char* PlayerBuiltWonder::GetTypeName() {
    return "REQUIREMENT_PLAYER_BUILT_WONDER";
}

// Linux XP2 RVA 0x237c070
bool PlayerBuiltWonder::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_WonderRatio = args.GetNumericValue("WonderRatio", FixedPointT<8>(0)).AsFloat();

    auto& gameEvents = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructedHandle = gameEvents.OnBuildingConstructed.Subscribe(
        // Linux XP2 RVA 0x2400070
        [this](GameCore::City::Instance* city, GameCore::BuildingTypes building, int, bool original) {
            if (city && original &&
                GameCore::Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building))->IsIsWonder())
                OnBuildingCompleted(city, building, false);
        });
    return true;
}

// Linux XP2 RVA 0x237c220
RequirementState PlayerBuiltWonder::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetNumWonders();
    const auto b = subject->GetStats().GetNumWonders();
    if (a > 0 || b > 0) {
        if (m_WonderRatio > 0) {
            if (b >= a * m_WonderRatio) return RequirementState::Met;
        } else {
            if (a >= -(b * m_WonderRatio)) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237c2d0
void PlayerBuiltWonder::OnBuildingCompleted(
    const GameCore::City::Instance* city,
    GameCore::BuildingTypes,
    bool) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == city->GetOwner() || subject->GetID() == city->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerBuiltWonder>> autoregPlayerBuiltWonder;
}

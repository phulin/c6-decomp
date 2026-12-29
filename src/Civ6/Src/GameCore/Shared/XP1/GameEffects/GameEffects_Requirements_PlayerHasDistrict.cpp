#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "au/GameEffects/Requirements/PlayerHasDistrict.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bcd50
const char * PlayerHasDistrict::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DISTRICT"; }

// Linux XP2 RVA 0x23bcd60
void PlayerHasDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bcd70
bool PlayerHasDistrict::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_eDistrict = static_cast<GameCore::DistrictTypes>(args.GetDefinitionIndex(
        "DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictConstructedHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x2413fa0
        [this](const GameCore::District::Instance* district, bool) {
#ifdef _MSC_VER
            OnDistrictCompleted(district, true);
#else
            OnDistrictCompleted(district, false);
#endif
        });
    return true;
}

// Linux XP2 RVA 0x23bce80
// Linux XP2 RVA 0x23bcee0
PlayerHasDistrict::~PlayerHasDistrict() {
    m_OnDistrictConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bcf00
RequirementState PlayerHasDistrict::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        const auto* player = view->GetPlayer();
        if (player && m_eDistrict != GameCore::DistrictTypes::NO_DISTRICT) {
            if (player->GetDistricts().GetNumDistrictsOfType(m_eDistrict, false, false) > 0)
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bcf70
void PlayerHasDistrict::OnDistrictCompleted(const GameCore::District::Instance* district, bool) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    const auto* player = view->GetPlayer();
    if (player && player->GetID() == district->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasDistrict.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDistrict>> autoregPlayerHasDistrict;
}

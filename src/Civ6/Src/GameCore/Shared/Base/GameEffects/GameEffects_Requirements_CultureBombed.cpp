#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CultureBombed.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameEffects/Requirements/CultureBombed.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2378170
const char * CultureBombed::GetTypeName() { return "REQUIREMENT_CULTURE_BOMBED"; }

// Linux XP2 RVA 0x2378180
void CultureBombed::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2378240
// Linux XP2 RVA 0x23782a0
CultureBombed::~CultureBombed() {
    m_OnCultureBombedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2378190
bool CultureBombed::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCultureBombedHandle = signals.OnPlotAcquiredFromCultureBomb.Subscribe(
        // Linux XP2 RVA 0x23fedf0
        [this](
            GameCore::PlayerTypes eConqueror,
            const GameCore::PlotCoord&,
            const GameCore::PlotCoord&,
            GameCore::BuildingTypes,
            GameCore::ImprovementTypes,
            GameCore::PlayerTypes eFormerOwner) {
            OnCultureBombed(eConqueror, eFormerOwner);
        });
    return true;
}

// Linux XP2 RVA 0x23782c0
RequirementState CultureBombed::Test() {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        if (target->EditPlayer()->GetDiplomacy().GetNumTilesCultureBombed(owner->GetPlayerId()) > 0)
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378330
void CultureBombed::OnCultureBombed(GameCore::PlayerTypes eConqueror, GameCore::PlayerTypes eFormerOwner) {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        auto* player = context->EditPlayer();
        player->GetDiplomacy();
        if (subject->GetPlayerId() == eConqueror && player->GetID() == eFormerOwner)
            Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CultureBombed>> autoregCultureBombed;
}

#include "GameEffects/Requirements/CultureBombed.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CultureBombed.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CultureBombed>> autoregCultureBombed;
}

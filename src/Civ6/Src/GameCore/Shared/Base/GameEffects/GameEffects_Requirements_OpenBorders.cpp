#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_OpenBorders.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/OpenBorders.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237ae70
void OpenBorders::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b100
// Linux XP2 RVA 0x237b1b0
OpenBorders::~OpenBorders() {
    m_OnEstablishedEventHandle.Unsubscribe();
    m_OnEndedEventHandle.Unsubscribe();
    m_OnOwnerTurnStarted.Unsubscribe();
}

// Linux XP2 RVA 0x237ae60
const char* OpenBorders::GetTypeName() {
    return "REQUIREMENT_OPEN_BORDERS";
}

// Linux XP2 RVA 0x237ae80
bool OpenBorders::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor argumentProcessor(parameters);
    m_gracePeriod = argumentProcessor.GetNumericValue("GracePeriod", FixedPointT<8>(0)).AsInt();

    auto* contextInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const int owner = contextInterface ? static_cast<int>(contextInterface->GetPlayer()->GetID()) : -1;
    // Linux XP2 RVA 0x23ffe70
    auto changed = [this](const GameCore::Player::Instance* receiver, const GameCore::Player::Instance* granter) {
        GameEffects::PlayerReference receiverReference = const_cast<GameCore::Player::Instance*>(receiver);
        GameEffects::PlayerReference granterReference = const_cast<GameCore::Player::Instance*>(granter);
        OnOpenBordersEstablished(receiverReference, granterReference);
    };
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnEstablishedEventHandle = signals_.OnOpenBordersDeclared.Subscribe(changed);
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnEndedEventHandle = signals_.OnOpenBordersEnded.Subscribe(changed);
    }
    if (m_gracePeriod > 0) {
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnOwnerTurnStarted = signals_.OnPlayerTurnStarted.Subscribe(
            // Linux XP2 RVA 0x23fff70
            [this, owner](GameEffects::PlayerReference player) {
                if (static_cast<int>(player->GetID()) == owner) OnPlayerTurnStarted(player);
            });
        }
    }
    return true;
}

// Linux XP2 RVA 0x237b1d0
GameEffects::RequirementState OpenBorders::Test() {
    auto* contextInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    auto* subjectInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
    if (contextInterface && subjectInterface) {
        const auto* context = contextInterface->GetPlayer();
        const auto* subject = subjectInterface->GetPlayer();
        GameCore::Context::Globals::GetMap();
        context->GetID();
        if (context->GetDiplomacy().HasOpenBordersFrom(subject->GetID())) return RequirementState::Met;
        if (m_gracePeriod > 0) {
            const auto elapsed = context->GetDiplomacy().GetTurnsSinceOpenBordersEnded(subject->GetID());
            if (elapsed >= 0 && elapsed < m_gracePeriod) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237b2c0
void OpenBorders::OnOpenBordersEstablished(const GameEffects::PlayerReference& receiver,
                                           const GameEffects::PlayerReference& granter) {
    const auto* context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == receiver->GetID() && subject && subject->GetID() == granter->GetID())
        Invalidate();
}

// Linux XP2 RVA 0x237b360
void OpenBorders::OnPlayerTurnStarted(const GameEffects::PlayerReference &) {
    Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpenBorders>> autoregOpenBorders;
}

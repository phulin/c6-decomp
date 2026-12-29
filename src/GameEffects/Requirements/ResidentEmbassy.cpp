#include "GameEffects/Requirements/ResidentEmbassy.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/ResidentEmbassy.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23914c0
void ResidentEmbassy::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23915e0
// Linux XP2 RVA 0x2391660
ResidentEmbassy::~ResidentEmbassy() {
    m_OnEstablishedEventHandle.Unsubscribe();
    m_OnEndedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23914b0
const char* ResidentEmbassy::GetTypeName() {
    return "REQUIREMENT_RESIDENT_EMBASSY";
}

// Linux XP2 RVA 0x2391710
void ResidentEmbassy::OnResidentEmbassyEstablished(
    const GameEffects::PlayerReference & sender,
    const GameEffects::PlayerReference & sendee) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == sendee->GetID() &&
        subject && subject->GetID() == sender->GetID())
        Invalidate();
}

// Linux XP2 RVA 0x2391680
RequirementState ResidentEmbassy::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        GameCore::Context::Globals::GetMap();
        owner->GetID();
        if (player->GetDiplomacy().HasEmbassyAt(owner->GetID()))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23914d0
bool ResidentEmbassy::OnInitialize(const RequirementParameters& parameters) {
    // Linux XP2 RVA 0x2407d80
    const auto changed = [this](const GameCore::Player::Instance* sender, const GameCore::Player::Instance* sendee) {
        OnResidentEmbassyEstablished(const_cast<GameCore::Player::Instance*>(sender),
                const_cast<GameCore::Player::Instance*>(sendee));
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnEstablishedEventHandle = signals.OnEmbassyEstablished.Subscribe(changed);
#ifdef _MSC_VER
    auto& endSignals = parameters.GameEffects.GetSignals();
#else
    auto& endSignals = signals;
#endif
    m_OnEndedEventHandle = endSignals.OnEmbassyEnded.Subscribe(changed);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/ResidentEmbassy.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::ResidentEmbassy>> autoregResidentEmbassy;
}

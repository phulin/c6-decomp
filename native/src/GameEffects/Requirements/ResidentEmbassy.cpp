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

} // namespace GameEffects::Requirements

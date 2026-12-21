#include "GameEffects/Requirements/CityTransferTypeMatches.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23779b0
const char * CityTransferTypeMatches::GetTypeName() { return "REQUIREMENT_CITY_TRANSFER_TYPE_MATCHES"; }

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23779c0
void CityTransferTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("CityTransferTypeMatches");
    info.SubjectInterface<GameEffects::ICityInterface>();
    info.Description("Requirement for filtering city acquisitions by type");
    info.Argument("TransferType")
        .Description("BY_COMBAT, BY_GIFT, BY_LIBERATION, BY_CULTURAL_IDENTITY, BY_SETTLER")
        .ArgumentType("text");
}

// Linux XP2 RVA 0x2377a20
bool CityTransferTypeMatches::OnInitialize(const RequirementParameters& parameters) {
    const GameCore::CityTransferTypes type = static_cast<GameCore::CityTransferTypes>(GameCore::Utilities::MakeHash(
        ArgumentProcessor(parameters).GetStringValue("TransferType", "").c_str()));
    const GameEffects::ICityInterface* view = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<GameEffects::ICityInterface>();
    const GameCore::City::Instance* city = view ? view->GetCity() : nullptr;
    SetState(city && city->GetOwner() != GameCore::PlayerTypes::NO_PLAYER && city->GetLastTransferType() == type
        ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

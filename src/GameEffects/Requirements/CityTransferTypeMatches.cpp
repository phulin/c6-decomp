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
#include "au/GameEffects/Requirements/CityTransferTypeMatches.cpp.h"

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
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT);
}

// Linux XP2 RVA 0x2377a20
bool CityTransferTypeMatches::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor args(parameters);
    const GameCore::CityTransferTypes type = static_cast<GameCore::CityTransferTypes>(GameCore::Utilities::MakeHash(
        args.GetStringValue("TransferType", "").c_str()));
    RequirementState state = RequirementState::NeverMet;
    ICityInterface* cityInterface = GetSubject()->QueryInterface<ICityInterface>();
    if (!cityInterface) cityInterface = GetContext()->QueryInterface<ICityInterface>();
    if (cityInterface) {
        const GameCore::City::Instance* city = cityInterface->GetCity();
        if (city) {
            const GameCore::PlayerTypes owner = city->GetOwner();
            if (owner != GameCore::PlayerTypes::NO_PLAYER && city->GetLastTransferType() == type)
                state = RequirementState::AlwaysMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityTransferTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityTransferTypeMatches>> autoregCityTransferTypeMatches;
}

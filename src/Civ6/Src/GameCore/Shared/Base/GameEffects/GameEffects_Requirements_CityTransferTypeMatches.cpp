#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityTransferTypeMatches.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23779b0
const char * CityTransferTypeMatches::GetTypeName() { return "REQUIREMENT_CITY_TRANSFER_TYPE_MATCHES"; }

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityTransferTypeMatches>> autoregCityTransferTypeMatches;
}

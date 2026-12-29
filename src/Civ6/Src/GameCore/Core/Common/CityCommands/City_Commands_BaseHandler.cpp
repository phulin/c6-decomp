#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "au/GameCore/City/Commands/BaseHandler.cpp.h"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x2819380
bool BaseHandler::MakeRequest(const ::Data::TypedVariantMap& kParameters, Request* pkRequest) const {
    pkRequest->eCommand = GetType();
    pkRequest->pkParameters = MakeParameters();
    if (const auto* flags = kParameters.FindVariant(0xc65a8ea6u))
        pkRequest->iFlags = flags->GetValue().m_iValue;
    if (pkRequest->pkParameters) {
        if (const auto* modifiers = kParameters.FindVariant(0x97b20a17u))
            pkRequest->pkParameters->uiModifiers = modifiers->GetValue().m_uiValue;
        pkRequest->pkParameters->Read(kParameters);
    }
    return true;
}

// Linux XP2 RVA 0x2819450
SharedParameters::InstanceRef BaseHandler::MakeParameters() const {
    return {};
}

// Linux XP2 RVA 0x2819290
void BaseHandler::Register(GameCore::CityCommandTypes eRegistration) {
    m_eCommandType = eRegistration;
}

// Linux XP2 RVA 0x28192a0
void BaseHandler::Start(GameCore::City::Instance* city, District::Instance* district, const Command&) {
    if (!city || city->GetOwner() != Context::Globals::GetLocalPlayer()) return;
    if (district) {
        Reporting::Event::Send(0x1d103404u, city->GetComponentID(),
            district->GetComponentID(), static_cast<int>(GetHash()), 0);
    } else {
        Reporting::Event::Send(0x1d103404u, city->GetComponentID(),
            city->GetDistrict().GetComponentID(), static_cast<int>(GetHash()), 0);
    }
}

} // namespace GameCore::City::Commands

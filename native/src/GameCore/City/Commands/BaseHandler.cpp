#include "GameCore/City/Commands/BaseHandler.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/SharedParameters/Instance.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x28198c0
BaseHandler::BaseHandler() noexcept = default;

// Linux XP2 RVA 0x2819460
GameCore::CityCommandTypes BaseHandler::GetType() const {
    return m_eCommandType;
}

// Linux XP2 RVA 0x2705d30
uint BaseHandler::GetHash() const {
    return m_uiCommandTypeHash;
}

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
        const Reporting::Event::Type event(0x1d103404u);
        const auto cityID = city->GetComponentID();
        const auto districtID = district->GetComponentID();
        Reporting::Event::Send(event, cityID, districtID, static_cast<int>(GetHash()), 0);
    } else {
        const Reporting::Event::Type event(0x1d103404u);
        const auto cityID = city->GetComponentID();
        const auto districtID = city->GetDistrict().GetComponentID();
        Reporting::Event::Send(event, cityID, districtID, static_cast<int>(GetHash()), 0);
    }
}

// Linux XP2 RVA 0x2705d00
// Linux XP2 RVA 0x2819470
BaseHandler::~BaseHandler() = default;

} // namespace GameCore::City::Commands

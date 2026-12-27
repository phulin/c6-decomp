#include "Localization/Functions.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Localization/String.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d0c0
BaseHandler::BaseHandler() noexcept = default;

// Linux XP2 RVA 0x2d7d1f0
uint BaseHandler::GetHash() const {
    return m_uiCommandTypeHash;
}

// Linux XP2 RVA 0x2d7d200
bool BaseHandler::GetResults(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return false;
}

// Linux XP2 RVA 0x2d7e7a0
bool BaseHandler::MakeRequest(const ::Data::TypedVariantMap& kParameters, Request* pkRequest) const {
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

// Linux XP2 RVA 0x2d7e870
SharedParameters::InstanceRef BaseHandler::MakeParameters() const {
    return {};
}

// Linux XP2 RVA 0x2d7e720
void BaseHandler::Register(GameCore::UnitCommandTypes eRegistration) {
    m_eCommandType = eRegistration;
}

// Linux XP2 RVA 0x2d7e730
void BaseHandler::Start(GameCore::Unit::Instance* unit, const Command&) {
    if (unit->GetOwner() != Context::Globals::GetLocalPlayer()) return;
    Reporting::Event::Send(Reporting::Event::Type(0xfc7db95eu, GetHash()),
                           unit->GetComponentID(), 0, 0);
}

// Linux XP2 RVA 0x2d7d1c0
// Linux XP2 RVA 0x2d7e940
BaseHandler::~BaseHandler() = default;

// Linux XP2 RVA 0x2d7e880
Localization::String BaseHandler::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text;
    if (const auto * pkDefinition = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash))
        text = Localization::Lookup(pkDefinition->GetHelp());
    return text;
}

} // namespace GameCore::Unit::Commands

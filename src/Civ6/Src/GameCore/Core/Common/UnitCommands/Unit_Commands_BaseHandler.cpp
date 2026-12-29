#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Unit/Commands/BaseHandler.cpp.h"

namespace GameCore::Unit::Commands {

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

} // namespace GameCore::Unit::Commands

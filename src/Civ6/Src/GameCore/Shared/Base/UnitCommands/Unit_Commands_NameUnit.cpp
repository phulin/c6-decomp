#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/NameUnit.cpp.h"

#include <cstring>

namespace GameCore::Unit::Commands {

static const int CurrentVersion_GameCore_Unit_Commands_NameUnit = 1;

// Linux XP2 RVA 0x2d8c9b0
void NameUnit::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8cb50
NameUnit::NameUnit() {
    m_uiCommandTypeHash = Types::NAME_UNIT;
}

// Linux XP2 RVA 0x2d8ca70
bool NameUnit::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion_GameCore_Unit_Commands_NameUnit;
    saveTo << uiModifiers;
    Serialization::operator<<(saveTo, sName);
    return true;
}

// Linux XP2 RVA 0x2d8cab0
bool NameUnit::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    Serialization::operator>>(loadFrom, sName);
    return true;
}

// Linux XP2 RVA 0x2d8cb70
bool NameUnit::CanStart(const GameCore::Unit::Instance* pkUnit,
                        const GameCore::Unit::Commands::Command&,
                        bool,
                        GameCore::Unit::Commands::ResultsType*) {
    if (!GameCore::Definitions::GetUnitCommandDefinitions().Find(GetHash()))
        return false;

    if (!pkUnit->IsCombat()) {
        const char* promotionClass = pkUnit->GetDefinition()->GetPromotionClass();
        if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_MONK") != 0)
            return false;
    }

    const auto* unitDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
        static_cast<uint32_t>(pkUnit->GetType()));
    if (unitDefinition && unitDefinition->IsImmediatelyName())
        return true;

    if (String::Base<String::UTF8>::EmptyString == pkUnit->GetExperience().GetVeteranName()) return pkUnit->GetExperience().GetLevel() > GameCore::Context::Globals::GetParameters()
                                   ->UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME();
    return false;
}

// Linux XP2 RVA 0x2d8cc60
void NameUnit::Start(GameCore::Unit::Instance* pkUnit,
                     const GameCore::Unit::Commands::Command& kCommand) {
    String::BasicU8 name(static_cast<const ClassParameters*>(kCommand.pkParameters.get())->sName);
    if (pkUnit) {
        pkUnit->EditExperience().SetVeteranName(name);
        auto* game = GameCore::Context::Globals::GetGame();
        auto& gameSignals = game->GetSignals();
        gameSignals.OnUnitNamed.Dispatch(pkUnit);
    }
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d8cdb0
SharedParameters::InstanceRef NameUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_NameUnit.cpp"),
        156, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8caf0
bool NameUnit::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (const auto* name = parameters.FindVariant(0xd98081f5u)) sName = name->GetAs<const char>();
    return true;
}

} // namespace GameCore::Unit::Commands

#include "GameCore/Unit/Commands/NameUnit.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/NameUnit.cpp.h"

#include <cstring>

extern template const char* const String::Base<String::UTF8>::EmptyString;

namespace GameCore::Unit::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d8ca30
GameCore::Unit::Commands::NameUnit * NameUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_NameUnit.cpp",
        24, 51, 0) NameUnit();
}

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
    saveTo << CurrentVersion;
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

    const auto& experience = pkUnit->GetExperience();
    if (experience.GetVeteranName() != String::Base<String::UTF8>::EmptyString)
        return false;

    return experience.GetLevel() > GameCore::Context::Globals::GetParameters()
                                   ->UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME();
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_NameUnit.cpp",
        156, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8caf0
bool NameUnit::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (const auto* name = parameters.FindVariant(0xd98081f5u)) sName = name->GetAs<const char>();
    return true;
}

} // namespace GameCore::Unit::Commands

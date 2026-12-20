#include "GameCore/Unit/Commands/NameUnit.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8ca30
GameCore::Unit::Commands::NameUnit * NameUnit::Create() { return new NameUnit(); }

// Linux XP2 RVA 0x2d8c9b0
void NameUnit::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8cb50
NameUnit::NameUnit() {
    m_uiCommandTypeHash = Types::NAME_UNIT;
}

// Linux XP2 RVA 0x2d8cdb0
SharedParameters::InstanceRef NameUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2d8caf0
bool NameUnit::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (const auto* name = parameters.FindVariant(0xd98081f5u)) sName = name->GetAs<const char>();
    return true;
}

} // namespace GameCore::Unit::Commands

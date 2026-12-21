#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8a8e0
GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * HeroTransformUnit::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d89da0
void HeroTransformUnit::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d89e20
HeroTransformUnit* HeroTransformUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_TransformUnit.cpp",
        40, 51, 0) HeroTransformUnit();
}

// Linux XP2 RVA 0x2d8a690
SharedParameters::InstanceRef HeroTransformUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_TransformUnit.cpp",
        203, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8a8d0
const HeroTransformUnit::ClassParameters* HeroTransformUnit::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d89e90
HeroTransformUnit::HeroTransformUnit() : m_iTargetUnitLifespan(10) {
    m_uiCommandTypeHash = Types::TRANSFORM_UNIT;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    m_uiTargetUnitTypeHash = Utilities::MakeHash("UNIT_QUESTING_KNIGHT");
    if (const auto* unit = Definitions::GetUnitDefinitions().Find(m_uiTargetUnitTypeHash))
        m_iTargetUnitLifespan = Rules::Units::Shared::Instance::GetUnitBaseLifespan(
            static_cast<UnitTypes>(unit->GetCollectionIndex()));
    Initialize();
}

} // namespace GameCore::Unit::Commands

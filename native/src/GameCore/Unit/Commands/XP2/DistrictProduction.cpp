#include "GameCore/Unit/Commands/XP2/DistrictProduction.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93100
void DistrictProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d93180
DistrictProduction* DistrictProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_DistrictProduction.cpp",
        34, 51, 0) DistrictProduction();
}

// Linux XP2 RVA 0x2d931f0
DistrictProduction::DistrictProduction() {
    m_uiCommandTypeHash = Types::DISTRICT_PRODUCTION;
}

} // namespace GameCore::Unit::Commands::XP2

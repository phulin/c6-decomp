#include "GameCore/Unit/Commands/HeroCompleteDistrict.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84650
void HeroCompleteDistrict::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d846d0
HeroCompleteDistrict* HeroCompleteDistrict::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CompleteDistrict.cpp",
        34, 51, 0) HeroCompleteDistrict();
}

// Linux XP2 RVA 0x2d84740
HeroCompleteDistrict::HeroCompleteDistrict() {
    m_uiCommandTypeHash = Types::COMPLETE_DISTRICT;
    m_iChargesRequired = 2;
    Initialize();
}

} // namespace GameCore::Unit::Commands

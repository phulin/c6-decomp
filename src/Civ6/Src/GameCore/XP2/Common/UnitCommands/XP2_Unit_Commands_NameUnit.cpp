#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/XP2/NameUnit.cpp.h"

#include <cstring>

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93770
void NameUnit::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d93880
bool NameUnit::CanStart(const GameCore::Unit::Instance* pkUnit,
                        const GameCore::Unit::Commands::Command&,
                        bool,
                        GameCore::Unit::Commands::ResultsType*) {
    if (!GameCore::Definitions::GetUnitCommandDefinitions().Find(GetHash()))
        return false;

    const auto& experience = pkUnit->GetExperience();
    if (experience.GetVeteranName() != String::Base<String::UTF8>::EmptyString)
        return false;

    if (GameCore::Rules::Tourism::CanEverTourismBomb(pkUnit) == true)
        return true;

    const auto* unitDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
        static_cast<uint32_t>(pkUnit->GetType()));
    if (unitDefinition && unitDefinition->IsImmediatelyName())
        return true;

    if (!pkUnit->IsCombat()) {
        const char* promotionClass = pkUnit->GetDefinition()->GetPromotionClass();
        if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_MONK") != 0)
            return false;
    }

    return experience.GetLevel() > GameCore::Context::Globals::GetParameters()
                                   ->UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME();
}

} // namespace GameCore::Unit::Commands::XP2

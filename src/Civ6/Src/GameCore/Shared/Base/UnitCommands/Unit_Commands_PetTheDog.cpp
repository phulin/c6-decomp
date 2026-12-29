#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/PetTheDog.cpp.h"

namespace Platform {
int strcmp(const char* szLeft, const char* szRight);
}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8df80
bool PetTheDog::CanStart(const GameCore::Unit::Instance* pkUnit,
                         const GameCore::Unit::Commands::Command&,
                         bool bIsExclusionTest,
                         GameCore::Unit::Commands::ResultsType* pkResults) {
    if (!pkUnit || !pkUnit->GetFormation() || !pkUnit->GetPlot() || !pkUnit->CanMove()) {
        return false;
    }

    const auto& units = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
        pkUnit->GetLayeredLocation());
    const auto* formation = pkUnit->GetFormation();
    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, units, false) >
        GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
        return false;
    }

    auto validUnit = m_eValidUnit;
    if (validUnit == GameCore::UnitTypes(-1)) {
        const auto* scout = GameCore::Definitions::GetUnitDefinitions().Find(
            GameCore::Utilities::MakeHash("UNIT_SCOUT"));
        if (scout) {
            validUnit = GameCore::UnitTypes(scout->GetCollectionIndex());
            m_eValidUnit = validUnit;
            if (validUnit == GameCore::UnitTypes(-1)) {
                return false;
            }
        } else {
            validUnit = m_eValidUnit;
            if (validUnit == GameCore::UnitTypes(-1)) {
                return false;
            }
        }
    }
    if (validUnit != pkUnit->GetType()) {
        return false;
    }
    if (bIsExclusionTest) {
        return true;
    }

    if (!m_bCheckedForCat) {
        if (GameCore::Context::Globals::GetConfiguration()) {
            {
                const auto enabledMods = GameCore::Context::Globals::GetConfiguration()->GetEnabledMods();
                for (const auto& mod : enabledMods) {
                    if (Platform::strcmp(mod.first, "0c0c1169-cc34-44a6-9db9-52ca4499a2cf") == 0) {
                        m_bCatEnabled = true;
                        break;
                    }
                }
            }
            m_bCheckedForCat = true;
        }
    }

    if (m_bCatEnabled) {
        const auto text = Localization::Lookup("LOC_UNITCOMMAND_PET_THE_CAT_DESCRIPTION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        return false;
    }
    return true;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void PetTheDog::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands

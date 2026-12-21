#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace Platform {
int strcmp(const char* szLeft, const char* szRight);
}

namespace Localization {
String Lookup(const char* key);
}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8df10
GameCore::Unit::Commands::PetTheDog * PetTheDog::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.cpp",
        24, 51, 0) PetTheDog();
}

// Linux XP2 RVA 0x2d8de90
void PetTheDog::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8df50
PetTheDog::PetTheDog() {
    m_uiCommandTypeHash = Types::PET_THE_DOG;
    m_eValidUnit = UnitTypes::NO_UNIT;
    m_bCheckedForCat = false;
    m_bCatEnabled = false;
}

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

// Linux XP2 RVA 0x2d8e190
void PetTheDog::Start(GameCore::Unit::Instance* pkUnit,
                      const GameCore::Unit::Commands::Command& kCommand) {
    GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xb6b48d9cu),
                                         pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0xe8cb814eu),
            GameCore::Reporting::Value(0xf0548bb7u, pkUnit->GetComponentID()),
            GameCore::Reporting::Value(0x6e3a8f43u,
                GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())));
    }
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands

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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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

void PetTheDog::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8df10
GameCore::Unit::Commands::PetTheDog * PetTheDog::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_PetTheDog.cpp"),
        24, 51, 0) PetTheDog();
}

// Linux XP2 RVA 0x2d8df50
PetTheDog::PetTheDog() {
    m_uiCommandTypeHash = Types::PET_THE_DOG;
    m_eValidUnit = UnitTypes::NO_UNIT;
    m_bCheckedForCat = false;
    m_bCatEnabled = false;
}

// Linux XP2 RVA 0x2d8e190
void PetTheDog::Start(GameCore::Unit::Instance* pkUnit,
                      const GameCore::Unit::Commands::Command& kCommand) {
    GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(0xb6b48d9cu,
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

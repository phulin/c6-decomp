#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include <cstring>

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93770
void NameUnit::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d937f0
GameCore::Unit::Commands::XP2::NameUnit * NameUnit::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Common\UnitCommands\XP2_Unit_Commands_NameUnit.cpp)", "XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.cpp"),
        28, 51, 0) NameUnit();
}

// Linux XP2 RVA 0x2d93860
NameUnit::NameUnit() {
    m_uiCommandTypeHash = Types::NAME_UNIT;
}

// Linux XP2 RVA 0x2d93880
bool NameUnit::CanStart(const GameCore::Unit::Instance* pkUnit,
                        const GameCore::Unit::Commands::Command&,
                        bool,
                        GameCore::Unit::Commands::ResultsType*) {
    if (GameCore::Definitions::GetUnitCommandDefinitions().Find(GetHash())) {
        const auto& experience = pkUnit->GetExperience();
        if (experience.GetVeteranName() != String::Base<String::UTF8>::EmptyString) return false;
        if (GameCore::Rules::Tourism::CanEverTourismBomb(pkUnit) == true) return true;

        const auto* unitDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
            static_cast<uint32_t>(pkUnit->GetType()));
        if (unitDefinition && unitDefinition->IsImmediatelyName()) return true;

        if (!pkUnit->IsCombat()) {
            const char* promotionClass = pkUnit->GetDefinition()->GetPromotionClass();
            if (promotionClass != nullptr && strcmp(promotionClass, "PROMOTION_CLASS_MONK") != 0) return false;
        }

        if (experience.GetLevel() > GameCore::Context::Globals::GetParameters()->UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME())
            return true;
        return false;
    }
    return false;
}

} // namespace GameCore::Unit::Commands::XP2

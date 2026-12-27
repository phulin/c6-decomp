#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Tourism.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/XP2/NameUnit.cpp.h"

#include <cstring>

extern template const char* const String::Base<String::UTF8>::EmptyString;

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d937f0
GameCore::Unit::Commands::XP2::NameUnit * NameUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.cpp",
        28, 51, 0) NameUnit();
}

// Linux XP2 RVA 0x2d93860
NameUnit::NameUnit() {
    m_uiCommandTypeHash = Types::NAME_UNIT;
}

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

    if (GameCore::Rules::Tourism::CanEverTourismBomb(pkUnit))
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

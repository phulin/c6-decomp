#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Values.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5dcd0
bool MapScriptHandler::Validate(const GameCore::Player::ComponentID& kID, const char*) { return kID.GetID() == 0x6ced5ca0u; }

// Linux XP2 RVA 0x2d5dcf0
bool MapScriptHandler::SetOriginal(const GameCore::Player::ComponentID&, ValueEntry& kEntry) {
    const auto& map = GameCore::Configuration::Map::GetInstance();
    ::String::Buffer<1300, ::String::ASCII> script;
    map.GetScript(script.GetBufferWriter(), script.GetBufferSize());
    kEntry.SetValue(script.c_str());
    return true;
}

// Linux XP2 RVA 0x2d5ddb0
bool MapScriptHandler::SetTarget(const GameCore::Player::ComponentID&, const ValueEntry& kValue) {
    const char* script = static_cast<const char*>(kValue.GetValue());
    GameCore::Configuration::Map::EditInstance().SetScript(script);
    return true;
}

// Linux XP2 RVA 0x2d5dde0
bool RulesetHandler::Validate(const GameCore::Player::ComponentID& kID, const char*) { return kID.GetID() == 0xc45925deu; }

// Linux XP2 RVA 0x2d5de00
bool RulesetHandler::SetOriginal(const GameCore::Player::ComponentID&, ValueEntry& kEntry) {
    kEntry.SetValue(GameCore::Configuration::Game::GetInstance().GetRuleSet());
    return true;
}

// Linux XP2 RVA 0x2d5de20
bool RulesetHandler::SetTarget(const GameCore::Player::ComponentID&, const ValueEntry& kValue) {
    const char* ruleset = static_cast<const char*>(kValue.GetValue());
    GameCore::Configuration::Game::EditInstance().SetRuleSet(ruleset);
    return true;
}

} // namespace GameCore::WorldBuilder::Configuration

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Values.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"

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

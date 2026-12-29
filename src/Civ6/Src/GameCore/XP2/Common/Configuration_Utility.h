#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariant; }
namespace Data { class TypedVariantMap; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Configuration {

class Utility {
public:
    // XP2 declaration 0x28ec460
    static ::Data::TypedVariant * SetDefaultValue(::Data::TypedVariantMap * pkMap, ::Data::VariantKey key, int iValue, bool bForce);
    // XP2 declaration 0x28ec4c0
    static ::Data::TypedVariant * SetDefaultValue(::Data::TypedVariantMap * pkMap, ::Data::VariantKey key, uint uiValue, bool bForce);
    // XP2 declaration 0x28ec520
    static ::Data::TypedVariant * SetDefaultValue(::Data::TypedVariantMap * pkMap, ::Data::VariantKey key, float fValue, bool bForce);
};

} // namespace GameCore::Configuration

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Configuration::Detail {

constexpr bool IsNetworkMode(GameModeTypes mode) {
    return mode == GameModeTypes::CROSSPLAY || mode == GameModeTypes::LAN ||
           mode == GameModeTypes::NETWORKMULTIPLAYER || mode == GameModeTypes::INTERNET;
}

constexpr bool IsParticipant(SlotStatus status) {
    return status == SlotStatus::SS_COMPUTER || status == SlotStatus::SS_TAKEN;
}

constexpr bool IsAvailable(SlotStatus status) {
    return status == SlotStatus::SS_OPEN || status == SlotStatus::SS_CANDIDATE_COMPUTER;
}

constexpr bool IsPossibleParticipant(SlotStatus status) {
    return IsParticipant(status) || IsAvailable(status);
}

} // namespace GameCore::Configuration::Detail

namespace GameCore::Configuration::Game { class Instance; }

namespace GameCore::Configuration::Game::Resolver {

// XP2 declaration 0x28e7180
bool CITY_STATE_COUNT(GameCore::Configuration::Game::Instance & kConfig);
// XP2 declaration 0x28e7840
bool FREE_CITIES(GameCore::Configuration::Game::Instance & kConfig);
// XP2 declaration 0x28e6f60
bool NO_BARBARIANS(GameCore::Configuration::Game::Instance & kConfig);
// XP2 declaration 0x28e7460
bool RandomCityStates(GameCore::Configuration::Game::Instance & kConfig);

} // namespace GameCore::Configuration::Game::Resolver

#pragma once

#include "xp2/types.hpp"

#include <functional>
#include <tuple>

namespace GameEffects {

// XP2 declaration 0x23289e0
GameEffects::ObjectPool * GetObjectPool();
// XP2 declaration 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState);
// XP2 declaration 0x23ddac0
GameEffects::ModifierObjectReference GetModifierObject(int instanceId);
// XP2 declaration 0x241d5b0
void MakeHash(uint64_t & seed, const int & v, unsigned int args, xp2::Specialization<"int, unsigned int">);
// XP2 declaration 0x242e740
bool Index_LessThan(const GameCore::Map::Plot::Instance * a, const GameCore::Map::Plot::Instance * b, xp2::Specialization<"GameCore::Map::Plot::Instance">);
// XP2 declaration 0x242e780
std::function<void(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> Slot(GameEffects::GameEventHandler * object, void (GameEffects::GameEventHandler::*method)(const std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>> &), std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>> (*convert)(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes, const std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > &, std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > ">);
// XP2 declaration 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b);
// XP2 declaration 0x242e9d0
std::function<void(GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)> Slot(GameEffects::GameEventHandler * object, void (GameEffects::GameEventHandler::*method)(const GameEffects::ImprovementReference &), GameEffects::ImprovementReference (*convert)(GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &, const GameEffects::ImprovementReference &, GameEffects::ImprovementReference">);
// XP2 declaration 0x242eab0
std::function<void(GameCore::City::Instance *)> Slot(GameEffects::GameEventHandler * object, void (GameEffects::GameEventHandler::*method)(GameCore::City::Instance *const &), GameCore::City::Instance *(*convert)(GameCore::City::Instance *), const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::City::Instance *, GameCore::City::Instance *const &, GameCore::City::Instance *">);
// XP2 declaration 0x242eb00
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * c);
// XP2 declaration 0x242ebc0
std::function<void(GameCore::District::Instance *)> Slot(GameEffects::GameEventHandler * object, void (GameEffects::GameEventHandler::*method)(GameCore::District::Instance *const &), GameCore::District::Instance *(*convert)(GameCore::District::Instance *), const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::District::Instance *, GameCore::District::Instance *const &, GameCore::District::Instance *">);
// XP2 declaration 0x242ec10
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * d);
// XP2 declaration 0x242f2e0
std::function<void(GameCore::Unit::Instance *, GameCore::GoodyHutTypes)> Slot(GameEffects::GameEventHandler * object, void (GameEffects::GameEventHandler::*method)(const GameEffects::UnitGoodyHutReference &), GameEffects::UnitGoodyHutReference (*convert)(GameCore::Unit::Instance *, GameCore::GoodyHutTypes), const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Unit::Instance *, GameCore::GoodyHutTypes, const GameEffects::UnitGoodyHutReference &, GameEffects::UnitGoodyHutReference">);
// XP2 declaration 0x242f3c0
std::function<void(const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)> Slot(GameEffects::GameEventHandler * object, void (GameEffects::GameEventHandler::*method)(const GameEffects::PlotGoodyHutReference &), GameEffects::PlotGoodyHutReference (*convert)(const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes, const GameEffects::PlotGoodyHutReference &, GameEffects::PlotGoodyHutReference">);
// XP2 declaration 0x242f560
std::function<void(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)> Slot(GameEffects::GameEventHandler * object, void (GameEffects::GameEventHandler::*method)(const std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> &), std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> (*convert)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes, const std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> &, std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> ">);
// XP2 declaration 0x244c010
void MakeHash(uint64_t & seed, const unsigned int & v, xp2::Specialization<"unsigned int">);
} // namespace GameEffects

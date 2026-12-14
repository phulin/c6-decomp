#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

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
xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > &)"> method, xp2::Type<"std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > (*)(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes, const std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > &, std::__1::tuple<GameCore::BeliefTypes, std::__1::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> > ">);
// XP2 declaration 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b);
// XP2 declaration 0x242e9d0
xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameEffects::ImprovementReference &)"> method, xp2::Type<"GameEffects::ImprovementReference (*)(GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &, const GameEffects::ImprovementReference &, GameEffects::ImprovementReference">);
// XP2 declaration 0x242eab0
xp2::Type<"std::__1::function<void (GameCore::City::Instance *)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::City::Instance *const &)"> method, xp2::Type<"GameCore::City::Instance *(*)(GameCore::City::Instance *)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::City::Instance *, GameCore::City::Instance *const &, GameCore::City::Instance *">);
// XP2 declaration 0x242eb00
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * c);
// XP2 declaration 0x242ebc0
xp2::Type<"std::__1::function<void (GameCore::District::Instance *)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(GameCore::District::Instance *const &)"> method, xp2::Type<"GameCore::District::Instance *(*)(GameCore::District::Instance *)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::District::Instance *, GameCore::District::Instance *const &, GameCore::District::Instance *">);
// XP2 declaration 0x242ec10
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * d);
// XP2 declaration 0x242f2e0
xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameEffects::UnitGoodyHutReference &)"> method, xp2::Type<"GameEffects::UnitGoodyHutReference (*)(GameCore::Unit::Instance *, GameCore::GoodyHutTypes)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, GameCore::Unit::Instance *, GameCore::GoodyHutTypes, const GameEffects::UnitGoodyHutReference &, GameEffects::UnitGoodyHutReference">);
// XP2 declaration 0x242f3c0
xp2::Type<"std::__1::function<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const GameEffects::PlotGoodyHutReference &)"> method, xp2::Type<"GameEffects::PlotGoodyHutReference (*)(const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes, const GameEffects::PlotGoodyHutReference &, GameEffects::PlotGoodyHutReference">);
// XP2 declaration 0x242f560
xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)>"> Slot(GameEffects::GameEventHandler * object, xp2::Type<"void (GameEffects::GameEventHandler::*)(const std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> &)"> method, xp2::Type<"std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> (*)(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)"> convert, const char * szLiteralName, xp2::Specialization<"GameEffects::GameEventHandler, void, const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes, const std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> &, std::__1::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> ">);
// XP2 declaration 0x244c010
void MakeHash(uint64_t & seed, const unsigned int & v, xp2::Specialization<"unsigned int">);
} // namespace xp2::GameEffects

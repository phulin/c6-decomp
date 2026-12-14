#pragma once

#include "XP2/Types.hpp"

#include <functional>
#include <tuple>

namespace GameEffects {

ObjectPool* GetObjectPool(Instance& game);
// XP2 declaration 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState);
std::shared_ptr<Objects::ModifierObject> GetModifierObject(Instance& game, int instanceId);
// XP2 declaration 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b);
// XP2 declaration 0x242eb00
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * c);
// XP2 declaration 0x242ec10
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * d);

template<class T, class... Args>
void MakeHash(uint64_t& seed, const T& v, Args... args);

// XP2 declaration 0x241d5b0
template<> void MakeHash(uint64_t& seed, const int& v, unsigned int args);

// XP2 declaration 0x244c010
template<> void MakeHash(uint64_t& seed, const unsigned int& v);

template<class T>
bool Index_LessThan(const T* a, const T* b);

// XP2 declaration 0x242e740
template<> bool Index_LessThan(
    const GameCore::Map::Plot::Instance* a, const GameCore::Map::Plot::Instance* b);

template<class Object, class Result, class Arg1, class Param, class Converted>
std::function<Result(Arg1)> Slot(
    Object* object, Result (Object::*method)(Param),
    Converted (*convert)(Arg1), const char* szLiteralName);

// XP2 declaration 0x242eab0
template<>
std::function<void(GameCore::City::Instance*)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(GameCore::City::Instance* const&),
    GameCore::City::Instance* (*convert)(GameCore::City::Instance*),
    const char* szLiteralName);

// XP2 declaration 0x242ebc0
template<>
std::function<void(GameCore::District::Instance*)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(GameCore::District::Instance* const&),
    GameCore::District::Instance* (*convert)(GameCore::District::Instance*),
    const char* szLiteralName);

template<class Object, class Result, class Arg1, class Arg2, class Param, class Converted>
std::function<Result(Arg1, Arg2)> Slot(
    Object* object, Result (Object::*method)(Param),
    Converted (*convert)(Arg1, Arg2), const char* szLiteralName);

// XP2 declaration 0x242e9d0
template<>
std::function<void(
    GameCore::Map::Plot::Instance*, const GameCore::ImprovementInitializationParameters&)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(const ImprovementReference&),
    ImprovementReference (*convert)(
        GameCore::Map::Plot::Instance*, const GameCore::ImprovementInitializationParameters&),
    const char* szLiteralName);

// XP2 declaration 0x242f2e0
template<>
std::function<void(GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(const UnitGoodyHutReference&),
    UnitGoodyHutReference (*convert)(GameCore::Unit::Instance*, GameCore::GoodyHutTypes),
    const char* szLiteralName);

// XP2 declaration 0x242f3c0
template<>
std::function<void(const GameCore::Map::Plot::Instance*, GameCore::GoodyHutTypes)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(const PlotGoodyHutReference&),
    PlotGoodyHutReference (*convert)(const GameCore::Map::Plot::Instance*, GameCore::GoodyHutTypes),
    const char* szLiteralName);

template<class Object, class Result, class Arg1, class Arg2, class Arg3, class Param, class Converted>
std::function<Result(Arg1, Arg2, Arg3)> Slot(
    Object* object, Result (Object::*method)(Param),
    Converted (*convert)(Arg1, Arg2, Arg3), const char* szLiteralName);

// XP2 declaration 0x242e780
template<>
std::function<void(GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(
        const std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>>&),
    std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>>
        (*convert)(
            GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes),
    const char* szLiteralName);

// XP2 declaration 0x242f560
template<>
std::function<void(
    const GameCore::Player::Instance*, const GameCore::Player::Instance*, GameCore::AllianceTypes)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(
        const std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes>&),
    std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes>
        (*convert)(
            const GameCore::Player::Instance*, const GameCore::Player::Instance*, GameCore::AllianceTypes),
    const char* szLiteralName);

} // namespace GameEffects

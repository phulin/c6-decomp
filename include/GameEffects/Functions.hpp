#pragma once

#include "GameEffects/Utilities.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>
#include <tuple>

namespace GameEffects {

ObjectPool* GetObjectPool(Instance& game);
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState);
std::shared_ptr<Objects::ModifierObject> GetModifierObject(Instance& game, int instanceId);
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b);
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * c);
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * d);

// Linux XP2 RVA 0x241d5b0 0x244c010
template<class T, class... Args>
void MakeHash(uint64_t& seed, const T& v, Args... args) {
    std::hash<T> hasher;
    seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    MakeHash(seed, args...);
}

template<class T>
bool Index_LessThan(const T* a, const T* b);

template<> bool Index_LessThan(
    const GameCore::Map::Plot::Instance* a, const GameCore::Map::Plot::Instance* b);

namespace detail {

template<class Object, class Result, class Param, class Converted, class... Args>
std::function<Result(Args...)> MakeSlot(
    Object* object, Result (Object::*method)(Param),
    Converted (*convert)(Args...)) {
    return [object, method, convert](Args... args) -> Result {
        return (object->*method)(convert(args...));
    };
}

} // namespace detail

// Linux XP2 RVA 0x242eab0 0x242ebc0
template<class Object, class Result, class Arg1, class Param, class Converted>
std::function<Result(Arg1)> Slot(
    Object* object, Result (Object::*method)(Param),
    Converted (*convert)(Arg1), const char*) {
    return detail::MakeSlot(object, method, convert);
}

// Linux XP2 RVA 0x242e9d0
template<class Object, class Result, class Arg1, class Arg2, class Param, class Converted>
std::function<Result(Arg1, Arg2)> Slot(
    Object* object, Result (Object::*method)(Param),
    Converted (*convert)(Arg1, Arg2), const char*) {
    return detail::MakeSlot(object, method, convert);
}

template<>
std::function<void(GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(const UnitGoodyHutReference&),
    UnitGoodyHutReference (*convert)(GameCore::Unit::Instance*, GameCore::GoodyHutTypes),
    const char* szLiteralName);

template<>
std::function<void(const GameCore::Map::Plot::Instance*, GameCore::GoodyHutTypes)>
Slot(
    GameEventHandler* object,
    void (GameEventHandler::*method)(const PlotGoodyHutReference&),
    PlotGoodyHutReference (*convert)(const GameCore::Map::Plot::Instance*, GameCore::GoodyHutTypes),
    const char* szLiteralName);

// Linux XP2 RVA 0x242e780 0x242f560
template<class Object, class Result, class Arg1, class Arg2, class Arg3, class Param, class Converted>
std::function<Result(Arg1, Arg2, Arg3)> Slot(
    Object* object, Result (Object::*method)(Param),
    Converted (*convert)(Arg1, Arg2, Arg3), const char*) {
    return detail::MakeSlot(object, method, convert);
}

} // namespace GameEffects

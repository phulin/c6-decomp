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

AllianceReference MakeAllianceReference(const GameCore::Player::Instance*, const GameCore::Player::Instance*, GameCore::AllianceTypes);

// The listener borrows the handler and literal. Conversion runs once per
// invocation and its result stays alive through the member call.
// Linux XP2 RVA 0x242e780 0x242e9d0 0x242eab0 0x242ebc0 0x242f560 0x242f2e0 0x242f3c0
template<class Object, class Result, class Param, class Converted, class... Args>
std::function<Result(Args...)> Slot(
    Object* object, Result (Object::*method)(Param),
    Converted (*convert)(Args...), const char* literal) {
    // Linux XP2 RVA 0x2625490 0x2625fe0 0x26263c0 0x26268e0 0x2629830 0x2628e70 0x2629210
    return [object, method, literal, convert](Args... args) -> Result {
        (void)literal;
        return (object->*method)(convert(args...));
    };
}

} // namespace GameEffects

#pragma once

#include <functional>

namespace GameEffects {

// XP2 exposes separate conversion overloads for each signal arity.
// Linux XP2 RVA 0x242eab0
// Linux XP2 RVA 0x242ebc0
template<class Object, class Result, class A, class Param, class Converted>
std::function<Result(A)> Slot(Object* object, Result (Object::*method)(Param),
                                 Converted (*convert)(A), const char* event) {
    // Linux XP2 RVA 0x26263c0
    // Linux XP2 RVA 0x26268e0
    return [object, method, event, convert](A a) -> Result {
        (void)event;
        return (object->*method)(convert(a));
    };
}

// Linux XP2 RVA 0x242e9d0
// Linux XP2 RVA 0x242f2e0
// Linux XP2 RVA 0x242f3c0
template<class Object, class Result, class A, class B, class Param, class Converted>
std::function<Result(A, B)> Slot(Object* object, Result (Object::*method)(Param),
                                    Converted (*convert)(A, B), const char* event) {
    // Linux XP2 RVA 0x2625fe0
    // Linux XP2 RVA 0x2628e70
    // Linux XP2 RVA 0x2629210
    return [object, method, event, convert](A a, B b) -> Result {
        (void)event;
        return (object->*method)(convert(a, b));
    };
}

// Linux XP2 RVA 0x242e780
// Linux XP2 RVA 0x242f560
template<class Object, class Result, class A, class B, class C, class Param, class Converted>
std::function<Result(A, B, C)> Slot(Object* object, Result (Object::*method)(Param),
                                       Converted (*convert)(A, B, C), const char* event) {
    // Linux XP2 RVA 0x2625490
    // Linux XP2 RVA 0x2629830
    return [object, method, event, convert](A a, B b, C c) -> Result {
        (void)event;
        return (object->*method)(convert(a, b, c));
    };
}

} // namespace GameEffects

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore {

template<class T>
class Optional {
    bool m_bIsValid;
    T m_Value;
public:
    // XP2 declaration 0x2128a60
    // XP2 declaration 0x2278010
    // XP2 declaration 0x2278920
    // XP2 declaration 0x2278e90
    // XP2 declaration 0x227d0e0
    Optional();
    // XP2 declaration 0x2222690
    // XP2 declaration 0x2224a40
    // XP2 declaration 0x2239870
    // XP2 declaration 0x2d373c0
    // XP2 declaration 0x2d37460
    // XP2 declaration 0x2d37e50
    // XP2 declaration 0x2d37e90
    Optional(const T & t);
    // XP2 declaration 0x2222680
    // XP2 declaration 0x2224a30
    // XP2 declaration 0x2239860
    // XP2 declaration 0x2d37e60
    // XP2 declaration 0x2d37ea0
    Optional(const std::nullptr_t & t);
    // XP2 declaration 0x1fe6cb0
    // XP2 declaration 0x2129470
    // XP2 declaration 0x21c14c0
    // XP2 declaration 0x243d0a0
    // XP2 declaration 0x2a29e90
    // XP2 declaration 0x2a2ad60
    Optional(const Optional & other);
    // XP2 declaration 0x21297b0
    // XP2 declaration 0x2d387f0
    // XP2 declaration 0x2d38bf0
    Optional(Optional && t);
    // XP2 declaration 0x2d37350
    // XP2 declaration 0x2d51530
    void Assign(const T & t);
    // XP2 declaration 0x21297f0
    // XP2 declaration 0x221f9a0
    // XP2 declaration 0x2d38870
    // XP2 declaration 0x2d388e0
    // XP2 declaration 0x2d38c70
    void Clear();
    // XP2 declaration 0x1fe73e0
    // XP2 declaration 0x221f980
    // XP2 declaration 0x2cc3250
    Optional & operator=(const T & v);
    Optional & operator=(std::nullptr_t);
    // XP2 declaration 0x22789b0
    // XP2 declaration 0x22793a0
    // XP2 declaration 0x227d140
    // XP2 declaration 0x271b7a0
    Optional & operator=(const Optional & rhs);
    // XP2 declaration 0x2129870
    // XP2 declaration 0x2d388c0
    Optional & operator=(Optional && other);
    // XP2 declaration 0x231abf0
    // XP2 declaration 0x29d3f90
    // XP2 declaration 0x2a3e360
    operator bool() const;
    // XP2 declaration 0x26f91c0
    bool operator!() const;
    // XP2 declaration 0x1fe7280
    // XP2 declaration 0x1fe73b0
    // XP2 declaration 0x2a25d00
    // XP2 declaration 0x2a25d10
    // XP2 declaration 0x2a25de0
    const T & Get() const;
    // XP2 declaration 0x1fe27c0
    // XP2 declaration 0x21c1440
    // XP2 declaration 0x242d360
    // XP2 declaration 0x2cc3240
    // XP2 declaration 0x2cc3270
    // XP2 declaration 0x2d37e40
    // XP2 declaration 0x2d37e80
    T & Get();
    // XP2 declaration 0x1fe27a0
    // XP2 declaration 0x1fe7270
    // XP2 declaration 0x1fe7380
    // XP2 declaration 0x21c1430
    // XP2 declaration 0x242d350
    // XP2 declaration 0x2a25cf0
    // XP2 declaration 0x2a25dd0
    // XP2 declaration 0x2cc3230
    // XP2 declaration 0x2cc3260
    bool IsValid() const;
};

} // namespace GameCore

#include <utility>

namespace GameCore {

// Linux XP2 template Optional.Optional
template<class T>
Optional<T>::Optional() : m_bIsValid(false) {}

// Linux XP2 template Optional.OptionalNull
template<class T>
Optional<T>::Optional(const std::nullptr_t&) : m_bIsValid(false) {}

// Linux XP2 template Optional.OptionalValue
template<class T>
Optional<T>::Optional(const T& value) : m_bIsValid(true), m_Value(value) {}

// Linux XP2 template Optional.OptionalCopy
template<class T>
Optional<T>::Optional(const Optional& other)
    : m_bIsValid(other.m_bIsValid), m_Value(other.m_Value) {}

// Linux XP2 template Optional.OptionalMove
template<class T>
Optional<T>::Optional(Optional&& other) : m_bIsValid(false) {
    m_bIsValid = other.m_bIsValid;
    m_Value = std::move(other.m_Value);
    other.Clear();
}

// The generated declaration uses the implicit destructor.
// Linux XP2 template Optional.~Optional

// Linux XP2 template Optional.operator=Copy
template<class T>
Optional<T>& Optional<T>::operator=(const Optional& rhs) {
    m_bIsValid = rhs.m_bIsValid;
    m_Value = rhs.m_Value;
    return *this;
}

// Linux XP2 template Optional.operator=Move
template<class T>
Optional<T>& Optional<T>::operator=(Optional&& other) {
    if (this != &other) {
        m_bIsValid = other.m_bIsValid;
        m_Value = std::move(other.m_Value);
        other.Clear();
    }
    return *this;
}

// Linux XP2 template Optional.operator=Value
template<class T>
Optional<T>& Optional<T>::operator=(const T& value) {
    m_bIsValid = true;
    m_Value = value;
    return *this;
}

template<class T>
Optional<T>& Optional<T>::operator=(std::nullptr_t) {
    Clear();
    return *this;
}

// Linux XP2 template Optional.Assign
template<class T>
void Optional<T>::Assign(const T& value) {
    m_bIsValid = true;
    m_Value = value;
}

// Linux XP2 template Optional.Clear
template<class T>
void Optional<T>::Clear() {
    m_bIsValid = false;
    m_Value = T();
}

// Linux XP2 template Optional.IsValid
template<class T>
bool Optional<T>::IsValid() const { return m_bIsValid; }

// Linux XP2 template Optional.Bool
template<class T>
Optional<T>::operator bool() const { return m_bIsValid; }

// Linux XP2 template Optional.operator!
template<class T>
bool Optional<T>::operator!() const { return !m_bIsValid; }

// Linux XP2 template Optional.Get
template<class T>
T& Optional<T>::Get() { return m_Value; }

// Linux XP2 template Optional.GetConst
template<class T>
const T& Optional<T>::Get() const { return m_Value; }

} // namespace GameCore

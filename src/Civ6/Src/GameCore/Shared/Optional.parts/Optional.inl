#pragma once

#include "Civ6/Src/GameCore/Shared/Optional.h"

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

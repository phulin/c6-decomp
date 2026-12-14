#pragma once

#include <cstddef>
#include <utility>

namespace GameCore {

template<class T>
class Optional {
public:
    // Linux XP2 template Optional.Optional
    Optional() : m_bIsValid(false) {}

    // Linux XP2 template Optional.OptionalNull
    Optional(const std::nullptr_t&) : m_bIsValid(false) {}

    // Linux XP2 template Optional.OptionalValue
    Optional(const T& value) : m_bIsValid(true), m_Value(value) {}

    // Linux XP2 template Optional.OptionalCopy
    Optional(const Optional& other) : m_bIsValid(other.m_bIsValid), m_Value(other.m_Value) {}

    // Linux XP2 template Optional.OptionalMove
    Optional(Optional&& other) : m_bIsValid(false) {
        m_bIsValid = other.m_bIsValid;
        m_Value = std::move(other.m_Value);
        other.Clear();
    }

    // Linux XP2 template Optional.~Optional
    ~Optional() = default;

    // Linux XP2 template Optional.operator=Copy
    Optional& operator=(const Optional&) = default;

    // Linux XP2 template Optional.operator=Move
    Optional& operator=(Optional&& other) {
        if (this != &other) {
            m_bIsValid = other.m_bIsValid;
            m_Value = std::move(other.m_Value);
            other.Clear();
        }
        return *this;
    }

    // Linux XP2 template Optional.operator=Value
    Optional& operator=(const T& value) {
        Assign(value);
        return *this;
    }

    // Linux XP2 template Optional.Assign
    void Assign(const T& value) {
        m_bIsValid = true;
        m_Value = value;
    }

    // Linux XP2 template Optional.Clear
    void Clear() {
        m_bIsValid = false;
        m_Value = T{};
    }

    // Linux XP2 template Optional.IsValid
    bool IsValid() const { return m_bIsValid; }

    // Linux XP2 template Optional.Bool
    operator bool() const { return m_bIsValid; }

    // Linux XP2 template Optional.operator!
    bool operator!() const { return !m_bIsValid; }

    // Linux XP2 template Optional.Get
    T& Get() { return m_Value; }

    // Linux XP2 template Optional.GetConst
    const T& Get() const { return m_Value; }

private:
    bool m_bIsValid;
    T m_Value;
};

} // namespace GameCore

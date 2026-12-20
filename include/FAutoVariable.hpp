#pragma once

namespace GameCore::Player { struct Diplomacy; }

struct FAutoArchive;

// The XP2 base is polymorphic. Its delta, streaming and desync methods are
// still external. Pending owners have no binding until archive initialization.
struct FAutoVariableBase {
    virtual ~FAutoVariableBase() = default;
protected:
    static void Release(FAutoArchive&, const void*) noexcept;
};

template<class T, class Owner = void>
class FAutoVariable : public FAutoVariableBase {
    friend Owner;
    // Diplomacy owns the dynamic visibility variable specialized on Player::Instance.
    friend struct GameCore::Player::Diplomacy;
    FAutoArchive* m_owner = nullptr;
    T m_value{};

    FAutoVariable(const char* name, FAutoArchive& archive);
    FAutoVariable(const char* name, FAutoArchive& archive, T initial);
    T& edit();
public:
    FAutoVariable() = default;
    ~FAutoVariable() override {
        if (m_owner) Release(*m_owner, &m_value);
    }
};

// Existing simulator views keep the value on the component itself.
template<class T>
struct FAutoVariable<T, void> {
    static T& Edit(T& value, auto mark) noexcept(noexcept(mark(value))) {
        mark(value);
        return value;
    }

    // Construct before overwriting. Several owners initialize nested arrays using rule counts.
    static void Reset(T& value, auto initialize) {
        T fresh;
        initialize(fresh);
        value = fresh;
    }
    static void DummyLoadDelta(auto read) {
        T discard;
        read(discard);
    }
};

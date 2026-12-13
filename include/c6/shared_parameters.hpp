#pragma once

#include <cstdint>
#include <string>

namespace GameCore::SharedParameters {
struct Instance {
    std::uint32_t modifiers = 0;
    Instance() = default;
    // Linux XP2 RVA 0x2d51fe0
    virtual std::string toString() const {
        std::string text;
        text.reserve(128);
        text = "uiModifiers: ";
        text += std::to_string(modifiers);
        return text;
    }
    virtual ~Instance() = default;
    // Linux XP2 RVA 0x270c0c0
    Instance(const Instance&) = default;
    // Linux XP2 RVA 0x2861ac0
    Instance& operator=(const Instance&) = default;
    // Linux XP2 RVA 0x21a3950
    void SetModifiers(std::uint32_t value) { modifiers = value; }

#if 0 // XP2 scaffold
// GameCore::SharedParameters::Instance
    // XP2 declaration 0x2d51cd0
    // XP2 declaration 0x2d51fd0
    virtual ~Instance();  // virtual slot 0
    // No separate body
    virtual bool Read(Serialization::IStream &) = 0;  // virtual slot 2
    // No separate body
    virtual bool Write(Serialization::OStream &) const = 0;  // virtual slot 3
    // No separate body
    virtual bool Read(const Data::TypedVariantMap &) = 0;  // virtual slot 4
    // XP2 declaration 0x28199e0
    virtual bool Write(Data::TypedVariantMap & kParameters) const;  // virtual slot 5
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::SharedParameters::Location0
namespace GameCore::SharedParameters {
struct Location0 {
public:
    // XP2 declaration 0x281ad30
    Location0();
    // No separate body
    void SetAsLocation0(int, int);
    // No separate body
    void SetX0(int);
    // No separate body
    void SetY0(int);
protected:
    GameCore::PlotCoord kLocation0;  // offset 0x0
};
}
#endif // XP2 scaffold

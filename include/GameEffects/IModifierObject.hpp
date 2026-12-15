#pragma once

#include "XP2/Types.hpp"

namespace Simulation::Modifiers {

// GUID bytes in the order stored by the Linux module.
struct ObjectTypeId {
    std::array<std::uint8_t, 16> bytes{};
    // Linux XP2 RVA 0x24249a0
    bool operator==(const ObjectTypeId& other) const { return bytes == other.bytes; }
    // Linux XP2 RVA 0x24249f0
    bool operator<(const ObjectTypeId& other) const { return bytes < other.bytes; }
};

}

namespace GameEffects {

struct IModifierObjectInterface {};
using ModifierObjectInterfaceTypeId = Simulation::Modifiers::ObjectTypeId;

class IModifierObject : public std::enable_shared_from_this<IModifierObject> {
public:
    IModifierObject();
    virtual ~IModifierObject();
    virtual Simulation::Modifiers::ObjectTypeId GetTypeId() const = 0;
    virtual IModifierObjectInterface* QueryInterface(const ModifierObjectInterfaceTypeId&, bool) = 0;
    virtual int GetInstanceId() const = 0;

    template<class Interface>
    Interface* TryQueryInterface();

    template<class Interface>
    Interface* QueryInterface();
};

} // namespace GameEffects

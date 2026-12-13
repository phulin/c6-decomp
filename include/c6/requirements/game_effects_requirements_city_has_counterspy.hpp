#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class CityHasCounterspy : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25007f0
    CityHasCounterspy() = default;
    // Linux XP2 RVA 0x2375810
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_COUNTERSPY"; }
private:
    Unsubscribe m_OnUnitDestroyedHandle{};
    Unsubscribe m_OnUnitMovedHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasCounterspy
namespace GameEffects::Requirements {
class CityHasCounterspy : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2375970
    // XP2 declaration 0x23759f0
    virtual ~CityHasCounterspy();  // virtual slot 0
    // XP2 declaration 0x2375820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2375830
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2375a10
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2375ba0
    void OnUnitDestroyed(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2375c30
    void OnUnitMoved(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kFrom, const GameCore::PlotCoord & kTo);
    GameCore::Message::Handle m_OnUnitDestroyedHandle;  // offset 0x88
    GameCore::Message::Handle m_OnUnitMovedHandle;  // offset 0x98
};
}
#endif // XP2 scaffold

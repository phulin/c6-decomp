#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class CityHasAnyWonder : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x24ff560
    CityHasAnyWonder() = default;
    // Linux XP2 RVA 0x2375030
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_ANY_WONDER"; }
private:
    Unsubscribe m_OnBuildingConstructedHandle{};
    Unsubscribe m_OnBuildingDestroyedHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasAnyWonder
namespace GameEffects::Requirements {
class CityHasAnyWonder : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2375180
    // XP2 declaration 0x2375200
    virtual ~CityHasAnyWonder();  // virtual slot 0
    // XP2 declaration 0x2375040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2375050
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2375220
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23752d0
    void OnBuildingConstructed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2375350
    void OnBuildingDestroyed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
    GameCore::Message::Handle m_OnBuildingConstructedHandle;  // offset 0x88
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;  // offset 0x98
};
}
#endif // XP2 scaffold

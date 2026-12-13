#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class CityIsProducingProject : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2504180
    CityIsProducingProject() = default;
    // Linux XP2 RVA 0x23774d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_IS_PRODUCING_PROJECT"; }
private:
    Unsubscribe m_OnTurnBeginsHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsProducingProject
namespace GameEffects::Requirements {
class CityIsProducingProject : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23775c0
    // XP2 declaration 0x2377620
    virtual ~CityIsProducingProject();  // virtual slot 0
    // XP2 declaration 0x23774e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23774f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2377640
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23776b0
    void OnTurnBegins(const GameCore::PlayerTypes ePlayer);
    GameCore::Message::Handle m_OnTurnBeginsHandle;  // offset 0x88
};
}
#endif // XP2 scaffold

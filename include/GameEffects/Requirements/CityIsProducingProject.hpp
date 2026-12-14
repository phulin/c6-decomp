#pragma once

#include "GameEffects/Objects/Societies.hpp"

namespace c6::requirements {

class CityIsProducingProject final : public SimpleRequirement {
public:
    explicit CityIsProducingProject(c6::modifiers::events::SocietyBindings& data);
    ~CityIsProducingProject() override;
    // Linux XP2 RVA 0x23774d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_IS_PRODUCING_PROJECT"; }
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnBegins(int player);
private:
    Unsubscribe m_OnTurnBeginsHandle{};
    c6::modifiers::events::SocietyBindings& data_;
};

} // namespace c6::requirements

#pragma once

#include "GameEffects/Objects/Societies.hpp"

namespace GameEffects::Requirements {

class PlayerIsMajor final : public GameEffects::Requirements::ConstRequirement {
public:
    explicit PlayerIsMajor(Simulation::Modifiers::Events::SocietyBindings& data);
    ~PlayerIsMajor() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
private:
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    Simulation::Modifiers::Events::SocietyBindings& data_;
};

} // namespace GameEffects::Requirements

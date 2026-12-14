#pragma once

#include "GameEffects/Objects/Societies.hpp"

namespace GameEffects::Collections {

class PlayerImprovements final : public GameEffects::Collections::SimpleCollection {
public:
    explicit PlayerImprovements(Simulation::Modifiers::Events::SocietyBindings& data);
    ~PlayerImprovements() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize() override;
    bool GetItems(Simulation::Modifiers::Objects&) override;
private:
    void Disconnect();
    std::array<Simulation::Requirements::Unsubscribe, 5> handles_{};
    Simulation::Modifiers::Events::SocietyBindings& data_;
};

} // namespace GameEffects::Collections

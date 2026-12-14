#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class OwnerPlayer final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit OwnerPlayer(Simulation::Modifiers::Collections::Roster&);
    OwnerPlayer(const OwnerPlayer&) = delete;
    OwnerPlayer& operator=(const OwnerPlayer&) = delete;
    ~OwnerPlayer() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    Simulation::Modifiers::Object m_Object;
};

} // namespace GameEffects::Collections

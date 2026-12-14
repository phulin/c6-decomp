#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class OwnerUnit final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit OwnerUnit(Simulation::Modifiers::Collections::Roster&);
    OwnerUnit(const OwnerUnit&) = delete;
    OwnerUnit& operator=(const OwnerUnit&) = delete;
    ~OwnerUnit() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    Simulation::Modifiers::Object m_Object;
};

} // namespace GameEffects::Collections

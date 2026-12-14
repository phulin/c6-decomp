#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class TeamDistricts final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit TeamDistricts(Simulation::Modifiers::Collections::Roster&);
    TeamDistricts(const TeamDistricts&) = delete;
    TeamDistricts& operator=(const TeamDistricts&) = delete;
    ~TeamDistricts() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnDistrictConstructedOrDestroyed();
};

} // namespace GameEffects::Collections

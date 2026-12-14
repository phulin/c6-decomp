#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace GameEffects::Collections {

class TeamDistricts final : public c6::modifiers::collections::RosterCollection {
public:
    explicit TeamDistricts(c6::modifiers::collections::Roster&);
    TeamDistricts(const TeamDistricts&) = delete;
    TeamDistricts& operator=(const TeamDistricts&) = delete;
    ~TeamDistricts() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnDistrictConstructedOrDestroyed();
};

} // namespace GameEffects::Collections

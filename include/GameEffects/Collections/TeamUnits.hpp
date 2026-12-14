#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace GameEffects::Collections {

class TeamUnits final : public c6::modifiers::collections::RosterCollection {
public:
    explicit TeamUnits(c6::modifiers::collections::Roster&);
    TeamUnits(const TeamUnits&) = delete;
    TeamUnits& operator=(const TeamUnits&) = delete;
    ~TeamUnits() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnUnitCreatedOrDestroyed();
};

} // namespace GameEffects::Collections

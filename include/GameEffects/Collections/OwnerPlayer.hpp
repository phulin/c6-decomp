#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace GameEffects::Collections {

class OwnerPlayer final : public c6::modifiers::collections::RosterCollection {
public:
    explicit OwnerPlayer(c6::modifiers::collections::Roster&);
    OwnerPlayer(const OwnerPlayer&) = delete;
    OwnerPlayer& operator=(const OwnerPlayer&) = delete;
    ~OwnerPlayer() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    c6::modifiers::Object m_Object;
};

} // namespace GameEffects::Collections

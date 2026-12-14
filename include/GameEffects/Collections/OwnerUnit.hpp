#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace GameEffects::Collections {

class OwnerUnit final : public c6::modifiers::collections::RosterCollection {
public:
    explicit OwnerUnit(c6::modifiers::collections::Roster&);
    OwnerUnit(const OwnerUnit&) = delete;
    OwnerUnit& operator=(const OwnerUnit&) = delete;
    ~OwnerUnit() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    c6::modifiers::Object m_Object;
};

} // namespace GameEffects::Collections

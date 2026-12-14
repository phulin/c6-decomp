#pragma once

#include "c6/modifiers/events/societies.hpp"

namespace GameEffects::Requirements {

class PlayerIsMajor final : public c6::requirements::ConstRequirement {
public:
    explicit PlayerIsMajor(c6::modifiers::events::SocietyBindings& data);
    ~PlayerIsMajor() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
private:
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::modifiers::events::SocietyBindings& data_;
};

} // namespace GameEffects::Requirements

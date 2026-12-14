#pragma once

#include "GameEffects/Objects/Societies.hpp"

namespace GameEffects::Collections {

class PlayerImprovements final : public c6::modifiers::SimpleCollection {
public:
    explicit PlayerImprovements(c6::modifiers::events::SocietyBindings& data);
    ~PlayerImprovements() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize() override;
    bool GetItems(c6::modifiers::Objects&) override;
private:
    void Disconnect();
    std::array<c6::requirements::Unsubscribe, 5> handles_{};
    c6::modifiers::events::SocietyBindings& data_;
};

} // namespace GameEffects::Collections

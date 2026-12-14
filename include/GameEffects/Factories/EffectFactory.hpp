#pragma once

#include "GameEffects/Factories/Factory.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"

namespace GameEffects::Factories {

template<class EffectType>
class EffectFactory : public IModifierEffectFactory {
public:
    // Linux XP2 template EffectFactory.EffectFactory
    EffectFactory() : m_TypeId(GameCore::Utilities::MakeHash(EffectType::GetTypeName())) {}

    // Linux XP2 template EffectFactory.Destroy
    ~EffectFactory() override = default;

    // Linux XP2 template EffectFactory.GetTypeId
    EffectTypeId GetTypeId() const override { return m_TypeId; }

    // Linux XP2 template EffectFactory.GetTypeName
    const char* GetTypeName() const override { return EffectType::GetTypeName(); }

    // Linux XP2 template EffectFactory.GetTypeInfo
    void GetTypeInfo(TypeInfo& info) const override { EffectType::GetTypeInfo(info); }

    // Linux XP2 template EffectFactory.GetSupportsRemove
    bool GetSupportsRemove() const override { return true; }

    // Linux XP2 template EffectFactory.Create
    ModifierEffectReference Create(const EffectParameters& parameters) override {
        return CreateInitialized<EffectType>(parameters);
    }

    // Linux XP2 template EffectFactory.ValidateDefinition
    ValidateDefinitionResult ValidateDefinition(const ModifierDefinitionReference& definition) override {
        return definition ? ValidateDefinitionResult::Valid : ValidateDefinitionResult::MissingDefinition;
    }

private:
    EffectTypeId m_TypeId;
};

} // namespace GameEffects::Factories

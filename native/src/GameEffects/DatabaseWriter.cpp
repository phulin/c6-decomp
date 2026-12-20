#include "GameEffects/DatabaseWriter.hpp"
#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/IRequirementSetFactory.hpp"
#include "GameEffects/Registry.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23274f0
void DatabaseWriter::WriteCollectionData() {
    for (const auto& factory : Registry<IModifierCollectionFactory>::GetTypes()) {
        const auto* type = factory->GetTypeName();
        WriteType(type, "KIND_COLLECTION");
        TypeInfo info;
        factory->GetTypeInfo(info);
        WriteTypeInfo(type, info, nullptr);
    }
}

// Linux XP2 RVA 0x23275a0
void DatabaseWriter::WriteEffectData() {
    for (const auto& factory : Registry<IModifierEffectFactory>::GetTypes()) {
        const auto* type = factory->GetTypeName();
        WriteType(type, "KIND_EFFECT");
        TypeInfo info;
        factory->GetTypeInfo(info);
        // XP2 calls the getter but still passes a null pointer at 0x2327607.
        (void)factory->GetSupportsRemove();
        WriteTypeInfo(type, info, nullptr);
    }
}

// Linux XP2 RVA 0x2327650
void DatabaseWriter::WriteRequirementData() {
    for (const auto& factory : Registry<IRequirementFactory>::GetTypes()) {
        const auto* type = factory->GetTypeName();
        WriteType(type, "KIND_REQUIREMENT");
        TypeInfo info;
        factory->GetTypeInfo(info);
        WriteTypeInfo(type, info, nullptr);
    }
}

// Linux XP2 RVA 0x2327700
void DatabaseWriter::WriteRequirementSetData() {
    for (const auto& factory : Registry<IRequirementSetFactory>::GetTypes()) {
        const auto* type = factory->GetTypeName();
        WriteType(type, "KIND_REQUIREMENTSET");
        TypeInfo info;
        factory->GetTypeInfo(info);
        WriteTypeInfo(type, info, nullptr);
    }
}

} // namespace GameEffects

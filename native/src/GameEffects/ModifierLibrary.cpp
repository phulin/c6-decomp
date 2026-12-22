#include "GameEffects/FactoryRepository.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/ModifierLibrary.hpp"

#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Factories/DynamicModifierFactory.hpp"
#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/Registry.hpp"

#include <algorithm>
#include <memory>

namespace GameEffects {

// Linux XP2 RVA 0x232ec40
ModifierLibrary::ModifierLibrary(GameEffects::Instance& gameEffects)
    : m_GameEffects(gameEffects) {}

// Linux XP2 RVA 0x232ec60
// Linux XP2 RVA 0x232ec80
ModifierLibrary::~ModifierLibrary() = default;

// Linux XP2 RVA 0x232eca0
void ModifierLibrary::Initialize() {
    const CollectionTypeId collection_owner = GameCore::Utilities::MakeHash("COLLECTION_OWNER");
    auto& effectFactories = Registry<IModifierEffectFactory>::GetTypes();
    auto& collectionFactories = Registry<IModifierCollectionFactory>::GetTypes();
    auto dynamicModifiers = m_GameEffects.GetDatabaseUtility().GetDynamicModifiers();

    for (auto& modifier : dynamicModifiers) {
        bool bCollectionError;
        IModifierCollectionFactory* collectionFactory = nullptr;
        if (modifier.CollectionTypeId == collection_owner) {
            bCollectionError = false;
        } else {
            auto collectionIt = std::find_if(collectionFactories.begin(), collectionFactories.end(),
                [&modifier](const std::unique_ptr<IModifierCollectionFactory>& factory) {
                    return factory->GetTypeId() == modifier.CollectionTypeId;
                });
            if (collectionIt == collectionFactories.end()) {
                bCollectionError = true;
                Logging::FailedToBuildFactoryMissingCollection(modifier.CollectionTypeId);
            } else {
                collectionFactory = collectionIt->get();
                bCollectionError = false;
            }
        }

        auto effectIt = std::find_if(effectFactories.begin(), effectFactories.end(),
            [&modifier](const std::unique_ptr<IModifierEffectFactory>& factory) {
                return factory->GetTypeId() == modifier.EffectTypeId;
            });
        if (effectIt == effectFactories.end()) {
            Logging::FailedToBuildFactoryMissingEffect(modifier.EffectTypeId);
        } else if (!bCollectionError) {
            Memory::Allocator<Factories::DynamicModifierFactory> alloc;
            std::shared_ptr<IModifierFactory> factory =
                std::allocate_shared<Factories::DynamicModifierFactory>(
                    alloc, m_GameEffects, collectionFactory, effectIt->get());
            if (factory) {
                m_ModifierFactories.Register(modifier.ModifierTypeId, factory);
            }
        }
    }
}

// Linux XP2 RVA 0x241ba10
ModifierFactoryReference ModifierLibrary::GetModifierFactoryByType(ModifierTypeId typeId) const {
    return m_ModifierFactories.Find(typeId);
}

} // namespace GameEffects

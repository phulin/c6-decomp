#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_DynamicModifierFactory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include <algorithm>
#include <memory>

namespace GameEffects {

// Linux XP2 RVA 0x232eca0
void ModifierLibrary::Initialize() {
    CollectionTypeId collection_owner = GameCore::Utilities::MakeHash("COLLECTION_OWNER");
    auto& effectFactories = Registry<IModifierEffectFactory>::GetTypes();
    auto& collectionFactories = Registry<IModifierCollectionFactory>::GetTypes();
    auto dynamicModifiers = m_GameEffects.GetDatabaseUtility().GetDynamicModifiers();

    for (auto& modifier : dynamicModifiers) {
        bool bCollectionError = false;
        IModifierCollectionFactory* collectionFactory = nullptr;
        if (modifier.CollectionTypeId != collection_owner) {
            auto collectionIt = std::find_if(collectionFactories.begin(), collectionFactories.end(),
                [&modifier](const std::unique_ptr<IModifierCollectionFactory>& factory) {
                    return factory->GetTypeId() == modifier.CollectionTypeId;
                });
            if (collectionIt != collectionFactories.end()) {
                collectionFactory = collectionIt->get();
            } else {
                bCollectionError = true;
                Logging::FailedToBuildFactoryMissingCollection(modifier.CollectionTypeId);
            }
        }

        auto effectIt = std::find_if(effectFactories.begin(), effectFactories.end(),
            [&modifier](const std::unique_ptr<IModifierEffectFactory>& factory) {
                return factory->GetTypeId() == modifier.EffectTypeId;
            });
        if (effectIt != effectFactories.end()) {
            if (!bCollectionError) {
                Memory::Allocator<Factories::DynamicModifierFactory> alloc;
                std::shared_ptr<IModifierFactory> factory =
                    std::static_pointer_cast<IModifierFactory>(std::allocate_shared<Factories::DynamicModifierFactory>(
                        alloc, m_GameEffects, collectionFactory, effectIt->get()));
                if (factory) {
                    m_ModifierFactories.Register(modifier.ModifierTypeId, factory);
                }
            }
        } else {
            Logging::FailedToBuildFactoryMissingEffect(modifier.EffectTypeId);
        }
    }
}

} // namespace GameEffects

namespace GameEffects {

ModifierLibrary::~ModifierLibrary() {}

ModifierLibrary::ModifierLibrary(GameEffects::Instance& gameEffects)
    : m_GameEffects(gameEffects) {}

} // namespace GameEffects

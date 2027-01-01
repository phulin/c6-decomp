#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_AllianceDistricts.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2399a20
// Linux XP2 RVA 0x2399a90
AllianceDistricts::~AllianceDistricts() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2399ab0
const char* AllianceDistricts::GetTypeName() { return "COLLECTION_ALLIANCE_DISTRICTS"; }

// Linux XP2 RVA 0x2399ac0
void AllianceDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2399ad0
bool AllianceDistricts::GetItems(ModifierObjectReferenceList& items) {
    auto& playerManager = GameCore::Player::Manager::GetInstance();
    auto* allianceInterface = GetOwner()->QueryInterface<IAllianceInterface>();

    if (allianceInterface != nullptr) {
        const auto alliance = allianceInterface->GetAlliance();

        auto* player1 = playerManager.EditValidPlayer(std::get<0>(alliance));
        auto* player2 = playerManager.EditValidPlayer(std::get<1>(alliance));

        const auto& districts1 = player1->GetDistricts();
        for (auto it = districts1.Begin(); it != districts1.End(); ++it) {
            const GameCore::District::Instance* pDistrict = &*it;
            if (pDistrict->IsComplete() && !pDistrict->IsMarkedForDelete()) {
                items.push_back(MakeObject(pDistrict));
            }
        }

        const auto& districts2 = player2->GetDistricts();
        for (auto it = districts2.Begin(); it != districts2.End(); ++it) {
            const GameCore::District::Instance* pDistrict = &*it;
            if (pDistrict->IsComplete() && !pDistrict->IsMarkedForDelete()) {
                items.push_back(MakeObject(pDistrict));
            }
        }
    }

    return true;
}

// Linux XP2 RVA 0x2399d10
bool AllianceDistricts::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictBuiltEventHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240b300
        [this](GameCore::District::Instance* district, bool) {
            OnDistrictBuiltOrDestroyed(district);
        });
    m_OnDistrictDestroyedEventHandle = signals.OnDistrictDestroyed.Subscribe(
        // Linux XP2 RVA 0x240b3e0
        [this](GameCore::District::Instance* district) {
            OnDistrictBuiltOrDestroyed(district);
        });
    return true;
}

// Linux XP2 RVA 0x2399e50
void AllianceDistricts::OnDistrictBuiltOrDestroyed(GameCore::District::Instance* district) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return;
    const auto alliance = owner->GetAlliance();
    if (district->GetOwner() == std::get<0>(alliance) || district->GetOwner() == std::get<1>(alliance))
        Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>> autoregAllianceDistricts;

} // namespace

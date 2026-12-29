#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllUnitDeaths.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Collections/AllUnitDeaths.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233f190
const char* AllUnitDeaths::GetTypeName() { return "COLLECTION_ALL_UNIT_DEATHS"; }

// Linux XP2 RVA 0x233f1a0
void AllUnitDeaths::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x233f110
// Linux XP2 RVA 0x233f170
AllUnitDeaths::~AllUnitDeaths() {
    m_OnCombat.Unsubscribe();
}

// Linux XP2 RVA 0x233f1b0
bool AllUnitDeaths::GetItems(ModifierObjectReferenceList& items) {
    for (int count = 0; count <= GameCore::Game::Stats::Get().GetNumUnitsKilled(); ++count)
        items.push_back(MakeObject(static_cast<const GameCore::Combat::Results*>(nullptr), count));
    return true;
}

// Linux XP2 RVA 0x233f290
bool AllUnitDeaths::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCombat = signals.OnCombatOccurred.Subscribe(
        // Linux XP2 RVA 0x23fa730
        [this](const GameCore::Combat::Results& results) {
            using namespace GameCore::Combat;
            if ((results.GetUnit(MEMBER_ATTACKER) && results.GetUnit(MEMBER_ATTACKER)->IsDelayedDeath()) ||
                (results.GetUnit(MEMBER_DEFENDER) && results.GetUnit(MEMBER_DEFENDER)->IsDelayedDeath()))
                SimpleCollection::AddItem(MakeObject(&results, GameCore::Game::Stats::Get().GetNumUnitsKilled()));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>> autoregAllUnitDeaths;
}

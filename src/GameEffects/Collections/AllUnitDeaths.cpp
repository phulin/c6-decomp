#include "GameEffects/Collections/AllUnitDeaths.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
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

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllUnitDeaths.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>> autoregAllUnitDeaths;
}

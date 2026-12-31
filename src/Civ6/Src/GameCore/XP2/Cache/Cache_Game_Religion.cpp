#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2766d00
void Religion::Initialize(const GameCore::Game::Religion* pkGame, bool) { Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy); }

// Linux XP2 RVA 0x2766d10
void Religion::Fill(const GameCore::Game::Religion* pkGame, Values& kValues, bool) {
    const uint uiSize = pkGame->m_kReligions.get().size();
    kValues.m_Religions.resize(uiSize);
    auto * pkBuffer = kValues.m_Religions.data();
    for (uint uiIndex = 0; uiIndex < uiSize; ++uiIndex, ++pkBuffer) {
        const auto & kReligionEntry = pkGame->m_kReligions.get()[uiIndex];
        pkBuffer->m_eReligion = kReligionEntry.m_eReligion;
        pkBuffer->m_eFounder = kReligionEntry.m_eFounder;
        pkBuffer->m_iTurnFounded = kReligionEntry.m_iTurnFounded;
        pkBuffer->m_szCustomName = pkGame->GetReligion(pkBuffer->m_eReligion)->GetName();
        pkBuffer->m_Beliefs = kReligionEntry.m_Beliefs;
    }
}

// Linux XP2 RVA 0x2766e00
void Religion::Update(const GameCore::Game::Religion* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy);
}

// Linux XP2 RVA 0x2766e30
void Religion::Check(const GameCore::Game::Religion* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, ::GameCore::Cache::FullCopy);
}

// Linux XP2 RVA 0x2766e80
void Religion::Update(const ReligionList& kReligions) { m_kValues.m_Religions = kReligions; }

Religion::Religion() = default;
}

namespace GameCore::Cache::Game {
Religion::~Religion() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2767090
int Religion::GetMinimumFaithNextPantheon() const {
    return GameCore::Game::Religion::Get().GetMinimumFaithNextPantheon();
}

// Linux XP2 RVA 0x2766e90
void Religion::GetReligions(GameCore::Cache::Game::Religion::ReligionList & kReligions) const {
    kReligions = m_kValues.m_Religions;
}

// Linux XP2 RVA 0x2766f60
bool Religion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    return GameCore::Game::Religion::Get().HasBeenFounded(eReligion);
}

// Linux XP2 RVA 0x2766f80
bool Religion::HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const {
    return GameCore::Game::Religion::Get().HasBeliefEachType(eReligion, ePlayer);
}

// Linux XP2 RVA 0x2766fa0
bool Religion::IsInSomePantheon(GameCore::BeliefTypes eBelief) const {
    return GameCore::Game::Religion::Get().IsInSomePantheon(eBelief);
}

// Linux XP2 RVA 0x2767050
bool Religion::IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    return GameCore::Game::Religion::Get().IsNewTypeForReligion(eBelief, eReligion);
}

// Linux XP2 RVA 0x2767070
bool Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    return GameCore::Game::Religion::Get().IsTooManyForReligion(eBelief, eReligion);
}

// Linux XP2 RVA 0x2766ea0
Localization::String Religion::GetName(GameCore::ReligionTypes eReligion) const {
    if (eReligion != static_cast<GameCore::ReligionTypes>(-1)) {
        auto& religionDefinitions = GameCore::Definitions::GetReligionDefinitions();
        if (religionDefinitions.At(static_cast<unsigned int>(eReligion))->IsRequiresCustomName()) {
            const auto size2 = m_kValues.m_Religions.size();
            if (size2 != 0) {
                int i2 = 0;
                do {
                    auto& value = m_kValues.m_Religions[i2];
                    if (value.m_eReligion == eReligion) return Localization::String(value.m_szCustomName.c_str());
                    ++i2;
                } while (i2 < size2);
                return Localization::Lookup(religionDefinitions.At(static_cast<unsigned int>(eReligion))->GetName());
            }
            return Localization::Lookup(religionDefinitions.At(static_cast<unsigned int>(eReligion))->GetName());
        }
        return Localization::Lookup(religionDefinitions.At(static_cast<unsigned int>(eReligion))->GetName());
    }
    return Localization::String();
}

// Linux XP2 RVA 0x2766fc0
bool Religion::IsInSomeReligion(GameCore::BeliefTypes eBelief) const {
    for (const auto& religion : m_kValues.m_Religions)
        if (std::find(religion.m_Beliefs.begin(), religion.m_Beliefs.end(), eBelief) !=
            religion.m_Beliefs.end()) return true;
    return false;
}

// Linux XP2 RVA 0x2766df0
void Religion::Uninitialize() {}

} // namespace GameCore::Cache::Game

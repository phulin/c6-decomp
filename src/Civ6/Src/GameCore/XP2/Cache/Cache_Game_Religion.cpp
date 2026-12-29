#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.inl"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2766d00
void Religion::Initialize(const GameCore::Game::Religion* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

// Linux XP2 RVA 0x2766d10
void Religion::Fill(const GameCore::Game::Religion* pkGame, Values& kValues, bool) {
    const auto& vReligions = pkGame->m_kReligions.get();
    const uint uiCount = vReligions.size();
    kValues.m_Religions.resize(uiCount);
    auto* pkEntry = kValues.m_Religions.data();
    for (uint i = 0; i < uiCount; ++i, ++pkEntry) {
        const auto& kSource = vReligions[i];
        const auto eReligion = kSource.m_eReligion;
        pkEntry->m_eReligion = eReligion;
        pkEntry->m_eFounder = kSource.m_eFounder;
        pkEntry->m_iTurnFounded = kSource.m_iTurnFounded;
        pkEntry->m_szCustomName = pkGame->GetReligion(eReligion)->GetName();
        pkEntry->m_Beliefs = kSource.m_Beliefs;
    }
}

// Linux XP2 RVA 0x2766e00
void Religion::Update(const GameCore::Game::Religion* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x2766e30
void Religion::Check(const GameCore::Game::Religion* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x2766e80
void Religion::Update(const ReligionList& kReligions) { m_kValues.m_Religions = kReligions; }

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {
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

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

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
    GameCore::BeliefTypes * result;
    for (auto& religion : m_kValues.m_Religions) {
        auto* begin2 = religion.m_Beliefs.begin();
        auto* end2 = religion.m_Beliefs.end();
        if (begin2 != end2) {
            GameCore::BeliefTypes * it2 = const_cast<GameCore::BeliefTypes *>(begin2);
            do {
                if (*it2 == eBelief) break;
                ++it2;
            } while (end2 != it2);
            result = it2;
        } else {
            result = const_cast<GameCore::BeliefTypes *>(begin2);
        }
        if (result != religion.m_Beliefs.end()) return true;
    }
    return false;
}

} // namespace GameCore::Cache::Game

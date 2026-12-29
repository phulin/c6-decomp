#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerReligion::EventStream { class Entry; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Religion; }

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerReligion_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Player {

class Religion {
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameAttribute m_FaithYield;
    GameCore::PlayerReligion::Reflection::Variants1 m_Variants;
public:
    // XP2 declaration 0x27e55e0
    Religion(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27e5660
    ~Religion();
    // XP2 declaration 0x27e5670
    void Initialize(const GameCore::Player::Religion * pkReligion, bool bInitailizeChildObjects);
    // XP2 declaration 0x27e5780
    void Uninitialize();
    // XP2 declaration 0x27e5680
    void Update(const GameCore::Player::Religion * pkReligion, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e5880
    void Update(const GameCore::Cache::PlayerReligion::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e58c0
    GameCore::FixedPoint GetFaithYield() const;
    // XP2 declaration 0x27e58e0
    std::string GetFaithYieldToolTip() const;
    // XP2 declaration 0x27e5900
    GameCore::FixedPoint GetFaithBalance() const;
    // XP2 declaration 0x27e5920
    GameCore::ReligionTypes GetReligionTypeCreated() const;
    // XP2 declaration 0x27e5930
    GameCore::BeliefTypes GetPantheon() const;
    // XP2 declaration 0x27e5950
    bool HasReligiousFoundingUnit() const;
    // XP2 declaration 0x27e5980
    int GetNumBeliefsEarned() const;
    // XP2 declaration 0x27e5940
    bool CanCreatePantheon() const;
    // XP2 declaration 0x27e5990
    GameCore::Player::CityID GetHolyCityID() const;
    // XP2 declaration 0x27e5960
    bool HasLaunchedInquisition() const;
    // XP2 declaration 0x27e5970
    GameCore::ReligionTypes GetReligionInMajorityOfCities() const;
    // XP2 declaration 0x27e59b0
    bool CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x27e5790
    static void Fill(const GameCore::Player::Religion * pkReligion, GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer);
};

} // namespace GameCore::Cache::Player

#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class Religion {
public:
    // XP2 declaration 0x27e55e0
    Religion(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27e5660
    ~Religion();
    // XP2 declaration 0x27e5670
    void Initialize(const GameCore::Player::Religion * pkReligion, bool bInitailizeChildObjects);
    // XP2 declaration 0x27e5680
    void Update(const GameCore::Player::Religion * pkReligion, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e5780
    void Uninitialize();
    // XP2 declaration 0x27e5790
    static void Fill(const GameCore::Player::Religion * pkReligion, GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27e5880
    void Update(const GameCore::Cache::PlayerReligion::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e58c0
    GameCore::FixedPoint GetFaithYield() const;
    // XP2 declaration 0x27e58e0
    // DWARF: std::__1::string GetFaithYieldToolTip() const;
    xp2::Type<"std::__1::string"> GetFaithYieldToolTip() const;
    // XP2 declaration 0x27e5900
    GameCore::FixedPoint GetFaithBalance() const;
    // XP2 declaration 0x27e5920
    GameCore::ReligionTypes GetReligionTypeCreated() const;
    // XP2 declaration 0x27e5930
    GameCore::BeliefTypes GetPantheon() const;
    // XP2 declaration 0x27e5940
    bool CanCreatePantheon() const;
    // XP2 declaration 0x27e5950
    bool HasReligiousFoundingUnit() const;
    // XP2 declaration 0x27e5960
    bool HasLaunchedInquisition() const;
    // XP2 declaration 0x27e5970
    GameCore::ReligionTypes GetReligionInMajorityOfCities() const;
    // XP2 declaration 0x27e5980
    int GetNumBeliefsEarned() const;
    // XP2 declaration 0x27e5990
    GameCore::Player::CityID GetHolyCityID() const;
    // XP2 declaration 0x27e59b0
    bool CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    xp2::Type<"GameAttribute"> m_FaithYield;  // 0x8
    xp2::Type<"GameCore::PlayerReligion::Reflection::Variants1"> m_Variants;  // 0x68
};

} // namespace xp2::GameCore::Cache::Player

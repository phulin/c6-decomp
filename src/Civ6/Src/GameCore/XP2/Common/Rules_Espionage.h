#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules {

enum class EspionageResultTypes : int { NO_ESPIONAGE_RESULT = -1, ESPIONAGE_KILLED = 0, ESPIONAGE_CAPTURED = 1, ESPIONAGE_FAIL_MUST_ESCAPE = 2, ESPIONAGE_FAIL_UNDETECTED = 3, ESPIONAGE_SUCCESS_MUST_ESCAPE = 4, ESPIONAGE_SUCCESS_UNDETECTED = 5, NUM_ESPIONAGE_RESULTS = 6, };

enum class EspionageCityDisplacementReasonTypes : int { NO_DISPLACEMENT_REASON = -1, DISPLACEMENT_REASON_CITY_CAPTURED = 0, DISPLACEMENT_REASON_ALLIANCE = 1, };

} // namespace GameCore::Rules

namespace GameCore::Rules::Espionage {

enum InstanceKind { ESPIONAGE = 879132819, };

} // namespace GameCore::Rules::Espionage

namespace GameCore::City { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Espionage_Shared.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Espionage {

class Instance : public GameCore::Rules::Espionage::Shared::Instance, public GameCore::Rules::IInstance {
    using ResultsArray = eastl::vector<int, eastl::allocator>;
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2be62b0
    Instance();
    // XP2 declaration 0x2be6280
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2be62a0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bea510
    virtual uint GetID() const;
    // XP2 declaration 0x2be6300
    virtual void Initialize();
    // XP2 declaration 0x2be6310
    virtual void InitializePostLoad();
    // XP2 declaration 0x2be6320
    virtual void Uninitialize();
    // XP2 declaration 0x2be62e0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2be62f0
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2be6350
    GameCore::Rules::EspionageResultTypes GetEspionageResult(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, GameCore::Unit::Instance * pkCounterSpy);
    // XP2 declaration 0x2be6620
    GameCore::FixedPoint GetResultProbability(GameCore::Rules::EspionageResultTypes eResult, GameCore::UnitOperationTypes eOperation, const GameCore::Unit::Instance * pkSpy, const GameCore::Unit::Instance * pkCounterSpy, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2be6760
    int GetTimeToComplete(GameCore::UnitOperationTypes eOperation, const GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2be6850
    GameCore::Unit::Instance * GetCounterSpy(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2be6a80
    Localization::String BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText);
    // XP2 declaration 0x2be73c0
    GameCore::Rules::EspionageResultTypes GetEscapeResult(GameCore::Unit::Instance * pkSpy, GameCore::Unit::Instance * pkCounterSpy, bool bPoliceInPosition);
    // XP2 declaration 0x2be75c0
    void JumpToCityCenter(GameCore::Unit::Instance * pkSpy, GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x2be7b20
    void JumpToDistrict(GameCore::Unit::Instance * pkSpy, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2be7bd0
    bool IsCityCenterContaminated(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2be7c30
    bool IsRequiredDistrictContaminated(const GameCore::City::Instance * pkCity, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2be7c90
    void AbortMission(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2be8070
    void ResetFailedSpy(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2be82d0
    void CaptureSpy(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, GameCore::Unit::Instance * pkCounterSpy);
    // XP2 declaration 0x2be7650
    void KillSpy(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, GameCore::Unit::Instance * pkCounterSpy);
    // XP2 declaration 0x2be8800
    void RewardCounterSpy(GameCore::UnitOperationTypes eOperation, GameCore::Rules::EspionageResultTypes eResult, GameCore::Unit::Instance * pkCounterSpy);
    // XP2 declaration 0x2be8ba0
    void ResolveEscape(GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2be92d0
    void AwardLoot(GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2be7f20
    void ResetSpyData(GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2be8b40
    void LevelUpSpy(GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2be99f0
    int GetTravelTime(const GameCore::Unit::Instance * pkUnit, const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2be9ab0
    int GetEstablishInCityTime(const GameCore::Unit::Instance * pkUnit, const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2be9b90
    void DisplaceSpiesOnAlliance(const GameCore::City::Instance * pkCity, GameCore::PlayerTypes eCityOwnerAlly);
    // XP2 declaration 0x2be9f80
    void DisplaceSpiesOnCityCapture(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2be9fe0
    void DisplaceSpiesOnCityDestroy(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2be9bb0
    void DisplacePlayerSpiesFromCity(const GameCore::City::Instance * pkCity, GameCore::PlayerTypes ePlayer, GameCore::Rules::EspionageCityDisplacementReasonTypes eReason);
    // XP2 declaration 0x2be90e0
    bool ArePoliceInPosition(GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2be9ff0
    bool DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes ePlayer, GameCore::UnitOperationTypes eOperation, GameCore::PlotCoord kLocation);
protected:
    // XP2 declaration 0x2be6470
    GameCore::Rules::Espionage::Instance::ResultsArray GetResultsArray(GameCore::UnitOperationTypes eOperation, const GameCore::Unit::Instance * pkSpy, const GameCore::Unit::Instance * pkCounterSpy, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2be9530
    int ComputeNeededDieRoll(GameCore::UnitOperationTypes eOperation, const GameCore::Unit::Instance * pkSpy, const GameCore::Unit::Instance * pkCounterSpy, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2be98f0
    int GetNumRollsForResult(int iLowRoll, int iHighRoll);
    // XP2 declaration 0x2be74c0
    GameCore::Rules::Espionage::Instance::ResultsArray GetEscapeResultsArray(GameCore::Unit::Instance * pkSpy, GameCore::Unit::Instance * pkCounterSpy, bool bPoliceInPosition);
    // XP2 declaration 0x2be9920
    int ComputeEscapeNeededDieRoll(GameCore::Unit::Instance * pkSpy, GameCore::Unit::Instance * pkCounterSpy, bool bPoliceInPosition);
};

inline uint Instance::GetID() const { return 0x34668093; }
}

namespace GameCore::Rules::Espionage { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Espionage {

// XP2 declaration 0x2be61f0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be6270
GameCore::Rules::Espionage::Instance & Get();

} // namespace GameCore::Rules::Espionage

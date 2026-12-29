#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Player { class DiplomaticModifierTracker; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::DiplomaticModifierTracker &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::DiplomaticModifierTracker &);
}

namespace GameCore::Player {

class DiplomaticModifierTracker {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::DiplomaticModifierTracker &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::DiplomaticModifierTracker &);
    bool m_isActive;
    GameCore::FixedPoint m_currentValue;
    int m_accumulationTurnCount;
    ::String::Basic m_modifierName;
    GameCore::DiplomaticVisibilityTypes m_visibility;
    GameCore::FixedPoint m_initialValue;
    GameCore::FixedPoint m_maxValue;
    GameCore::FixedPoint m_increment;
    int m_incrementTurns;
    GameCore::FixedPoint m_reduction;
    int m_cooldownTurns;
public:
    // XP2 declaration 0x2adaef0
    DiplomaticModifierTracker();
    // XP2 declaration 0x2adaf80
    bool Initialize(GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction, const char * modifierName, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x2adb2f0
    void Activate();
    // XP2 declaration 0x2adb390
    void Deactivate();
    // XP2 declaration 0x2adccc0
    bool IsActive() const;
    // XP2 declaration 0x2adb110
    void Update();
    // XP2 declaration 0x2adcd70
    GameCore::DiplomaticVisibilityTypes Visibility() const;
    // XP2 declaration 0x20a0960
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2adcce0
    const ::String::Basic & GetName() const;
    // XP2 declaration 0x2adae60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;
namespace GameCore::Player { class DiplomaticModifierTracker; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Player { struct PlayerDiploInitParameters; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Player { class DiplomacyBlackboard; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::DiplomacyBlackboard &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::DiplomacyBlackboard &);
}

namespace GameCore::Player {

class DiplomacyBlackboard {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::DiplomacyBlackboard &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::DiplomacyBlackboard &);
    static const uint DIPLOMATIC_MODIFIERS = 402487228;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    eastl::map<std::int64_t, ::Types::StaticArray<FixedPointT<8>, 64>, eastl::less<std::int64_t>, eastl::allocator> m_fixedPointArrays;
    eastl::map<std::int64_t, ::Types::StaticArray<unsigned int, 64>, eastl::less<std::int64_t>, eastl::allocator> m_uintArrays;
    eastl::map<std::int64_t, ::Types::StaticArray<bool, 64>, eastl::less<std::int64_t>, eastl::allocator> m_boolArrays;
    ::Types::Vector<eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>, ::Types::LinearAlloc::Default<1, 0> > m_diplomaticModifiers;
    GameCore::PlayerTypes m_warmongerScratchPlayer;
    GameCore::FixedPoint m_warmongerScalingMultiplier;
    GameCore::FixedPoint m_warmongerScratchValue;
    ::Types::StaticArray<int, 64> m_aiBrokenPromises;
    ::Types::StaticArray<int, 64> m_aiKeptPromises;
    ::Types::StaticArray<int, 64> m_aiNoPromises;
    ::Types::StaticArray<int, 64> m_aiBrokenPromiseTurn;
    ::Types::StaticArray<int, 64> m_aiBrokenPledges;
    ::Types::StaticArray<int, 64> m_aiKeptPledges;
    ::Types::StaticArray<int, 64> m_aiNoPledges;
    ::Types::StaticArray<int, 64> m_aiFirstImpressions;
    ::Types::StaticArray<int, 64> m_aiOneSidedTradeValue;
public:
    // XP2 declaration 0x2adb3c0
    DiplomacyBlackboard();
    // XP2 declaration 0x2adb4b0
    void Initialize(GameCore::Player::Instance * pPlayer, const GameCore::Player::PlayerDiploInitParameters & kParams);
    // XP2 declaration 0x2adb730
    void Uninitialize();
    // XP2 declaration 0x2adccd0
    const GameCore::Player::Instance & GetPlayer() const;
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2adb740
    void Activate(GameCore::PlayerTypes opponent, GameCore::IDType modifierId, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction, const char * modifierName, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x2adbab0
    void Deactivate(GameCore::PlayerTypes opponent, GameCore::IDType modifierId);
    // XP2 declaration 0x2adbcb0
    void Update();
    // XP2 declaration 0x2adbf40
    GameCore::FixedPoint GetDiplomaticModifier(GameCore::PlayerTypes opponent, GameCore::DiplomaticVisibilityTypes vis) const;
    // XP2 declaration 0x2adc090
    GameCore::FixedPoint GetDiplomaticModifierFrom(GameCore::PlayerTypes opponent, GameCore::DiplomaticVisibilityTypes vis, GameCore::IDType modifierId) const;
    // XP2 declaration 0x20a08f0
    const eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator> & GetAllDiplomaticModifiersFrom(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x24239b0
    int GetOneSidedTradeValueTo(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2adc020
    void ChangeOneSidedTradeValueTo(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2423870
    int GetBrokenPromisesOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2423890
    void ResetBrokenPromisesOn(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2adc180
    void ChangeBrokenPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2423910
    int GetKeptPromisesOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2423930
    void ChangeKeptPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2423960
    int GetNoPromisesOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2423980
    void ChangeNoPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2ab6db0
    int GetBrokenPromiseTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2429360
    int GetBrokenPledgesOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2429380
    void ResetBrokenPledgesOn(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2ab89d0
    void ChangeBrokenPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x24293b0
    int GetKeptPledgesOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x24293d0
    void ChangeKeptPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2429400
    int GetNoPledgesOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2429420
    void ChangeNoPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2429450
    int GetFirstImpression(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2ada980
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x2adb910
    void LogModifierActivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, ::String::Basic name, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction);
    // XP2 declaration 0x2adbe10
    void LogModifierUpdate(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, ::String::Basic name, GameCore::FixedPoint newValue);
    // XP2 declaration 0x2adbb90
    void LogModifierDeactivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, ::String::Basic name);
    // XP2 declaration 0x2adcf60
    int64 GetId(uint32 id, uint32 tag) const;
public:
    // XP2 declaration 0x2adc1d0
    // XP2 declaration 0x2adc3d0
    // XP2 declaration 0x2adc5d0
    template<class MethodT0>
    MethodT0 & Get(uint32 id, uint32 tag, int index);
    // XP2 declaration 0x2adc290
    // XP2 declaration 0x2adc490
    // XP2 declaration 0x2adc690
    template<class MethodT0>
    const MethodT0 & Get(uint32 id, uint32 tag, int index) const;
    // XP2 declaration 0x2adc300
    // XP2 declaration 0x2adc500
    // XP2 declaration 0x2adc700
    template<class MethodT0>
    void Set(uint32 id, uint32 tag, int index, MethodT0 & value);
};

} // namespace GameCore::Player

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
inline bool GameCore::Player::DiplomaticModifierTracker::IsActive() const {
    return m_isActive;
}
namespace GameCore::Player {
inline DiplomaticModifierTracker::DiplomaticModifierTracker()
    : m_isActive(false), m_currentValue(0), m_accumulationTurnCount(0), m_modifierName("Unknown"),
      m_visibility(DiplomaticVisibilityTypes(-1)), m_initialValue(0), m_maxValue(0), m_increment(0),
      m_incrementTurns(0), m_reduction(0), m_cooldownTurns(0) {}
}
namespace GameCore::Player {
inline GameCore::FixedPoint DiplomaticModifierTracker::Value() const {
    return m_currentValue;
}
}
namespace GameCore::Player {
inline const ::String::Basic & DiplomaticModifierTracker::GetName() const {
    return m_modifierName;
}
}
namespace GameCore::Player {
inline GameCore::DiplomaticVisibilityTypes DiplomaticModifierTracker::Visibility() const {
    return m_visibility;
}
}

namespace GameCore::Player {
inline const eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator> & DiplomacyBlackboard::GetAllDiplomaticModifiersFrom(GameCore::PlayerTypes opponent) const {
    return m_diplomaticModifiers[static_cast<size_t>(opponent)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetBrokenPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPromises[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ResetBrokenPromisesOn(GameCore::PlayerTypes ePlayer) {
    m_aiBrokenPromises[static_cast<size_t>(ePlayer)] = 0;
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetKeptPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiKeptPromises[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetNoPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiNoPromises[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetOneSidedTradeValueTo(GameCore::PlayerTypes ePlayer) const {
    return m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetBrokenPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPledges[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ResetBrokenPledgesOn(GameCore::PlayerTypes ePlayer) {
    m_aiBrokenPledges[static_cast<size_t>(ePlayer)] = 0;
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetKeptPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiKeptPledges[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetNoPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiNoPledges[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetFirstImpression(GameCore::PlayerTypes ePlayer) const {
    return m_aiFirstImpressions[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetBrokenPromiseTurn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPromiseTurn[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline const GameCore::Player::Instance & DiplomacyBlackboard::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeKeptPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiKeptPromises[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeNoPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiNoPromises[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeKeptPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiKeptPledges[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeNoPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiNoPledges[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeBrokenPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiBrokenPledges[static_cast<size_t>(ePlayer)] += iDelta;
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2adcf60
inline int64 DiplomacyBlackboard::GetId(uint32 id, uint32 tag) const {
    return static_cast<int64>((static_cast<uint64>(id) << 32) | tag);
}

} // namespace GameCore::Player

#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/MinorCivBonusTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionMinorCivBonusTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::MinorCivBonusTypes m_minorCivBonus;
    ::Types::StaticArray<GameCore::MinorCivBonusTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::MinorCivBonusTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5c950
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5c960
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5c9b0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5ca00
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5cb10
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5cbd0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c616e0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::MinorCivBonusTypes & target);
    // XP2 declaration 0x2c61700
    virtual const ::Types::Vector<GameCore::MinorCivBonusTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::MinorCivBonusTypes a);
    // XP2 declaration 0x2c5cc90
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5cca0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5cce0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5cd80
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5ce40
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5cef0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61710
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5cf60
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5cfc0
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61700
inline const ::Types::Vector<MinorCivBonusTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, MinorCivBonusTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

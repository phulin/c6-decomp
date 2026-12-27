#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionYieldTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::YieldTypes m_yield;
    ::Types::StaticArray<GameCore::YieldTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::YieldTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5d730
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5d740
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5d790
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5d7e0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5d8f0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5d9b0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61760
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::YieldTypes & target);
    // XP2 declaration 0x2c61780
    virtual const ::Types::Vector<GameCore::YieldTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::YieldTypes a);
    // XP2 declaration 0x2c5da70
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5da80
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5dac0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5db60
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5dc20
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5dcd0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61790
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5dd40
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5dda0
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61780
inline const ::Types::Vector<YieldTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionYieldTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, YieldTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

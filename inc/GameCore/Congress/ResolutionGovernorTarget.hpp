#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionGovernorTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::GovernorTypes m_governor;
    ::Types::StaticArray<GameCore::GovernorTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::GovernorTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5d040
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5d050
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5d0a0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5d0f0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5d200
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5d2c0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61720
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GovernorTypes & target);
    // XP2 declaration 0x2c61740
    virtual const ::Types::Vector<GameCore::GovernorTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GovernorTypes a);
    // XP2 declaration 0x2c5d380
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5d390
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5d3d0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5d470
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5d530
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5d5e0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61750
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5d650
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5d6b0
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61740
inline const ::Types::Vector<GovernorTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGovernorTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernorTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

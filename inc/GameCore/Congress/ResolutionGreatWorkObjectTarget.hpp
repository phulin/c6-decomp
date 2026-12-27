#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionGreatWorkObjectTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::GreatWorkObjectTypes m_greatWorkObject;
    ::Types::StaticArray<GameCore::GreatWorkObjectTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5bb70
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5bb80
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5bbd0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5bc20
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5bd30
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5bdf0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61660
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GreatWorkObjectTypes & target);
    // XP2 declaration 0x2c61680
    virtual const ::Types::Vector<GameCore::GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GreatWorkObjectTypes a);
    // XP2 declaration 0x2c5beb0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5bec0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5bf00
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5bfa0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5c060
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5c110
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61690
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5c180
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5c1e0
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61680
inline const ::Types::Vector<GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatWorkObjectTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

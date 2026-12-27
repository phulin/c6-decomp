#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionPlayerTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::PlayerTypes m_player;
    ::Types::StaticArray<GameCore::PlayerTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c58480
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c58490
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c584f0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c58550
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c58620
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c586e0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61080
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::PlayerTypes & target);
    // XP2 declaration 0x2c61370
    virtual const ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::PlayerTypes a);
    // XP2 declaration 0x2c587a0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c587b0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c587f0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c58880
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c58910
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c58a00
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61470
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c58a60
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c58ac0
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61370
inline const ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionPlayerTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PlayerTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

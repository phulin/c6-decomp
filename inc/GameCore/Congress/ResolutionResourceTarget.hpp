#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionResourceTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::ResourceTypes m_resource;
    ::Types::StaticArray<GameCore::ResourceTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c591f0
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c59200
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c59250
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c592a0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c593b0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c59470
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c614e0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ResourceTypes & target);
    // XP2 declaration 0x2c61500
    virtual const ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ResourceTypes a);
    // XP2 declaration 0x2c59530
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c59540
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c59580
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c59620
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c596e0
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c59790
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61510
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c59800
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c59860
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61500
inline const ::Types::Vector<ResourceTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionResourceTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ResourceTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

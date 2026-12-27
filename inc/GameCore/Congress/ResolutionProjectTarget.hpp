#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionProjectTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::ProjectTypes m_project;
    ::Types::StaticArray<GameCore::ProjectTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::ProjectTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5b480
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5b490
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5b4e0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5b530
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5b640
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5b700
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61620
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ProjectTypes & target);
    // XP2 declaration 0x2c61640
    virtual const ::Types::Vector<GameCore::ProjectTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ProjectTypes a);
    // XP2 declaration 0x2c5b7c0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5b7d0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5b810
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5b8b0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5b970
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5ba20
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61650
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5ba90
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5baf0
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61640
inline const ::Types::Vector<ProjectTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionProjectTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ProjectTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionUnitPromotionTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::UnitPromotionClassTypes m_promotionClass;
    ::Types::StaticArray<GameCore::UnitPromotionClassTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c598c0
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c598d0
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c59920
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c59970
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c59a80
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c59b40
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61520
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::UnitPromotionClassTypes & target);
    // XP2 declaration 0x2c61540
    virtual const ::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::UnitPromotionClassTypes a);
    // XP2 declaration 0x2c59c00
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c59c10
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c59c50
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c59cf0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c59db0
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c59e60
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61550
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c59ed0
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c59f30
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61540
inline const ::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionUnitPromotionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitPromotionClassTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

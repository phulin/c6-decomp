#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Congress { class ResolutionTarget; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Congress::ResolutionTarget &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Congress::ResolutionTarget &);
}

namespace GameCore::Congress {

class ResolutionTarget {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Congress::ResolutionTarget &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Congress::ResolutionTarget &);
public:
    virtual const char * GetResolutionTypeString() const = 0;
    virtual ::String::Basic GetTargetTypeString() const = 0;
    virtual ::String::Basic GetTargetStringForUI() const = 0;
    virtual void FindResolutionOptions() = 0;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > &) const = 0;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > &) const = 0;
    // XP2 declaration 0x2c61480
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::PlayerTypes & target);
    // XP2 declaration 0x2c610a0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ReligionTypes & target);
    // XP2 declaration 0x2c610d0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ResourceTypes & target);
    // XP2 declaration 0x2c61100
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::UnitPromotionClassTypes & target);
    // XP2 declaration 0x2c61130
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::DistrictTypes & target);
    // XP2 declaration 0x2c61160
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::PolicyTypes & target);
    // XP2 declaration 0x2c61190
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GovernmentTypes & target);
    // XP2 declaration 0x2c611c0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ProjectTypes & target);
    // XP2 declaration 0x2c611f0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GreatWorkObjectTypes & target);
    // XP2 declaration 0x2c61220
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GreatPersonClassTypes & target);
    // XP2 declaration 0x2c61250
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::MinorCivBonusTypes & target);
    // XP2 declaration 0x2c61280
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GovernorTypes & target);
    // XP2 declaration 0x2c612b0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::YieldTypes & target);
    // XP2 declaration 0x2c612e0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::BuildingTypes & target);
    // XP2 declaration 0x2c61310
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::FeatureTypes & target);
    // XP2 declaration 0x2c61340
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::UnitOperationTypes & target);
    virtual void SetFinalTarget(uint) = 0;
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes) = 0;
    // XP2 declaration 0x2c614b0
    virtual const ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::PlayerTypes a);
    // XP2 declaration 0x2c61380
    virtual const ::Types::Vector<GameCore::ReligionTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ReligionTypes a);
    // XP2 declaration 0x2c61390
    virtual const ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ResourceTypes a);
    // XP2 declaration 0x2c613a0
    virtual const ::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::UnitPromotionClassTypes a);
    // XP2 declaration 0x2c613b0
    virtual const ::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::DistrictTypes a);
    // XP2 declaration 0x2c613c0
    virtual const ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::PolicyTypes a);
    // XP2 declaration 0x2c613d0
    virtual const ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GovernmentTypes a);
    // XP2 declaration 0x2c613e0
    virtual const ::Types::Vector<GameCore::ProjectTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ProjectTypes a);
    // XP2 declaration 0x2c613f0
    virtual const ::Types::Vector<GameCore::GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GreatWorkObjectTypes a);
    // XP2 declaration 0x2c61400
    virtual const ::Types::Vector<GameCore::GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GreatPersonClassTypes a);
    // XP2 declaration 0x2c61410
    virtual const ::Types::Vector<GameCore::MinorCivBonusTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::MinorCivBonusTypes a);
    // XP2 declaration 0x2c61420
    virtual const ::Types::Vector<GameCore::GovernorTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GovernorTypes a);
    // XP2 declaration 0x2c61430
    virtual const ::Types::Vector<GameCore::YieldTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::YieldTypes a);
    // XP2 declaration 0x2c61440
    virtual const ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::BuildingTypes a);
    // XP2 declaration 0x2c61450
    virtual const ::Types::Vector<GameCore::FeatureTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::FeatureTypes a);
    // XP2 declaration 0x2c61460
    virtual const ::Types::Vector<GameCore::UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::UnitOperationTypes a);
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > &) = 0;
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > &) = 0;
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> &) const = 0;
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> &) const = 0;
    virtual uint GetFinalTargetIndex() const = 0;
protected:
    virtual ::Serialization::OStream & Write(::Serialization::OStream &) const = 0;
    virtual ::Serialization::IStream & Read(::Serialization::IStream &) = 0;
public:
    // XP2 declaration 0x2c61e70
    // XP2 declaration 0x2c61e80
    // XP2 declaration 0x2c61e90
    // XP2 declaration 0x2c61ea0
    // XP2 declaration 0x2c61eb0
    // XP2 declaration 0x2c61ec0
    // XP2 declaration 0x2c61ed0
    // XP2 declaration 0x2c61ee0
    // XP2 declaration 0x2c61ef0
    // XP2 declaration 0x2c61f00
    // XP2 declaration 0x2c61f10
    // XP2 declaration 0x2c61f20
    // XP2 declaration 0x2c61f30
    // XP2 declaration 0x2c61f40
    // XP2 declaration 0x2c61f50
    // XP2 declaration 0x2c626e0
    template<class MethodT0>
    void SubmitTarget(GameCore::PlayerTypes player, const MethodT0 & target);
    // XP2 declaration 0x2c61f60
    // XP2 declaration 0x2c61fe0
    // XP2 declaration 0x2c62060
    // XP2 declaration 0x2c620e0
    // XP2 declaration 0x2c62160
    // XP2 declaration 0x2c621e0
    // XP2 declaration 0x2c62260
    // XP2 declaration 0x2c622e0
    // XP2 declaration 0x2c62360
    // XP2 declaration 0x2c623e0
    // XP2 declaration 0x2c62460
    // XP2 declaration 0x2c624e0
    // XP2 declaration 0x2c62560
    // XP2 declaration 0x2c625e0
    // XP2 declaration 0x2c62660
    // XP2 declaration 0x2c626f0
    template<class MethodT0>
    const ::Types::Vector<MethodT0, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, MethodT0 unused);
};

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

// Linux XP2 RVA 0x2c61370
inline const ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionPlayerTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PlayerTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress {

class ResolutionReligionTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::ReligionTypes m_religion;
    ::Types::StaticArray<GameCore::ReligionTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::ReligionTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c58b20
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c58b30
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c58b80
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c58bc0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c58ca0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c58d60
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61490
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ReligionTypes & target);
    // XP2 declaration 0x2c614c0
    virtual const ::Types::Vector<GameCore::ReligionTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ReligionTypes a);
    // XP2 declaration 0x2c58e20
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c58e30
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c58e70
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c58f10
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c58fd0
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c590c0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c614d0
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c59130
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c59190
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

// Linux XP2 RVA 0x2c614c0
inline const ::Types::Vector<ReligionTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionReligionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ReligionTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

// Linux XP2 RVA 0x2c61500
inline const ::Types::Vector<ResourceTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionResourceTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ResourceTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

// Linux XP2 RVA 0x2c61540
inline const ::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionUnitPromotionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitPromotionClassTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress {

class ResolutionDistrictTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::DistrictTypes m_district;
    ::Types::StaticArray<GameCore::DistrictTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c59fb0
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c59fc0
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5a010
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5a060
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5a170
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5a230
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61560
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::DistrictTypes & target);
    // XP2 declaration 0x2c61580
    virtual const ::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::DistrictTypes a);
    // XP2 declaration 0x2c5a2f0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5a300
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5a340
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5a3e0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5a4a0
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5a550
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61590
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5a5c0
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5a620
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

// Linux XP2 RVA 0x2c61580
inline const ::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionDistrictTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, DistrictTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress {

class ResolutionPolicyTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::PolicyTypes m_policy;
    ::Types::StaticArray<GameCore::PolicyTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5a6a0
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5a6b0
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5a700
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5a750
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5a860
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5a920
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c615a0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::PolicyTypes & target);
    // XP2 declaration 0x2c615c0
    virtual const ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::PolicyTypes a);
    // XP2 declaration 0x2c5a9e0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5a9f0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5aa30
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5aad0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5ab90
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5ac40
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c615d0
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5acb0
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5ad10
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

// Linux XP2 RVA 0x2c615c0
inline const ::Types::Vector<PolicyTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionPolicyTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PolicyTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress {

class ResolutionGovernmentTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::GovernmentTypes m_government;
    ::Types::StaticArray<GameCore::GovernmentTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5ad90
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5ada0
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5adf0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5ae40
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5af50
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5b010
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c615e0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GovernmentTypes & target);
    // XP2 declaration 0x2c61600
    virtual const ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GovernmentTypes a);
    // XP2 declaration 0x2c5b0d0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5b0e0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5b120
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5b1c0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5b280
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5b330
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61610
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5b3a0
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5b400
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

// Linux XP2 RVA 0x2c61600
inline const ::Types::Vector<GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGovernmentTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernmentTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

// Linux XP2 RVA 0x2c61640
inline const ::Types::Vector<ProjectTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionProjectTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ProjectTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

// Linux XP2 RVA 0x2c61680
inline const ::Types::Vector<GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatWorkObjectTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress {

class ResolutionGreatPersonClassTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::GreatPersonClassTypes m_greatPersonClass;
    ::Types::StaticArray<GameCore::GreatPersonClassTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5c260
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5c270
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5c2c0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5c310
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5c420
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5c4e0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c616a0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GreatPersonClassTypes & target);
    // XP2 declaration 0x2c616c0
    virtual const ::Types::Vector<GameCore::GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GreatPersonClassTypes a);
    // XP2 declaration 0x2c5c5a0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5c5b0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5c5f0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5c690
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5c750
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5c800
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c616d0
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5c870
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5c8d0
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

// Linux XP2 RVA 0x2c616c0
inline const ::Types::Vector<GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatPersonClassTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

// Linux XP2 RVA 0x2c61700
inline const ::Types::Vector<MinorCivBonusTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, MinorCivBonusTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

// Linux XP2 RVA 0x2c61740
inline const ::Types::Vector<GovernorTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGovernorTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernorTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

// Linux XP2 RVA 0x2c61780
inline const ::Types::Vector<YieldTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionYieldTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, YieldTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress {

class ResolutionBuildingTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::BuildingTypes m_building;
    ::Types::StaticArray<GameCore::BuildingTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5de20
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5de30
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5de80
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5ded0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5dfe0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5e0a0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c617a0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::BuildingTypes & target);
    // XP2 declaration 0x2c617c0
    virtual const ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::BuildingTypes a);
    // XP2 declaration 0x2c5e160
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5e170
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5e1b0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5e250
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5e310
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5e3c0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c617d0
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5e430
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5e490
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

// Linux XP2 RVA 0x2c617c0
inline const ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionBuildingTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, BuildingTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress {

class ResolutionFeatureTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::FeatureTypes m_Feature;
    ::Types::StaticArray<GameCore::FeatureTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::FeatureTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5e510
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5e520
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5e570
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5e5c0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5e6d0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5e790
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c617e0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::FeatureTypes & target);
    // XP2 declaration 0x2c61800
    virtual const ::Types::Vector<GameCore::FeatureTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::FeatureTypes a);
    // XP2 declaration 0x2c5e850
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5e860
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5e8a0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5e940
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5ea00
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5eab0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61810
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5eb20
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5eb80
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

// Linux XP2 RVA 0x2c61800
inline const ::Types::Vector<FeatureTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionFeatureTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, FeatureTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress {

class ResolutionUnitOperationTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::UnitOperationTypes m_Operation;
    ::Types::StaticArray<GameCore::UnitOperationTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5ec00
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5ec10
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5ec60
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5ecb0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5edc0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5ee80
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61820
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::UnitOperationTypes & target);
    // XP2 declaration 0x2c61840
    virtual const ::Types::Vector<GameCore::UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::UnitOperationTypes a);
    // XP2 declaration 0x2c5ef40
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5ef50
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5ef90
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5f030
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5f0f0
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5f1a0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61850
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5f210
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5f270
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

// Linux XP2 RVA 0x2c61840
inline const ::Types::Vector<UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionUnitOperationTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitOperationTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress

namespace GameCore::Congress { class ResolutionTarget; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Congress { class Resolution; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Congress::Resolution &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Congress::Resolution &);
}

namespace GameCore::Congress {

class Resolution {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Congress::Resolution &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Congress::Resolution &);
    template<class MethodT0>
    using PossibleResolutionVector = ::Types::Vector<MethodT0, ::Types::LinearAlloc::Default<1, 0> >;
    GameCore::ResolutionTypes eResolution;
    ::Types::StaticArray<int, 64> iSelectedOption;
    ::Types::StaticArray<int, 64> iPlayerVotes;
    GameCore::PlayerTypes eWinningPlayer;
    std::shared_ptr<GameCore::Congress::ResolutionTarget> m_target;
public:
    // XP2 declaration 0x2c56520
    Resolution();
    // XP2 declaration 0x2c565d0
    Resolution(GameCore::ResolutionTypes resolution);
    // XP2 declaration 0x2c566d0
    void Copy(const GameCore::Congress::Resolution & otherResolution);
    // XP2 declaration 0x2c58360
    void Reset(bool forBidding);
    // XP2 declaration 0x204bb50
    GameCore::ResolutionTypes GetResolutionType() const;
    // XP2 declaration 0x280cd40
    int GetSelectedOption() const;
    // XP2 declaration 0x280d040
    int GetSelectedOption(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x280cdf0
    GameCore::PlayerTypes GetWinningPlayer() const;
    // XP2 declaration 0x2c56780
    void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c56820
    void LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c568c0
    void LogOptionsChosen(GameCore::PlayerTypes player, int option, int target);
    // XP2 declaration 0x2c56970
    void FindResolutionOptions();
    // XP2 declaration 0x2c56cf0
    int GetPlayerVotes(GameCore::PlayerTypes voter) const;
    // XP2 declaration 0x2c56d10
    bool SetPlayerVotes(GameCore::PlayerTypes voter, int newVotes);
    // XP2 declaration 0x2c56d40
    int GetTotalVotes() const;
    // XP2 declaration 0x2c56d90
    GameCore::PlayerTypes CalculateWinningPlayer();
    // XP2 declaration 0x2907860
    const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c4f950
    ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x280cdc0
    ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c583c0
    bool DidPlayerChooseWinningTarget(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2c58440
    void GetResolutionTargetsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c58460
    void GetChosenTargetsForUI(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c58340
    bool IsVotingAllowed() const;
    // XP2 declaration 0x2c58350
    bool IsBiddingAllowed() const;
private:
    // XP2 declaration 0x2c55c90
    void InitializeTarget(uint targetHash);
public:
    // XP2 declaration 0x204bb00
    // XP2 declaration 0x204c170
    // XP2 declaration 0x204c660
    // XP2 declaration 0x204c9b0
    // XP2 declaration 0x204cf70
    // XP2 declaration 0x204d530
    // XP2 declaration 0x204da20
    // XP2 declaration 0x204df70
    // XP2 declaration 0x204e2c0
    // XP2 declaration 0x204e880
    // XP2 declaration 0x204ee40
    // XP2 declaration 0x204f400
    // XP2 declaration 0x204f9b0
    // XP2 declaration 0x204ffe0
    // XP2 declaration 0x2050560
    // XP2 declaration 0x2050c90
    // XP2 declaration 0x2c58420
    template<class MethodT0>
    void GetResolutionTargets(GameCore::PlayerTypes player, GameCore::Congress::Resolution::PossibleResolutionVector<MethodT0> & output) const;
    // XP2 declaration 0x204be50
    // XP2 declaration 0x204c430
    // XP2 declaration 0x204c6b0
    // XP2 declaration 0x204cc70
    // XP2 declaration 0x204d230
    // XP2 declaration 0x204d7f0
    // XP2 declaration 0x204dd40
    // XP2 declaration 0x204dfc0
    // XP2 declaration 0x204e580
    // XP2 declaration 0x204eb40
    // XP2 declaration 0x204f100
    // XP2 declaration 0x204f6c0
    // XP2 declaration 0x204fc70
    // XP2 declaration 0x2050260
    // XP2 declaration 0x2050820
    // XP2 declaration 0x2050f50
    template<class MethodT0>
    void SubmitTargetAndOption(GameCore::PlayerTypes ePlayer, const MethodT0 & target, int option);
};

} // namespace GameCore::Congress

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const PlayerTypes& target) {
    SubmitTarget<PlayerTypes>(player, target);
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const ReligionTypes& target) {
    SubmitTarget<ReligionTypes>(player, static_cast<ReligionTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const ResourceTypes& target) {
    SubmitTarget<ResourceTypes>(player, static_cast<ResourceTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const UnitPromotionClassTypes& target) {
    SubmitTarget<UnitPromotionClassTypes>(player, static_cast<UnitPromotionClassTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const DistrictTypes& target) {
    SubmitTarget<DistrictTypes>(player, static_cast<DistrictTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const PolicyTypes& target) {
    SubmitTarget<PolicyTypes>(player, static_cast<PolicyTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const GovernmentTypes& target) {
    SubmitTarget<GovernmentTypes>(player, static_cast<GovernmentTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const ProjectTypes& target) {
    SubmitTarget<ProjectTypes>(player, static_cast<ProjectTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const GreatWorkObjectTypes& target) {
    SubmitTarget<GreatWorkObjectTypes>(player, static_cast<GreatWorkObjectTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const GreatPersonClassTypes& target) {
    SubmitTarget<GreatPersonClassTypes>(player, static_cast<GreatPersonClassTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const MinorCivBonusTypes& target) {
    SubmitTarget<MinorCivBonusTypes>(player, static_cast<MinorCivBonusTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const GovernorTypes& target) {
    SubmitTarget<GovernorTypes>(player, static_cast<GovernorTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const YieldTypes& target) {
    SubmitTarget<YieldTypes>(player, static_cast<YieldTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const BuildingTypes& target) {
    SubmitTarget<BuildingTypes>(player, static_cast<BuildingTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const FeatureTypes& target) {
    SubmitTarget<FeatureTypes>(player, static_cast<FeatureTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const UnitOperationTypes& target) {
    SubmitTarget<UnitOperationTypes>(player, static_cast<UnitOperationTypes>(Types::GetHash(target)));
}
}

namespace GameCore::Congress {
inline void ResolutionPlayerTarget::SubmitTarget(PlayerTypes player, const PlayerTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionPlayerTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_player);
}
}

namespace GameCore::Congress {
inline void ResolutionReligionTarget::SubmitTarget(PlayerTypes player, const ReligionTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionReligionTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_religion);
}
}

namespace GameCore::Congress {
inline void ResolutionResourceTarget::SubmitTarget(PlayerTypes player, const ResourceTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionResourceTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_resource);
}
}

namespace GameCore::Congress {
inline void ResolutionUnitPromotionTarget::SubmitTarget(PlayerTypes player, const UnitPromotionClassTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionUnitPromotionTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_promotionClass);
}
}

namespace GameCore::Congress {
inline void ResolutionDistrictTarget::SubmitTarget(PlayerTypes player, const DistrictTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionDistrictTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_district);
}
}

namespace GameCore::Congress {
inline void ResolutionPolicyTarget::SubmitTarget(PlayerTypes player, const PolicyTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionPolicyTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_policy);
}
}

namespace GameCore::Congress {
inline void ResolutionGovernmentTarget::SubmitTarget(PlayerTypes player, const GovernmentTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionGovernmentTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_government);
}
}

namespace GameCore::Congress {
inline void ResolutionProjectTarget::SubmitTarget(PlayerTypes player, const ProjectTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionProjectTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_project);
}
}

namespace GameCore::Congress {
inline void ResolutionGreatWorkObjectTarget::SubmitTarget(PlayerTypes player, const GreatWorkObjectTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionGreatWorkObjectTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_greatWorkObject);
}
}

namespace GameCore::Congress {
inline void ResolutionGreatPersonClassTarget::SubmitTarget(PlayerTypes player, const GreatPersonClassTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionGreatPersonClassTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_greatPersonClass);
}
}

namespace GameCore::Congress {
inline void ResolutionMinorCivBonusTarget::SubmitTarget(PlayerTypes player, const MinorCivBonusTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionMinorCivBonusTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_minorCivBonus);
}
}

namespace GameCore::Congress {
inline void ResolutionGovernorTarget::SubmitTarget(PlayerTypes player, const GovernorTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionGovernorTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_governor);
}
}

namespace GameCore::Congress {
inline void ResolutionYieldTarget::SubmitTarget(PlayerTypes player, const YieldTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionYieldTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_yield);
}
}

namespace GameCore::Congress {
inline void ResolutionBuildingTarget::SubmitTarget(PlayerTypes player, const BuildingTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionBuildingTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_building);
}
}

namespace GameCore::Congress {
inline void ResolutionFeatureTarget::SubmitTarget(PlayerTypes player, const FeatureTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionFeatureTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_Feature);
}
}

namespace GameCore::Congress {
inline void ResolutionUnitOperationTarget::SubmitTarget(PlayerTypes player, const UnitOperationTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionUnitOperationTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_Operation);
}
}

namespace GameCore::Congress {

// Linux XP2 RVA 0x204bb50
inline GameCore::ResolutionTypes Resolution::GetResolutionType() const {
    return eResolution;
}

// Linux XP2 RVA 0x280cd40
inline int Resolution::GetSelectedOption() const {
    const auto index = static_cast<int64_t>(eWinningPlayer);
    return static_cast<uint>(index) <= 63 ? iSelectedOption[static_cast<size_t>(index)] : -1;
}

} // namespace GameCore::Congress

#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
inline GameCore::PlayerTypes GameCore::Congress::Resolution::GetWinningPlayer() const { return eWinningPlayer; }

namespace GameCore::Congress {
inline int Resolution::GetSelectedOption(PlayerTypes player) const {
    if (static_cast<uint>(player) >= 64) return -1;
    return iSelectedOption[static_cast<int>(player)];
}
}
namespace GameCore::Congress {
inline const char* Resolution::GetResolutionTypeString() const {
    if (!m_target) return nullptr;
    return m_target->GetResolutionTypeString();
}
}
namespace GameCore::Congress {
// Linux XP2 RVA 0x2c4f950
inline String::Basic Resolution::GetTargetTypeString() const {
    return m_target ? m_target->GetTargetTypeString() : String::Basic();
}

#ifdef _MSC_VER
inline String::Basic Resolution::GetTargetStringForUI() const {
    return m_target ? m_target->GetTargetStringForUI() : String::Basic();
}

#endif
} // namespace GameCore::Congress

namespace GameCore::Congress {

template<class T>
void ResolutionTarget::SubmitTarget(PlayerTypes, const T&) {}

template<class T>
using TargetVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

// Linux XP2 RVA 0x2c614b0
inline const TargetVector<PlayerTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PlayerTypes value) {
    return GetPossibleResolutionTargetsFor<PlayerTypes>(player, value);
}

// Linux XP2 RVA 0x2c61380
inline const TargetVector<ReligionTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ReligionTypes value) {
    return GetPossibleResolutionTargetsFor<ReligionTypes>(player, value);
}

// Linux XP2 RVA 0x2c61390
inline const TargetVector<ResourceTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ResourceTypes value) {
    return GetPossibleResolutionTargetsFor<ResourceTypes>(player, value);
}

// Linux XP2 RVA 0x2c613a0
inline const TargetVector<UnitPromotionClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitPromotionClassTypes value) {
    return GetPossibleResolutionTargetsFor<UnitPromotionClassTypes>(player, value);
}

// Linux XP2 RVA 0x2c613b0
inline const TargetVector<DistrictTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, DistrictTypes value) {
    return GetPossibleResolutionTargetsFor<DistrictTypes>(player, value);
}

// Linux XP2 RVA 0x2c613c0
inline const TargetVector<PolicyTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PolicyTypes value) {
    return GetPossibleResolutionTargetsFor<PolicyTypes>(player, value);
}

// Linux XP2 RVA 0x2c613d0
inline const TargetVector<GovernmentTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernmentTypes value) {
    return GetPossibleResolutionTargetsFor<GovernmentTypes>(player, value);
}

// Linux XP2 RVA 0x2c613e0
inline const TargetVector<ProjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ProjectTypes value) {
    return GetPossibleResolutionTargetsFor<ProjectTypes>(player, value);
}

// Linux XP2 RVA 0x2c613f0
inline const TargetVector<GreatWorkObjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatWorkObjectTypes value) {
    return GetPossibleResolutionTargetsFor<GreatWorkObjectTypes>(player, value);
}

// Linux XP2 RVA 0x2c61400
inline const TargetVector<GreatPersonClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatPersonClassTypes value) {
    return GetPossibleResolutionTargetsFor<GreatPersonClassTypes>(player, value);
}

// Linux XP2 RVA 0x2c61410
inline const TargetVector<MinorCivBonusTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, MinorCivBonusTypes value) {
    return GetPossibleResolutionTargetsFor<MinorCivBonusTypes>(player, value);
}

// Linux XP2 RVA 0x2c61420
inline const TargetVector<GovernorTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernorTypes value) {
    return GetPossibleResolutionTargetsFor<GovernorTypes>(player, value);
}

// Linux XP2 RVA 0x2c61430
inline const TargetVector<YieldTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, YieldTypes value) {
    return GetPossibleResolutionTargetsFor<YieldTypes>(player, value);
}

// Linux XP2 RVA 0x2c61440
inline const TargetVector<BuildingTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, BuildingTypes value) {
    return GetPossibleResolutionTargetsFor<BuildingTypes>(player, value);
}

// Linux XP2 RVA 0x2c61450
inline const TargetVector<FeatureTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, FeatureTypes value) {
    return GetPossibleResolutionTargetsFor<FeatureTypes>(player, value);
}

// Linux XP2 RVA 0x2c61460
inline const TargetVector<UnitOperationTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitOperationTypes value) {
    return GetPossibleResolutionTargetsFor<UnitOperationTypes>(player, value);
}

template<class T>
const TargetVector<T>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes, T) {
    static const TargetVector<T> kEmptyVector;
    return kEmptyVector;
}

} // namespace GameCore::Congress

namespace GameCore::Congress {

template<class T>
inline void Resolution::GetResolutionTargets(PlayerTypes player, PossibleResolutionVector<T>& output) const {
    if (m_target && static_cast<uint>(player) <= 63) output = m_target->GetPossibleResolutionTargetsFor(player, T{});
}

template<>
void Resolution::GetResolutionTargets<String::Basic>(PlayerTypes player, PossibleResolutionVector<String::Basic>& output) const;

template<class T>
inline void Resolution::SubmitTargetAndOption(PlayerTypes player, const T& target, int option) {
    if (static_cast<uint>(player) <= 63) iSelectedOption[static_cast<int>(player)] = option;
    if (m_target) m_target->SubmitTarget(player, target);
}

} // namespace GameCore::Congress

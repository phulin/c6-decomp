#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class Yield; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City { class Resources; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Resources &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Resources &);
}

namespace GameCore::City {

class Resources {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Resources &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Resources &);
    using YieldArray = GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>;
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    int m_HarvestBonusModifier;
    int m_iExtraAccumulationModifier;
    int m_iExtraAccumulationForStrategicDiversityModifier;
    int m_iExtraAmenityModifier;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiExtraAccumulationTerrainModifier;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiExtraAccumulationSpecificResourceModifier;
    GameCore::City::Resources::YieldArray m_aResourceYieldByCount;
    GameCore::City::Resources::YieldArray m_aYieldByNumberOfResources;
public:
    // XP2 declaration 0x28c66b0
    Resources();
    // XP2 declaration 0x28c6740
    ~Resources();
    // XP2 declaration 0x28c65d0
    void Initialize(GameCore::City::Instance * city);
    // XP2 declaration 0x28c65c0
    void Uninitialize();
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28c6da0
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x28c6780
    int CountLocalResources(GameCore::ResourceClassTypes eResourceClass) const;
    // XP2 declaration 0x28c68f0
    int CountLocalResourceTypes(GameCore::ResourceTypes eResourceType, bool bImproved) const;
    // XP2 declaration 0x28c6a40
    void GetLocalResourceTypes(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & resourceCounts, bool improved) const;
    // XP2 declaration 0x2be5980
    const int GetHarvestBonusModifier() const;
    // XP2 declaration 0x24286c0
    void ChangeHarvestBonusModifier(int iBonusDelta);
    // XP2 declaration 0x28c6fb0
    int GetResourceYieldByCount(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x24222f0
    void ChangeResourceYieldByCount(GameCore::YieldTypes eYield, int iAmount);
    // XP2 declaration 0x28c6bc0
    int GetCalculatedResourceYieldByCount(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28c6fc0
    int GetYieldByNumberOfResources(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2423340
    void ChangeYieldByNumberOfResources(GameCore::YieldTypes eYield, int iAmount);
    // XP2 declaration 0x28c6c70
    int GetCalculatedYieldByNumberOfResources(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b74d20
    const int GetExtraAccumulationModifier() const;
    // XP2 declaration 0x242b280
    void ChangeExtraAccumulationModifier(int iBonusDelta);
    // XP2 declaration 0x2b74d50
    const int GetExtraAccumulationForStrategicDiversityModifier() const;
    // XP2 declaration 0x242b2a0
    void ChangeExtraAccumulationForStrategicDiversityModifier(int iBonusDelta);
    // XP2 declaration 0x288c730
    const int GetExtraAmenityModifier() const;
    // XP2 declaration 0x242b2f0
    void ChangeExtraAmenityModifier(int iBonusDelta);
    // XP2 declaration 0x21d5f70
    const int GetExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x242b6d0
    void ChangeExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain, int iBonusDelta);
    // XP2 declaration 0x2b74d30
    const int GetExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x242b2c0
    void ChangeExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource, int iBonusDelta);
    // XP2 declaration 0x28c6d10
    AutoVariableString toString() const;
};

} // namespace GameCore::City

inline const GameCore::City::Instance & GameCore::City::Resources::GetCity() const {
    return *m_pCity;
}
namespace GameCore::City {
inline void Resources::ChangeHarvestBonusModifier(int iBonusDelta) {
    m_HarvestBonusModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationModifier(int iBonusDelta) {
    m_iExtraAccumulationModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationForStrategicDiversityModifier(int iBonusDelta) {
    m_iExtraAccumulationForStrategicDiversityModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAmenityModifier(int iBonusDelta) {
    m_iExtraAmenityModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeResourceYieldByCount(GameCore::YieldTypes eYield, int iAmount) {
    m_aResourceYieldByCount[int(eYield)] += iAmount;
}
}

namespace GameCore::City {
inline void Resources::ChangeYieldByNumberOfResources(GameCore::YieldTypes eYield, int iAmount) {
    m_aYieldByNumberOfResources[int(eYield)] += iAmount;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain, int iBonusDelta) {
    m_aiExtraAccumulationTerrainModifier[int(eTerrain)] += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource, int iBonusDelta) {
    m_aiExtraAccumulationSpecificResourceModifier[int(eResource)] += iBonusDelta;
}
}
inline const int GameCore::City::Resources::GetExtraAmenityModifier() const {
    return m_iExtraAmenityModifier;
}
namespace GameCore::City {
inline const int Resources::GetExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain) const {
    return m_aiExtraAccumulationTerrainModifier[static_cast<int>(eTerrain)];
}
}
namespace GameCore::City {
inline const int Resources::GetExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource) const {
    return m_aiExtraAccumulationSpecificResourceModifier[static_cast<int>(eResource)];
}
}
namespace GameCore::City {
inline int Resources::GetResourceYieldByCount(GameCore::YieldTypes eYield) const {
    return m_aResourceYieldByCount[int(eYield)];
}
}
namespace GameCore::City {
inline int Resources::GetYieldByNumberOfResources(GameCore::YieldTypes eYield) const {
    return m_aYieldByNumberOfResources[int(eYield)];
}
}

namespace GameCore::City {

// Linux XP2 RVA 0x2b74d20
inline const int Resources::GetExtraAccumulationModifier() const {
    return m_iExtraAccumulationModifier;
}

// Linux XP2 RVA 0x2b74d50
inline const int Resources::GetExtraAccumulationForStrategicDiversityModifier() const {
    return m_iExtraAccumulationForStrategicDiversityModifier;
}

// Linux XP2 RVA 0x2be5980
inline const int Resources::GetHarvestBonusModifier() const {
    return m_HarvestBonusModifier;
}

} // namespace GameCore::City

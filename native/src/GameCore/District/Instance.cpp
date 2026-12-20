#include "FAutoVariableAccess.inl"
#include "GameCore/District/Instance.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Validation.hpp"

namespace GameCore::District {

// Linux XP2 RVA 0x2420e20
::Data::TypedVariantMap & Instance::EditDynamicProperties() { return m_kProperties.edit(); }

// Linux XP2 RVA 0x28bcfc0
FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}

} // namespace GameCore::District

// Linux XP2 RVA 0x20bcfa0
bool GameCore::District::Instance::IsMarkedForDelete() const { return m_MarkedForDelete; }

// Linux XP2 RVA 0x2886df0
void GameCore::District::Instance::MarkForDelete() { m_MarkedForDelete = true; }

// Linux XP2 RVA 0x2002c90
const GameCore::PlotCoord & GameCore::District::Instance::GetLocation() const { return m_kLocation.get(); }

// Linux XP2 RVA 0x1fe24b0
bool GameCore::District::Instance::IsComplete() const { return m_bIsComplete.get(); }

// Linux XP2 RVA 0x291eb20
bool GameCore::District::Instance::IsPillaged() const { return m_bPillaged.get(); }

// Linux XP2 RVA 0x1fe57d0
GameCore::DistrictTypes GameCore::District::Instance::GetType() const { return m_eDistrictType.get(); }

// Linux XP2 RVA 0x2b14620
int GameCore::District::Instance::GetGreatPersonPointMultiplier() const { return m_iGreatPersonPointMultiplier.get(); }

// Linux XP2 RVA 0x2b14610
int GameCore::District::Instance::GetGreatPersonPointAdjuster() const { return m_iGreatPersonPointAdder.get(); }

// Linux XP2 RVA 0x2883210
int GameCore::District::Instance::GetTourismChange() const { return m_iTourismChange.get(); }

// Linux XP2 RVA 0x288c750
int GameCore::District::Instance::GetExtraRegionalRange() const { return m_iExtraRegionalRange.get(); }

// Linux XP2 RVA 0x288c760
int GameCore::District::Instance::GetExtraRegionalEntertainment() const { return m_iExtraRegionalEntertainment.get(); }

// Linux XP2 RVA 0x288c770
int GameCore::District::Instance::GetExtraEntertainment() const { return m_iExtraEntertainment.get(); }

// Linux XP2 RVA 0x2bea3d0
int GameCore::District::Instance::GetWithinOneHexEspionageDefenseBonus() const { return m_iWithinOneHexEspionageDefenseBonus.get(); }

// Linux XP2 RVA 0x2872110
int GameCore::District::Instance::GetLastTurnDamaged() const { return m_iLastTurnDamaged.get(); }

// Linux XP2 RVA 0x28602a0
GameCore::District::Combat & GameCore::District::Instance::GetCombat() { return m_kCombat; }

// Linux XP2 RVA 0x285f7b0
int GameCore::District::Instance::GetCost() const { return m_iCost.get(); }

// Linux XP2 RVA 0x2cac010
const ::Data::TypedVariantMap & GameCore::District::Instance::GetDynamicProperties() const { return m_kProperties.get(); }

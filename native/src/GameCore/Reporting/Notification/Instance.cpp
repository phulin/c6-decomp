#include "GameCore/Reporting/Notification/Instance.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d2e650
void GameCore::Reporting::Notification::Instance::RegisterDefault() {
}

// Linux XP2 RVA 0x2722dc0
GameCore::Notifications::Types GameCore::Reporting::Notification::Instance::GetType() const { return m_eType; }

// Linux XP2 RVA 0x2cd05c0
GameCore::Notifications::Severity::Types GameCore::Reporting::Notification::Instance::GetSeverity() const { return m_eSeverity; }

// Linux XP2 RVA 0x2cd0420
int GameCore::Reporting::Notification::Instance::GetCount() const { return m_iCount; }

// Linux XP2 RVA 0x2d313c0
bool GameCore::Reporting::Notification::Instance::HasBeenActivated() const { return m_bHasBeenActivated; }

// Linux XP2 RVA 0x2cd0330
const GameCore::Reporting::Notification::ParameterMap & GameCore::Reporting::Notification::Instance::GetParameters() const { return m_kParameters; }

// Linux XP2 RVA 0x2cd02f0
const GameCore::PlotCoord & GameCore::Reporting::Notification::Instance::GetLocation() const { return m_kLocation; }

// Linux XP2 RVA 0x2cd0300
const GameCore::Player::ComponentID & GameCore::Reporting::Notification::Instance::GetTarget() const { return m_kTarget; }

// Linux XP2 RVA 0x2722dd0
bool GameCore::Reporting::Notification::Instance::IsDismissed() const { return m_bDismissed; }

// Linux XP2 RVA 0x2cd0410
int GameCore::Reporting::Notification::Instance::GetAddedTurn() const { return m_iAddedOnTurn; }

// Linux XP2 RVA 0x2d29200
bool GameCore::Reporting::Notification::Instance::IsValidForPhase() const { return true; }

// Linux XP2 RVA 0x2d2e2c0
bool GameCore::Reporting::Notification::Instance::CanUserDismiss() const { return m_bCanUserDismiss; }

// Linux XP2 RVA 0x2d2e4c0
void GameCore::Reporting::Notification::Instance::ExpireIfSupersededBy(const GameCore::Reporting::Notification::Instance &) {}

// Linux XP2 RVA 0x2d2e4b0
void GameCore::Reporting::Notification::Instance::OnAdd() {}

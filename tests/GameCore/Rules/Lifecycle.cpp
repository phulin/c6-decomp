#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Reconstruction/inc/GameCore/Rules/Civics/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Civics.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include <cassert>

struct EspionageChecks : GameCore::Rules::Espionage::Instance {
    using Instance::GetNumRollsForResult;
    using Instance::m_uiLastReadVersion;
};

int main() {
    using namespace GameCore;
    using namespace GameCore::Rules;
    EspionageChecks spy;
    assert(spy.m_uiLastReadVersion == 0);
    spy.m_uiLastReadVersion = 5;
    spy.Initialize();
    assert(spy.m_uiLastReadVersion == 0);
    assert(spy.GetNumRollsForResult(3, 18) == 216);
    assert(spy.GetNumRollsForResult(10, 11) == 54);
    assert(spy.GetNumRollsForResult(3, 3) == 1);
    assert(spy.GetNumRollsForResult(18, 18) == 1);
    assert(spy.GetNumRollsForResult(11, 10) == 0);

    Placement::ExpelOptions options;
    Player::ComponentID id(static_cast<PlayerTypes>(3), 5, Player::ComponentID::UNIT);
    options.SetExpeller(id);
    options.SetFailureAction(Placement::ExpelOptions::KILL_ON_FAILURE);
    assert(options.kExpeller == id);
    assert(options.eOnFailureAction == Placement::ExpelOptions::KILL_ON_FAILURE);
    options.Clear();
    assert(options.kExpeller.IsInvalid() && options.kExpellee.IsInvalid());
    assert(options.eOnFailureAction == Placement::ExpelOptions::KEEP_ON_FAILURE);
    assert(options.eMapLayer == Map::UnitLayers::INVALID_UNIT_LAYER);
    assert(!options.ExpelFailedHandler && !options.ExpelTerrioryCheckHandler);

    Manager::Create();
    auto& manager = Manager::Get();
    Manager::Create();
    Manager::Set(&manager);
    assert(&manager == &Manager::Get());
    manager.Register(nullptr, Buildings::Create);
    manager.Register("first", Civics::Create);
    manager.Register("first", Buildings::Create);
    manager.Register("second", Civics::Create);
    const auto first = Utilities::MakeHash("first");
    const auto second = Utilities::MakeHash("second");
    assert(!manager.GetRules(first));
    manager.Initialize();
    assert(manager.GetRules(first) == &Buildings::Get());
    assert(manager.GetRules(second) == &Civics::Get());
    assert(Buildings::Create() == &Buildings::Get());
    assert(Buildings::Get().IsKindOf(0) && !Buildings::Get().IsFinalKindOf(0));
    assert(Civics::Get().IsFinalKindOf(Civics::Get().GetID()));
    manager.InitializePostLoad();
    manager.Uninitialize();
    assert(!manager.GetRules(first) && !manager.GetRules(second));
    Manager::Set(nullptr);
}

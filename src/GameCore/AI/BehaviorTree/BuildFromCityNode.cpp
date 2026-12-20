#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityNode.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dccd0
GameCore::AI::BehaviorTree::ACTION_STATE BuildFromCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    using enum ACTION_STATE;
    auto& d = data.get<BuildFromCityData>();
    const auto* units = d.DesiredUnits.Get();
    const auto* buildings = d.DesiredBuildings.Get();
    const auto* districts = d.DesiredDistricts.Get();
    d.MakeContract = false;
    if (!units && !buildings && !districts) return BT_ERROR;
    if (const int* output = d.ContractId.Get()) {
        if (currentTree.GetContract(*output) != nullptr) return BT_RUNNING;
        if (d.UnitContract) return BT_FAILURE;
    }
    IdList cities;
    owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cities);
    // XP2 bypasses RequiredCity for a single controlled city, leaving INVALID_ID.
    d.ChosenCity = cities.empty() && d.RequiredCity.Get() ? *d.RequiredCity.Get() :
                   cities.size() >= 2 ? cities.front() : UINT32_MAX;
    const int unit = units && !units->empty() ? static_cast<int>(units->front().Item) : -1;
    const int building = buildings && !buildings->empty() ? static_cast<int>(buildings->front().Item) : -1;
    const int district = districts && !districts->empty() ? static_cast<int>(districts->front().Item) : -1;
    if (unit == -1 && building == -1 && district == -1) return BT_SUCCESS;
    const auto& records = owner.GetCities()->cities;
    if (const auto found = records.find(d.ChosenCity); found != records.end()) {
        const auto& city = found->second;
        if (building != -1 && city.buildings.HasBuilding(building) && !city.buildings.IsPillaged(building))
            return BT_SUCCESS;
        const auto* zones = city.queue.effects.districts;
        if (district != -1 && zones && zones->GetNumDistrictsOfType(district, true, false) &&
            !zones->AreAllPillaged(district)) return BT_SUCCESS;
    }
    const auto& grants = *currentTree.manager().grants;
    if (!(unit != -1 && owner.GetTechs()->HasTechForUnit(grants.techs, unit) &&
          owner.GetCulture()->HasCivicsForUnit(grants.civics, unit)) &&
        !(building != -1 && owner.GetTechs()->HasTechForBuilding(grants.techs, building) &&
          owner.GetCulture()->HasCivicsFor(BuildingTypes(building))) &&
        !(district != -1 && owner.GetTechs()->HasTechForDistrict(grants.techs, district) &&
          owner.GetCulture()->HasCivicsFor(DistrictTypes(district)))) return BT_FAILURE;
    d.MakeContract = true;
    return BT_RUNNING;
}

// XP2 pending 0x26dd0b0
const char * BuildFromCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dd0b0: push   r15
    0x26dd0b2: push   r14
    0x26dd0b4: push   rbx
    0x26dd0b5: sub    rsp,0x20
    0x26dd0b9: mov    r14,rcx
    0x26dd0bc: mov    rbx,rdi
    0x26dd0bf: or     esi,0x1
    0x26dd0c2: cmp    esi,0x5
    0x26dd0c5: jne    26dd0d3
    0x26dd0c7: lea    rbx,[rip+0x71fc84]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dd0ce: jmp    26dd278
    0x26dd0d3: mov    eax,DWORD PTR [rbx+0x90]
    0x26dd0d9: lea    r15,[rsp+0x10]
    0x26dd0de: mov    rdi,r15
    0x26dd0e1: mov    rsi,rdx
    0x26dd0e4: mov    edx,eax
    0x26dd0e6: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26dd0eb: mov    rdi,r15
    0x26dd0ee: call   1f47b80 <GameCore::AI::Control::UnitRequestContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>() const@plt>
    0x26dd0f3: mov    r15,rax
    0x26dd0f6: lea    rdi,[rsp+0x10]
    0x26dd0fb: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd100: test   r15,r15
    0x26dd103: je     26dd141
    0x26dd105: mov    edi,DWORD PTR [rbx+0x9c]
    0x26dd10b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26dd110: mov    rdi,r15
    0x26dd113: call   1e5bb00 <GameCore::AI::Control::UnitRequestContract::GetUnit() const@plt>
    0x26dd118: cmp    eax,0xffffffff
    0x26dd11b: je     26dd14d
    0x26dd11d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26dd122: mov    rbx,rax
    0x26dd125: mov    rdi,r15
    0x26dd128: call   1e5bb00 <GameCore::AI::Control::UnitRequestContract::GetUnit() const@plt>
    0x26dd12d: mov    rdi,rbx
    0x26dd130: mov    esi,eax
    0x26dd132: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26dd137: mov    rdi,rax
    0x26dd13a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26dd13f: jmp    26dd1b1
    0x26dd141: lea    rbx,[rip+0x827f00]        # 2f05048 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x188>
    0x26dd148: jmp    26dd278
    0x26dd14d: mov    rdi,r15
    0x26dd150: call   1e6ec90 <GameCore::AI::Control::UnitRequestContract::GetBuilding() const@plt>
    0x26dd155: cmp    eax,0xffffffff
    0x26dd158: je     26dd17e
    0x26dd15a: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26dd15f: mov    rbx,rax
    0x26dd162: mov    rdi,r15
    0x26dd165: call   1e6ec90 <GameCore::AI::Control::UnitRequestContract::GetBuilding() const@plt>
    0x26dd16a: mov    rdi,rbx
    0x26dd16d: mov    esi,eax
    0x26dd16f: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26dd174: mov    rdi,rax
    0x26dd177: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x26dd17c: jmp    26dd1b1
    0x26dd17e: mov    rdi,r15
    0x26dd181: call   1f86b60 <GameCore::AI::Control::UnitRequestContract::GetDistrict() const@plt>
    0x26dd186: cmp    eax,0xffffffff
    0x26dd189: je     26dd285
    0x26dd18f: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26dd194: mov    rbx,rax
    0x26dd197: mov    rdi,r15
    0x26dd19a: call   1f86b60 <GameCore::AI::Control::UnitRequestContract::GetDistrict() const@plt>
    0x26dd19f: mov    rdi,rbx
    0x26dd1a2: mov    esi,eax
    0x26dd1a4: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26dd1a9: mov    rdi,rax
    0x26dd1ac: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x26dd1b1: mov    rdi,r14
    0x26dd1b4: mov    rsi,rax
    0x26dd1b7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dd1bc: lea    rsi,[rip+0x82502f]        # 2f021f2 <typeinfo name for GameCore::ObjectPairing::Manager+0xa2>
    0x26dd1c3: mov    rdi,r14
    0x26dd1c6: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dd1cb: mov    rdi,r15
    0x26dd1ce: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26dd1d3: add    eax,0xfffffffe
    0x26dd1d6: cmp    eax,0x5
    0x26dd1d9: ja     26dd20f
    0x26dd1db: lea    rcx,[rip+0x827e4e]        # 2f05030 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x170>
    0x26dd1e2: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26dd1e6: add    rax,rcx
    0x26dd1e9: jmp    rax
    0x26dd1eb: lea    rsi,[rip+0x8278e6]        # 2f04ad8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x598>
    0x26dd1f2: jmp    26dd216
    0x26dd1f4: lea    rsi,[rip+0x8278e9]        # 2f04ae4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5a4>
    0x26dd1fb: jmp    26dd216
    0x26dd1fd: lea    rsi,[rip+0x8278eb]        # 2f04aef <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5af>
    0x26dd204: jmp    26dd216
    0x26dd206: lea    rsi,[rip+0x8278ed]        # 2f04afa <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5ba>
    0x26dd20d: jmp    26dd216
    0x26dd20f: lea    rsi,[rip+0x8278eb]        # 2f04b01 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5c1>
    0x26dd216: mov    rdi,r14
    0x26dd219: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dd21e: lea    rdi,[rsp+0x10]
    0x26dd223: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26dd228: lea    rdi,[rsp+0x8]
    0x26dd22d: mov    rsi,r15
    0x26dd230: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x26dd235: lea    rdi,[rsp+0x8]
    0x26dd23a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x26dd23f: cvtss2sd xmm0,xmm0
    0x26dd243: lea    rsi,[rip+0x827e0b]        # 2f05055 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x195>
    0x26dd24a: lea    rdi,[rsp+0x10]
    0x26dd24f: mov    al,0x1
    0x26dd251: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dd256: lea    rsi,[rsp+0x10]
    0x26dd25b: mov    rdi,r14
    0x26dd25e: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dd263: mov    rdi,r14
    0x26dd266: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dd26b: mov    rbx,rax
    0x26dd26e: lea    rdi,[rsp+0x10]
    0x26dd273: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dd278: mov    rax,rbx
    0x26dd27b: add    rsp,0x20
    0x26dd27f: pop    rbx
    0x26dd280: pop    r14
    0x26dd282: pop    r15
    0x26dd284: ret
    0x26dd285: lea    rsi,[rip+0x827838]        # 2f04ac4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x584>
    0x26dd28c: mov    rdi,r14
    0x26dd28f: jmp    26dd1b7
    0x26dd294: mov    rbx,rax
    0x26dd297: lea    rdi,[rsp+0x10]
    0x26dd29c: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd2a1: mov    rdi,rbx
    0x26dd2a4: call   1f76d40 <_Unwind_Resume@plt>
    0x26dd2a9: jmp    26dd2ab
    0x26dd2ab: mov    rbx,rax
    0x26dd2ae: lea    rdi,[rsp+0x10]
    0x26dd2b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dd2b8: mov    rdi,rbx
    0x26dd2bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26dd0b0);
}

// Linux XP2 RVA 0x26dd2c0
void BuildFromCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance & player) {
    if (player.GetAiControlManager().human) return;
    auto& d = data.get<BuildFromCityData>();
    if (!d.MakeContract) return;
    if (currentTree.GetContract(d.UnitContract).As<Control::UnitRequestContract>()) return;
    auto* game = Context::Globals::GetGame();
    if (!game || !game->HasGlobalAi()) return;
    auto handle = game->GetGlobalAi().GetControlFactory().CreateContract(Control::ContractType::CreateUnit);
    auto* request = handle.As<Control::UnitRequestContract>();
    if (!request) return;
    const int value = d.PresentValue.Get() ? *d.PresentValue.Get() : 0;
    const auto priority = d.ContractPriority.Get() ? Control::ControlPriority(*d.ContractPriority.Get())
                                                    : currentTree.GetRequestPriority();
    const auto location = [&] {
        const auto* site = d.DesiredLocation.Get();
        return site && site->IsValid() ? *site : Simulation::Initialization::invalid;
    };
    if (const auto* districts = d.DesiredDistricts.Get(); districts && !districts->empty()) {
        handle = request->Initialize(districts->front().Item, location(), player, currentTree.GetControlId(),
                                     priority, value, d.ChosenCity);
    } else if (const auto* units = d.DesiredUnits.Get(); units && !units->empty()) {
        const int unit = player.GetUnits()->GetBuildUnit(static_cast<int>(units->front().Item));
        if (unit == -1) return;
        const bool keep = d.ReleaseUnitWhenBuilt.Get() && !*d.ReleaseUnitWhenBuilt.Get();
        handle = request->Initialize(UnitTypes(unit), player, currentTree.GetControlId(),
                                     priority, value, d.ChosenCity, keep);
    } else if (const auto* buildings = d.DesiredBuildings.Get(); buildings && !buildings->empty()) {
        const auto* production = player.GetCities()->production;
        if (!production) return;
        const int building = production->GetBuildBuilding(static_cast<int>(buildings->front().Item));
        if (building == -1) return;
        handle = request->Initialize(BuildingTypes(building), location(), player, currentTree.GetControlId(),
                                     priority, value, d.ChosenCity);
    }
    d.ContractOwner = PlayerTypes(player.GetID());
    player.GetAiControlManager().SubmitContract(handle);
    d.UnitContract = handle->GetId();
    if (handle->GetProgress() != Simulation::AICities::Progress::CP_ACCEPTED) return;
    currentTree.ManageContract(handle);
    if (auto* output = d.ContractId.Get()) *output = static_cast<int>(handle->GetId());
}

} // namespace GameCore::AI::BehaviorTree

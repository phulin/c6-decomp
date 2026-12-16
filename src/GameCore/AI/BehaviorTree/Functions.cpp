#include "GameCore/AI/BehaviorTree/Functions.hpp"

#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/Types/Functions.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c2a60
void InitializeBehaviorTreeNodeIndices() {
    /* XP2 assembly
    0x26c2a60: push   rax
    0x26c2a61: lea    rdi,[rip+0x841ba7]        # 2f0460f <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0xcf>
    0x26c2a68: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2a6d: mov    edi,eax
    0x26c2a6f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2a74: mov    rcx,QWORD PTR [rip+0x1456375]        # 3b18df0 <GameCore::AI::BehaviorTree::NT_CONCURRENT-0xe8a28>
    0x26c2a7b: mov    DWORD PTR [rcx],eax
    0x26c2a7d: lea    rdi,[rip+0x737da7]        # 2dfa82b <_fini+0x857>
    0x26c2a84: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2a89: mov    edi,eax
    0x26c2a8b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2a90: mov    rcx,QWORD PTR [rip+0x1455271]        # 3b17d08 <GameCore::AI::BehaviorTree::NT_PRIORITY-0xe9b14>
    0x26c2a97: mov    DWORD PTR [rcx],eax
    0x26c2a99: lea    rdi,[rip+0x841b7a]        # 2f0461a <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0xda>
    0x26c2aa0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2aa5: mov    edi,eax
    0x26c2aa7: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2aac: mov    rcx,QWORD PTR [rip+0x14538d5]        # 3b16388 <GameCore::AI::BehaviorTree::NT_SEQUENCE-0xeb498>
    0x26c2ab3: mov    DWORD PTR [rcx],eax
    0x26c2ab5: lea    rdi,[rip+0x841b67]        # 2f04623 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0xe3>
    0x26c2abc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2ac1: mov    edi,eax
    0x26c2ac3: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2ac8: mov    rcx,QWORD PTR [rip+0x14471e9]        # 3b09cb8 <GameCore::AI::BehaviorTree::NT_ADDGOALTECH-0xf7b6c>
    0x26c2acf: mov    DWORD PTR [rcx],eax
    0x26c2ad1: lea    rdi,[rip+0x841b59]        # 2f04631 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0xf1>
    0x26c2ad8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2add: mov    edi,eax
    0x26c2adf: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2ae4: mov    rcx,QWORD PTR [rip+0x14463c5]        # 3b08eb0 <GameCore::AI::BehaviorTree::NT_BUILD_FROM_CITY-0xf8978>
    0x26c2aeb: mov    DWORD PTR [rcx],eax
    0x26c2aed: lea    rdi,[rip+0x841b48]        # 2f0463c <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0xfc>
    0x26c2af4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2af9: mov    edi,eax
    0x26c2afb: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2b00: mov    rcx,QWORD PTR [rip+0x144da89]        # 3b10590 <GameCore::AI::BehaviorTree::NT_FINDUNIT-0xf129c>
    0x26c2b07: mov    DWORD PTR [rcx],eax
    0x26c2b09: lea    rdi,[rip+0x841b40]        # 2f04650 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x110>
    0x26c2b10: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2b15: mov    edi,eax
    0x26c2b17: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2b1c: mov    rcx,QWORD PTR [rip+0x14539bd]        # 3b164e0 <GameCore::AI::BehaviorTree::NT_NOTIFY_OWNER-0xeb350>
    0x26c2b23: mov    DWORD PTR [rcx],eax
    0x26c2b25: lea    rdi,[rip+0x841b31]        # 2f0465d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x11d>
    0x26c2b2c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2b31: mov    edi,eax
    0x26c2b33: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2b38: mov    rcx,QWORD PTR [rip+0x1459159]        # 3b1bc98 <GameCore::AI::BehaviorTree::NT_BARBARIAN_SPAWN-0xe5b9c>
    0x26c2b3f: mov    DWORD PTR [rcx],eax
    0x26c2b41: lea    rdi,[rip+0x841b2c]        # 2f04674 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x134>
    0x26c2b48: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2b4d: mov    edi,eax
    0x26c2b4f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2b54: mov    rcx,QWORD PTR [rip+0x1447e9d]        # 3b0a9f8 <GameCore::AI::BehaviorTree::NT_RUNTREE-0xf6e40>
    0x26c2b5b: mov    DWORD PTR [rcx],eax
    0x26c2b5d: lea    rdi,[rip+0x841b22]        # 2f04686 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x146>
    0x26c2b64: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2b69: mov    edi,eax
    0x26c2b6b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2b70: mov    rcx,QWORD PTR [rip+0x1446491]        # 3b09008 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE-0xf8834>
    0x26c2b77: mov    DWORD PTR [rcx],eax
    0x26c2b79: lea    rdi,[rip+0x841b15]        # 2f04695 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x155>
    0x26c2b80: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2b85: mov    edi,eax
    0x26c2b87: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2b8c: mov    rcx,QWORD PTR [rip+0x145423d]        # 3b16dd0 <GameCore::AI::BehaviorTree::NT_DECODE_TRIGGER-0xeaa70>
    0x26c2b93: mov    DWORD PTR [rcx],eax
    0x26c2b95: lea    rdi,[rip+0x841b08]        # 2f046a4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x164>
    0x26c2b9c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2ba1: mov    edi,eax
    0x26c2ba3: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2ba8: mov    rcx,QWORD PTR [rip+0x145b5b1]        # 3b1e160 <GameCore::AI::BehaviorTree::NT_CHOOSE_CITY-0xe36e4>
    0x26c2baf: mov    DWORD PTR [rcx],eax
    0x26c2bb1: lea    rdi,[rip+0x7678ec]        # 2e2a4a4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x284>
    0x26c2bb8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2bbd: mov    edi,eax
    0x26c2bbf: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2bc4: mov    rcx,QWORD PTR [rip+0x145afe5]        # 3b1dbb0 <GameCore::AI::BehaviorTree::NT_BUILDIMPROVEMENT-0xe3c98>
    0x26c2bcb: mov    DWORD PTR [rcx],eax
    0x26c2bcd: lea    rdi,[rip+0x841adc]        # 2f046b0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x170>
    0x26c2bd4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2bd9: mov    edi,eax
    0x26c2bdb: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2be0: mov    rcx,QWORD PTR [rip+0x145db51]        # 3b20738 <GameCore::AI::BehaviorTree::NT_BUILDMILITARYIMPROVEMENT-0xe1114>
    0x26c2be7: mov    DWORD PTR [rcx],eax
    0x26c2be9: lea    rdi,[rip+0x841adb]        # 2f046cb <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x18b>
    0x26c2bf0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2bf5: mov    edi,eax
    0x26c2bf7: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2bfc: mov    rcx,QWORD PTR [rip+0x1444fcd]        # 3b07bd0 <GameCore::AI::BehaviorTree::NT_BUILDPRODUCTION-0xf9c80>
    0x26c2c03: mov    DWORD PTR [rcx],eax
    0x26c2c05: lea    rdi,[rip+0x841ad0]        # 2f046dc <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x19c>
    0x26c2c0c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2c11: mov    edi,eax
    0x26c2c13: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2c18: mov    rcx,QWORD PTR [rip+0x1456311]        # 3b18f30 <GameCore::AI::BehaviorTree::NT_MOVEUNIT-0xe8924>
    0x26c2c1f: mov    DWORD PTR [rcx],eax
    0x26c2c21: lea    rdi,[rip+0x841abe]        # 2f046e6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1a6>
    0x26c2c28: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2c2d: mov    edi,eax
    0x26c2c2f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2c34: mov    rcx,QWORD PTR [rip+0x14445ad]        # 3b071e8 <GameCore::AI::BehaviorTree::NT_OPERATION_ATTACK-0xfa670>
    0x26c2c3b: mov    DWORD PTR [rcx],eax
    0x26c2c3d: lea    rdi,[rip+0x73b074]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x26c2c44: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2c49: mov    edi,eax
    0x26c2c4b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2c50: mov    rcx,QWORD PTR [rip+0x1444719]        # 3b07370 <GameCore::AI::BehaviorTree::NT_NOT-0xfa4ec>
    0x26c2c57: mov    DWORD PTR [rcx],eax
    0x26c2c59: lea    rdi,[rip+0x841a97]        # 2f046f7 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1b7>
    0x26c2c60: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2c65: mov    edi,eax
    0x26c2c67: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2c6c: mov    rcx,QWORD PTR [rip+0x1459c25]        # 3b1c898 <GameCore::AI::BehaviorTree::NT_PURCHASE_PLOT-0xe4fc8>
    0x26c2c73: mov    DWORD PTR [rcx],eax
    0x26c2c75: lea    rdi,[rip+0x841a89]        # 2f04705 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1c5>
    0x26c2c7c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2c81: mov    edi,eax
    0x26c2c83: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2c88: mov    rcx,QWORD PTR [rip+0x144e451]        # 3b110e0 <GameCore::AI::BehaviorTree::NT_RECRUIT_UNITS-0xf0784>
    0x26c2c8f: mov    DWORD PTR [rcx],eax
    0x26c2c91: lea    rdi,[rip+0x841a7b]        # 2f04713 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1d3>
    0x26c2c98: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2c9d: mov    edi,eax
    0x26c2c9f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2ca4: mov    rcx,QWORD PTR [rip+0x144ffbd]        # 3b12c68 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE_ATTACK-0xeec00>
    0x26c2cab: mov    DWORD PTR [rcx],eax
    0x26c2cad: lea    rdi,[rip+0x841a76]        # 2f0472a <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1ea>
    0x26c2cb4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2cb9: mov    edi,eax
    0x26c2cbb: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2cc0: mov    rcx,QWORD PTR [rip+0x1452f21]        # 3b15be8 <GameCore::AI::BehaviorTree::NT_CHOOSE_IMPROVEMENT-0xebc84>
    0x26c2cc7: mov    DWORD PTR [rcx],eax
    0x26c2cc9: lea    rdi,[rip+0x841a6d]        # 2f0473d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1fd>
    0x26c2cd0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2cd5: mov    edi,eax
    0x26c2cd7: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2cdc: mov    rcx,QWORD PTR [rip+0x1444555]        # 3b07238 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RAID-0xfa638>
    0x26c2ce3: mov    DWORD PTR [rcx],eax
    0x26c2ce5: lea    rdi,[rip+0x841a66]        # 2f04752 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x212>
    0x26c2cec: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2cf1: mov    edi,eax
    0x26c2cf3: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2cf8: mov    rcx,QWORD PTR [rip+0x1455431]        # 3b18130 <GameCore::AI::BehaviorTree::NT_DIFFICULTY_DECORATOR-0xe9744>
    0x26c2cff: mov    DWORD PTR [rcx],eax
    0x26c2d01: lea    rdi,[rip+0x841a5e]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x26c2d08: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2d0d: mov    edi,eax
    0x26c2d0f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2d14: mov    rcx,QWORD PTR [rip+0x14467b5]        # 3b094d0 <GameCore::AI::BehaviorTree::NT_SETTLE_ACTION-0xf83a8>
    0x26c2d1b: mov    DWORD PTR [rcx],eax
    0x26c2d1d: lea    rdi,[rip+0x841a49]        # 2f0476d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x22d>
    0x26c2d24: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2d29: mov    edi,eax
    0x26c2d2b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2d30: mov    rcx,QWORD PTR [rip+0x145e889]        # 3b215c0 <GameCore::AI::BehaviorTree::NT_CHECK_PLOT-0xe02bc>
    0x26c2d37: mov    DWORD PTR [rcx],eax
    0x26c2d39: lea    rdi,[rip+0x841a38]        # 2f04778 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x238>
    0x26c2d40: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2d45: mov    edi,eax
    0x26c2d47: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2d4c: mov    rcx,QWORD PTR [rip+0x1442f35]        # 3b05c88 <GameCore::AI::BehaviorTree::NT_CLEAR_PLOT-0xfbbf8>
    0x26c2d53: mov    DWORD PTR [rcx],eax
    0x26c2d55: lea    rdi,[rip+0x841a27]        # 2f04783 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x243>
    0x26c2d5c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2d61: mov    edi,eax
    0x26c2d63: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2d68: mov    rcx,QWORD PTR [rip+0x1447cb9]        # 3b0aa28 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RECRUIT-0xf6e5c>
    0x26c2d6f: mov    DWORD PTR [rcx],eax
    0x26c2d71: lea    rdi,[rip+0x84dc71]        # 2f109e9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x499>
    0x26c2d78: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2d7d: mov    edi,eax
    0x26c2d7f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2d84: mov    rcx,QWORD PTR [rip+0x1444e35]        # 3b07bc0 <GameCore::AI::BehaviorTree::NT_INTERVAL_DECORATOR-0xf9cc8>
    0x26c2d8b: mov    DWORD PTR [rcx],eax
    0x26c2d8d: lea    rdi,[rip+0x841a01]        # 2f04795 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x255>
    0x26c2d94: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2d99: mov    edi,eax
    0x26c2d9b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2da0: mov    rcx,QWORD PTR [rip+0x144e5f1]        # 3b11398 <GameCore::AI::BehaviorTree::NT_OPERATION_PROTECT-0xf04f4>
    0x26c2da7: mov    DWORD PTR [rcx],eax
    0x26c2da9: lea    rdi,[rip+0x8419fc]        # 2f047ac <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x26c>
    0x26c2db0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2db5: mov    edi,eax
    0x26c2db7: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2dbc: mov    rcx,QWORD PTR [rip+0x144732d]        # 3b0a0f0 <GameCore::AI::BehaviorTree::NT_TURNLIMIT_DECORATOR-0xf77a0>
    0x26c2dc3: mov    DWORD PTR [rcx],eax
    0x26c2dc5: lea    rdi,[rip+0x8419ed]        # 2f047b9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x279>
    0x26c2dcc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2dd1: mov    edi,eax
    0x26c2dd3: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2dd8: mov    rcx,QWORD PTR [rip+0x14516d1]        # 3b144b0 <GameCore::AI::BehaviorTree::NT_OPERATION_CHANGE_TARGET-0xed3e4>
    0x26c2ddf: mov    DWORD PTR [rcx],eax
    0x26c2de1: lea    rdi,[rip+0x8419e9]        # 2f047d1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x291>
    0x26c2de8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2ded: mov    edi,eax
    0x26c2def: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2df4: mov    rcx,QWORD PTR [rip+0x144b385]        # 3b0e180 <GameCore::AI::BehaviorTree::NT_OPERATION_IS_READY-0xf3718>
    0x26c2dfb: mov    DWORD PTR [rcx],eax
    0x26c2dfd: lea    rdi,[rip+0x8419e0]        # 2f047e4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x2a4>
    0x26c2e04: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2e09: mov    edi,eax
    0x26c2e0b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2e10: mov    rcx,QWORD PTR [rip+0x145acf9]        # 3b1db10 <GameCore::AI::BehaviorTree::NT_CONTRACT_DECORATOR-0xe3d8c>
    0x26c2e17: mov    DWORD PTR [rcx],eax
    0x26c2e19: lea    rdi,[rip+0x8419df]        # 2f047ff <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x2bf>
    0x26c2e20: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2e25: mov    edi,eax
    0x26c2e27: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2e2c: mov    rcx,QWORD PTR [rip+0x1449aed]        # 3b0c920 <GameCore::AI::BehaviorTree::NT_OPERATION_AIR_ATTACK-0xf4f80>
    0x26c2e33: mov    DWORD PTR [rcx],eax
    0x26c2e35: lea    rdi,[rip+0x8419d9]        # 2f04815 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x2d5>
    0x26c2e3c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2e41: mov    edi,eax
    0x26c2e43: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2e48: mov    rcx,QWORD PTR [rip+0x144c7c9]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26c2e4f: mov    DWORD PTR [rcx],eax
    0x26c2e51: lea    rdi,[rip+0x8419d3]        # 2f0482b <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x2eb>
    0x26c2e58: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2e5d: mov    edi,eax
    0x26c2e5f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2e64: mov    rcx,QWORD PTR [rip+0x14529e5]        # 3b15850 <GameCore::AI::BehaviorTree::NT_MAKE_FORMATION-0xec058>
    0x26c2e6b: mov    DWORD PTR [rcx],eax
    0x26c2e6d: lea    rdi,[rip+0x8419c6]        # 2f0483a <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x2fa>
    0x26c2e74: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2e79: mov    edi,eax
    0x26c2e7b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2e80: mov    rcx,QWORD PTR [rip+0x145cc11]        # 3b1fa98 <GameCore::AI::BehaviorTree::NT_PROTECT_UNIT-0xe1e14>
    0x26c2e87: mov    DWORD PTR [rcx],eax
    0x26c2e89: lea    rdi,[rip+0x8419b7]        # 2f04847 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x307>
    0x26c2e90: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2e95: mov    edi,eax
    0x26c2e97: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2e9c: mov    rcx,QWORD PTR [rip+0x1457665]        # 3b1a508 <GameCore::AI::BehaviorTree::NT_CITY_ATTACK_UNITS-0xe73a8>
    0x26c2ea3: mov    DWORD PTR [rcx],eax
    0x26c2ea5: lea    rdi,[rip+0x8419a7]        # 2f04853 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x313>
    0x26c2eac: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2eb1: mov    edi,eax
    0x26c2eb3: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2eb8: mov    rcx,QWORD PTR [rip+0x145d689]        # 3b20548 <GameCore::AI::BehaviorTree::NT_NAVAL_CHOOSE_TARGET-0xe13ac>
    0x26c2ebf: mov    DWORD PTR [rcx],eax
    0x26c2ec1: lea    rdi,[rip+0x84199f]        # 2f04867 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x327>
    0x26c2ec8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2ecd: mov    edi,eax
    0x26c2ecf: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2ed4: mov    rcx,QWORD PTR [rip+0x145dbfd]        # 3b20ad8 <GameCore::AI::BehaviorTree::NT_NAVAL_PATROL-0xe0e20>
    0x26c2edb: mov    DWORD PTR [rcx],eax
    0x26c2edd: lea    rdi,[rip+0x841990]        # 2f04874 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x334>
    0x26c2ee4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2ee9: mov    edi,eax
    0x26c2eeb: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2ef0: mov    rcx,QWORD PTR [rip+0x144f171]        # 3b12068 <GameCore::AI::BehaviorTree::NT_NAVAL_PILLAGE-0xef894>
    0x26c2ef7: mov    DWORD PTR [rcx],eax
    0x26c2ef9: lea    rdi,[rip+0x841982]        # 2f04882 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x342>
    0x26c2f00: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2f05: mov    edi,eax
    0x26c2f07: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2f0c: mov    rcx,QWORD PTR [rip+0x145cd6d]        # 3b1fc80 <GameCore::AI::BehaviorTree::NT_RESERVE_PLOT-0xe1c34>
    0x26c2f13: mov    DWORD PTR [rcx],eax
    0x26c2f15: lea    rdi,[rip+0x841973]        # 2f0488f <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x34f>
    0x26c2f1c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2f21: mov    edi,eax
    0x26c2f23: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2f28: mov    rcx,QWORD PTR [rip+0x1449fc1]        # 3b0cef0 <GameCore::AI::BehaviorTree::NT_OPERATION_PILLAGE-0xf49c8>
    0x26c2f2f: mov    DWORD PTR [rcx],eax
    0x26c2f31: lea    rdi,[rip+0x841969]        # 2f048a1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x361>
    0x26c2f38: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2f3d: mov    edi,eax
    0x26c2f3f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2f44: mov    rcx,QWORD PTR [rip+0x145639d]        # 3b192e8 <GameCore::AI::BehaviorTree::NT_OPERATION_SIEGE_CITY-0xe85d4>
    0x26c2f4b: mov    DWORD PTR [rcx],eax
    0x26c2f4d: lea    rdi,[rip+0x841962]        # 2f048b6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x376>
    0x26c2f54: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2f59: mov    edi,eax
    0x26c2f5b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2f60: mov    rcx,QWORD PTR [rip+0x145d429]        # 3b20390 <GameCore::AI::BehaviorTree::NT_OPERATION_GARRISON_CITY-0xe1530>
    0x26c2f67: mov    DWORD PTR [rcx],eax
    0x26c2f69: lea    rdi,[rip+0x841954]        # 2f048c4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x384>
    0x26c2f70: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2f75: mov    edi,eax
    0x26c2f77: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2f7c: mov    rcx,QWORD PTR [rip+0x14460c5]        # 3b09048 <GameCore::AI::BehaviorTree::NT_CITY_THREATENED-0xf887c>
    0x26c2f83: mov    DWORD PTR [rcx],eax
    0x26c2f85: lea    rdi,[rip+0x84194b]        # 2f048d7 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x397>
    0x26c2f8c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2f91: mov    edi,eax
    0x26c2f93: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2f98: mov    rcx,QWORD PTR [rip+0x1455a59]        # 3b189f8 <GameCore::AI::BehaviorTree::NT_CITY_CAN_ALPHA-0xe8ed0>
    0x26c2f9f: mov    DWORD PTR [rcx],eax
    0x26c2fa1: lea    rdi,[rip+0x84193e]        # 2f048e6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x3a6>
    0x26c2fa8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2fad: mov    edi,eax
    0x26c2faf: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2fb4: mov    rcx,QWORD PTR [rip+0x144446d]        # 3b07428 <GameCore::AI::BehaviorTree::NT_CITY_BUILD_RAILROAD-0xfa4a4>
    0x26c2fbb: mov    DWORD PTR [rcx],eax
    0x26c2fbd: lea    rdi,[rip+0x841932]        # 2f048f6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x3b6>
    0x26c2fc4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2fc9: mov    edi,eax
    0x26c2fcb: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2fd0: mov    rcx,QWORD PTR [rip+0x1452e11]        # 3b15de8 <GameCore::AI::BehaviorTree::NT_IS_AT_WAR-0xebae8>
    0x26c2fd7: mov    DWORD PTR [rcx],eax
    0x26c2fd9: lea    rdi,[rip+0x841920]        # 2f04900 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x3c0>
    0x26c2fe0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c2fe5: mov    edi,eax
    0x26c2fe7: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c2fec: mov    rcx,QWORD PTR [rip+0x1454f7d]        # 3b17f70 <GameCore::AI::BehaviorTree::NT_FIND_TARGETS-0xe9964>
    0x26c2ff3: mov    DWORD PTR [rcx],eax
    0x26c2ff5: lea    rdi,[rip+0x841916]        # 2f04912 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x3d2>
    0x26c2ffc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3001: mov    edi,eax
    0x26c3003: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3008: mov    rcx,QWORD PTR [rip+0x14441f1]        # 3b07200 <GameCore::AI::BehaviorTree::NT_HAS_VALID_TARGET-0xfa6d8>
    0x26c300f: mov    DWORD PTR [rcx],eax
    0x26c3011: lea    rdi,[rip+0x84190b]        # 2f04923 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x3e3>
    0x26c3018: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c301d: mov    edi,eax
    0x26c301f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3024: mov    rcx,QWORD PTR [rip+0x144c0fd]        # 3b0f128 <GameCore::AI::BehaviorTree::NT_UPGRADE_UNITS-0xf27b4>
    0x26c302b: mov    DWORD PTR [rcx],eax
    0x26c302d: lea    rdi,[rip+0x8418fd]        # 2f04931 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x3f1>
    0x26c3034: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3039: mov    edi,eax
    0x26c303b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3040: mov    rcx,QWORD PTR [rip+0x145a421]        # 3b1d468 <GameCore::AI::BehaviorTree::NT_HAS_GREAT_PERSON-0xe4478>
    0x26c3047: mov    DWORD PTR [rcx],eax
    0x26c3049: lea    rdi,[rip+0x767308]        # 2e2a358 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x138>
    0x26c3050: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3055: mov    edi,eax
    0x26c3057: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c305c: mov    rcx,QWORD PTR [rip+0x144e3dd]        # 3b11440 <GameCore::AI::BehaviorTree::NT_USE_GREAT_PERSON-0xf04a4>
    0x26c3063: mov    DWORD PTR [rcx],eax
    0x26c3065: lea    rdi,[rip+0x8418d6]        # 2f04942 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x402>
    0x26c306c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3071: mov    edi,eax
    0x26c3073: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3078: mov    rcx,QWORD PTR [rip+0x14447a1]        # 3b07820 <GameCore::AI::BehaviorTree::NT_CANCEL_CONTRACT-0xfa0c8>
    0x26c307f: mov    DWORD PTR [rcx],eax
    0x26c3081: lea    rdi,[rip+0x8418ca]        # 2f04952 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x412>
    0x26c3088: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c308d: mov    edi,eax
    0x26c308f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3094: mov    rcx,QWORD PTR [rip+0x1451995]        # 3b14a30 <GameCore::AI::BehaviorTree::NT_LOCK_UNITS-0xecebc>
    0x26c309b: mov    DWORD PTR [rcx],eax
    0x26c309d: lea    rdi,[rip+0x8418b9]        # 2f0495d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x41d>
    0x26c30a4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c30a9: mov    edi,eax
    0x26c30ab: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c30b0: mov    rcx,QWORD PTR [rip+0x1454561]        # 3b17618 <GameCore::AI::BehaviorTree::NT_DIPLOMACY-0xea2d8>
    0x26c30b7: mov    DWORD PTR [rcx],eax
    0x26c30b9: lea    rdi,[rip+0x8418b1]        # 2f04971 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x431>
    0x26c30c0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c30c5: mov    edi,eax
    0x26c30c7: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c30cc: mov    rcx,QWORD PTR [rip+0x144f315]        # 3b123e8 <GameCore::AI::BehaviorTree::NT_SPY_CHOOSE_MISSION-0xef518>
    0x26c30d3: mov    DWORD PTR [rcx],eax
    0x26c30d5: lea    rdi,[rip+0x8418a9]        # 2f04985 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x445>
    0x26c30dc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c30e1: mov    edi,eax
    0x26c30e3: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c30e8: mov    rcx,QWORD PTR [rip+0x1453de1]        # 3b16ed0 <GameCore::AI::BehaviorTree::NT_SPY_DO_OPERATION-0xeaa34>
    0x26c30ef: mov    DWORD PTR [rcx],eax
    0x26c30f1: lea    rdi,[rip+0x84189f]        # 2f04997 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x457>
    0x26c30f8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c30fd: mov    edi,eax
    0x26c30ff: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3104: mov    rcx,QWORD PTR [rip+0x14478dd]        # 3b0a9e8 <GameCore::AI::BehaviorTree::NT_SPY_MOVE_TO_CITY-0xf6f20>
    0x26c310b: mov    DWORD PTR [rcx],eax
    0x26c310d: lea    rdi,[rip+0x84188f]        # 2f049a3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x463>
    0x26c3114: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3119: mov    edi,eax
    0x26c311b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3120: mov    rcx,QWORD PTR [rip+0x1459cb9]        # 3b1cde0 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DIG-0xe4b2c>
    0x26c3127: mov    DWORD PTR [rcx],eax
    0x26c3129: lea    rdi,[rip+0x841884]        # 2f049b4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x474>
    0x26c3130: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3135: mov    edi,eax
    0x26c3137: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c313c: mov    rcx,QWORD PTR [rip+0x145920d]        # 3b1c350 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DONATE-0xe55c0>
    0x26c3143: mov    DWORD PTR [rcx],eax
    0x26c3145: lea    rdi,[rip+0x84187c]        # 2f049c8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x488>
    0x26c314c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3151: mov    edi,eax
    0x26c3153: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3158: mov    rcx,QWORD PTR [rip+0x1455b41]        # 3b18ca0 <GameCore::AI::BehaviorTree::NT_OPERATION_NAVAL_ESCORT-0xe8c74>
    0x26c315f: mov    DWORD PTR [rcx],eax
    0x26c3161: lea    rdi,[rip+0x841877]        # 2f049df <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x49f>
    0x26c3168: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c316d: mov    edi,eax
    0x26c316f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3174: mov    rcx,QWORD PTR [rip+0x1458a05]        # 3b1bb80 <GameCore::AI::BehaviorTree::NT_PLAYER_ABILITY_DECORATOR-0xe5d98>
    0x26c317b: mov    DWORD PTR [rcx],eax
    0x26c317d: lea    rdi,[rip+0x84186e]        # 2f049f2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4b2>
    0x26c3184: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3189: mov    edi,eax
    0x26c318b: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3190: mov    rcx,QWORD PTR [rip+0x144e8d1]        # 3b11a68 <GameCore::AI::BehaviorTree::NT_HAS_INQUISITION-0xefeb4>
    0x26c3197: mov    DWORD PTR [rcx],eax
    0x26c3199: lea    rdi,[rip+0x841862]        # 2f04a02 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4c2>
    0x26c31a0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c31a5: mov    edi,eax
    0x26c31a7: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c31ac: mov    rcx,QWORD PTR [rip+0x1456a7d]        # 3b19c30 <GameCore::AI::BehaviorTree::NT_LAUNCH_INQUISITION-0xe7cf0>
    0x26c31b3: mov    DWORD PTR [rcx],eax
    0x26c31b5: lea    rdi,[rip+0x841859]        # 2f04a15 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4d5>
    0x26c31bc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c31c1: mov    edi,eax
    0x26c31c3: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c31c8: mov    rcx,QWORD PTR [rip+0x144c239]        # 3b0f408 <GameCore::AI::BehaviorTree::NT_WILL_USE_NUKES-0xf251c>
    0x26c31cf: mov    DWORD PTR [rcx],eax
    0x26c31d1: lea    rdi,[rip+0x84184c]        # 2f04a24 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4e4>
    0x26c31d8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c31dd: mov    edi,eax
    0x26c31df: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c31e4: mov    rcx,QWORD PTR [rip+0x144605d]        # 3b09248 <GameCore::AI::BehaviorTree::NT_OPERATION_LAUNCH_NUKES-0xf86e0>
    0x26c31eb: mov    DWORD PTR [rcx],eax
    0x26c31ed: lea    rdi,[rip+0x841846]        # 2f04a3a <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x4fa>
    0x26c31f4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c31f9: mov    edi,eax
    0x26c31fb: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3200: mov    rcx,QWORD PTR [rip+0x1445509]        # 3b08710 <GameCore::AI::BehaviorTree::NT_IS_NEAR_FALLOUT-0xf921c>
    0x26c3207: mov    DWORD PTR [rcx],eax
    0x26c3209: lea    rdi,[rip+0x84183a]        # 2f04a4a <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x50a>
    0x26c3210: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3215: mov    edi,eax
    0x26c3217: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c321c: mov    rcx,QWORD PTR [rip+0x1453e85]        # 3b170a8 <GameCore::AI::BehaviorTree::NT_LUA_SCRIPT-0xea888>
    0x26c3223: mov    DWORD PTR [rcx],eax
    0x26c3225: lea    rdi,[rip+0x841833]        # 2f04a5f <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x51f>
    0x26c322c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c3231: mov    edi,eax
    0x26c3233: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3238: mov    rcx,QWORD PTR [rip+0x1457969]        # 3b1aba8 <GameCore::AI::BehaviorTree::NT_OPERATION_MILITARY_FORMATION-0xe6d8c>
    0x26c323f: mov    DWORD PTR [rcx],eax
    0x26c3241: lea    rdi,[rip+0x841834]        # 2f04a7c <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x53c>
    0x26c3248: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26c324d: mov    edi,eax
    0x26c324f: call   1e18d90 <GameCore::Types::GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26c3254: mov    rcx,QWORD PTR [rip+0x1453ccd]        # 3b16f28 <GameCore::AI::BehaviorTree::NT_USE_SCRIPTED_COMMAND-0xeaa10>
    0x26c325b: mov    DWORD PTR [rcx],eax
    0x26c325d: pop    rax
    0x26c325e: ret
    */
    // The simulator dispatches on dense local slots. Store the native collection
    // indices separately so a new game can load a different definition order.
    auto& indices = Factory::Edit().nodeIndices;
    indices.fill(NODE_TYPE::NT_INVALID_NODE);
    const auto bind = [&](NODE_TYPE slot, const char* name) {
        indices[static_cast<unsigned>(slot)] = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash(name)));
    };
    using enum NODE_TYPE;
    bind(NT_CONCURRENT, "Concurrent");
    bind(NT_PRIORITY, "Priority");
    bind(NT_SEQUENCE, "Sequence");
    bind(NT_NOTIFY_OWNER, "Notify Owner");
    bind(NT_BARBARIAN_SPAWN, "Barbarian Spawn Change");
    bind(NT_OPERATION_MOVE, "Operation Move");
    bind(NT_OPERATION_ATTACK, "Operation Attack");
    bind(NT_OPERATION_CHANGE_TARGET, "Operation Change Target");
    bind(NT_OPERATION_IS_READY, "Operation Is Ready");
    bind(NT_CONTRACT_DECORATOR, "Contract Manager Decorator");
    bind(NT_DECODE_TRIGGER, "Decode Trigger");
    bind(NT_NOT, "Not");
    bind(NT_RECRUIT_UNITS, "Recruit Units");
    bind(NT_OPERATION_MOVE_ATTACK, "Operation Attack Units");
    bind(NT_BARBARIAN_RAID, "Barbarian Raid Check");
    bind(NT_DIFFICULTY_DECORATOR, "In Difficulty Range");
    bind(NT_BARBARIAN_RECRUIT, "Barbarian Recruit");
    bind(NT_OPERATION_PROTECT, "Operation Defend Units");
    bind(NT_INTERVAL_DECORATOR, "Interval");
    bind(NT_TURNLIMIT_DECORATOR, "Turn Limiter");
    bind(NT_OPERATION_CITY_ATTACK, "Operation Attack City");
    bind(NT_LOCK_UNITS, "Lock Units");
    bind(NT_PURCHASE_PLOT, "Purchase Plot");
    bind(NT_CANCEL_CONTRACT, "Cancel Contract");
    bind(NT_PLAYER_ABILITY_DECORATOR, "Has Player Ability");
    bind(NT_BUILD_FROM_CITY, "Build Unit");
    bind(NT_PROTECT_UNIT, "Protect Unit");
    bind(NT_ADDGOALTECH, "Add Goal Tech");
    bind(NT_BUILDIMPROVEMENT, "Build Improvement");
    bind(NT_BUILDPRODUCTION, "Build Production");
    bind(NT_CHECK_PLOT, "Check Plot");
    bind(NT_CITY_ATTACK_UNITS, "City Attack");
    bind(NT_CLEAR_PLOT, "Clear Plot");
    bind(NT_RESERVE_PLOT, "Reserve Plot");
    bind(NT_ARCHAEOLOGIST_DIG, "ARCHAEOLOGY: Dig");
    bind(NT_ARCHAEOLOGIST_DONATE, "ARCHAEOLOGY: Donate");
    bind(NT_CITY_BUILD_RAILROAD, "Railroad Target");
    bind(NT_OPERATION_AIR_ATTACK, "Operation Air Assault");
    bind(NT_OPERATION_NAVAL_ESCORT, "Operation Naval Escort");
    bind(NT_DIPLOMACY, "Operation Diplomacy");
    bind(NT_CHOOSE_CITY, "Choose City");
    bind(NT_BUILDMILITARYIMPROVEMENT, "Build Military Improvement");
    bind(NT_HAS_GREAT_PERSON, "Has Great Person");
    bind(NT_USE_GREAT_PERSON, "Use Great Person");
    bind(NT_WILL_USE_NUKES, "Will use nukes");
    bind(NT_OPERATION_LAUNCH_NUKES, "Operation Launch nuke");
    bind(NT_SETTLE_ACTION, "Settle");
    bind(NT_HAS_VALID_TARGET, "Has Valid Target");
    bind(NT_SPY_CHOOSE_MISSION, "SPY: Choose Mission");
    bind(NT_SPY_DO_OPERATION, "SPY: Do Operation");
    bind(NT_SPY_MOVE_TO_CITY, "SPY: Travel");
    bind(NT_IS_AT_WAR, "Is At War");
    bind(NT_MAKE_FORMATION, "Make Formation");
    bind(NT_FINDUNIT, "Find Available Unit");
    bind(NT_MOVEUNIT, "Move Unit");
    bind(NT_FIND_TARGETS, "Find Unit Targets");
    bind(NT_UPGRADE_UNITS, "Upgrade Units");
    bind(NT_OPERATION_PILLAGE, "Operation Pillage");
    bind(NT_OPERATION_SIEGE_CITY, "Operation Siege City");
    bind(NT_NAVAL_CHOOSE_TARGET, "Naval Choose Target");
    bind(NT_NAVAL_PATROL, "Naval Patrol");
    bind(NT_NAVAL_PILLAGE, "Naval Pillage");
    bind(NT_OPERATION_GARRISON_CITY, "Garrison City");
    bind(NT_CITY_CAN_ALPHA, "Can Alpha City");
    bind(NT_CITY_THREATENED, "Is City Threatened");
}

} // namespace GameCore::AI::BehaviorTree

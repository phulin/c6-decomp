#include "GameCore/AI/DiploActions/Functions.hpp"

#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace GameCore::AI::DiploActions {

namespace {
DiplomaticPreference preference(const Diplomatic& diplo, const Player::Instance& other, DiplomaticActions action) {
    const auto general = diplo.GetActionDesirability(action);
    if (general != DiplomaticPreference::NEUTRAL) return general;
    return diplo.GetPartnerActionPreference(PlayerTypes{other.GetID()}, action);
}
} // namespace

// Linux XP2 RVA 0x20844d0
GameCore::FixedPoint GetActionCost(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x20844d0: push   rbp
    0x20844d1: push   r15
    0x20844d3: push   r14
    0x20844d5: push   r13
    0x20844d7: push   r12
    0x20844d9: push   rbx
    0x20844da: sub    rsp,0x38
    0x20844de: mov    r13d,r8d
    0x20844e1: mov    r15,rcx
    0x20844e4: mov    r14,rdx
    0x20844e7: mov    QWORD PTR [rsp+0x20],rsi
    0x20844ec: mov    rbp,rdi
    0x20844ef: lea    rdi,[rsp+0x8]
    0x20844f4: xor    esi,esi
    0x20844f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20844fb: mov    rax,QWORD PTR [r15]
    0x20844fe: mov    rbx,QWORD PTR [rax+0x18]
    0x2084502: mov    rdi,r14
    0x2084505: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208450a: mov    rdi,r15
    0x208450d: mov    esi,eax
    0x208450f: call   rbx
    0x2084511: mov    ebx,eax
    0x2084513: test   ebx,ebx
    0x2084515: js     2084731
    0x208451b: mov    QWORD PTR [rsp+0x18],rbp
    0x2084520: mov    rdi,r15
    0x2084523: mov    esi,r13d
    0x2084526: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x208452b: mov    r12d,eax
    0x208452e: test   r12d,r12d
    0x2084531: jne    208454b
    0x2084533: mov    rdi,r14
    0x2084536: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208453b: mov    rdi,r15
    0x208453e: mov    esi,eax
    0x2084540: mov    edx,r13d
    0x2084543: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x2084548: mov    r12d,eax
    0x208454b: call   1e7cbc0 <GameCore::Definitions::GetDiplomaticStateDefinitions()@plt>
    0x2084550: mov    rdi,rax
    0x2084553: mov    esi,ebx
    0x2084555: call   1f99530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::At(unsigned int) const@plt>
    0x208455a: mov    rdi,rax
    0x208455d: call   1e14e50 <GameCore::Definition::DiplomaticState::GetValidActions() const@plt>
    0x2084562: mov    rbx,rax
    0x2084565: mov    rdi,rbx
    0x2084568: call   1fb0c10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::begin() const@plt>
    0x208456d: mov    rbp,rax
    0x2084570: mov    rdi,rbx
    0x2084573: call   1f03860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::end() const@plt>
    0x2084578: mov    r14,rax
    0x208457b: cmp    rbp,r14
    0x208457e: lea    rbx,[rsp+0x8]
    0x2084583: je     208471d
    0x2084589: lea    r15,[rsp+0x30]
    0x208458e: mov    DWORD PTR [rsp+0x14],r12d
    0x2084593: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20845a0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20845a4: test   rdi,rdi
    0x20845a7: je     2084710
    0x20845ad: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x20845b2: test   rax,rax
    0x20845b5: je     2084710
    0x20845bb: mov    rdi,QWORD PTR [rbp+0x0]
    0x20845bf: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x20845c4: mov    rdi,rax
    0x20845c7: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x20845cc: cmp    eax,r13d
    0x20845cf: jne    2084710
    0x20845d5: mov    rdi,QWORD PTR [rbp+0x0]
    0x20845d9: call   1e57230 <GameCore::Definition::DiplomaticStateAction::GetCost() const@plt>
    0x20845de: mov    rdi,rbx
    0x20845e1: mov    esi,eax
    0x20845e3: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20845e8: cmp    r12d,0x1
    0x20845ec: jne    2084600
    0x20845ee: xor    esi,esi
    0x20845f0: mov    rdi,r15
    0x20845f3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20845f8: mov    rdi,r15
    0x20845fb: mov    rsi,rbx
    0x20845fe: jmp    2084616
    0x2084600: cmp    r12d,0xffffffff
    0x2084604: jne    208462c
    0x2084606: xor    esi,esi
    0x2084608: mov    rdi,r15
    0x208460b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2084610: mov    rdi,rbx
    0x2084613: mov    rsi,r15
    0x2084616: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208461b: test   al,al
    0x208461d: mov    rsi,rbx
    0x2084620: cmovne rsi,r15
    0x2084624: mov    rdi,rbx
    0x2084627: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208462c: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2084631: mov    rbx,rax
    0x2084634: mov    rdi,QWORD PTR [rbp+0x0]
    0x2084638: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x208463d: mov    rdi,rax
    0x2084640: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x2084645: mov    rdi,rbx
    0x2084648: mov    esi,eax
    0x208464a: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x208464f: lea    rbx,[rsp+0x28]
    0x2084654: mov    rdi,rbx
    0x2084657: mov    esi,eax
    0x2084659: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208465e: mov    rax,QWORD PTR [rip+0x1a8839b]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2084665: mov    edx,DWORD PTR [rax]
    0x2084667: mov    rdi,r15
    0x208466a: mov    rsi,rbx
    0x208466d: mov    rcx,QWORD PTR [rsp+0x20]
    0x2084672: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x2084677: cmp    r12d,0xffffffff
    0x208467b: je     20846c6
    0x208467d: cmp    r12d,0x1
    0x2084681: lea    rbx,[rsp+0x8]
    0x2084686: jne    20846f6
    0x2084688: xor    esi,esi
    0x208468a: mov    r12,r15
    0x208468d: mov    r15d,r13d
    0x2084690: lea    r13,[rsp+0x10]
    0x2084695: mov    rdi,r13
    0x2084698: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208469d: mov    rdi,r13
    0x20846a0: mov    rsi,r12
    0x20846a3: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20846a8: test   al,al
    0x20846aa: mov    rsi,r12
    0x20846ad: cmovne rsi,r13
    0x20846b1: mov    r13d,r15d
    0x20846b4: mov    r15,r12
    0x20846b7: mov    r12d,DWORD PTR [rsp+0x14]
    0x20846bc: mov    rdi,r15
    0x20846bf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20846c4: jmp    20846f6
    0x20846c6: xor    esi,esi
    0x20846c8: lea    rbx,[rsp+0x10]
    0x20846cd: mov    rdi,rbx
    0x20846d0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20846d5: mov    rdi,r15
    0x20846d8: mov    rsi,rbx
    0x20846db: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20846e0: test   al,al
    0x20846e2: mov    rsi,r15
    0x20846e5: cmovne rsi,rbx
    0x20846e9: mov    rdi,r15
    0x20846ec: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20846f1: lea    rbx,[rsp+0x8]
    0x20846f6: mov    rdi,rbx
    0x20846f9: mov    rsi,r15
    0x20846fc: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2084701: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2084710: add    rbp,0x8
    0x2084714: cmp    r14,rbp
    0x2084717: jne    20845a0
    0x208471d: lea    rsi,[rsp+0x8]
    0x2084722: mov    rbp,QWORD PTR [rsp+0x18]
    0x2084727: mov    rdi,rbp
    0x208472a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208472f: jmp    208473e
    0x2084731: mov    esi,0x2710
    0x2084736: mov    rdi,rbp
    0x2084739: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208473e: mov    rax,rbp
    0x2084741: add    rsp,0x38
    0x2084745: pop    rbx
    0x2084746: pop    r12
    0x2084748: pop    r13
    0x208474a: pop    r14
    0x208474c: pop    r15
    0x208474e: pop    rbp
    0x208474f: ret
    */
    const auto opponent = PlayerTypes{b.GetID()};
    const int state = diplo->GetDiplomaticStateIndex(opponent);
    if (state < 0) return FixedPoint{10000};
    const auto favored = preference(*diplo, b, action);
    const auto* row = Definitions::GetDiplomaticStateDefinitions().At(state);
    for (const auto* link : row->GetValidActions()) {
        if (!link || !link->GetDiplomaticActionReference()) continue;
        if (link->GetDiplomaticActionReference()->GetCollectionIndex() != static_cast<unsigned>(action)) continue;
        // No stock city-state contact state has a matching row. This branch
        // also requires the economic rule's game-speed-adjusted gold price.
        (void)favored;
        throw std::logic_error("diplomatic state action cost requires economic rule valuation");
    }
    return FixedPoint{0};
}

// Linux XP2 RVA 0x2084750
GameCore::FixedPoint GetActionWorth(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x2084750: push   rbp
    0x2084751: push   r15
    0x2084753: push   r14
    0x2084755: push   r13
    0x2084757: push   r12
    0x2084759: push   rbx
    0x208475a: sub    rsp,0x48
    0x208475e: mov    r14d,r8d
    0x2084761: mov    r15,rcx
    0x2084764: mov    r12,rdx
    0x2084767: mov    QWORD PTR [rsp+0x38],rsi
    0x208476c: mov    rbp,rdi
    0x208476f: lea    rdi,[rsp+0x8]
    0x2084774: xor    esi,esi
    0x2084776: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208477b: mov    rax,QWORD PTR [r15]
    0x208477e: mov    rbx,QWORD PTR [rax+0x18]
    0x2084782: mov    rdi,r12
    0x2084785: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208478a: mov    rdi,r15
    0x208478d: mov    esi,eax
    0x208478f: call   rbx
    0x2084791: mov    ebx,eax
    0x2084793: test   ebx,ebx
    0x2084795: js     20849bf
    0x208479b: mov    QWORD PTR [rsp+0x30],rbp
    0x20847a0: mov    rdi,r15
    0x20847a3: mov    DWORD PTR [rsp+0x4],r14d
    0x20847a8: mov    esi,r14d
    0x20847ab: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x20847b0: mov    r14d,eax
    0x20847b3: test   r14d,r14d
    0x20847b6: jne    20847d1
    0x20847b8: mov    rdi,r12
    0x20847bb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20847c0: mov    rdi,r15
    0x20847c3: mov    esi,eax
    0x20847c5: mov    edx,DWORD PTR [rsp+0x4]
    0x20847c9: call   1e6c880 <GameCore::AI::Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x20847ce: mov    r14d,eax
    0x20847d1: mov    QWORD PTR [rsp+0x20],r12
    0x20847d6: mov    QWORD PTR [rsp+0x28],r15
    0x20847db: call   1e7cbc0 <GameCore::Definitions::GetDiplomaticStateDefinitions()@plt>
    0x20847e0: mov    rdi,rax
    0x20847e3: mov    esi,ebx
    0x20847e5: call   1f99530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::At(unsigned int) const@plt>
    0x20847ea: mov    rdi,rax
    0x20847ed: call   1e14e50 <GameCore::Definition::DiplomaticState::GetValidActions() const@plt>
    0x20847f2: mov    rbx,rax
    0x20847f5: mov    rdi,rbx
    0x20847f8: call   1fb0c10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::begin() const@plt>
    0x20847fd: mov    r15,rax
    0x2084800: mov    rdi,rbx
    0x2084803: call   1f03860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::end() const@plt>
    0x2084808: mov    r12,rax
    0x208480b: cmp    r15,r12
    0x208480e: mov    ebx,DWORD PTR [rsp+0x4]
    0x2084812: je     208497d
    0x2084818: lea    r13,[rsp+0x18]
    0x208481d: nop    DWORD PTR [rax]
    0x2084820: mov    rdi,QWORD PTR [r15]
    0x2084823: test   rdi,rdi
    0x2084826: je     2084970
    0x208482c: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x2084831: test   rax,rax
    0x2084834: je     2084970
    0x208483a: mov    rdi,QWORD PTR [r15]
    0x208483d: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x2084842: mov    rdi,rax
    0x2084845: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x208484a: cmp    eax,ebx
    0x208484c: jne    2084970
    0x2084852: mov    rdi,QWORD PTR [r15]
    0x2084855: call   1e1c7a0 <GameCore::Definition::DiplomaticStateAction::GetWorth() const@plt>
    0x208485a: lea    rbx,[rsp+0x8]
    0x208485f: mov    rdi,rbx
    0x2084862: mov    esi,eax
    0x2084864: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2084869: cmp    r14d,0x1
    0x208486d: jne    2084881
    0x208486f: xor    esi,esi
    0x2084871: mov    rdi,r13
    0x2084874: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2084879: mov    rdi,rbx
    0x208487c: mov    rsi,r13
    0x208487f: jmp    2084897
    0x2084881: cmp    r14d,0xffffffff
    0x2084885: jne    20848ad
    0x2084887: xor    esi,esi
    0x2084889: mov    rdi,r13
    0x208488c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2084891: mov    rdi,r13
    0x2084894: mov    rsi,rbx
    0x2084897: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208489c: test   al,al
    0x208489e: mov    rsi,rbx
    0x20848a1: cmovne rsi,r13
    0x20848a5: mov    rdi,rbx
    0x20848a8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20848ad: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20848b2: mov    rbx,rax
    0x20848b5: mov    rdi,QWORD PTR [r15]
    0x20848b8: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x20848bd: mov    rdi,rax
    0x20848c0: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x20848c5: mov    rdi,rbx
    0x20848c8: mov    esi,eax
    0x20848ca: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x20848cf: lea    rbx,[rsp+0x40]
    0x20848d4: mov    rdi,rbx
    0x20848d7: mov    esi,eax
    0x20848d9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20848de: mov    rax,QWORD PTR [rip+0x1a8811b]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20848e5: mov    edx,DWORD PTR [rax]
    0x20848e7: mov    rdi,r13
    0x20848ea: mov    rsi,rbx
    0x20848ed: mov    rcx,QWORD PTR [rsp+0x38]
    0x20848f2: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20848f7: cmp    r14d,0x1
    0x20848fb: jne    208492e
    0x20848fd: xor    esi,esi
    0x20848ff: lea    rbx,[rsp+0x10]
    0x2084904: mov    rdi,rbx
    0x2084907: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208490c: mov    rdi,rbx
    0x208490f: mov    rsi,r13
    0x2084912: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2084917: test   al,al
    0x2084919: mov    rsi,r13
    0x208491c: cmovne rsi,rbx
    0x2084920: mov    rdi,r13
    0x2084923: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2084928: mov    ebx,DWORD PTR [rsp+0x4]
    0x208492c: jmp    2084963
    0x208492e: cmp    r14d,0xffffffff
    0x2084932: mov    ebx,DWORD PTR [rsp+0x4]
    0x2084936: jne    2084963
    0x2084938: xor    esi,esi
    0x208493a: lea    rbp,[rsp+0x10]
    0x208493f: mov    rdi,rbp
    0x2084942: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2084947: mov    rdi,r13
    0x208494a: mov    rsi,rbp
    0x208494d: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2084952: test   al,al
    0x2084954: mov    rsi,r13
    0x2084957: cmovne rsi,rbp
    0x208495b: mov    rdi,r13
    0x208495e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2084963: lea    rdi,[rsp+0x8]
    0x2084968: mov    rsi,r13
    0x208496b: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2084970: add    r15,0x8
    0x2084974: cmp    r12,r15
    0x2084977: jne    2084820
    0x208497d: mov    rdi,QWORD PTR [rsp+0x20]
    0x2084982: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2084987: lea    rbp,[rsp+0x18]
    0x208498c: mov    rdi,rbp
    0x208498f: mov    rsi,QWORD PTR [rsp+0x28]
    0x2084994: mov    edx,eax
    0x2084996: mov    ecx,ebx
    0x2084998: call   1e04140 <GameCore::AI::Diplomatic::GetPartnerActionWorth(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x208499d: lea    rbx,[rsp+0x8]
    0x20849a2: mov    rdi,rbx
    0x20849a5: mov    rsi,rbp
    0x20849a8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20849ad: mov    rbp,QWORD PTR [rsp+0x30]
    0x20849b2: mov    rdi,rbp
    0x20849b5: mov    rsi,rbx
    0x20849b8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20849bd: jmp    20849cc
    0x20849bf: mov    esi,0x2710
    0x20849c4: mov    rdi,rbp
    0x20849c7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20849cc: mov    rax,rbp
    0x20849cf: add    rsp,0x48
    0x20849d3: pop    rbx
    0x20849d4: pop    r12
    0x20849d6: pop    r13
    0x20849d8: pop    r14
    0x20849da: pop    r15
    0x20849dc: pop    rbp
    0x20849dd: ret
    */
    const auto opponent = PlayerTypes{b.GetID()};
    const int state = diplo->GetDiplomaticStateIndex(opponent);
    if (state < 0) return FixedPoint{10000};
    const auto favored = preference(*diplo, b, action);
    const auto* row = Definitions::GetDiplomaticStateDefinitions().At(state);
    for (const auto* link : row->GetValidActions()) {
        if (!link || !link->GetDiplomaticActionReference()) continue;
        if (link->GetDiplomaticActionReference()->GetCollectionIndex() != static_cast<unsigned>(action)) continue;
        // No stock city-state contact state has a matching row. This branch
        // also requires the economic rule's game-speed-adjusted gold price.
        (void)favored;
        throw std::logic_error("diplomatic state action worth requires economic rule valuation");
    }
    return diplo->GetPartnerActionWorth(opponent, action);
}

// Linux XP2 RVA 0x20849e0
GameCore::FixedPoint GetThreatValue(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action, GameCore::AI::DiploActions::ActionScaling scaling, bool isPositive) {
    const auto favored = preference(*diplo, b, action);
    if ((favored == DiplomaticPreference::FAVORED && !isPositive) ||
        (favored == DiplomaticPreference::DISFAVORED && isPositive)) return FixedPoint{0};
    const auto opponent = PlayerTypes{b.GetID()};
    if (diplo->GetThreatValue(opponent) == FixedPoint{0}) return FixedPoint{0};

    const int rank = diplo->GetThreatRanking(opponent);
    const int majors = diplo->GetNumMajorsMet();
    int limit = 1;
    FixedPoint value{0};
    switch (scaling) {
    case ActionScaling::MINOR:
        limit = static_cast<int>(std::ceil(majors * 0.25f));
        value = 10;
        break;
    case ActionScaling::MODERATE:
        limit = static_cast<int>(std::ceil(majors * 0.5f));
        value = 20;
        break;
    case ActionScaling::MAJOR:
        limit = majors;
        value = 40;
        break;
    }
    if (rank > limit) return FixedPoint{0};
    value *= FixedPoint{limit + 1 - rank};
    value.raw = static_cast<int>(std::int64_t{value.raw} * 256 / FixedPoint{limit}.raw);
    if (!isPositive) value *= FixedPoint{-1};
    return value;
}

// Linux XP2 RVA 0x2084be0
GameCore::FixedPoint GetTrustValue(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action, GameCore::AI::DiploActions::ActionScaling scaling, bool isPositive) {
    auto value = diplo->GetTrustValue(PlayerTypes{b.GetID()});
    const auto favored = preference(*diplo, b, action);
    if ((value.raw > 0) == isPositive ? favored == DiplomaticPreference::DISFAVORED
                                     : favored == DiplomaticPreference::FAVORED)
        return FixedPoint{0};
    const FixedPoint cap{scaling == ActionScaling::MINOR ? 10 : scaling == ActionScaling::MODERATE ? 20 : 40};
    value *= FixedPoint{0.02f};
    value *= cap;
    value.raw = std::clamp(value.raw, -cap.raw, cap.raw);
    if (!isPositive) value *= FixedPoint{-1};
    return value;
}

} // namespace GameCore::AI::DiploActions

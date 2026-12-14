#include "xp2/GameCore/AI/functions.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fc84a0
void InitializeIndices() {
    /* XP2 assembly
    0x1fc84a0: push   rax
    0x1fc84a1: lea    rdi,[rip+0xe31b48]        # 2df9ff0 <_fini+0x1c>
    0x1fc84a8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc84ad: mov    edi,eax
    0x1fc84af: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc84b4: mov    rcx,QWORD PTR [rip+0x1b4c2ad]        # 3b14768 <GameCore::PSEUDOYIELD_CLEAR_BANDIT_CAMPS-0xebf40>
    0x1fc84bb: mov    DWORD PTR [rcx],eax
    0x1fc84bd: lea    rdi,[rip+0xe31b4b]        # 2dfa00f <_fini+0x3b>
    0x1fc84c4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc84c9: mov    edi,eax
    0x1fc84cb: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc84d0: mov    rcx,QWORD PTR [rip+0x1b42be9]        # 3b0b0c0 <GameCore::PSEUDOYIELD_CITY_BASE-0xf55ec>
    0x1fc84d7: mov    DWORD PTR [rcx],eax
    0x1fc84d9: lea    rdi,[rip+0xe31b45]        # 2dfa025 <_fini+0x51>
    0x1fc84e0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc84e5: mov    edi,eax
    0x1fc84e7: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc84ec: mov    rcx,QWORD PTR [rip+0x1b5335d]        # 3b1b850 <GameCore::PSEUDOYIELD_CITY_DEFENSES-0xe4e60>
    0x1fc84f3: mov    DWORD PTR [rcx],eax
    0x1fc84f5: lea    rdi,[rip+0xe31b43]        # 2dfa03f <_fini+0x6b>
    0x1fc84fc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8501: mov    edi,eax
    0x1fc8503: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8508: mov    rcx,QWORD PTR [rip+0x1b46211]        # 3b0e720 <GameCore::PSEUDOYIELD_CITY_DEFENDING_UNITS-0xf1f94>
    0x1fc850f: mov    DWORD PTR [rcx],eax
    0x1fc8511: lea    rdi,[rip+0xe31b48]        # 2dfa060 <_fini+0x8c>
    0x1fc8518: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc851d: mov    edi,eax
    0x1fc851f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8524: mov    rcx,QWORD PTR [rip+0x1b4366d]        # 3b0bb98 <GameCore::PSEUDOYIELD_CITY_ORIGINAL_CAPITAL-0xf4b20>
    0x1fc852b: mov    DWORD PTR [rcx],eax
    0x1fc852d: lea    rdi,[rip+0xe31b4e]        # 2dfa082 <_fini+0xae>
    0x1fc8534: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8539: mov    edi,eax
    0x1fc853b: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8540: mov    rcx,QWORD PTR [rip+0x1b51569]        # 3b19ab0 <GameCore::PSEUDOYIELD_CITY_POPULATION-0xe6c0c>
    0x1fc8547: mov    DWORD PTR [rcx],eax
    0x1fc8549: lea    rdi,[rip+0xe31b4e]        # 2dfa09e <_fini+0xca>
    0x1fc8550: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8555: mov    edi,eax
    0x1fc8557: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc855c: mov    rcx,QWORD PTR [rip+0x1b4abcd]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x1fc8563: mov    DWORD PTR [rcx],eax
    0x1fc8565: lea    rdi,[rip+0xe31b4f]        # 2dfa0bb <_fini+0xe7>
    0x1fc856c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8571: mov    edi,eax
    0x1fc8573: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8578: mov    rcx,QWORD PTR [rip+0x1b446b9]        # 3b0cc38 <GameCore::PSEUDOYIELD_DIPLOMATIC_GRIEVANCE-0xf3a8c>
    0x1fc857f: mov    DWORD PTR [rcx],eax
    0x1fc8581: lea    rdi,[rip+0xe31b54]        # 2dfa0dc <_fini+0x108>
    0x1fc8588: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc858d: mov    edi,eax
    0x1fc858f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8594: mov    rcx,QWORD PTR [rip+0x1b4554d]        # 3b0dae8 <GameCore::PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT-0xf2be0>
    0x1fc859b: mov    DWORD PTR [rcx],eax
    0x1fc859d: lea    rdi,[rip+0xe31b5d]        # 2dfa101 <_fini+0x12d>
    0x1fc85a4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc85a9: mov    edi,eax
    0x1fc85ab: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc85b0: mov    rcx,QWORD PTR [rip+0x1b58101]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x1fc85b7: mov    DWORD PTR [rcx],eax
    0x1fc85b9: lea    rdi,[rip+0xe31b5d]        # 2dfa11d <_fini+0x149>
    0x1fc85c0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc85c5: mov    edi,eax
    0x1fc85c7: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc85cc: mov    rcx,QWORD PTR [rip+0x1b57115]        # 3b1f6e8 <GameCore::PSEUDOYIELD_GOVERNOR-0xe0fe8>
    0x1fc85d3: mov    DWORD PTR [rcx],eax
    0x1fc85d5: lea    rdi,[rip+0xe31b56]        # 2dfa132 <_fini+0x15e>
    0x1fc85dc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc85e1: mov    edi,eax
    0x1fc85e3: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc85e8: mov    rcx,QWORD PTR [rip+0x1b51821]        # 3b19e10 <GameCore::PSEUDOYIELD_GPP_GENERAL-0xe68c4>
    0x1fc85ef: mov    DWORD PTR [rcx],eax
    0x1fc85f1: lea    rdi,[rip+0xe31b52]        # 2dfa14a <_fini+0x176>
    0x1fc85f8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc85fd: mov    edi,eax
    0x1fc85ff: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8604: mov    rcx,QWORD PTR [rip+0x1b4e975]        # 3b16f80 <GameCore::PSEUDOYIELD_GPP_ADMIRAL-0xe9758>
    0x1fc860b: mov    DWORD PTR [rcx],eax
    0x1fc860d: lea    rdi,[rip+0xe31b4e]        # 2dfa162 <_fini+0x18e>
    0x1fc8614: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8619: mov    edi,eax
    0x1fc861b: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8620: mov    rcx,QWORD PTR [rip+0x1b40749]        # 3b08d70 <GameCore::PSEUDOYIELD_GPP_ENGINEER-0xf796c>
    0x1fc8627: mov    DWORD PTR [rcx],eax
    0x1fc8629: lea    rdi,[rip+0xe31b4b]        # 2dfa17b <_fini+0x1a7>
    0x1fc8630: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8635: mov    edi,eax
    0x1fc8637: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc863c: mov    rcx,QWORD PTR [rip+0x1b4dee5]        # 3b16528 <GameCore::PSEUDOYIELD_GPP_MERCHANT-0xea1b8>
    0x1fc8643: mov    DWORD PTR [rcx],eax
    0x1fc8645: lea    rdi,[rip+0xe31b48]        # 2dfa194 <_fini+0x1c0>
    0x1fc864c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8651: mov    edi,eax
    0x1fc8653: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8658: mov    rcx,QWORD PTR [rip+0x1b3fd31]        # 3b08390 <GameCore::PSEUDOYIELD_GPP_PROPHET-0xf8354>
    0x1fc865f: mov    DWORD PTR [rcx],eax
    0x1fc8661: lea    rdi,[rip+0xe31b44]        # 2dfa1ac <_fini+0x1d8>
    0x1fc8668: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc866d: mov    edi,eax
    0x1fc866f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8674: mov    rcx,QWORD PTR [rip+0x1b469cd]        # 3b0f048 <GameCore::PSEUDOYIELD_GPP_SCIENTIST-0xf16a0>
    0x1fc867b: mov    DWORD PTR [rcx],eax
    0x1fc867d: lea    rdi,[rip+0xe31b42]        # 2dfa1c6 <_fini+0x1f2>
    0x1fc8684: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8689: mov    edi,eax
    0x1fc868b: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8690: mov    rcx,QWORD PTR [rip+0x1b50cf9]        # 3b19390 <GameCore::PSEUDOYIELD_GPP_WRITER-0xe735c>
    0x1fc8697: mov    DWORD PTR [rcx],eax
    0x1fc8699: lea    rdi,[rip+0xe31b3d]        # 2dfa1dd <_fini+0x209>
    0x1fc86a0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc86a5: mov    edi,eax
    0x1fc86a7: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc86ac: mov    rcx,QWORD PTR [rip+0x1b4f1dd]        # 3b17890 <GameCore::PSEUDOYIELD_GPP_ARTIST-0xe8e60>
    0x1fc86b3: mov    DWORD PTR [rcx],eax
    0x1fc86b5: lea    rdi,[rip+0xe31b38]        # 2dfa1f4 <_fini+0x220>
    0x1fc86bc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc86c1: mov    edi,eax
    0x1fc86c3: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc86c8: mov    rcx,QWORD PTR [rip+0x1b46f81]        # 3b0f650 <GameCore::PSEUDOYIELD_GPP_MUSICIAN-0xf10a4>
    0x1fc86cf: mov    DWORD PTR [rcx],eax
    0x1fc86d1: lea    rdi,[rip+0xe31b35]        # 2dfa20d <_fini+0x239>
    0x1fc86d8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc86dd: mov    edi,eax
    0x1fc86df: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc86e4: mov    rcx,QWORD PTR [rip+0x1b57f0d]        # 3b205f8 <GameCore::PSEUDOYIELD_HAPPINESS-0xe0100>
    0x1fc86eb: mov    DWORD PTR [rcx],eax
    0x1fc86ed: lea    rdi,[rip+0xe31b2f]        # 2dfa223 <_fini+0x24f>
    0x1fc86f4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc86f9: mov    edi,eax
    0x1fc86fb: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8700: mov    rcx,QWORD PTR [rip+0x1b40a31]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x1fc8707: mov    DWORD PTR [rcx],eax
    0x1fc8709: lea    rdi,[rip+0xe31b29]        # 2dfa239 <_fini+0x265>
    0x1fc8710: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8715: mov    edi,eax
    0x1fc8717: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc871c: mov    rcx,QWORD PTR [rip+0x1b3da8d]        # 3b061b0 <GameCore::PSEUDOYIELD_IMPROVEMENT-0xfa550>
    0x1fc8723: mov    DWORD PTR [rcx],eax
    0x1fc8725: lea    rdi,[rip+0xe31b25]        # 2dfa251 <_fini+0x27d>
    0x1fc872c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8731: mov    edi,eax
    0x1fc8733: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8738: mov    rcx,QWORD PTR [rip+0x1b4ed01]        # 3b17440 <GameCore::PSEUDOYIELD_ENVIRONMENT-0xe92c4>
    0x1fc873f: mov    DWORD PTR [rcx],eax
    0x1fc8741: lea    rdi,[rip+0xe31b21]        # 2dfa269 <_fini+0x295>
    0x1fc8748: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc874d: mov    edi,eax
    0x1fc874f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8754: mov    rcx,QWORD PTR [rip+0x1b518f5]        # 3b1a050 <GameCore::PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE-0xe66b8>
    0x1fc875b: mov    DWORD PTR [rcx],eax
    0x1fc875d: lea    rdi,[rip+0xe31b2a]        # 2dfa28e <_fini+0x2ba>
    0x1fc8764: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8769: mov    edi,eax
    0x1fc876b: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8770: mov    rcx,QWORD PTR [rip+0x1b49509]        # 3b11c80 <GameCore::PSEUDOYIELD_UNIT_ARCHAEOLOGIST-0xeea8c>
    0x1fc8777: mov    DWORD PTR [rcx],eax
    0x1fc8779: lea    rdi,[rip+0xe31b2d]        # 2dfa2ad <_fini+0x2d9>
    0x1fc8780: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8785: mov    edi,eax
    0x1fc8787: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc878c: mov    rcx,QWORD PTR [rip+0x1b40335]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x1fc8793: mov    DWORD PTR [rcx],eax
    0x1fc8795: lea    rdi,[rip+0xe31b29]        # 2dfa2c5 <_fini+0x2f1>
    0x1fc879c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc87a1: mov    edi,eax
    0x1fc87a3: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc87a8: mov    rcx,QWORD PTR [rip+0x1b57ab1]        # 3b20260 <GameCore::PSEUDOYIELD_UNIT_NAVAL_COMBAT-0xe04b4>
    0x1fc87af: mov    DWORD PTR [rcx],eax
    0x1fc87b1: lea    rdi,[rip+0xe31b2b]        # 2dfa2e3 <_fini+0x30f>
    0x1fc87b8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc87bd: mov    edi,eax
    0x1fc87bf: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc87c4: mov    rcx,QWORD PTR [rip+0x1b3e545]        # 3b06d10 <GameCore::PSEUDOYIELD_UNIT_AIR_COMBAT-0xf9a08>
    0x1fc87cb: mov    DWORD PTR [rcx],eax
    0x1fc87cd: lea    rdi,[rip+0xe31b2b]        # 2dfa2ff <_fini+0x32b>
    0x1fc87d4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc87d9: mov    edi,eax
    0x1fc87db: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc87e0: mov    rcx,QWORD PTR [rip+0x1b49969]        # 3b12150 <GameCore::PSEUDOYIELD_UNIT_EXPLORER-0xee5cc>
    0x1fc87e7: mov    DWORD PTR [rcx],eax
    0x1fc87e9: lea    rdi,[rip+0xe31b29]        # 2dfa319 <_fini+0x345>
    0x1fc87f0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc87f5: mov    edi,eax
    0x1fc87f7: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc87fc: mov    rcx,QWORD PTR [rip+0x1b5944d]        # 3b21c50 <GameCore::PSEUDOYIELD_UNIT_SETTLER-0xdead0>
    0x1fc8803: mov    DWORD PTR [rcx],eax
    0x1fc8805: lea    rdi,[rip+0xe31b26]        # 2dfa332 <_fini+0x35e>
    0x1fc880c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8811: mov    edi,eax
    0x1fc8813: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8818: mov    rcx,QWORD PTR [rip+0x1b516f1]        # 3b19f10 <GameCore::PSEUDOYIELD_UNIT_RELIGIOUS-0xe6814>
    0x1fc881f: mov    DWORD PTR [rcx],eax
    0x1fc8821: lea    rdi,[rip+0xe31b25]        # 2dfa34d <_fini+0x379>
    0x1fc8828: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc882d: mov    edi,eax
    0x1fc882f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8834: mov    rcx,QWORD PTR [rip+0x1b44575]        # 3b0cdb0 <GameCore::PSEUDOYIELD_UNIT_TRADE-0xf3978>
    0x1fc883b: mov    DWORD PTR [rcx],eax
    0x1fc883d: lea    rdi,[rip+0xe31b20]        # 2dfa364 <_fini+0x390>
    0x1fc8844: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8849: mov    edi,eax
    0x1fc884b: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8850: mov    rcx,QWORD PTR [rip+0x1b432c1]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x1fc8857: mov    DWORD PTR [rcx],eax
    0x1fc8859: lea    rdi,[rip+0xe31b19]        # 2dfa379 <_fini+0x3a5>
    0x1fc8860: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8865: mov    edi,eax
    0x1fc8867: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc886c: mov    rcx,QWORD PTR [rip+0x1b54a2d]        # 3b1d2a0 <GameCore::PSEUDOYIELD_DISTRICT-0xe3490>
    0x1fc8873: mov    DWORD PTR [rcx],eax
    0x1fc8875: lea    rdi,[rip+0xe31b12]        # 2dfa38e <_fini+0x3ba>
    0x1fc887c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8881: mov    edi,eax
    0x1fc8883: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8888: mov    rcx,QWORD PTR [rip+0x1b4e6f9]        # 3b16f88 <GameCore::PSEUDOYIELD_WONDER-0xe97ac>
    0x1fc888f: mov    DWORD PTR [rcx],eax
    0x1fc8891: lea    rdi,[rip+0xe31b09]        # 2dfa3a1 <_fini+0x3cd>
    0x1fc8898: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc889d: mov    edi,eax
    0x1fc889f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc88a4: mov    rcx,QWORD PTR [rip+0x1b5116d]        # 3b19a18 <GameCore::PSEUDOYIELD_GREATWORK_SCULPTURE-0xe6d20>
    0x1fc88ab: mov    DWORD PTR [rcx],eax
    0x1fc88ad: lea    rdi,[rip+0xe31b0d]        # 2dfa3c1 <_fini+0x3ed>
    0x1fc88b4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc88b9: mov    edi,eax
    0x1fc88bb: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc88c0: mov    rcx,QWORD PTR [rip+0x1b537e1]        # 3b1c0a8 <GameCore::PSEUDOYIELD_GREATWORK_PORTRAIT-0xe4694>
    0x1fc88c7: mov    DWORD PTR [rcx],eax
    0x1fc88c9: lea    rdi,[rip+0xe31b10]        # 2dfa3e0 <_fini+0x40c>
    0x1fc88d0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc88d5: mov    edi,eax
    0x1fc88d7: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc88dc: mov    rcx,QWORD PTR [rip+0x1b4d8c5]        # 3b161a8 <GameCore::PSEUDOYIELD_GREATWORK_LANDSCAPE-0xea598>
    0x1fc88e3: mov    DWORD PTR [rcx],eax
    0x1fc88e5: lea    rdi,[rip+0xe31b14]        # 2dfa400 <_fini+0x42c>
    0x1fc88ec: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc88f1: mov    edi,eax
    0x1fc88f3: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc88f8: mov    rcx,QWORD PTR [rip+0x1b3d4b9]        # 3b05db8 <GameCore::PSEUDOYIELD_GREATWORK_RELIGIOUS-0xfa98c>
    0x1fc88ff: mov    DWORD PTR [rcx],eax
    0x1fc8901: lea    rdi,[rip+0xe31b18]        # 2dfa420 <_fini+0x44c>
    0x1fc8908: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc890d: mov    edi,eax
    0x1fc890f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8914: mov    rcx,QWORD PTR [rip+0x1b54855]        # 3b1d170 <GameCore::PSEUDOYIELD_GREATWORK_ARTIFACT-0xe35d8>
    0x1fc891b: mov    DWORD PTR [rcx],eax
    0x1fc891d: lea    rdi,[rip+0xe31b1b]        # 2dfa43f <_fini+0x46b>
    0x1fc8924: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8929: mov    edi,eax
    0x1fc892b: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8930: mov    rcx,QWORD PTR [rip+0x1b58951]        # 3b21288 <GameCore::PSEUDOYIELD_GREATWORK_WRITING-0xdf4c4>
    0x1fc8937: mov    DWORD PTR [rcx],eax
    0x1fc8939: lea    rdi,[rip+0xe31b1d]        # 2dfa45d <_fini+0x489>
    0x1fc8940: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8945: mov    edi,eax
    0x1fc8947: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc894c: mov    rcx,QWORD PTR [rip+0x1b50315]        # 3b18c68 <GameCore::PSEUDOYIELD_GREATWORK_MUSIC-0xe7ae8>
    0x1fc8953: mov    DWORD PTR [rcx],eax
    0x1fc8955: lea    rdi,[rip+0xe31b1d]        # 2dfa479 <_fini+0x4a5>
    0x1fc895c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8961: mov    edi,eax
    0x1fc8963: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8968: mov    rcx,QWORD PTR [rip+0x1b44a81]        # 3b0d3f0 <GameCore::PSEUDOYIELD_GREATWORK_RELIC-0xf3364>
    0x1fc896f: mov    DWORD PTR [rcx],eax
    0x1fc8971: lea    rdi,[rip+0xe31b1d]        # 2dfa495 <_fini+0x4c1>
    0x1fc8978: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc897d: mov    edi,eax
    0x1fc897f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8984: mov    rcx,QWORD PTR [rip+0x1b59315]        # 3b21ca0 <GameCore::PSEUDOYIELD_DIPLOMATIC_BONUS-0xdeab8>
    0x1fc898b: mov    DWORD PTR [rcx],eax
    0x1fc898d: lea    rdi,[rip+0xe31b1e]        # 2dfa4b2 <_fini+0x4de>
    0x1fc8994: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8999: mov    edi,eax
    0x1fc899b: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc89a0: mov    rcx,QWORD PTR [rip+0x1b4d5a9]        # 3b15f50 <GameCore::PSEUDOYIELD_NUCLEAR_WEAPON-0xea80c>
    0x1fc89a7: mov    DWORD PTR [rcx],eax
    0x1fc89a9: lea    rdi,[rip+0xe31b1d]        # 2dfa4cd <_fini+0x4f9>
    0x1fc89b0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc89b5: mov    edi,eax
    0x1fc89b7: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc89bc: mov    rcx,QWORD PTR [rip+0x1b4f9e5]        # 3b183a8 <GameCore::PSEUDOYIELD_RESOURCE_LUXURY-0xe83b8>
    0x1fc89c3: mov    DWORD PTR [rcx],eax
    0x1fc89c5: lea    rdi,[rip+0xe31b1d]        # 2dfa4e9 <_fini+0x515>
    0x1fc89cc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc89d1: mov    edi,eax
    0x1fc89d3: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc89d8: mov    rcx,QWORD PTR [rip+0x1b411e9]        # 3b09bc8 <GameCore::PSEUDOYIELD_CIVIC-0xf6b9c>
    0x1fc89df: mov    DWORD PTR [rcx],eax
    0x1fc89e1: lea    rdi,[rip+0xe31b13]        # 2dfa4fb <_fini+0x527>
    0x1fc89e8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc89ed: mov    edi,eax
    0x1fc89ef: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc89f4: mov    rcx,QWORD PTR [rip+0x1b4e5e5]        # 3b16fe0 <GameCore::PSEUDOYIELD_SPACE_RACE-0xe9788>
    0x1fc89fb: mov    DWORD PTR [rcx],eax
    0x1fc89fd: lea    rdi,[rip+0xe31b0e]        # 2dfa512 <_fini+0x53e>
    0x1fc8a04: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8a09: mov    edi,eax
    0x1fc8a0b: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8a10: mov    rcx,QWORD PTR [rip+0x1b49a79]        # 3b12490 <GameCore::PSEUDOYIELD_STANDING_ARMY_NUMBER-0xee2dc>
    0x1fc8a17: mov    DWORD PTR [rcx],eax
    0x1fc8a19: lea    rdi,[rip+0xe31b13]        # 2dfa533 <_fini+0x55f>
    0x1fc8a20: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8a25: mov    edi,eax
    0x1fc8a27: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8a2c: mov    rcx,QWORD PTR [rip+0x1b49a7d]        # 3b124b0 <GameCore::PSEUDOYIELD_STANDING_ARMY_VALUE-0xee2c0>
    0x1fc8a33: mov    DWORD PTR [rcx],eax
    0x1fc8a35: lea    rdi,[rip+0xe31b17]        # 2dfa553 <_fini+0x57f>
    0x1fc8a3c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8a41: mov    edi,eax
    0x1fc8a43: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8a48: mov    rcx,QWORD PTR [rip+0x1b534e1]        # 3b1bf30 <GameCore::PSEUDOYIELD_TECHNOLOGY-0xe4844>
    0x1fc8a4f: mov    DWORD PTR [rcx],eax
    0x1fc8a51: lea    rdi,[rip+0xe31b12]        # 2dfa56a <_fini+0x596>
    0x1fc8a58: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8a5d: mov    edi,eax
    0x1fc8a5f: call   1f65060 <GameCore::Types::GetIndex(GameCore::PseudoYieldTypes)@plt>
    0x1fc8a64: mov    rcx,QWORD PTR [rip+0x1b54cfd]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x1fc8a6b: mov    DWORD PTR [rcx],eax
    0x1fc8a6d: lea    rdi,[rip+0xe31b0a]        # 2dfa57e <_fini+0x5aa>
    0x1fc8a74: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8a79: mov    edi,eax
    0x1fc8a7b: call   1ee7a10 <GameCore::Types::GetIndex(GameCore::UnitTypes)@plt>
    0x1fc8a80: mov    rcx,QWORD PTR [rip+0x1b4bec9]        # 3b14950 <GameCore::UNIT_BUILDER-0xebe2c>
    0x1fc8a87: mov    DWORD PTR [rcx],eax
    0x1fc8a89: lea    rdi,[rip+0xe31afb]        # 2dfa58b <_fini+0x5b7>
    0x1fc8a90: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8a95: mov    edi,eax
    0x1fc8a97: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8a9c: mov    rcx,QWORD PTR [rip+0x1b54195]        # 3b1cc38 <GameCore::AI::AI_EVENT_GAIN_TECH-0xe3b48>
    0x1fc8aa3: mov    DWORD PTR [rcx],eax
    0x1fc8aa5: lea    rdi,[rip+0xe31af2]        # 2dfa59e <_fini+0x5ca>
    0x1fc8aac: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ab1: mov    edi,eax
    0x1fc8ab3: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8ab8: mov    rcx,QWORD PTR [rip+0x1b4b699]        # 3b14158 <GameCore::AI::AI_EVENT_GAIN_CIVIC-0xec62c>
    0x1fc8abf: mov    DWORD PTR [rcx],eax
    0x1fc8ac1: lea    rdi,[rip+0xe31aea]        # 2dfa5b2 <_fini+0x5de>
    0x1fc8ac8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8acd: mov    edi,eax
    0x1fc8acf: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8ad4: mov    rcx,QWORD PTR [rip+0x1b58c45]        # 3b21720 <GameCore::AI::AI_EVENT_UNIT_CAPTURED-0xdf068>
    0x1fc8adb: mov    DWORD PTR [rcx],eax
    0x1fc8add: lea    rdi,[rip+0xe31ae5]        # 2dfa5c9 <_fini+0x5f5>
    0x1fc8ae4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ae9: mov    edi,eax
    0x1fc8aeb: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8af0: mov    rcx,QWORD PTR [rip+0x1b51b49]        # 3b1a640 <GameCore::AI::AI_EVENT_DESIRE_SETTLE-0xe614c>
    0x1fc8af7: mov    DWORD PTR [rcx],eax
    0x1fc8af9: lea    rdi,[rip+0xe31ae0]        # 2dfa5e0 <_fini+0x60c>
    0x1fc8b00: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8b05: mov    edi,eax
    0x1fc8b07: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8b0c: mov    rcx,QWORD PTR [rip+0x1b576c5]        # 3b201d8 <GameCore::AI::AI_EVENT_MANAGE_GREAT_PERSON-0xe05b8>
    0x1fc8b13: mov    DWORD PTR [rcx],eax
    0x1fc8b15: lea    rdi,[rip+0xe31ae1]        # 2dfa5fd <_fini+0x629>
    0x1fc8b1c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8b21: mov    edi,eax
    0x1fc8b23: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8b28: mov    rcx,QWORD PTR [rip+0x1b4b7b9]        # 3b142e8 <GameCore::AI::AI_EVENT_MANAGE_SPY-0xec4ac>
    0x1fc8b2f: mov    DWORD PTR [rcx],eax
    0x1fc8b31: lea    rdi,[rip+0xe31ad9]        # 2dfa611 <_fini+0x63d>
    0x1fc8b38: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8b3d: mov    edi,eax
    0x1fc8b3f: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8b44: mov    rcx,QWORD PTR [rip+0x1b4748d]        # 3b0ffd8 <GameCore::AI::AI_EVENT_MANAGE_ARCHAEOLOGIST-0xf07c0>
    0x1fc8b4b: mov    DWORD PTR [rcx],eax
    0x1fc8b4d: lea    rdi,[rip+0xe31adb]        # 2dfa62f <_fini+0x65b>
    0x1fc8b54: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8b59: mov    edi,eax
    0x1fc8b5b: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8b60: mov    rcx,QWORD PTR [rip+0x1b49a69]        # 3b125d0 <GameCore::AI::AI_EVENT_NEEDS_RAILROAD-0xee1cc>
    0x1fc8b67: mov    DWORD PTR [rcx],eax
    0x1fc8b69: lea    rdi,[rip+0xe31ad7]        # 2dfa647 <_fini+0x673>
    0x1fc8b70: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8b75: mov    edi,eax
    0x1fc8b77: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8b7c: mov    rcx,QWORD PTR [rip+0x1b46b7d]        # 3b0f700 <GameCore::AI::AI_EVENT_RELIGIOUS_CITY_CONVERTED-0xf10a0>
    0x1fc8b83: mov    DWORD PTR [rcx],eax
    0x1fc8b85: lea    rdi,[rip+0xe31add]        # 2dfa669 <_fini+0x695>
    0x1fc8b8c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8b91: mov    edi,eax
    0x1fc8b93: call   1ec2cb0 <GameCore::Types::GetIndex(GameCore::AI::AiEvent)@plt>
    0x1fc8b98: mov    rcx,QWORD PTR [rip+0x1b562e9]        # 3b1ee88 <GameCore::AI::AI_EVENT_FOUNDED_RELIGION-0xe191c>
    0x1fc8b9f: mov    DWORD PTR [rcx],eax
    0x1fc8ba1: lea    rdi,[rip+0xe31adb]        # 2dfa683 <_fini+0x6af>
    0x1fc8ba8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8bad: mov    edi,eax
    0x1fc8baf: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8bb4: mov    rcx,QWORD PTR [rip+0x1b50f1d]        # 3b19ad8 <GameCore::AI::NEAREST_ENEMY_CITY-0xe6cd0>
    0x1fc8bbb: mov    DWORD PTR [rcx],eax
    0x1fc8bbd: lea    rdi,[rip+0xe31ad2]        # 2dfa696 <_fini+0x6c2>
    0x1fc8bc4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8bc9: mov    edi,eax
    0x1fc8bcb: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8bd0: mov    rcx,QWORD PTR [rip+0x1b57e59]        # 3b20a30 <GameCore::AI::NEAREST_FRIENDLY_CITY-0xdfd7c>
    0x1fc8bd7: mov    DWORD PTR [rcx],eax
    0x1fc8bd9: lea    rdi,[rip+0xe31acc]        # 2dfa6ac <_fini+0x6d8>
    0x1fc8be0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8be5: mov    edi,eax
    0x1fc8be7: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8bec: mov    rcx,QWORD PTR [rip+0x1b4a93d]        # 3b13530 <GameCore::AI::NEW_RESOURCES-0xed280>
    0x1fc8bf3: mov    DWORD PTR [rcx],eax
    0x1fc8bf5: lea    rdi,[rip+0xe31abe]        # 2dfa6ba <_fini+0x6e6>
    0x1fc8bfc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8c01: mov    edi,eax
    0x1fc8c03: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8c08: mov    rcx,QWORD PTR [rip+0x1b47e19]        # 3b10a28 <GameCore::AI::YIELD_INNER-0xefd8c>
    0x1fc8c0f: mov    DWORD PTR [rcx],eax
    0x1fc8c11: lea    rdi,[rip+0xe31ab3]        # 2dfa6cb <_fini+0x6f7>
    0x1fc8c18: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8c1d: mov    edi,eax
    0x1fc8c1f: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8c24: mov    rcx,QWORD PTR [rip+0x1b46715]        # 3b0f340 <GameCore::AI::YIELD_TOTAL-0xf1478>
    0x1fc8c2b: mov    DWORD PTR [rcx],eax
    0x1fc8c2d: lea    rdi,[rip+0xe31aa3]        # 2dfa6d7 <_fini+0x703>
    0x1fc8c34: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8c39: mov    edi,eax
    0x1fc8c3b: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8c40: mov    rcx,QWORD PTR [rip+0x1b3fdf9]        # 3b08a40 <GameCore::AI::COAST-0xf7d7c>
    0x1fc8c47: mov    DWORD PTR [rcx],eax
    0x1fc8c49: lea    rdi,[rip+0xe31a8f]        # 2dfa6df <_fini+0x70b>
    0x1fc8c50: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8c55: mov    edi,eax
    0x1fc8c57: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8c5c: mov    rcx,QWORD PTR [rip+0x1b4882d]        # 3b11490 <GameCore::AI::FRESH_WATER-0xef330>
    0x1fc8c63: mov    DWORD PTR [rcx],eax
    0x1fc8c65: lea    rdi,[rip+0xe31a7f]        # 2dfa6eb <_fini+0x717>
    0x1fc8c6c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8c71: mov    edi,eax
    0x1fc8c73: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8c78: mov    rcx,QWORD PTR [rip+0x1b4cac9]        # 3b15748 <GameCore::AI::SPECIFIC_RESOURCE-0xeb07c>
    0x1fc8c7f: mov    DWORD PTR [rcx],eax
    0x1fc8c81: lea    rdi,[rip+0xe31a75]        # 2dfa6fd <_fini+0x729>
    0x1fc8c88: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8c8d: mov    edi,eax
    0x1fc8c8f: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8c94: mov    rcx,QWORD PTR [rip+0x1b56f75]        # 3b1fc10 <GameCore::AI::SPECIFIC_FEATURE-0xe0bb8>
    0x1fc8c9b: mov    DWORD PTR [rcx],eax
    0x1fc8c9d: lea    rdi,[rip+0xe31a6a]        # 2dfa70e <_fini+0x73a>
    0x1fc8ca4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ca9: mov    edi,eax
    0x1fc8cab: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8cb0: mov    rcx,QWORD PTR [rip+0x1b4d731]        # 3b163e8 <GameCore::AI::RESOURCE_CLASS-0xea3e4>
    0x1fc8cb7: mov    DWORD PTR [rcx],eax
    0x1fc8cb9: lea    rdi,[rip+0xe31a5d]        # 2dfa71d <_fini+0x749>
    0x1fc8cc0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8cc5: mov    edi,eax
    0x1fc8cc7: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8ccc: mov    rcx,QWORD PTR [rip+0x1b4b98d]        # 3b14660 <GameCore::AI::FOREIGN_CONTINENT-0xec170>
    0x1fc8cd3: mov    DWORD PTR [rcx],eax
    0x1fc8cd5: lea    rdi,[rip+0xe31a53]        # 2dfa72f <_fini+0x75b>
    0x1fc8cdc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ce1: mov    edi,eax
    0x1fc8ce3: call   1e7d240 <GameCore::Types::GetIndex(GameCore::AI::CitySiteConditions)@plt>
    0x1fc8ce8: mov    rcx,QWORD PTR [rip+0x1b41541]        # 3b0a230 <GameCore::AI::CULTURAL_PRESSURE-0xf65a4>
    0x1fc8cef: mov    DWORD PTR [rcx],eax
    0x1fc8cf1: lea    rdi,[rip+0xe31a49]        # 2dfa741 <_fini+0x76d>
    0x1fc8cf8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8cfd: mov    edi,eax
    0x1fc8cff: call   1e018a0 <GameCore::Types::GetIndex(GameCore::AI::CitySettlementPreferences)@plt>
    0x1fc8d04: mov    rcx,QWORD PTR [rip+0x1b528d5]        # 3b1b5e0 <GameCore::AI::SETTLEMENT_MIN_VALUE_NEEDED-0xe51f8>
    0x1fc8d0b: mov    DWORD PTR [rcx],eax
    0x1fc8d0d: lea    rdi,[rip+0xe31a49]        # 2dfa75d <_fini+0x789>
    0x1fc8d14: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8d19: mov    edi,eax
    0x1fc8d1b: call   1e018a0 <GameCore::Types::GetIndex(GameCore::AI::CitySettlementPreferences)@plt>
    0x1fc8d20: mov    rcx,QWORD PTR [rip+0x1b43879]        # 3b0c5a0 <GameCore::AI::SETTLEMENT_ADDITIONAL_VALUE_PER_CITY-0xf423c>
    0x1fc8d27: mov    DWORD PTR [rcx],eax
    0x1fc8d29: lea    rdi,[rip+0xe31a52]        # 2dfa782 <_fini+0x7ae>
    0x1fc8d30: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8d35: mov    edi,eax
    0x1fc8d37: call   1e018a0 <GameCore::Types::GetIndex(GameCore::AI::CitySettlementPreferences)@plt>
    0x1fc8d3c: mov    rcx,QWORD PTR [rip+0x1b439b5]        # 3b0c6f8 <GameCore::AI::SETTLEMENT_DECAY_TURNS-0xf40e8>
    0x1fc8d43: mov    DWORD PTR [rcx],eax
    0x1fc8d45: lea    rdi,[rip+0xe31a4d]        # 2dfa799 <_fini+0x7c5>
    0x1fc8d4c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8d51: mov    edi,eax
    0x1fc8d53: call   1e018a0 <GameCore::Types::GetIndex(GameCore::AI::CitySettlementPreferences)@plt>
    0x1fc8d58: mov    rcx,QWORD PTR [rip+0x1b46659]        # 3b0f3b8 <GameCore::AI::SETTLEMENT_DECAY_AMOUNT-0xf142c>
    0x1fc8d5f: mov    DWORD PTR [rcx],eax
    0x1fc8d61: lea    rdi,[rip+0xe31a49]        # 2dfa7b1 <_fini+0x7dd>
    0x1fc8d68: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8d6d: mov    edi,eax
    0x1fc8d6f: call   1e018a0 <GameCore::Types::GetIndex(GameCore::AI::CitySettlementPreferences)@plt>
    0x1fc8d74: mov    rcx,QWORD PTR [rip+0x1b55f45]        # 3b1ecc0 <GameCore::AI::SETTLEMENT_CITY_MINIMUM_VALUE-0xe1b28>
    0x1fc8d7b: mov    DWORD PTR [rcx],eax
    0x1fc8d7d: lea    rdi,[rip+0xe31a4b]        # 2dfa7cf <_fini+0x7fb>
    0x1fc8d84: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8d89: mov    edi,eax
    0x1fc8d8b: call   1e018a0 <GameCore::Types::GetIndex(GameCore::AI::CitySettlementPreferences)@plt>
    0x1fc8d90: mov    rcx,QWORD PTR [rip+0x1b52d29]        # 3b1bac0 <GameCore::AI::SETTLEMENT_CITY_VALUE_MULTIPLIER-0xe4d2c>
    0x1fc8d97: mov    DWORD PTR [rcx],eax
    0x1fc8d99: lea    rdi,[rip+0xe31a50]        # 2dfa7f0 <_fini+0x81c>
    0x1fc8da0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8da5: mov    edi,eax
    0x1fc8da7: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8dac: mov    rcx,QWORD PTR [rip+0x1b449d5]        # 3b0d788 <GameCore::AI::MOVE_FIRST_TURN_SETTLER-0xf3068>
    0x1fc8db3: mov    DWORD PTR [rcx],eax
    0x1fc8db5: lea    rdi,[rip+0xe31a47]        # 2dfa803 <_fini+0x82f>
    0x1fc8dbc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8dc1: mov    edi,eax
    0x1fc8dc3: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8dc8: mov    rcx,QWORD PTR [rip+0x1b4fb01]        # 3b188d0 <GameCore::AI::MOVE_TO_SAFETY-0xe7f24>
    0x1fc8dcf: mov    DWORD PTR [rcx],eax
    0x1fc8dd1: lea    rdi,[rip+0xe31a3a]        # 2dfa812 <_fini+0x83e>
    0x1fc8dd8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ddd: mov    edi,eax
    0x1fc8ddf: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8de4: mov    rcx,QWORD PTR [rip+0x1b5052d]        # 3b19318 <GameCore::AI::MOVE_EXPLORE-0xe74e0>
    0x1fc8deb: mov    DWORD PTR [rcx],eax
    0x1fc8ded: lea    rdi,[rip+0xe616e9]        # 2e2a4dd <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2bd>
    0x1fc8df4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8df9: mov    edi,eax
    0x1fc8dfb: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8e00: mov    rcx,QWORD PTR [rip+0x1b4d299]        # 3b160a0 <GameCore::AI::MOVE_END_TURN-0xea75c>
    0x1fc8e07: mov    DWORD PTR [rcx],eax
    0x1fc8e09: lea    rdi,[rip+0xe31a0f]        # 2dfa81f <_fini+0x84b>
    0x1fc8e10: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8e15: mov    edi,eax
    0x1fc8e17: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8e1c: mov    rcx,QWORD PTR [rip+0x1b54d15]        # 3b1db38 <GameCore::AI::MOVE_ATTACK_HIGH_PRIORITY-0xe2cc8>
    0x1fc8e23: mov    DWORD PTR [rcx],eax
    0x1fc8e25: lea    rdi,[rip+0xe31a08]        # 2dfa834 <_fini+0x860>
    0x1fc8e2c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8e31: mov    edi,eax
    0x1fc8e33: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8e38: mov    rcx,QWORD PTR [rip+0x1b4a269]        # 3b130a8 <GameCore::AI::MOVE_ATTACK_MEDIUM_PRIORITY-0xed75c>
    0x1fc8e3f: mov    DWORD PTR [rcx],eax
    0x1fc8e41: lea    rdi,[rip+0xe31a03]        # 2dfa84b <_fini+0x877>
    0x1fc8e48: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8e4d: mov    edi,eax
    0x1fc8e4f: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8e54: mov    rcx,QWORD PTR [rip+0x1b4cbe5]        # 3b15a40 <GameCore::AI::MOVE_ATTACK_LOW_PRIORITY-0xeadc8>
    0x1fc8e5b: mov    DWORD PTR [rcx],eax
    0x1fc8e5d: lea    rdi,[rip+0xe319fb]        # 2dfa85f <_fini+0x88b>
    0x1fc8e64: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8e69: mov    edi,eax
    0x1fc8e6b: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8e70: mov    rcx,QWORD PTR [rip+0x1b57129]        # 3b1ffa0 <GameCore::AI::MOVE_ATTACK_CIVILIANS-0xe086c>
    0x1fc8e77: mov    DWORD PTR [rcx],eax
    0x1fc8e79: lea    rdi,[rip+0xe319f0]        # 2dfa870 <_fini+0x89c>
    0x1fc8e80: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8e85: mov    edi,eax
    0x1fc8e87: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8e8c: mov    rcx,QWORD PTR [rip+0x1b4c375]        # 3b15208 <GameCore::AI::MOVE_ATTACK_ENEMY_DISTRICT-0xeb608>
    0x1fc8e93: mov    DWORD PTR [rcx],eax
    0x1fc8e95: lea    rdi,[rip+0xe319e4]        # 2dfa880 <_fini+0x8ac>
    0x1fc8e9c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ea1: mov    edi,eax
    0x1fc8ea3: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8ea8: mov    rcx,QWORD PTR [rip+0x1b47269]        # 3b10118 <GameCore::AI::MOVE_ATTACK_LEADER_FORMATION-0xf06fc>
    0x1fc8eaf: mov    DWORD PTR [rcx],eax
    0x1fc8eb1: lea    rdi,[rip+0xe319d9]        # 2dfa891 <_fini+0x8bd>
    0x1fc8eb8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ebd: mov    edi,eax
    0x1fc8ebf: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8ec4: mov    rcx,QWORD PTR [rip+0x1b57995]        # 3b20860 <GameCore::AI::MOVE_ATTACK_SUPPORT_FORMATION-0xdffb8>
    0x1fc8ecb: mov    DWORD PTR [rcx],eax
    0x1fc8ecd: lea    rdi,[rip+0xe319cf]        # 2dfa8a3 <_fini+0x8cf>
    0x1fc8ed4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ed9: mov    edi,eax
    0x1fc8edb: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8ee0: mov    rcx,QWORD PTR [rip+0x1b3d9b1]        # 3b06898 <GameCore::AI::MOVE_BUILDER_OUTSIDE_RING-0xf9f84>
    0x1fc8ee7: mov    DWORD PTR [rcx],eax
    0x1fc8ee9: lea    rdi,[rip+0xe319c8]        # 2dfa8b8 <_fini+0x8e4>
    0x1fc8ef0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ef5: mov    edi,eax
    0x1fc8ef7: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8efc: mov    rcx,QWORD PTR [rip+0x1b4cd05]        # 3b15c08 <GameCore::AI::MOVE_DEFEND_CAMP-0xeac18>
    0x1fc8f03: mov    DWORD PTR [rcx],eax
    0x1fc8f05: lea    rdi,[rip+0xe319b9]        # 2dfa8c5 <_fini+0x8f1>
    0x1fc8f0c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8f11: mov    edi,eax
    0x1fc8f13: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8f18: mov    rcx,QWORD PTR [rip+0x1b49399]        # 3b122b8 <GameCore::AI::MOVE_ATTACK_CAMP-0xee56c>
    0x1fc8f1f: mov    DWORD PTR [rcx],eax
    0x1fc8f21: lea    rdi,[rip+0xe31a66]        # 2dfa98e <_fini+0x9ba>
    0x1fc8f28: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8f2d: mov    edi,eax
    0x1fc8f2f: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8f34: mov    rcx,QWORD PTR [rip+0x1b4ae8d]        # 3b13dc8 <GameCore::AI::MOVE_HEAL-0xeca60>
    0x1fc8f3b: mov    DWORD PTR [rcx],eax
    0x1fc8f3d: lea    rdi,[rip+0xe3198e]        # 2dfa8d2 <_fini+0x8fe>
    0x1fc8f44: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8f49: mov    edi,eax
    0x1fc8f4b: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8f50: mov    rcx,QWORD PTR [rip+0x1b552c1]        # 3b1e218 <GameCore::AI::MOVE_MAKE_MILITARY_FORMATION-0xe2614>
    0x1fc8f57: mov    DWORD PTR [rcx],eax
    0x1fc8f59: lea    rdi,[rip+0xe3198a]        # 2dfa8ea <_fini+0x916>
    0x1fc8f60: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8f65: mov    edi,eax
    0x1fc8f67: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8f6c: mov    rcx,QWORD PTR [rip+0x1b4f875]        # 3b187e8 <GameCore::AI::MOVE_CHASE_TARGET-0xe8048>
    0x1fc8f73: mov    DWORD PTR [rcx],eax
    0x1fc8f75: lea    rdi,[rip+0xe3197b]        # 2dfa8f7 <_fini+0x923>
    0x1fc8f7c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8f81: mov    edi,eax
    0x1fc8f83: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8f88: mov    rcx,QWORD PTR [rip+0x1b44d99]        # 3b0dd28 <GameCore::AI::MOVE_WANDER-0xf2b0c>
    0x1fc8f8f: mov    DWORD PTR [rcx],eax
    0x1fc8f91: lea    rdi,[rip+0xe31966]        # 2dfa8fe <_fini+0x92a>
    0x1fc8f98: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8f9d: mov    edi,eax
    0x1fc8f9f: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8fa4: mov    rcx,QWORD PTR [rip+0x1b51485]        # 3b1a430 <GameCore::AI::MOVE_PILLAGE_IMPROVEMENT-0xe6408>
    0x1fc8fab: mov    DWORD PTR [rcx],eax
    0x1fc8fad: lea    rdi,[rip+0xe3195e]        # 2dfa912 <_fini+0x93e>
    0x1fc8fb4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8fb9: mov    edi,eax
    0x1fc8fbb: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8fc0: mov    rcx,QWORD PTR [rip+0x1b3cf41]        # 3b05f08 <GameCore::AI::MOVE_PILLAGE_DISTRICT-0xfa934>
    0x1fc8fc7: mov    DWORD PTR [rcx],eax
    0x1fc8fc9: lea    rdi,[rip+0xe31953]        # 2dfa923 <_fini+0x94f>
    0x1fc8fd0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8fd5: mov    edi,eax
    0x1fc8fd7: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8fdc: mov    rcx,QWORD PTR [rip+0x1b420e5]        # 3b0b0c8 <GameCore::AI::MOVE_PLUNDER_TRADER-0xf5778>
    0x1fc8fe3: mov    DWORD PTR [rcx],eax
    0x1fc8fe5: lea    rdi,[rip+0xe31946]        # 2dfa932 <_fini+0x95e>
    0x1fc8fec: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc8ff1: mov    edi,eax
    0x1fc8ff3: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc8ff8: mov    rcx,QWORD PTR [rip+0x1b4e809]        # 3b17808 <GameCore::AI::MOVE_GATHER_GOODY_HUT-0xe903c>
    0x1fc8fff: mov    DWORD PTR [rcx],eax
    0x1fc9001: lea    rdi,[rip+0xe3193b]        # 2dfa943 <_fini+0x96f>
    0x1fc9008: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc900d: mov    edi,eax
    0x1fc900f: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc9014: mov    rcx,QWORD PTR [rip+0x1b44095]        # 3b0d0b0 <GameCore::AI::MOVE_GREAT_PERSON-0xf3798>
    0x1fc901b: mov    DWORD PTR [rcx],eax
    0x1fc901d: lea    rdi,[rip+0xfa1044]        # 2f6a068 <RecycledIDContainerVersion_Current+0x454>
    0x1fc9024: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9029: mov    edi,eax
    0x1fc902b: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc9030: mov    rcx,QWORD PTR [rip+0x1b497d9]        # 3b12810 <GameCore::AI::MOVE_PROMOTE_UNIT-0xee03c>
    0x1fc9037: mov    DWORD PTR [rcx],eax
    0x1fc9039: lea    rdi,[rip+0xe61591]        # 2e2a5d1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3b1>
    0x1fc9040: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9045: mov    edi,eax
    0x1fc9047: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc904c: mov    rcx,QWORD PTR [rip+0x1b3f3e5]        # 3b08438 <GameCore::AI::MOVE_ROCKBAND-0xf8418>
    0x1fc9053: mov    DWORD PTR [rcx],eax
    0x1fc9055: lea    rdi,[rip+0xe318f9]        # 2dfa955 <_fini+0x981>
    0x1fc905c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9061: mov    edi,eax
    0x1fc9063: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc9068: mov    rcx,QWORD PTR [rip+0x1b481f9]        # 3b11268 <GameCore::AI::MOVE_MISSIONARIES-0xef5ec>
    0x1fc906f: mov    DWORD PTR [rcx],eax
    0x1fc9071: lea    rdi,[rip+0xe318ed]        # 2dfa965 <_fini+0x991>
    0x1fc9078: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc907d: mov    edi,eax
    0x1fc907f: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc9084: mov    rcx,QWORD PTR [rip+0x1b4c4fd]        # 3b15588 <GameCore::AI::MOVE_WANDER_NEAR_CAMP-0xeb2d0>
    0x1fc908b: mov    DWORD PTR [rcx],eax
    0x1fc908d: lea    rdi,[rip+0xe318e2]        # 2dfa976 <_fini+0x9a2>
    0x1fc9094: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9099: mov    edi,eax
    0x1fc909b: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc90a0: mov    rcx,QWORD PTR [rip+0x1b41e01]        # 3b0aea8 <GameCore::AI::MOVE_RELIGIOUS_COMBAT-0xf59b4>
    0x1fc90a7: mov    DWORD PTR [rcx],eax
    0x1fc90a9: lea    rdi,[rip+0xe318d7]        # 2dfa987 <_fini+0x9b3>
    0x1fc90b0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc90b5: mov    edi,eax
    0x1fc90b7: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc90bc: mov    rcx,QWORD PTR [rip+0x1b4bacd]        # 3b14b90 <GameCore::AI::MOVE_RELIGIOUS_HEAL-0xebcd0>
    0x1fc90c3: mov    DWORD PTR [rcx],eax
    0x1fc90c5: lea    rdi,[rip+0xe318c7]        # 2dfa993 <_fini+0x9bf>
    0x1fc90cc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc90d1: mov    edi,eax
    0x1fc90d3: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc90d8: mov    rcx,QWORD PTR [rip+0x1b4adf1]        # 3b13ed0 <GameCore::AI::MOVE_WANDER_NEAR_CITY-0xec994>
    0x1fc90df: mov    DWORD PTR [rcx],eax
    0x1fc90e1: lea    rdi,[rip+0xe318bc]        # 2dfa9a4 <_fini+0x9d0>
    0x1fc90e8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc90ed: mov    edi,eax
    0x1fc90ef: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc90f4: mov    rcx,QWORD PTR [rip+0x1b4015d]        # 3b09258 <GameCore::AI::MOVE_COASTAL_RAID-0xf7610>
    0x1fc90fb: mov    DWORD PTR [rcx],eax
    0x1fc90fd: lea    rdi,[rip+0xe318ad]        # 2dfa9b1 <_fini+0x9dd>
    0x1fc9104: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9109: mov    edi,eax
    0x1fc910b: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc9110: mov    rcx,QWORD PTR [rip+0x1b54a61]        # 3b1db78 <GameCore::AI::MOVE_FOUND_NATIONAL_PARK-0xe2cf4>
    0x1fc9117: mov    DWORD PTR [rcx],eax
    0x1fc9119: lea    rdi,[rip+0xe3189c]        # 2dfa9bc <_fini+0x9e8>
    0x1fc9120: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9125: mov    edi,eax
    0x1fc9127: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc912c: mov    rcx,QWORD PTR [rip+0x1b51275]        # 3b1a3a8 <GameCore::AI::MOVE_AIR_DEPLOY-0xe64c8>
    0x1fc9133: mov    DWORD PTR [rcx],eax
    0x1fc9135: lea    rdi,[rip+0xf3b6cd]        # 2f04809 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x2c9>
    0x1fc913c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9141: mov    edi,eax
    0x1fc9143: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc9148: mov    rcx,QWORD PTR [rip+0x1b429a9]        # 3b0baf8 <GameCore::AI::MOVE_AIR_ASSAULT-0xf4d7c>
    0x1fc914f: mov    DWORD PTR [rcx],eax
    0x1fc9151: lea    rdi,[rip+0xe3186f]        # 2dfa9c7 <_fini+0x9f3>
    0x1fc9158: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc915d: mov    edi,eax
    0x1fc915f: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc9164: mov    rcx,QWORD PTR [rip+0x1b4a46d]        # 3b135d8 <GameCore::AI::MOVE_AIR_REBASE-0xed2a0>
    0x1fc916b: mov    DWORD PTR [rcx],eax
    0x1fc916d: lea    rdi,[rip+0xe3185e]        # 2dfa9d2 <_fini+0x9fe>
    0x1fc9174: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9179: mov    edi,eax
    0x1fc917b: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc9180: mov    rcx,QWORD PTR [rip+0x1b466e1]        # 3b0f868 <GameCore::AI::MOVE_BARBARIAN_RAMPAGE-0xf1014>
    0x1fc9187: mov    DWORD PTR [rcx],eax
    0x1fc9189: lea    rdi,[rip+0xe31854]        # 2dfa9e4 <_fini+0xa10>
    0x1fc9190: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9195: mov    edi,eax
    0x1fc9197: call   1e2ab00 <GameCore::Types::GetIndex(GameCore::AI::MoveType)@plt>
    0x1fc919c: mov    rcx,QWORD PTR [rip+0x1b4f68d]        # 3b18830 <GameCore::AI::MOVE_ZOMBIE_HORDE-0xe8050>
    0x1fc91a3: mov    DWORD PTR [rcx],eax
    0x1fc91a5: lea    rdi,[rip+0xe3184c]        # 2dfa9f8 <_fini+0xa24>
    0x1fc91ac: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc91b1: mov    edi,eax
    0x1fc91b3: call   1f421e0 <GameCore::Types::GetIndex(GameCore::AI::AiScoutUseType)@plt>
    0x1fc91b8: mov    rcx,QWORD PTR [rip+0x1b3ee31]        # 3b07ff0 <GameCore::AI::DEFAULT_LAND_SCOUTS-0xf8894>
    0x1fc91bf: mov    DWORD PTR [rcx],eax
    0x1fc91c1: lea    rdi,[rip+0xe31844]        # 2dfaa0c <_fini+0xa38>
    0x1fc91c8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc91cd: mov    edi,eax
    0x1fc91cf: call   1f421e0 <GameCore::Types::GetIndex(GameCore::AI::AiScoutUseType)@plt>
    0x1fc91d4: mov    rcx,QWORD PTR [rip+0x1b54355]        # 3b1d530 <GameCore::AI::DEFAULT_NAVAL_SCOUTS-0xe3358>
    0x1fc91db: mov    DWORD PTR [rcx],eax
    0x1fc91dd: lea    rdi,[rip+0xe3183d]        # 2dfaa21 <_fini+0xa4d>
    0x1fc91e4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc91e9: mov    edi,eax
    0x1fc91eb: call   1f421e0 <GameCore::Types::GetIndex(GameCore::AI::AiScoutUseType)@plt>
    0x1fc91f0: mov    rcx,QWORD PTR [rip+0x1b4f5a1]        # 3b18798 <GameCore::AI::LAND_SCOUTS_PER_PRIMARY_REGION-0xe80f4>
    0x1fc91f7: mov    DWORD PTR [rcx],eax
    0x1fc91f9: lea    rdi,[rip+0xe31840]        # 2dfaa40 <_fini+0xa6c>
    0x1fc9200: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9205: mov    edi,eax
    0x1fc9207: call   1f421e0 <GameCore::Types::GetIndex(GameCore::AI::AiScoutUseType)@plt>
    0x1fc920c: mov    rcx,QWORD PTR [rip+0x1b45735]        # 3b0e948 <GameCore::AI::LAND_SCOUTS_PER_SECONDARY_REGION-0xf1f48>
    0x1fc9213: mov    DWORD PTR [rcx],eax
    0x1fc9215: lea    rdi,[rip+0xe31845]        # 2dfaa61 <_fini+0xa8d>
    0x1fc921c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9221: mov    edi,eax
    0x1fc9223: call   1f421e0 <GameCore::Types::GetIndex(GameCore::AI::AiScoutUseType)@plt>
    0x1fc9228: mov    rcx,QWORD PTR [rip+0x1b544a1]        # 3b1d6d0 <GameCore::AI::NAVAL_SCOUTS_FOR_WORLD_EXPLORATION-0xe31c4>
    0x1fc922f: mov    DWORD PTR [rcx],eax
    0x1fc9231: lea    rdi,[rip+0xe3184c]        # 2dfaa84 <_fini+0xab0>
    0x1fc9238: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc923d: mov    edi,eax
    0x1fc923f: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9244: mov    rcx,QWORD PTR [rip+0x1b4363d]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x1fc924b: mov    DWORD PTR [rcx],eax
    0x1fc924d: lea    rdi,[rip+0xe31845]        # 2dfaa99 <_fini+0xac5>
    0x1fc9254: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9259: mov    edi,eax
    0x1fc925b: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9260: mov    rcx,QWORD PTR [rip+0x1b4aeb1]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x1fc9267: mov    DWORD PTR [rcx],eax
    0x1fc9269: lea    rdi,[rip+0xe31846]        # 2dfaab6 <_fini+0xae2>
    0x1fc9270: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9275: mov    edi,eax
    0x1fc9277: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc927c: mov    rcx,QWORD PTR [rip+0x1b41ae5]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x1fc9283: mov    DWORD PTR [rcx],eax
    0x1fc9285: lea    rdi,[rip+0xe31848]        # 2dfaad4 <_fini+0xb00>
    0x1fc928c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9291: mov    edi,eax
    0x1fc9293: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9298: mov    rcx,QWORD PTR [rip+0x1b42d19]        # 3b0bfb8 <GameCore::AI::TARGET_NEUTRAL_CITY-0xf48ec>
    0x1fc929f: mov    DWORD PTR [rcx],eax
    0x1fc92a1: lea    rdi,[rip+0xe31840]        # 2dfaae8 <_fini+0xb14>
    0x1fc92a8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc92ad: mov    edi,eax
    0x1fc92af: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc92b4: mov    rcx,QWORD PTR [rip+0x1b40d7d]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x1fc92bb: mov    DWORD PTR [rcx],eax
    0x1fc92bd: lea    rdi,[rip+0xe3183a]        # 2dfaafe <_fini+0xb2a>
    0x1fc92c4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc92c9: mov    edi,eax
    0x1fc92cb: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc92d0: mov    rcx,QWORD PTR [rip+0x1b3ecb9]        # 3b07f90 <GameCore::AI::TARGET_NEUTRAL_CIVILIAN-0xf891c>
    0x1fc92d7: mov    DWORD PTR [rcx],eax
    0x1fc92d9: lea    rdi,[rip+0xe3183b]        # 2dfab1b <_fini+0xb47>
    0x1fc92e0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc92e5: mov    edi,eax
    0x1fc92e7: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc92ec: mov    rcx,QWORD PTR [rip+0x1b3fccd]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x1fc92f3: mov    DWORD PTR [rcx],eax
    0x1fc92f5: lea    rdi,[rip+0xe31839]        # 2dfab35 <_fini+0xb61>
    0x1fc92fc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9301: mov    edi,eax
    0x1fc9303: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9308: mov    rcx,QWORD PTR [rip+0x1b44f41]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x1fc930f: mov    DWORD PTR [rcx],eax
    0x1fc9311: lea    rdi,[rip+0xe3182b]        # 2dfab43 <_fini+0xb6f>
    0x1fc9318: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc931d: mov    edi,eax
    0x1fc931f: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9324: mov    rcx,QWORD PTR [rip+0x1b528d5]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x1fc932b: mov    DWORD PTR [rcx],eax
    0x1fc932d: lea    rdi,[rip+0xe31824]        # 2dfab58 <_fini+0xb84>
    0x1fc9334: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9339: mov    edi,eax
    0x1fc933b: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9340: mov    rcx,QWORD PTR [rip+0x1b56d31]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x1fc9347: mov    DWORD PTR [rcx],eax
    0x1fc9349: lea    rdi,[rip+0xe31821]        # 2dfab71 <_fini+0xb9d>
    0x1fc9350: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9355: mov    edi,eax
    0x1fc9357: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc935c: mov    rcx,QWORD PTR [rip+0x1b533bd]        # 3b1c720 <GameCore::AI::TARGET_MEDIUM_PRIORITY_UNIT-0xe41a0>
    0x1fc9363: mov    DWORD PTR [rcx],eax
    0x1fc9365: lea    rdi,[rip+0xe31821]        # 2dfab8d <_fini+0xbb9>
    0x1fc936c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9371: mov    edi,eax
    0x1fc9373: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9378: mov    rcx,QWORD PTR [rip+0x1b3cfc9]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x1fc937f: mov    DWORD PTR [rcx],eax
    0x1fc9381: lea    rdi,[rip+0xe3181f]        # 2dfaba7 <_fini+0xbd3>
    0x1fc9388: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc938d: mov    edi,eax
    0x1fc938f: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9394: mov    rcx,QWORD PTR [rip+0x1b3d60d]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x1fc939b: mov    DWORD PTR [rcx],eax
    0x1fc939d: lea    rdi,[rip+0xe3181c]        # 2dfabc0 <_fini+0xbec>
    0x1fc93a4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc93a9: mov    edi,eax
    0x1fc93ab: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc93b0: mov    rcx,QWORD PTR [rip+0x1b53c01]        # 3b1cfb8 <GameCore::AI::TARGET_SETTLE_LOCATION-0xe3914>
    0x1fc93b7: mov    DWORD PTR [rcx],eax
    0x1fc93b9: lea    rdi,[rip+0xe31817]        # 2dfabd7 <_fini+0xc03>
    0x1fc93c0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc93c5: mov    edi,eax
    0x1fc93c7: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc93cc: mov    rcx,QWORD PTR [rip+0x1b44305]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x1fc93d3: mov    DWORD PTR [rcx],eax
    0x1fc93d5: lea    rdi,[rip+0xe3180c]        # 2dfabe8 <_fini+0xc14>
    0x1fc93dc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc93e1: mov    edi,eax
    0x1fc93e3: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc93e8: mov    rcx,QWORD PTR [rip+0x1b52761]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x1fc93ef: mov    DWORD PTR [rcx],eax
    0x1fc93f1: lea    rdi,[rip+0xe31804]        # 2dfabfc <_fini+0xc28>
    0x1fc93f8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc93fd: mov    edi,eax
    0x1fc93ff: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9404: mov    rcx,QWORD PTR [rip+0x1b4b1c5]        # 3b145d0 <GameCore::AI::TARGET_AIR_UNIT-0xec308>
    0x1fc940b: mov    DWORD PTR [rcx],eax
    0x1fc940d: lea    rdi,[rip+0xe317f8]        # 2dfac0c <_fini+0xc38>
    0x1fc9414: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9419: mov    edi,eax
    0x1fc941b: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9420: mov    rcx,QWORD PTR [rip+0x1b4d141]        # 3b16568 <GameCore::AI::TARGET_NAVAL_SUPERIORITY-0xea374>
    0x1fc9427: mov    DWORD PTR [rcx],eax
    0x1fc9429: lea    rdi,[rip+0xe317f5]        # 2dfac25 <_fini+0xc51>
    0x1fc9430: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9435: mov    edi,eax
    0x1fc9437: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc943c: mov    rcx,QWORD PTR [rip+0x1b56c05]        # 3b20048 <GameCore::AI::TARGET_SCRIPT_SUPPLIED-0xe0898>
    0x1fc9443: mov    DWORD PTR [rcx],eax
    0x1fc9445: lea    rdi,[rip+0xe317f0]        # 2dfac3c <_fini+0xc68>
    0x1fc944c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc9451: mov    edi,eax
    0x1fc9453: call   1f458f0 <GameCore::Types::GetIndex(GameCore::AI::AiTargetType)@plt>
    0x1fc9458: mov    rcx,QWORD PTR [rip+0x1b3e2c9]        # 3b07728 <GameCore::AI::TARGET_DISASTER_CAPABLE-0xf91bc>
    0x1fc945f: mov    DWORD PTR [rcx],eax
    0x1fc9461: lea    rdi,[rip+0xe317ec]        # 2dfac54 <_fini+0xc80>
    0x1fc9468: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fc946d: mov    edi,eax
    0x1fc946f: call   1fa52b0 <GameCore::Types::GetIndex(GameCore::RouteTypes)@plt>
    0x1fc9474: mov    rcx,QWORD PTR [rip+0x1b4bb3d]        # 3b14fb8 <GameCore::AI::ROUTE_RAILROAD-0xeb930>
    0x1fc947b: mov    DWORD PTR [rcx],eax
    0x1fc947d: pop    rax
    0x1fc947e: ret
    */
    xp2::unimplemented(0x1fc84a0);
}

// XP2 pending 0x1fc9480
bool IsActive() {
    /* XP2 assembly
    0x1fc9480: push   rax
    0x1fc9481: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x1fc9486: mov    rdi,rax
    0x1fc9489: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x1fc948e: xor    al,0x1
    0x1fc9490: pop    rcx
    0x1fc9491: ret
    */
    xp2::unimplemented(0x1fc9480);
}

// XP2 pending 0x2037b10
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::DistrictTypes preferredChoice, xp2::Specialization<"GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2037b10: push   rbp
    0x2037b11: push   r15
    0x2037b13: push   r14
    0x2037b15: push   r13
    0x2037b17: push   r12
    0x2037b19: push   rbx
    0x2037b1a: sub    rsp,0x28
    0x2037b1e: mov    r14d,ecx
    0x2037b21: mov    r15d,edx
    0x2037b24: mov    r12d,esi
    0x2037b27: mov    r13,rdi
    0x2037b2a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037b2f: lea    rbx,[rsp+0x10]
    0x2037b34: mov    rdi,rbx
    0x2037b37: call   1f46780 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037b3c: mov    rdi,r13
    0x2037b3f: mov    esi,r12d
    0x2037b42: mov    edx,r15d
    0x2037b45: mov    rcx,rbx
    0x2037b48: call   1edef80 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::DistrictTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037b4d: lea    rbp,[rsp+0x10]
    0x2037b52: mov    rdi,rbp
    0x2037b55: call   1e5b750 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037b5a: mov    rbx,rax
    0x2037b5d: mov    rdi,rbp
    0x2037b60: call   1f550f0 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037b65: cmp    rbx,rax
    0x2037b68: je     2037b7d
    0x2037b6a: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037b6e: xchg   ax,ax
    0x2037b70: cmp    DWORD PTR [rbx],ecx
    0x2037b72: je     2037b7d
    0x2037b74: add    rbx,0x4
    0x2037b78: cmp    rax,rbx
    0x2037b7b: jne    2037b70
    0x2037b7d: lea    rdi,[rsp+0x10]
    0x2037b82: call   1f550f0 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037b87: cmp    rbx,rax
    0x2037b8a: je     2037ba6
    0x2037b8c: mov    bl,0x1
    0x2037b8e: lea    rcx,[rsp+0x8]
    0x2037b93: mov    rdi,r13
    0x2037b96: mov    esi,r12d
    0x2037b99: mov    edx,r15d
    0x2037b9c: mov    r8d,r14d
    0x2037b9f: call   1e38260 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::DistrictTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::DistrictTypes const&, int)@plt>
    0x2037ba4: jmp    2037be9
    0x2037ba6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037bab: mov    rbx,rax
    0x2037bae: lea    rdi,[rsp+0x10]
    0x2037bb3: call   1efcf10 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037bb8: movzx  esi,ax
    0x2037bbb: lea    rdx,[rip+0xdca103]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2037bc2: mov    rdi,rbx
    0x2037bc5: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2037bca: movzx  eax,ax
    0x2037bcd: mov    DWORD PTR [rsp+0xc],eax
    0x2037bd1: lea    rcx,[rsp+0xc]
    0x2037bd6: mov    rdi,r13
    0x2037bd9: mov    esi,r12d
    0x2037bdc: mov    edx,r15d
    0x2037bdf: mov    r8d,r14d
    0x2037be2: call   1f7a940 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::DistrictTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::DistrictTypes const&, int)@plt>
    0x2037be7: xor    ebx,ebx
    0x2037be9: lea    rdi,[rsp+0x10]
    0x2037bee: call   1fb8cb8 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037bf3: mov    eax,ebx
    0x2037bf5: add    rsp,0x28
    0x2037bf9: pop    rbx
    0x2037bfa: pop    r12
    0x2037bfc: pop    r13
    0x2037bfe: pop    r14
    0x2037c00: pop    r15
    0x2037c02: pop    rbp
    0x2037c03: ret
    0x2037c04: jmp    2037c08
    0x2037c06: jmp    2037c08
    0x2037c08: mov    rbx,rax
    0x2037c0b: lea    rdi,[rsp+0x10]
    0x2037c10: call   1fb8cb8 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037c15: mov    rdi,rbx
    0x2037c18: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037b10);
}

// XP2 pending 0x2037c20
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::FeatureTypes preferredChoice, xp2::Specialization<"GameCore::FeatureTypes">) {
    /* XP2 assembly
    0x2037c20: push   rbp
    0x2037c21: push   r15
    0x2037c23: push   r14
    0x2037c25: push   r13
    0x2037c27: push   r12
    0x2037c29: push   rbx
    0x2037c2a: sub    rsp,0x28
    0x2037c2e: mov    r14d,ecx
    0x2037c31: mov    r15d,edx
    0x2037c34: mov    r12d,esi
    0x2037c37: mov    r13,rdi
    0x2037c3a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037c3f: lea    rbx,[rsp+0x10]
    0x2037c44: mov    rdi,rbx
    0x2037c47: call   1f82c10 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037c4c: mov    rdi,r13
    0x2037c4f: mov    esi,r12d
    0x2037c52: mov    edx,r15d
    0x2037c55: mov    rcx,rbx
    0x2037c58: call   1e90d50 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::FeatureTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037c5d: lea    rbp,[rsp+0x10]
    0x2037c62: mov    rdi,rbp
    0x2037c65: call   1e85440 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037c6a: mov    rbx,rax
    0x2037c6d: mov    rdi,rbp
    0x2037c70: call   1eef8f0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037c75: cmp    rbx,rax
    0x2037c78: je     2037c8d
    0x2037c7a: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037c7e: xchg   ax,ax
    0x2037c80: cmp    DWORD PTR [rbx],ecx
    0x2037c82: je     2037c8d
    0x2037c84: add    rbx,0x4
    0x2037c88: cmp    rax,rbx
    0x2037c8b: jne    2037c80
    0x2037c8d: lea    rdi,[rsp+0x10]
    0x2037c92: call   1eef8f0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037c97: cmp    rbx,rax
    0x2037c9a: je     2037cb6
    0x2037c9c: mov    bl,0x1
    0x2037c9e: lea    rcx,[rsp+0x8]
    0x2037ca3: mov    rdi,r13
    0x2037ca6: mov    esi,r12d
    0x2037ca9: mov    edx,r15d
    0x2037cac: mov    r8d,r14d
    0x2037caf: call   1e76680 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::FeatureTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::FeatureTypes const&, int)@plt>
    0x2037cb4: jmp    2037cf9
    0x2037cb6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037cbb: mov    rbx,rax
    0x2037cbe: lea    rdi,[rsp+0x10]
    0x2037cc3: call   1f786f0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037cc8: movzx  esi,ax
    0x2037ccb: lea    rdx,[rip+0xdc9ff3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2037cd2: mov    rdi,rbx
    0x2037cd5: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2037cda: movzx  eax,ax
    0x2037cdd: mov    DWORD PTR [rsp+0xc],eax
    0x2037ce1: lea    rcx,[rsp+0xc]
    0x2037ce6: mov    rdi,r13
    0x2037ce9: mov    esi,r12d
    0x2037cec: mov    edx,r15d
    0x2037cef: mov    r8d,r14d
    0x2037cf2: call   1e46ea0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::FeatureTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::FeatureTypes const&, int)@plt>
    0x2037cf7: xor    ebx,ebx
    0x2037cf9: lea    rdi,[rsp+0x10]
    0x2037cfe: call   1fb9788 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037d03: mov    eax,ebx
    0x2037d05: add    rsp,0x28
    0x2037d09: pop    rbx
    0x2037d0a: pop    r12
    0x2037d0c: pop    r13
    0x2037d0e: pop    r14
    0x2037d10: pop    r15
    0x2037d12: pop    rbp
    0x2037d13: ret
    0x2037d14: jmp    2037d18
    0x2037d16: jmp    2037d18
    0x2037d18: mov    rbx,rax
    0x2037d1b: lea    rdi,[rsp+0x10]
    0x2037d20: call   1fb9788 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037d25: mov    rdi,rbx
    0x2037d28: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037c20);
}

// XP2 pending 0x2037d30
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GovernmentTypes preferredChoice, xp2::Specialization<"GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2037d30: push   rbp
    0x2037d31: push   r15
    0x2037d33: push   r14
    0x2037d35: push   r13
    0x2037d37: push   r12
    0x2037d39: push   rbx
    0x2037d3a: sub    rsp,0x28
    0x2037d3e: mov    r14d,ecx
    0x2037d41: mov    r15d,edx
    0x2037d44: mov    r12d,esi
    0x2037d47: mov    r13,rdi
    0x2037d4a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037d4f: lea    rbx,[rsp+0x10]
    0x2037d54: mov    rdi,rbx
    0x2037d57: call   1ef8cd0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037d5c: mov    rdi,r13
    0x2037d5f: mov    esi,r12d
    0x2037d62: mov    edx,r15d
    0x2037d65: mov    rcx,rbx
    0x2037d68: call   1e2bd10 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::GovernmentTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037d6d: lea    rbp,[rsp+0x10]
    0x2037d72: mov    rdi,rbp
    0x2037d75: call   1e78a40 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037d7a: mov    rbx,rax
    0x2037d7d: mov    rdi,rbp
    0x2037d80: call   1e17840 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037d85: cmp    rbx,rax
    0x2037d88: je     2037d9d
    0x2037d8a: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037d8e: xchg   ax,ax
    0x2037d90: cmp    DWORD PTR [rbx],ecx
    0x2037d92: je     2037d9d
    0x2037d94: add    rbx,0x4
    0x2037d98: cmp    rax,rbx
    0x2037d9b: jne    2037d90
    0x2037d9d: lea    rdi,[rsp+0x10]
    0x2037da2: call   1e17840 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037da7: cmp    rbx,rax
    0x2037daa: je     2037dc6
    0x2037dac: mov    bl,0x1
    0x2037dae: lea    rcx,[rsp+0x8]
    0x2037db3: mov    rdi,r13
    0x2037db6: mov    esi,r12d
    0x2037db9: mov    edx,r15d
    0x2037dbc: mov    r8d,r14d
    0x2037dbf: call   1f40ca0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::GovernmentTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernmentTypes const&, int)@plt>
    0x2037dc4: jmp    2037e09
    0x2037dc6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037dcb: mov    rbx,rax
    0x2037dce: lea    rdi,[rsp+0x10]
    0x2037dd3: call   1f5e5e0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037dd8: movzx  esi,ax
    0x2037ddb: lea    rdx,[rip+0xdc9ee3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2037de2: mov    rdi,rbx
    0x2037de5: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2037dea: movzx  eax,ax
    0x2037ded: mov    DWORD PTR [rsp+0xc],eax
    0x2037df1: lea    rcx,[rsp+0xc]
    0x2037df6: mov    rdi,r13
    0x2037df9: mov    esi,r12d
    0x2037dfc: mov    edx,r15d
    0x2037dff: mov    r8d,r14d
    0x2037e02: call   1e38640 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GovernmentTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernmentTypes const&, int)@plt>
    0x2037e07: xor    ebx,ebx
    0x2037e09: lea    rdi,[rsp+0x10]
    0x2037e0e: call   1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037e13: mov    eax,ebx
    0x2037e15: add    rsp,0x28
    0x2037e19: pop    rbx
    0x2037e1a: pop    r12
    0x2037e1c: pop    r13
    0x2037e1e: pop    r14
    0x2037e20: pop    r15
    0x2037e22: pop    rbp
    0x2037e23: ret
    0x2037e24: jmp    2037e28
    0x2037e26: jmp    2037e28
    0x2037e28: mov    rbx,rax
    0x2037e2b: lea    rdi,[rsp+0x10]
    0x2037e30: call   1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037e35: mov    rdi,rbx
    0x2037e38: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037d30);
}

// XP2 pending 0x2037e40
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GreatPersonClassTypes preferredChoice, xp2::Specialization<"GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x2037e40: push   rbp
    0x2037e41: push   r15
    0x2037e43: push   r14
    0x2037e45: push   r13
    0x2037e47: push   r12
    0x2037e49: push   rbx
    0x2037e4a: sub    rsp,0x28
    0x2037e4e: mov    r14d,ecx
    0x2037e51: mov    r15d,edx
    0x2037e54: mov    r12d,esi
    0x2037e57: mov    r13,rdi
    0x2037e5a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037e5f: lea    rbx,[rsp+0x10]
    0x2037e64: mov    rdi,rbx
    0x2037e67: call   1ed8e80 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037e6c: mov    rdi,r13
    0x2037e6f: mov    esi,r12d
    0x2037e72: mov    edx,r15d
    0x2037e75: mov    rcx,rbx
    0x2037e78: call   1e02f70 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::GreatPersonClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037e7d: lea    rbp,[rsp+0x10]
    0x2037e82: mov    rdi,rbp
    0x2037e85: call   1e02350 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037e8a: mov    rbx,rax
    0x2037e8d: mov    rdi,rbp
    0x2037e90: call   1f97850 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037e95: cmp    rbx,rax
    0x2037e98: je     2037ead
    0x2037e9a: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037e9e: xchg   ax,ax
    0x2037ea0: cmp    DWORD PTR [rbx],ecx
    0x2037ea2: je     2037ead
    0x2037ea4: add    rbx,0x4
    0x2037ea8: cmp    rax,rbx
    0x2037eab: jne    2037ea0
    0x2037ead: lea    rdi,[rsp+0x10]
    0x2037eb2: call   1f97850 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037eb7: cmp    rbx,rax
    0x2037eba: je     2037ed6
    0x2037ebc: mov    bl,0x1
    0x2037ebe: lea    rcx,[rsp+0x8]
    0x2037ec3: mov    rdi,r13
    0x2037ec6: mov    esi,r12d
    0x2037ec9: mov    edx,r15d
    0x2037ecc: mov    r8d,r14d
    0x2037ecf: call   1f56780 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::GreatPersonClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatPersonClassTypes const&, int)@plt>
    0x2037ed4: jmp    2037f19
    0x2037ed6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037edb: mov    rbx,rax
    0x2037ede: lea    rdi,[rsp+0x10]
    0x2037ee3: call   1e548f0 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037ee8: movzx  esi,ax
    0x2037eeb: lea    rdx,[rip+0xdc9dd3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2037ef2: mov    rdi,rbx
    0x2037ef5: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2037efa: movzx  eax,ax
    0x2037efd: mov    DWORD PTR [rsp+0xc],eax
    0x2037f01: lea    rcx,[rsp+0xc]
    0x2037f06: mov    rdi,r13
    0x2037f09: mov    esi,r12d
    0x2037f0c: mov    edx,r15d
    0x2037f0f: mov    r8d,r14d
    0x2037f12: call   1e6ec70 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GreatPersonClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatPersonClassTypes const&, int)@plt>
    0x2037f17: xor    ebx,ebx
    0x2037f19: lea    rdi,[rsp+0x10]
    0x2037f1e: call   1fb9598 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037f23: mov    eax,ebx
    0x2037f25: add    rsp,0x28
    0x2037f29: pop    rbx
    0x2037f2a: pop    r12
    0x2037f2c: pop    r13
    0x2037f2e: pop    r14
    0x2037f30: pop    r15
    0x2037f32: pop    rbp
    0x2037f33: ret
    0x2037f34: jmp    2037f38
    0x2037f36: jmp    2037f38
    0x2037f38: mov    rbx,rax
    0x2037f3b: lea    rdi,[rsp+0x10]
    0x2037f40: call   1fb9598 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2037f45: mov    rdi,rbx
    0x2037f48: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037e40);
}

// XP2 pending 0x2037f50
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GreatWorkObjectTypes preferredChoice, xp2::Specialization<"GameCore::GreatWorkObjectTypes">) {
    /* XP2 assembly
    0x2037f50: push   rbp
    0x2037f51: push   r15
    0x2037f53: push   r14
    0x2037f55: push   r13
    0x2037f57: push   r12
    0x2037f59: push   rbx
    0x2037f5a: sub    rsp,0x28
    0x2037f5e: mov    r14d,ecx
    0x2037f61: mov    r15d,edx
    0x2037f64: mov    r12d,esi
    0x2037f67: mov    r13,rdi
    0x2037f6a: mov    DWORD PTR [rsp+0x8],r8d
    0x2037f6f: lea    rbx,[rsp+0x10]
    0x2037f74: mov    rdi,rbx
    0x2037f77: call   1e641f0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2037f7c: mov    rdi,r13
    0x2037f7f: mov    esi,r12d
    0x2037f82: mov    edx,r15d
    0x2037f85: mov    rcx,rbx
    0x2037f88: call   1e2f580 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::GreatWorkObjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2037f8d: lea    rbp,[rsp+0x10]
    0x2037f92: mov    rdi,rbp
    0x2037f95: call   1e899d0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2037f9a: mov    rbx,rax
    0x2037f9d: mov    rdi,rbp
    0x2037fa0: call   1ee5790 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037fa5: cmp    rbx,rax
    0x2037fa8: je     2037fbd
    0x2037faa: mov    ecx,DWORD PTR [rsp+0x8]
    0x2037fae: xchg   ax,ax
    0x2037fb0: cmp    DWORD PTR [rbx],ecx
    0x2037fb2: je     2037fbd
    0x2037fb4: add    rbx,0x4
    0x2037fb8: cmp    rax,rbx
    0x2037fbb: jne    2037fb0
    0x2037fbd: lea    rdi,[rsp+0x10]
    0x2037fc2: call   1ee5790 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2037fc7: cmp    rbx,rax
    0x2037fca: je     2037fe6
    0x2037fcc: mov    bl,0x1
    0x2037fce: lea    rcx,[rsp+0x8]
    0x2037fd3: mov    rdi,r13
    0x2037fd6: mov    esi,r12d
    0x2037fd9: mov    edx,r15d
    0x2037fdc: mov    r8d,r14d
    0x2037fdf: call   1eaad90 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::GreatWorkObjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatWorkObjectTypes const&, int)@plt>
    0x2037fe4: jmp    2038029
    0x2037fe6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2037feb: mov    rbx,rax
    0x2037fee: lea    rdi,[rsp+0x10]
    0x2037ff3: call   1f6c680 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2037ff8: movzx  esi,ax
    0x2037ffb: lea    rdx,[rip+0xdc9cc3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038002: mov    rdi,rbx
    0x2038005: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203800a: movzx  eax,ax
    0x203800d: mov    DWORD PTR [rsp+0xc],eax
    0x2038011: lea    rcx,[rsp+0xc]
    0x2038016: mov    rdi,r13
    0x2038019: mov    esi,r12d
    0x203801c: mov    edx,r15d
    0x203801f: mov    r8d,r14d
    0x2038022: call   1eba790 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GreatWorkObjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatWorkObjectTypes const&, int)@plt>
    0x2038027: xor    ebx,ebx
    0x2038029: lea    rdi,[rsp+0x10]
    0x203802e: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038033: mov    eax,ebx
    0x2038035: add    rsp,0x28
    0x2038039: pop    rbx
    0x203803a: pop    r12
    0x203803c: pop    r13
    0x203803e: pop    r14
    0x2038040: pop    r15
    0x2038042: pop    rbp
    0x2038043: ret
    0x2038044: jmp    2038048
    0x2038046: jmp    2038048
    0x2038048: mov    rbx,rax
    0x203804b: lea    rdi,[rsp+0x10]
    0x2038050: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038055: mov    rdi,rbx
    0x2038058: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2037f50);
}

// XP2 pending 0x2038060
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::MinorCivBonusTypes preferredChoice, xp2::Specialization<"GameCore::MinorCivBonusTypes">) {
    /* XP2 assembly
    0x2038060: push   rbp
    0x2038061: push   r15
    0x2038063: push   r14
    0x2038065: push   r13
    0x2038067: push   r12
    0x2038069: push   rbx
    0x203806a: sub    rsp,0x28
    0x203806e: mov    r14d,ecx
    0x2038071: mov    r15d,edx
    0x2038074: mov    r12d,esi
    0x2038077: mov    r13,rdi
    0x203807a: mov    DWORD PTR [rsp+0x8],r8d
    0x203807f: lea    rbx,[rsp+0x10]
    0x2038084: mov    rdi,rbx
    0x2038087: call   1ebe4b0 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x203808c: mov    rdi,r13
    0x203808f: mov    esi,r12d
    0x2038092: mov    edx,r15d
    0x2038095: mov    rcx,rbx
    0x2038098: call   1ec3670 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::MinorCivBonusTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x203809d: lea    rbp,[rsp+0x10]
    0x20380a2: mov    rdi,rbp
    0x20380a5: call   1e2c560 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20380aa: mov    rbx,rax
    0x20380ad: mov    rdi,rbp
    0x20380b0: call   1e16370 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20380b5: cmp    rbx,rax
    0x20380b8: je     20380cd
    0x20380ba: mov    ecx,DWORD PTR [rsp+0x8]
    0x20380be: xchg   ax,ax
    0x20380c0: cmp    DWORD PTR [rbx],ecx
    0x20380c2: je     20380cd
    0x20380c4: add    rbx,0x4
    0x20380c8: cmp    rax,rbx
    0x20380cb: jne    20380c0
    0x20380cd: lea    rdi,[rsp+0x10]
    0x20380d2: call   1e16370 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20380d7: cmp    rbx,rax
    0x20380da: je     20380f6
    0x20380dc: mov    bl,0x1
    0x20380de: lea    rcx,[rsp+0x8]
    0x20380e3: mov    rdi,r13
    0x20380e6: mov    esi,r12d
    0x20380e9: mov    edx,r15d
    0x20380ec: mov    r8d,r14d
    0x20380ef: call   1eec1a0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::MinorCivBonusTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::MinorCivBonusTypes const&, int)@plt>
    0x20380f4: jmp    2038139
    0x20380f6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20380fb: mov    rbx,rax
    0x20380fe: lea    rdi,[rsp+0x10]
    0x2038103: call   1f33130 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038108: movzx  esi,ax
    0x203810b: lea    rdx,[rip+0xdc9bb3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038112: mov    rdi,rbx
    0x2038115: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203811a: movzx  eax,ax
    0x203811d: mov    DWORD PTR [rsp+0xc],eax
    0x2038121: lea    rcx,[rsp+0xc]
    0x2038126: mov    rdi,r13
    0x2038129: mov    esi,r12d
    0x203812c: mov    edx,r15d
    0x203812f: mov    r8d,r14d
    0x2038132: call   1ed7570 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::MinorCivBonusTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::MinorCivBonusTypes const&, int)@plt>
    0x2038137: xor    ebx,ebx
    0x2038139: lea    rdi,[rsp+0x10]
    0x203813e: call   1fb9390 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038143: mov    eax,ebx
    0x2038145: add    rsp,0x28
    0x2038149: pop    rbx
    0x203814a: pop    r12
    0x203814c: pop    r13
    0x203814e: pop    r14
    0x2038150: pop    r15
    0x2038152: pop    rbp
    0x2038153: ret
    0x2038154: jmp    2038158
    0x2038156: jmp    2038158
    0x2038158: mov    rbx,rax
    0x203815b: lea    rdi,[rsp+0x10]
    0x2038160: call   1fb9390 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038165: mov    rdi,rbx
    0x2038168: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038060);
}

// XP2 pending 0x2038170
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::PlayerTypes preferredChoice, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2038170: push   rbp
    0x2038171: push   r15
    0x2038173: push   r14
    0x2038175: push   r13
    0x2038177: push   r12
    0x2038179: push   rbx
    0x203817a: sub    rsp,0x28
    0x203817e: mov    r14d,ecx
    0x2038181: mov    r15d,edx
    0x2038184: mov    r12d,esi
    0x2038187: mov    r13,rdi
    0x203818a: mov    DWORD PTR [rsp+0x8],r8d
    0x203818f: lea    rbx,[rsp+0x10]
    0x2038194: mov    rdi,rbx
    0x2038197: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x203819c: mov    rdi,r13
    0x203819f: mov    esi,r12d
    0x20381a2: mov    edx,r15d
    0x20381a5: mov    rcx,rbx
    0x20381a8: call   1ebb320 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::PlayerTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20381ad: lea    rbp,[rsp+0x10]
    0x20381b2: mov    rdi,rbp
    0x20381b5: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20381ba: mov    rbx,rax
    0x20381bd: mov    rdi,rbp
    0x20381c0: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20381c5: cmp    rbx,rax
    0x20381c8: je     20381dd
    0x20381ca: mov    ecx,DWORD PTR [rsp+0x8]
    0x20381ce: xchg   ax,ax
    0x20381d0: cmp    DWORD PTR [rbx],ecx
    0x20381d2: je     20381dd
    0x20381d4: add    rbx,0x4
    0x20381d8: cmp    rax,rbx
    0x20381db: jne    20381d0
    0x20381dd: lea    rdi,[rsp+0x10]
    0x20381e2: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20381e7: cmp    rbx,rax
    0x20381ea: je     2038206
    0x20381ec: mov    bl,0x1
    0x20381ee: lea    rcx,[rsp+0x8]
    0x20381f3: mov    rdi,r13
    0x20381f6: mov    esi,r12d
    0x20381f9: mov    edx,r15d
    0x20381fc: mov    r8d,r14d
    0x20381ff: call   1f80580 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::PlayerTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PlayerTypes const&, int)@plt>
    0x2038204: jmp    2038249
    0x2038206: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203820b: mov    rbx,rax
    0x203820e: lea    rdi,[rsp+0x10]
    0x2038213: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038218: movzx  esi,ax
    0x203821b: lea    rdx,[rip+0xdc9aa3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038222: mov    rdi,rbx
    0x2038225: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203822a: movzx  eax,ax
    0x203822d: mov    DWORD PTR [rsp+0xc],eax
    0x2038231: lea    rcx,[rsp+0xc]
    0x2038236: mov    rdi,r13
    0x2038239: mov    esi,r12d
    0x203823c: mov    edx,r15d
    0x203823f: mov    r8d,r14d
    0x2038242: call   1e25060 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::PlayerTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PlayerTypes const&, int)@plt>
    0x2038247: xor    ebx,ebx
    0x2038249: lea    rdi,[rsp+0x10]
    0x203824e: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038253: mov    eax,ebx
    0x2038255: add    rsp,0x28
    0x2038259: pop    rbx
    0x203825a: pop    r12
    0x203825c: pop    r13
    0x203825e: pop    r14
    0x2038260: pop    r15
    0x2038262: pop    rbp
    0x2038263: ret
    0x2038264: jmp    2038268
    0x2038266: jmp    2038268
    0x2038268: mov    rbx,rax
    0x203826b: lea    rdi,[rsp+0x10]
    0x2038270: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038275: mov    rdi,rbx
    0x2038278: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038170);
}

// XP2 pending 0x2038280
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::PolicyTypes preferredChoice, xp2::Specialization<"GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2038280: push   rbp
    0x2038281: push   r15
    0x2038283: push   r14
    0x2038285: push   r13
    0x2038287: push   r12
    0x2038289: push   rbx
    0x203828a: sub    rsp,0x28
    0x203828e: mov    r14d,ecx
    0x2038291: mov    r15d,edx
    0x2038294: mov    r12d,esi
    0x2038297: mov    r13,rdi
    0x203829a: mov    DWORD PTR [rsp+0x8],r8d
    0x203829f: lea    rbx,[rsp+0x10]
    0x20382a4: mov    rdi,rbx
    0x20382a7: call   1f3f8a0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20382ac: mov    rdi,r13
    0x20382af: mov    esi,r12d
    0x20382b2: mov    edx,r15d
    0x20382b5: mov    rcx,rbx
    0x20382b8: call   1f34f00 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::PolicyTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20382bd: lea    rbp,[rsp+0x10]
    0x20382c2: mov    rdi,rbp
    0x20382c5: call   1e2bee0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20382ca: mov    rbx,rax
    0x20382cd: mov    rdi,rbp
    0x20382d0: call   1e6adc0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20382d5: cmp    rbx,rax
    0x20382d8: je     20382ed
    0x20382da: mov    ecx,DWORD PTR [rsp+0x8]
    0x20382de: xchg   ax,ax
    0x20382e0: cmp    DWORD PTR [rbx],ecx
    0x20382e2: je     20382ed
    0x20382e4: add    rbx,0x4
    0x20382e8: cmp    rax,rbx
    0x20382eb: jne    20382e0
    0x20382ed: lea    rdi,[rsp+0x10]
    0x20382f2: call   1e6adc0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20382f7: cmp    rbx,rax
    0x20382fa: je     2038316
    0x20382fc: mov    bl,0x1
    0x20382fe: lea    rcx,[rsp+0x8]
    0x2038303: mov    rdi,r13
    0x2038306: mov    esi,r12d
    0x2038309: mov    edx,r15d
    0x203830c: mov    r8d,r14d
    0x203830f: call   1e4d980 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::PolicyTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PolicyTypes const&, int)@plt>
    0x2038314: jmp    2038359
    0x2038316: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203831b: mov    rbx,rax
    0x203831e: lea    rdi,[rsp+0x10]
    0x2038323: call   1fa6550 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038328: movzx  esi,ax
    0x203832b: lea    rdx,[rip+0xdc9993]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038332: mov    rdi,rbx
    0x2038335: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203833a: movzx  eax,ax
    0x203833d: mov    DWORD PTR [rsp+0xc],eax
    0x2038341: lea    rcx,[rsp+0xc]
    0x2038346: mov    rdi,r13
    0x2038349: mov    esi,r12d
    0x203834c: mov    edx,r15d
    0x203834f: mov    r8d,r14d
    0x2038352: call   1fa27f0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::PolicyTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PolicyTypes const&, int)@plt>
    0x2038357: xor    ebx,ebx
    0x2038359: lea    rdi,[rsp+0x10]
    0x203835e: call   1fb96b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038363: mov    eax,ebx
    0x2038365: add    rsp,0x28
    0x2038369: pop    rbx
    0x203836a: pop    r12
    0x203836c: pop    r13
    0x203836e: pop    r14
    0x2038370: pop    r15
    0x2038372: pop    rbp
    0x2038373: ret
    0x2038374: jmp    2038378
    0x2038376: jmp    2038378
    0x2038378: mov    rbx,rax
    0x203837b: lea    rdi,[rsp+0x10]
    0x2038380: call   1fb96b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038385: mov    rdi,rbx
    0x2038388: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038280);
}

// XP2 pending 0x2038390
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ProjectTypes preferredChoice, xp2::Specialization<"GameCore::ProjectTypes">) {
    /* XP2 assembly
    0x2038390: push   rbp
    0x2038391: push   r15
    0x2038393: push   r14
    0x2038395: push   r13
    0x2038397: push   r12
    0x2038399: push   rbx
    0x203839a: sub    rsp,0x28
    0x203839e: mov    r14d,ecx
    0x20383a1: mov    r15d,edx
    0x20383a4: mov    r12d,esi
    0x20383a7: mov    r13,rdi
    0x20383aa: mov    DWORD PTR [rsp+0x8],r8d
    0x20383af: lea    rbx,[rsp+0x10]
    0x20383b4: mov    rdi,rbx
    0x20383b7: call   1e3dcf0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20383bc: mov    rdi,r13
    0x20383bf: mov    esi,r12d
    0x20383c2: mov    edx,r15d
    0x20383c5: mov    rcx,rbx
    0x20383c8: call   1e01d70 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::ProjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20383cd: lea    rbp,[rsp+0x10]
    0x20383d2: mov    rdi,rbp
    0x20383d5: call   1f0f3f0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20383da: mov    rbx,rax
    0x20383dd: mov    rdi,rbp
    0x20383e0: call   1e03ae0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20383e5: cmp    rbx,rax
    0x20383e8: je     20383fd
    0x20383ea: mov    ecx,DWORD PTR [rsp+0x8]
    0x20383ee: xchg   ax,ax
    0x20383f0: cmp    DWORD PTR [rbx],ecx
    0x20383f2: je     20383fd
    0x20383f4: add    rbx,0x4
    0x20383f8: cmp    rax,rbx
    0x20383fb: jne    20383f0
    0x20383fd: lea    rdi,[rsp+0x10]
    0x2038402: call   1e03ae0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038407: cmp    rbx,rax
    0x203840a: je     2038426
    0x203840c: mov    bl,0x1
    0x203840e: lea    rcx,[rsp+0x8]
    0x2038413: mov    rdi,r13
    0x2038416: mov    esi,r12d
    0x2038419: mov    edx,r15d
    0x203841c: mov    r8d,r14d
    0x203841f: call   1f62d90 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::ProjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ProjectTypes const&, int)@plt>
    0x2038424: jmp    2038469
    0x2038426: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203842b: mov    rbx,rax
    0x203842e: lea    rdi,[rsp+0x10]
    0x2038433: call   1f00620 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038438: movzx  esi,ax
    0x203843b: lea    rdx,[rip+0xdc9883]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038442: mov    rdi,rbx
    0x2038445: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203844a: movzx  eax,ax
    0x203844d: mov    DWORD PTR [rsp+0xc],eax
    0x2038451: lea    rcx,[rsp+0xc]
    0x2038456: mov    rdi,r13
    0x2038459: mov    esi,r12d
    0x203845c: mov    edx,r15d
    0x203845f: mov    r8d,r14d
    0x2038462: call   1fb4820 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ProjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ProjectTypes const&, int)@plt>
    0x2038467: xor    ebx,ebx
    0x2038469: lea    rdi,[rsp+0x10]
    0x203846e: call   1fb8d30 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038473: mov    eax,ebx
    0x2038475: add    rsp,0x28
    0x2038479: pop    rbx
    0x203847a: pop    r12
    0x203847c: pop    r13
    0x203847e: pop    r14
    0x2038480: pop    r15
    0x2038482: pop    rbp
    0x2038483: ret
    0x2038484: jmp    2038488
    0x2038486: jmp    2038488
    0x2038488: mov    rbx,rax
    0x203848b: lea    rdi,[rsp+0x10]
    0x2038490: call   1fb8d30 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038495: mov    rdi,rbx
    0x2038498: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038390);
}

// XP2 pending 0x20384a0
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ReligionTypes preferredChoice, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x20384a0: push   rbp
    0x20384a1: push   r15
    0x20384a3: push   r14
    0x20384a5: push   r13
    0x20384a7: push   r12
    0x20384a9: push   rbx
    0x20384aa: sub    rsp,0x28
    0x20384ae: mov    r14d,ecx
    0x20384b1: mov    r15d,edx
    0x20384b4: mov    r12d,esi
    0x20384b7: mov    r13,rdi
    0x20384ba: mov    DWORD PTR [rsp+0x8],r8d
    0x20384bf: lea    rbx,[rsp+0x10]
    0x20384c4: mov    rdi,rbx
    0x20384c7: call   1e84750 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20384cc: mov    rdi,r13
    0x20384cf: mov    esi,r12d
    0x20384d2: mov    edx,r15d
    0x20384d5: mov    rcx,rbx
    0x20384d8: call   1f1ac10 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::ReligionTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20384dd: lea    rbp,[rsp+0x10]
    0x20384e2: mov    rdi,rbp
    0x20384e5: call   1e43280 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20384ea: mov    rbx,rax
    0x20384ed: mov    rdi,rbp
    0x20384f0: call   1e25020 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20384f5: cmp    rbx,rax
    0x20384f8: je     203850d
    0x20384fa: mov    ecx,DWORD PTR [rsp+0x8]
    0x20384fe: xchg   ax,ax
    0x2038500: cmp    DWORD PTR [rbx],ecx
    0x2038502: je     203850d
    0x2038504: add    rbx,0x4
    0x2038508: cmp    rax,rbx
    0x203850b: jne    2038500
    0x203850d: lea    rdi,[rsp+0x10]
    0x2038512: call   1e25020 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038517: cmp    rbx,rax
    0x203851a: je     2038536
    0x203851c: mov    bl,0x1
    0x203851e: lea    rcx,[rsp+0x8]
    0x2038523: mov    rdi,r13
    0x2038526: mov    esi,r12d
    0x2038529: mov    edx,r15d
    0x203852c: mov    r8d,r14d
    0x203852f: call   1f0efd0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::ReligionTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ReligionTypes const&, int)@plt>
    0x2038534: jmp    2038579
    0x2038536: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203853b: mov    rbx,rax
    0x203853e: lea    rdi,[rsp+0x10]
    0x2038543: call   1f68ce0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038548: movzx  esi,ax
    0x203854b: lea    rdx,[rip+0xdc9773]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038552: mov    rdi,rbx
    0x2038555: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203855a: movzx  eax,ax
    0x203855d: mov    DWORD PTR [rsp+0xc],eax
    0x2038561: lea    rcx,[rsp+0xc]
    0x2038566: mov    rdi,r13
    0x2038569: mov    esi,r12d
    0x203856c: mov    edx,r15d
    0x203856f: mov    r8d,r14d
    0x2038572: call   1e7dda0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ReligionTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ReligionTypes const&, int)@plt>
    0x2038577: xor    ebx,ebx
    0x2038579: lea    rdi,[rsp+0x10]
    0x203857e: call   1fb8840 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038583: mov    eax,ebx
    0x2038585: add    rsp,0x28
    0x2038589: pop    rbx
    0x203858a: pop    r12
    0x203858c: pop    r13
    0x203858e: pop    r14
    0x2038590: pop    r15
    0x2038592: pop    rbp
    0x2038593: ret
    0x2038594: jmp    2038598
    0x2038596: jmp    2038598
    0x2038598: mov    rbx,rax
    0x203859b: lea    rdi,[rsp+0x10]
    0x20385a0: call   1fb8840 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20385a5: mov    rdi,rbx
    0x20385a8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20384a0);
}

// XP2 pending 0x20385b0
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::ResourceTypes preferredChoice, xp2::Specialization<"GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x20385b0: push   rbp
    0x20385b1: push   r15
    0x20385b3: push   r14
    0x20385b5: push   r13
    0x20385b7: push   r12
    0x20385b9: push   rbx
    0x20385ba: sub    rsp,0x28
    0x20385be: mov    r14d,ecx
    0x20385c1: mov    r15d,edx
    0x20385c4: mov    r12d,esi
    0x20385c7: mov    r13,rdi
    0x20385ca: mov    DWORD PTR [rsp+0x8],r8d
    0x20385cf: lea    rbx,[rsp+0x10]
    0x20385d4: mov    rdi,rbx
    0x20385d7: call   1ed6be0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20385dc: mov    rdi,r13
    0x20385df: mov    esi,r12d
    0x20385e2: mov    edx,r15d
    0x20385e5: mov    rcx,rbx
    0x20385e8: call   1e61730 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::ResourceTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20385ed: lea    rbp,[rsp+0x10]
    0x20385f2: mov    rdi,rbp
    0x20385f5: call   1f69ef0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20385fa: mov    rbx,rax
    0x20385fd: mov    rdi,rbp
    0x2038600: call   1e91130 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038605: cmp    rbx,rax
    0x2038608: je     203861d
    0x203860a: mov    ecx,DWORD PTR [rsp+0x8]
    0x203860e: xchg   ax,ax
    0x2038610: cmp    DWORD PTR [rbx],ecx
    0x2038612: je     203861d
    0x2038614: add    rbx,0x4
    0x2038618: cmp    rax,rbx
    0x203861b: jne    2038610
    0x203861d: lea    rdi,[rsp+0x10]
    0x2038622: call   1e91130 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038627: cmp    rbx,rax
    0x203862a: je     2038646
    0x203862c: mov    bl,0x1
    0x203862e: lea    rcx,[rsp+0x8]
    0x2038633: mov    rdi,r13
    0x2038636: mov    esi,r12d
    0x2038639: mov    edx,r15d
    0x203863c: mov    r8d,r14d
    0x203863f: call   1e17cf0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::ResourceTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ResourceTypes const&, int)@plt>
    0x2038644: jmp    2038689
    0x2038646: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203864b: mov    rbx,rax
    0x203864e: lea    rdi,[rsp+0x10]
    0x2038653: call   1f896e0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038658: movzx  esi,ax
    0x203865b: lea    rdx,[rip+0xdc9663]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038662: mov    rdi,rbx
    0x2038665: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203866a: movzx  eax,ax
    0x203866d: mov    DWORD PTR [rsp+0xc],eax
    0x2038671: lea    rcx,[rsp+0xc]
    0x2038676: mov    rdi,r13
    0x2038679: mov    esi,r12d
    0x203867c: mov    edx,r15d
    0x203867f: mov    r8d,r14d
    0x2038682: call   1f460a0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ResourceTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ResourceTypes const&, int)@plt>
    0x2038687: xor    ebx,ebx
    0x2038689: lea    rdi,[rsp+0x10]
    0x203868e: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038693: mov    eax,ebx
    0x2038695: add    rsp,0x28
    0x2038699: pop    rbx
    0x203869a: pop    r12
    0x203869c: pop    r13
    0x203869e: pop    r14
    0x20386a0: pop    r15
    0x20386a2: pop    rbp
    0x20386a3: ret
    0x20386a4: jmp    20386a8
    0x20386a6: jmp    20386a8
    0x20386a8: mov    rbx,rax
    0x20386ab: lea    rdi,[rsp+0x10]
    0x20386b0: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20386b5: mov    rdi,rbx
    0x20386b8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20385b0);
}

// XP2 pending 0x20386c0
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::YieldTypes preferredChoice, xp2::Specialization<"GameCore::YieldTypes">) {
    /* XP2 assembly
    0x20386c0: push   rbp
    0x20386c1: push   r15
    0x20386c3: push   r14
    0x20386c5: push   r13
    0x20386c7: push   r12
    0x20386c9: push   rbx
    0x20386ca: sub    rsp,0x28
    0x20386ce: mov    r14d,ecx
    0x20386d1: mov    r15d,edx
    0x20386d4: mov    r12d,esi
    0x20386d7: mov    r13,rdi
    0x20386da: mov    DWORD PTR [rsp+0x8],r8d
    0x20386df: lea    rbx,[rsp+0x10]
    0x20386e4: mov    rdi,rbx
    0x20386e7: call   1e41870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20386ec: mov    rdi,r13
    0x20386ef: mov    esi,r12d
    0x20386f2: mov    edx,r15d
    0x20386f5: mov    rcx,rbx
    0x20386f8: call   1f89cb0 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::YieldTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20386fd: lea    rbp,[rsp+0x10]
    0x2038702: mov    rdi,rbp
    0x2038705: call   1e72040 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x203870a: mov    rbx,rax
    0x203870d: mov    rdi,rbp
    0x2038710: call   1e468b0 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038715: cmp    rbx,rax
    0x2038718: je     203872d
    0x203871a: mov    ecx,DWORD PTR [rsp+0x8]
    0x203871e: xchg   ax,ax
    0x2038720: cmp    DWORD PTR [rbx],ecx
    0x2038722: je     203872d
    0x2038724: add    rbx,0x4
    0x2038728: cmp    rax,rbx
    0x203872b: jne    2038720
    0x203872d: lea    rdi,[rsp+0x10]
    0x2038732: call   1e468b0 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038737: cmp    rbx,rax
    0x203873a: je     2038756
    0x203873c: mov    bl,0x1
    0x203873e: lea    rcx,[rsp+0x8]
    0x2038743: mov    rdi,r13
    0x2038746: mov    esi,r12d
    0x2038749: mov    edx,r15d
    0x203874c: mov    r8d,r14d
    0x203874f: call   1f60ef0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::YieldTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::YieldTypes const&, int)@plt>
    0x2038754: jmp    2038799
    0x2038756: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203875b: mov    rbx,rax
    0x203875e: lea    rdi,[rsp+0x10]
    0x2038763: call   1ea6870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038768: movzx  esi,ax
    0x203876b: lea    rdx,[rip+0xdc9553]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038772: mov    rdi,rbx
    0x2038775: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203877a: movzx  eax,ax
    0x203877d: mov    DWORD PTR [rsp+0xc],eax
    0x2038781: lea    rcx,[rsp+0xc]
    0x2038786: mov    rdi,r13
    0x2038789: mov    esi,r12d
    0x203878c: mov    edx,r15d
    0x203878f: mov    r8d,r14d
    0x2038792: call   1e56740 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::YieldTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::YieldTypes const&, int)@plt>
    0x2038797: xor    ebx,ebx
    0x2038799: lea    rdi,[rsp+0x10]
    0x203879e: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20387a3: mov    eax,ebx
    0x20387a5: add    rsp,0x28
    0x20387a9: pop    rbx
    0x20387aa: pop    r12
    0x20387ac: pop    r13
    0x20387ae: pop    r14
    0x20387b0: pop    r15
    0x20387b2: pop    rbp
    0x20387b3: ret
    0x20387b4: jmp    20387b8
    0x20387b6: jmp    20387b8
    0x20387b8: mov    rbx,rax
    0x20387bb: lea    rdi,[rsp+0x10]
    0x20387c0: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20387c5: mov    rdi,rbx
    0x20387c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20386c0);
}

// XP2 pending 0x20387d0
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::UnitPromotionClassTypes preferredChoice, xp2::Specialization<"GameCore::UnitPromotionClassTypes">) {
    /* XP2 assembly
    0x20387d0: push   rbp
    0x20387d1: push   r15
    0x20387d3: push   r14
    0x20387d5: push   r13
    0x20387d7: push   r12
    0x20387d9: push   rbx
    0x20387da: sub    rsp,0x28
    0x20387de: mov    r14d,ecx
    0x20387e1: mov    r15d,edx
    0x20387e4: mov    r12d,esi
    0x20387e7: mov    r13,rdi
    0x20387ea: mov    DWORD PTR [rsp+0x8],r8d
    0x20387ef: lea    rbx,[rsp+0x10]
    0x20387f4: mov    rdi,rbx
    0x20387f7: call   1e12360 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20387fc: mov    rdi,r13
    0x20387ff: mov    esi,r12d
    0x2038802: mov    edx,r15d
    0x2038805: mov    rcx,rbx
    0x2038808: call   1efd690 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::UnitPromotionClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x203880d: lea    rbp,[rsp+0x10]
    0x2038812: mov    rdi,rbp
    0x2038815: call   1eb8ae0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x203881a: mov    rbx,rax
    0x203881d: mov    rdi,rbp
    0x2038820: call   1f92e40 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038825: cmp    rbx,rax
    0x2038828: je     203883d
    0x203882a: mov    ecx,DWORD PTR [rsp+0x8]
    0x203882e: xchg   ax,ax
    0x2038830: cmp    DWORD PTR [rbx],ecx
    0x2038832: je     203883d
    0x2038834: add    rbx,0x4
    0x2038838: cmp    rax,rbx
    0x203883b: jne    2038830
    0x203883d: lea    rdi,[rsp+0x10]
    0x2038842: call   1f92e40 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038847: cmp    rbx,rax
    0x203884a: je     2038866
    0x203884c: mov    bl,0x1
    0x203884e: lea    rcx,[rsp+0x8]
    0x2038853: mov    rdi,r13
    0x2038856: mov    esi,r12d
    0x2038859: mov    edx,r15d
    0x203885c: mov    r8d,r14d
    0x203885f: call   1e0d6d0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::UnitPromotionClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitPromotionClassTypes const&, int)@plt>
    0x2038864: jmp    20388a9
    0x2038866: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x203886b: mov    rbx,rax
    0x203886e: lea    rdi,[rsp+0x10]
    0x2038873: call   1f01010 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038878: movzx  esi,ax
    0x203887b: lea    rdx,[rip+0xdc9443]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038882: mov    rdi,rbx
    0x2038885: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x203888a: movzx  eax,ax
    0x203888d: mov    DWORD PTR [rsp+0xc],eax
    0x2038891: lea    rcx,[rsp+0xc]
    0x2038896: mov    rdi,r13
    0x2038899: mov    esi,r12d
    0x203889c: mov    edx,r15d
    0x203889f: mov    r8d,r14d
    0x20388a2: call   1faa530 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::UnitPromotionClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitPromotionClassTypes const&, int)@plt>
    0x20388a7: xor    ebx,ebx
    0x20388a9: lea    rdi,[rsp+0x10]
    0x20388ae: call   1fb96c0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20388b3: mov    eax,ebx
    0x20388b5: add    rsp,0x28
    0x20388b9: pop    rbx
    0x20388ba: pop    r12
    0x20388bc: pop    r13
    0x20388be: pop    r14
    0x20388c0: pop    r15
    0x20388c2: pop    rbp
    0x20388c3: ret
    0x20388c4: jmp    20388c8
    0x20388c6: jmp    20388c8
    0x20388c8: mov    rbx,rax
    0x20388cb: lea    rdi,[rsp+0x10]
    0x20388d0: call   1fb96c0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20388d5: mov    rdi,rbx
    0x20388d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20387d0);
}

// XP2 pending 0x2038960
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::BuildingTypes preferredChoice, xp2::Specialization<"GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2038960: push   rbp
    0x2038961: push   r15
    0x2038963: push   r14
    0x2038965: push   r13
    0x2038967: push   r12
    0x2038969: push   rbx
    0x203896a: sub    rsp,0x28
    0x203896e: mov    r14d,ecx
    0x2038971: mov    r15d,edx
    0x2038974: mov    r12d,esi
    0x2038977: mov    r13,rdi
    0x203897a: mov    DWORD PTR [rsp+0x8],r8d
    0x203897f: lea    rbx,[rsp+0x10]
    0x2038984: mov    rdi,rbx
    0x2038987: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x203898c: mov    rdi,r13
    0x203898f: mov    esi,r12d
    0x2038992: mov    edx,r15d
    0x2038995: mov    rcx,rbx
    0x2038998: call   1e9a8e0 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::BuildingTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x203899d: lea    rbp,[rsp+0x10]
    0x20389a2: mov    rdi,rbp
    0x20389a5: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20389aa: mov    rbx,rax
    0x20389ad: mov    rdi,rbp
    0x20389b0: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20389b5: cmp    rbx,rax
    0x20389b8: je     20389cd
    0x20389ba: mov    ecx,DWORD PTR [rsp+0x8]
    0x20389be: xchg   ax,ax
    0x20389c0: cmp    DWORD PTR [rbx],ecx
    0x20389c2: je     20389cd
    0x20389c4: add    rbx,0x4
    0x20389c8: cmp    rax,rbx
    0x20389cb: jne    20389c0
    0x20389cd: lea    rdi,[rsp+0x10]
    0x20389d2: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20389d7: cmp    rbx,rax
    0x20389da: je     20389f6
    0x20389dc: mov    bl,0x1
    0x20389de: lea    rcx,[rsp+0x8]
    0x20389e3: mov    rdi,r13
    0x20389e6: mov    esi,r12d
    0x20389e9: mov    edx,r15d
    0x20389ec: mov    r8d,r14d
    0x20389ef: call   1e0d620 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::BuildingTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::BuildingTypes const&, int)@plt>
    0x20389f4: jmp    2038a39
    0x20389f6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20389fb: mov    rbx,rax
    0x20389fe: lea    rdi,[rsp+0x10]
    0x2038a03: call   1f6ec90 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038a08: movzx  esi,ax
    0x2038a0b: lea    rdx,[rip+0xdc92b3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038a12: mov    rdi,rbx
    0x2038a15: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2038a1a: movzx  eax,ax
    0x2038a1d: mov    DWORD PTR [rsp+0xc],eax
    0x2038a21: lea    rcx,[rsp+0xc]
    0x2038a26: mov    rdi,r13
    0x2038a29: mov    esi,r12d
    0x2038a2c: mov    edx,r15d
    0x2038a2f: mov    r8d,r14d
    0x2038a32: call   1fb73d0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::BuildingTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::BuildingTypes const&, int)@plt>
    0x2038a37: xor    ebx,ebx
    0x2038a39: lea    rdi,[rsp+0x10]
    0x2038a3e: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038a43: mov    eax,ebx
    0x2038a45: add    rsp,0x28
    0x2038a49: pop    rbx
    0x2038a4a: pop    r12
    0x2038a4c: pop    r13
    0x2038a4e: pop    r14
    0x2038a50: pop    r15
    0x2038a52: pop    rbp
    0x2038a53: ret
    0x2038a54: jmp    2038a58
    0x2038a56: jmp    2038a58
    0x2038a58: mov    rbx,rax
    0x2038a5b: lea    rdi,[rsp+0x10]
    0x2038a60: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038a65: mov    rdi,rbx
    0x2038a68: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038960);
}

// XP2 pending 0x2038a70
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::GovernorTypes preferredChoice, xp2::Specialization<"GameCore::GovernorTypes">) {
    /* XP2 assembly
    0x2038a70: push   rbp
    0x2038a71: push   r15
    0x2038a73: push   r14
    0x2038a75: push   r13
    0x2038a77: push   r12
    0x2038a79: push   rbx
    0x2038a7a: sub    rsp,0x28
    0x2038a7e: mov    r14d,ecx
    0x2038a81: mov    r15d,edx
    0x2038a84: mov    r12d,esi
    0x2038a87: mov    r13,rdi
    0x2038a8a: mov    DWORD PTR [rsp+0x8],r8d
    0x2038a8f: lea    rbx,[rsp+0x10]
    0x2038a94: mov    rdi,rbx
    0x2038a97: call   1f9e870 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2038a9c: mov    rdi,r13
    0x2038a9f: mov    esi,r12d
    0x2038aa2: mov    edx,r15d
    0x2038aa5: mov    rcx,rbx
    0x2038aa8: call   1ee1810 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::GovernorTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2038aad: lea    rbp,[rsp+0x10]
    0x2038ab2: mov    rdi,rbp
    0x2038ab5: call   1e56eb0 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2038aba: mov    rbx,rax
    0x2038abd: mov    rdi,rbp
    0x2038ac0: call   1f5ea10 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038ac5: cmp    rbx,rax
    0x2038ac8: je     2038add
    0x2038aca: mov    ecx,DWORD PTR [rsp+0x8]
    0x2038ace: xchg   ax,ax
    0x2038ad0: cmp    DWORD PTR [rbx],ecx
    0x2038ad2: je     2038add
    0x2038ad4: add    rbx,0x4
    0x2038ad8: cmp    rax,rbx
    0x2038adb: jne    2038ad0
    0x2038add: lea    rdi,[rsp+0x10]
    0x2038ae2: call   1f5ea10 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038ae7: cmp    rbx,rax
    0x2038aea: je     2038b06
    0x2038aec: mov    bl,0x1
    0x2038aee: lea    rcx,[rsp+0x8]
    0x2038af3: mov    rdi,r13
    0x2038af6: mov    esi,r12d
    0x2038af9: mov    edx,r15d
    0x2038afc: mov    r8d,r14d
    0x2038aff: call   1f65cf0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::GovernorTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernorTypes const&, int)@plt>
    0x2038b04: jmp    2038b49
    0x2038b06: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2038b0b: mov    rbx,rax
    0x2038b0e: lea    rdi,[rsp+0x10]
    0x2038b13: call   1e7f5a0 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038b18: movzx  esi,ax
    0x2038b1b: lea    rdx,[rip+0xdc91a3]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038b22: mov    rdi,rbx
    0x2038b25: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2038b2a: movzx  eax,ax
    0x2038b2d: mov    DWORD PTR [rsp+0xc],eax
    0x2038b31: lea    rcx,[rsp+0xc]
    0x2038b36: mov    rdi,r13
    0x2038b39: mov    esi,r12d
    0x2038b3c: mov    edx,r15d
    0x2038b3f: mov    r8d,r14d
    0x2038b42: call   1e21d30 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GovernorTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernorTypes const&, int)@plt>
    0x2038b47: xor    ebx,ebx
    0x2038b49: lea    rdi,[rsp+0x10]
    0x2038b4e: call   1fb9678 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038b53: mov    eax,ebx
    0x2038b55: add    rsp,0x28
    0x2038b59: pop    rbx
    0x2038b5a: pop    r12
    0x2038b5c: pop    r13
    0x2038b5e: pop    r14
    0x2038b60: pop    r15
    0x2038b62: pop    rbp
    0x2038b63: ret
    0x2038b64: jmp    2038b68
    0x2038b66: jmp    2038b68
    0x2038b68: mov    rbx,rax
    0x2038b6b: lea    rdi,[rsp+0x10]
    0x2038b70: call   1fb9678 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038b75: mov    rdi,rbx
    0x2038b78: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038a70);
}

// XP2 pending 0x2038b80
bool TryToSubmitChoiceAndOption(GameCore::Congress::Manager & congress, GameCore::PlayerTypes player, GameCore::ResolutionTypes res, int option, GameCore::UnitOperationTypes preferredChoice, xp2::Specialization<"GameCore::UnitOperationTypes">) {
    /* XP2 assembly
    0x2038b80: push   rbp
    0x2038b81: push   r15
    0x2038b83: push   r14
    0x2038b85: push   r13
    0x2038b87: push   r12
    0x2038b89: push   rbx
    0x2038b8a: sub    rsp,0x28
    0x2038b8e: mov    r14d,ecx
    0x2038b91: mov    r15d,edx
    0x2038b94: mov    r12d,esi
    0x2038b97: mov    r13,rdi
    0x2038b9a: mov    DWORD PTR [rsp+0x8],r8d
    0x2038b9f: lea    rbx,[rsp+0x10]
    0x2038ba4: mov    rdi,rbx
    0x2038ba7: call   1eb9900 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2038bac: mov    rdi,r13
    0x2038baf: mov    esi,r12d
    0x2038bb2: mov    edx,r15d
    0x2038bb5: mov    rcx,rbx
    0x2038bb8: call   1f18d40 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<GameCore::UnitOperationTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2038bbd: lea    rbp,[rsp+0x10]
    0x2038bc2: mov    rdi,rbp
    0x2038bc5: call   1e51440 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2038bca: mov    rbx,rax
    0x2038bcd: mov    rdi,rbp
    0x2038bd0: call   1f5a620 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038bd5: cmp    rbx,rax
    0x2038bd8: je     2038bed
    0x2038bda: mov    ecx,DWORD PTR [rsp+0x8]
    0x2038bde: xchg   ax,ax
    0x2038be0: cmp    DWORD PTR [rbx],ecx
    0x2038be2: je     2038bed
    0x2038be4: add    rbx,0x4
    0x2038be8: cmp    rax,rbx
    0x2038beb: jne    2038be0
    0x2038bed: lea    rdi,[rsp+0x10]
    0x2038bf2: call   1f5a620 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2038bf7: cmp    rbx,rax
    0x2038bfa: je     2038c16
    0x2038bfc: mov    bl,0x1
    0x2038bfe: lea    rcx,[rsp+0x8]
    0x2038c03: mov    rdi,r13
    0x2038c06: mov    esi,r12d
    0x2038c09: mov    edx,r15d
    0x2038c0c: mov    r8d,r14d
    0x2038c0f: call   1ea03e0 <bool GameCore::Congress::Manager::SubmitResolutionDecision<GameCore::UnitOperationTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitOperationTypes const&, int)@plt>
    0x2038c14: jmp    2038c59
    0x2038c16: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2038c1b: mov    rbx,rax
    0x2038c1e: lea    rdi,[rsp+0x10]
    0x2038c23: call   1fa4550 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2038c28: movzx  esi,ax
    0x2038c2b: lea    rdx,[rip+0xdc9093]        # 2e01cc5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x495>
    0x2038c32: mov    rdi,rbx
    0x2038c35: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2038c3a: movzx  eax,ax
    0x2038c3d: mov    DWORD PTR [rsp+0xc],eax
    0x2038c41: lea    rcx,[rsp+0xc]
    0x2038c46: mov    rdi,r13
    0x2038c49: mov    esi,r12d
    0x2038c4c: mov    edx,r15d
    0x2038c4f: mov    r8d,r14d
    0x2038c52: call   1f339a0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::UnitOperationTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitOperationTypes const&, int)@plt>
    0x2038c57: xor    ebx,ebx
    0x2038c59: lea    rdi,[rsp+0x10]
    0x2038c5e: call   1fb94a0 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038c63: mov    eax,ebx
    0x2038c65: add    rsp,0x28
    0x2038c69: pop    rbx
    0x2038c6a: pop    r12
    0x2038c6c: pop    r13
    0x2038c6e: pop    r14
    0x2038c70: pop    r15
    0x2038c72: pop    rbp
    0x2038c73: ret
    0x2038c74: jmp    2038c78
    0x2038c76: jmp    2038c78
    0x2038c78: mov    rbx,rax
    0x2038c7b: lea    rdi,[rsp+0x10]
    0x2038c80: call   1fb94a0 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2038c85: mov    rdi,rbx
    0x2038c88: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2038b80);
}

// XP2 pending 0x20601d0
void LogIt(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes ePlayer, const char * pszMsg) {
    /* XP2 assembly
    0x20601d0: push   rbp
    0x20601d1: push   r15
    0x20601d3: push   r14
    0x20601d5: push   r12
    0x20601d7: push   rbx
    0x20601d8: sub    rsp,0x10
    0x20601dc: mov    rbp,rdx
    0x20601df: mov    r14d,esi
    0x20601e2: mov    rbx,rdi
    0x20601e5: test   rbx,rbx
    0x20601e8: je     2060261
    0x20601ea: mov    rax,QWORD PTR [rbx]
    0x20601ed: mov    rdi,rbx
    0x20601f0: call   QWORD PTR [rax+0x38]
    0x20601f3: test   al,al
    0x20601f5: je     2060261
    0x20601f7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20601fc: mov    rdi,rax
    0x20601ff: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2060204: mov    r15d,eax
    0x2060207: lea    r12,[rsp+0x8]
    0x206020c: mov    rdi,r12
    0x206020f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2060214: test   rbp,rbp
    0x2060217: lea    r8,[rip+0xd9cb34]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x206021e: cmovne r8,rbp
    0x2060222: lea    rsi,[rip+0xda3f74]        # 2e0419d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5fd>
    0x2060229: xor    eax,eax
    0x206022b: mov    rdi,r12
    0x206022e: mov    edx,r15d
    0x2060231: mov    ecx,r14d
    0x2060234: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2060239: mov    rax,QWORD PTR [rbx]
    0x206023c: mov    rbp,QWORD PTR [rax+0x10]
    0x2060240: lea    rdi,[rsp+0x8]
    0x2060245: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x206024a: mov    rcx,rax
    0x206024d: xor    eax,eax
    0x206024f: mov    rdi,rbx
    0x2060252: mov    rsi,rcx
    0x2060255: call   rbp
    0x2060257: lea    rdi,[rsp+0x8]
    0x206025c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2060261: add    rsp,0x10
    0x2060265: pop    rbx
    0x2060266: pop    r12
    0x2060268: pop    r14
    0x206026a: pop    r15
    0x206026c: pop    rbp
    0x206026d: ret
    0x206026e: mov    rbx,rax
    0x2060271: lea    rdi,[rsp+0x8]
    0x2060276: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x206027b: mov    rdi,rbx
    0x206027e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20601d0);
}

// XP2 pending 0x2086db0
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2086db0: push   rbp
    0x2086db1: push   r15
    0x2086db3: push   r14
    0x2086db5: push   r13
    0x2086db7: push   r12
    0x2086db9: push   rbx
    0x2086dba: sub    rsp,0x98
    0x2086dc1: mov    rbp,rdx
    0x2086dc4: mov    QWORD PTR [rsp+0x18],rsi
    0x2086dc9: mov    r12,rdi
    0x2086dcc: xor    esi,esi
    0x2086dce: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2086dd3: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x2086dd8: mov    rbx,rax
    0x2086ddb: mov    rdi,rbp
    0x2086dde: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086de3: mov    edx,0xffffffff
    0x2086de8: mov    rdi,rbx
    0x2086deb: mov    esi,eax
    0x2086ded: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x2086df2: mov    rbx,rax
    0x2086df5: test   rbx,rbx
    0x2086df8: mov    QWORD PTR [rsp+0x38],r12
    0x2086dfd: mov    QWORD PTR [rsp+0x30],rbp
    0x2086e02: mov    QWORD PTR [rsp+0x50],rbx
    0x2086e07: je     2086e19
    0x2086e09: mov    rdi,rbx
    0x2086e0c: call   1ee5120 <GameCore::Emergency::Instance::IsComplete() const@plt>
    0x2086e11: test   al,al
    0x2086e13: je     2086fc6
    0x2086e19: mov    rdi,QWORD PTR [rsp+0x18]
    0x2086e1e: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x2086e23: mov    rbx,rax
    0x2086e26: mov    rdi,rbp
    0x2086e29: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086e2e: mov    ebp,eax
    0x2086e30: lea    r14,[rsp+0x90]
    0x2086e38: mov    rdi,r14
    0x2086e3b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2086e40: mov    edx,0x1
    0x2086e45: mov    r8d,0x5
    0x2086e4b: mov    rdi,rbx
    0x2086e4e: mov    esi,ebp
    0x2086e50: mov    rcx,r14
    0x2086e53: call   1ec3430 <GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes, bool, GameCore::PlotCoord, int) const@plt>
    0x2086e58: test   al,al
    0x2086e5a: je     208704d
    0x2086e60: mov    rdi,QWORD PTR [rsp+0x18]
    0x2086e65: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x2086e6a: mov    rdi,rax
    0x2086e6d: call   1f750b0 <GameCore::AI::Military::GetAllOperations() const@plt>
    0x2086e72: mov    rbx,rax
    0x2086e75: mov    rdi,rbx
    0x2086e78: call   1ecb910 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin() const@plt>
    0x2086e7d: mov    QWORD PTR [rsp+0x20],rax
    0x2086e82: mov    rdi,rbx
    0x2086e85: call   1f50010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end() const@plt>
    0x2086e8a: mov    QWORD PTR [rsp+0x28],rax
    0x2086e8f: lea    rdi,[rsp+0x20]
    0x2086e94: lea    rsi,[rsp+0x28]
    0x2086e99: call   1edbe30 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator const&)@plt>
    0x2086e9e: test   al,al
    0x2086ea0: mov    rbp,QWORD PTR [rsp+0x30]
    0x2086ea5: je     2086fbc
    0x2086eab: lea    r12,[rsp+0x20]
    0x2086eb0: mov    r15,QWORD PTR [rip+0x1a8d261]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2086eb7: nop    WORD PTR [rax+rax*1+0x0]
    0x2086ec0: mov    rdi,r12
    0x2086ec3: call   1e8f560 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2086ec8: mov    rbx,rax
    0x2086ecb: mov    rdi,rbx
    0x2086ece: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x2086ed3: mov    r14d,eax
    0x2086ed6: mov    rdi,rbp
    0x2086ed9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086ede: cmp    r14d,eax
    0x2086ee1: jne    2086f9f
    0x2086ee7: mov    rdi,rbx
    0x2086eea: call   1e1dc20 <GameCore::AI::Operation::Operation::GetTargetType() const@plt>
    0x2086eef: cmp    eax,DWORD PTR [r15]
    0x2086ef2: jne    2086f9f
    0x2086ef8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2086efd: mov    rbp,rax
    0x2086f00: mov    rax,QWORD PTR [rbp+0x0]
    0x2086f04: mov    r14,QWORD PTR [rax+0x78]
    0x2086f08: mov    rdi,rbx
    0x2086f0b: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x2086f10: mov    rdi,rbp
    0x2086f13: mov    rsi,rax
    0x2086f16: call   r14
    0x2086f19: mov    rcx,QWORD PTR [rax]
    0x2086f1c: mov    rdi,rax
    0x2086f1f: call   QWORD PTR [rcx+0x38]
    0x2086f22: lea    rbx,[rsp+0x48]
    0x2086f27: mov    rdi,rbx
    0x2086f2a: mov    rsi,rax
    0x2086f2d: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2086f32: mov    rdi,rbx
    0x2086f35: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2086f3a: test   al,al
    0x2086f3c: je     2086f9a
    0x2086f3e: mov    rdi,QWORD PTR [rsp+0x18]
    0x2086f43: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2086f48: mov    rdi,rax
    0x2086f4b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2086f50: mov    rbx,rax
    0x2086f53: lea    rbp,[rsp+0x88]
    0x2086f5b: mov    rdi,rbp
    0x2086f5e: lea    rsi,[rsp+0x48]
    0x2086f63: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2086f68: mov    rdi,rbx
    0x2086f6b: mov    rsi,rbp
    0x2086f6e: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x2086f73: test   rax,rax
    0x2086f76: je     2086f9a
    0x2086f78: lea    rbx,[rsp+0x40]
    0x2086f7d: mov    rdi,rbx
    0x2086f80: mov    rsi,rax
    0x2086f83: mov    rdx,QWORD PTR [rsp+0x18]
    0x2086f88: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x2086f8d: mov    rdi,QWORD PTR [rsp+0x38]
    0x2086f92: mov    rsi,rbx
    0x2086f95: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2086f9a: mov    rbp,QWORD PTR [rsp+0x30]
    0x2086f9f: mov    rdi,r12
    0x2086fa2: call   1e30650 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator++()@plt>
    0x2086fa7: mov    rdi,r12
    0x2086faa: lea    rsi,[rsp+0x28]
    0x2086faf: call   1edbe30 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator const&)@plt>
    0x2086fb4: test   al,al
    0x2086fb6: jne    2086ec0
    0x2086fbc: mov    r12,QWORD PTR [rsp+0x38]
    0x2086fc1: jmp    208704d
    0x2086fc6: mov    r13,QWORD PTR [rsp+0x18]
    0x2086fcb: mov    rdi,r13
    0x2086fce: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2086fd3: lea    r15,[rsp+0x20]
    0x2086fd8: mov    rdi,r15
    0x2086fdb: mov    rsi,rax
    0x2086fde: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2086fe3: mov    BYTE PTR [rsp+0x48],0x0
    0x2086fe8: mov    rdi,rbx
    0x2086feb: call   1f7b130 <GameCore::Emergency::Instance::GetType() const@plt>
    0x2086ff0: mov    r12d,eax
    0x2086ff3: lea    r14,[rsp+0x78]
    0x2086ff8: mov    rdi,r14
    0x2086ffb: mov    rsi,r15
    0x2086ffe: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2087003: mov    rdi,rbx
    0x2087006: call   1f4fda0 <GameCore::Emergency::Instance::GetTurnsRemaining() const@plt>
    0x208700b: mov    ebx,eax
    0x208700d: mov    rdi,rbp
    0x2087010: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087015: lea    rcx,[rsp+0x48]
    0x208701a: mov    QWORD PTR [rsp+0x8],rcx
    0x208701f: mov    DWORD PTR [rsp],eax
    0x2087022: lea    rbp,[rsp+0x28]
    0x2087027: xor    ecx,ecx
    0x2087029: mov    esi,r12d
    0x208702c: mov    r12,QWORD PTR [rsp+0x38]
    0x2087031: mov    rdi,rbp
    0x2087034: mov    rdx,r14
    0x2087037: mov    r8d,ebx
    0x208703a: mov    r9,r13
    0x208703d: call   1e08280 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)@plt>
    0x2087042: mov    rdi,r12
    0x2087045: mov    rsi,rbp
    0x2087048: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208704d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2087052: mov    rdi,rax
    0x2087055: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x208705a: mov    rbx,rax
    0x208705d: mov    rdi,rbx
    0x2087060: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2087065: mov    rbp,rax
    0x2087068: mov    rdi,rbx
    0x208706b: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2087070: mov    r15,rax
    0x2087073: cmp    rbp,r15
    0x2087076: je     20870d9
    0x2087078: lea    r14,[rsp+0x20]
    0x208707d: nop    DWORD PTR [rax]
    0x2087080: mov    ebx,DWORD PTR [rbp+0x0]
    0x2087083: mov    rdi,QWORD PTR [rsp+0x18]
    0x2087088: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208708d: cmp    ebx,eax
    0x208708f: je     20870d0
    0x2087091: mov    ebx,DWORD PTR [rbp+0x0]
    0x2087094: mov    rdi,QWORD PTR [rsp+0x30]
    0x2087099: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208709e: cmp    ebx,eax
    0x20870a0: je     20870d0
    0x20870a2: mov    esi,DWORD PTR [rbp+0x0]
    0x20870a5: mov    rdi,QWORD PTR [rsp+0x18]
    0x20870aa: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20870af: test   al,al
    0x20870b1: je     20870d0
    0x20870b3: mov    esi,0xa
    0x20870b8: mov    rdi,r14
    0x20870bb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20870c0: mov    rdi,r12
    0x20870c3: mov    rsi,r14
    0x20870c6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20870cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20870d0: add    rbp,0x4
    0x20870d4: cmp    r15,rbp
    0x20870d7: jne    2087080
    0x20870d9: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20870de: mov    rdi,rax
    0x20870e1: call   1ed2ea0 <GameCore::Player::Manager::GetAliveMinorIDs() const@plt>
    0x20870e6: mov    rbx,rax
    0x20870e9: mov    rdi,rbx
    0x20870ec: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20870f1: mov    rbp,rax
    0x20870f4: mov    rdi,rbx
    0x20870f7: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20870fc: mov    r15,rax
    0x20870ff: cmp    rbp,r15
    0x2087102: je     2087169
    0x2087104: lea    r14,[rsp+0x20]
    0x2087109: nop    DWORD PTR [rax+0x0]
    0x2087110: mov    ebx,DWORD PTR [rbp+0x0]
    0x2087113: mov    rdi,QWORD PTR [rsp+0x18]
    0x2087118: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208711d: cmp    ebx,eax
    0x208711f: je     2087160
    0x2087121: mov    ebx,DWORD PTR [rbp+0x0]
    0x2087124: mov    rdi,QWORD PTR [rsp+0x30]
    0x2087129: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208712e: cmp    ebx,eax
    0x2087130: je     2087160
    0x2087132: mov    esi,DWORD PTR [rbp+0x0]
    0x2087135: mov    rdi,QWORD PTR [rsp+0x18]
    0x208713a: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x208713f: test   al,al
    0x2087141: je     2087160
    0x2087143: mov    esi,0x5
    0x2087148: mov    rdi,r14
    0x208714b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087150: mov    rdi,r12
    0x2087153: mov    rsi,r14
    0x2087156: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x208715b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2087160: add    rbp,0x4
    0x2087164: cmp    r15,rbp
    0x2087167: jne    2087110
    0x2087169: mov    rdi,QWORD PTR [rsp+0x18]
    0x208716e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2087173: mov    rdi,rax
    0x2087176: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x208717b: mov    rbx,rax
    0x208717e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2087183: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087188: mov    rdi,rbx
    0x208718b: mov    esi,eax
    0x208718d: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x2087192: lea    rbx,[rsp+0x48]
    0x2087197: mov    rdi,rbx
    0x208719a: mov    rsi,rax
    0x208719d: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x20871a2: mov    rdi,QWORD PTR [rsp+0x50]
    0x20871a7: test   rdi,rdi
    0x20871aa: je     20871e0
    0x20871ac: call   1ee5120 <GameCore::Emergency::Instance::IsComplete() const@plt>
    0x20871b1: test   al,al
    0x20871b3: jne    20871e0
    0x20871b5: lea    rbp,[rsp+0x20]
    0x20871ba: xor    esi,esi
    0x20871bc: mov    rdi,rbp
    0x20871bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20871c4: mov    rdi,rbx
    0x20871c7: mov    rsi,rbp
    0x20871ca: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20871cf: test   al,al
    0x20871d1: cmove  rbp,rbx
    0x20871d5: mov    rdi,rbx
    0x20871d8: mov    rsi,rbp
    0x20871db: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20871e0: lea    rbx,[rsp+0x70]
    0x20871e5: lea    rsi,[rsp+0x48]
    0x20871ea: mov    rdi,rbx
    0x20871ed: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x20871f2: lea    rbp,[rsp+0x20]
    0x20871f7: mov    esi,0x32
    0x20871fc: mov    rdi,rbp
    0x20871ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087204: mov    rdi,rbx
    0x2087207: mov    rsi,rbp
    0x208720a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208720f: test   al,al
    0x2087211: je     2087220
    0x2087213: lea    rsi,[rsp+0x48]
    0x2087218: mov    rdi,r12
    0x208721b: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2087220: mov    rdi,QWORD PTR [rsp+0x18]
    0x2087225: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208722a: mov    rbx,rax
    0x208722d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2087232: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087237: mov    rdi,rbx
    0x208723a: mov    esi,eax
    0x208723c: call   1eb6a80 <GameCore::Player::Diplomacy::GetWarWearinessFrom(GameCore::PlayerTypes) const@plt>
    0x2087241: mov    ebx,eax
    0x2087243: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2087248: mov    rdi,rax
    0x208724b: call   1e5a480 <GameCore::Game::GlobalParameters::WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() const@plt>
    0x2087250: test   eax,eax
    0x2087252: jle    20874a0
    0x2087258: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x208725d: mov    rdi,rax
    0x2087260: call   1e5a480 <GameCore::Game::GlobalParameters::WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() const@plt>
    0x2087265: mov    ecx,eax
    0x2087267: mov    eax,ebx
    0x2087269: cdq
    0x208726a: idiv   ecx
    0x208726c: mov    r12d,eax
    0x208726f: test   r12d,r12d
    0x2087272: jle    20874a0
    0x2087278: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x208727d: mov    rdi,rax
    0x2087280: call   1eeeaa0 <GameCore::Game::GlobalParameters::WAR_WEARINESS_DECAY_PEACE_DECLARED() const@plt>
    0x2087285: xor    ecx,ecx
    0x2087287: sub    ebx,eax
    0x2087289: cmovs  ebx,ecx
    0x208728c: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2087291: mov    rdi,rax
    0x2087294: call   1e5a480 <GameCore::Game::GlobalParameters::WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() const@plt>
    0x2087299: mov    ecx,eax
    0x208729b: mov    eax,ebx
    0x208729d: cdq
    0x208729e: idiv   ecx
    0x20872a0: mov    r15d,eax
    0x20872a3: test   r15d,r15d
    0x20872a6: jle    20873a8
    0x20872ac: mov    DWORD PTR [rsp+0x50],r12d
    0x20872b1: lea    rbp,[rsp+0x40]
    0x20872b6: xor    esi,esi
    0x20872b8: mov    rdi,rbp
    0x20872bb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20872c0: mov    rdi,QWORD PTR [rsp+0x18]
    0x20872c5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20872ca: mov    r14,rax
    0x20872cd: mov    rdi,r14
    0x20872d0: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20872d5: mov    QWORD PTR [rsp+0x20],rax
    0x20872da: mov    rdi,r14
    0x20872dd: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20872e2: mov    QWORD PTR [rsp+0x28],rax
    0x20872e7: lea    rdi,[rsp+0x20]
    0x20872ec: jmp    2087382
    0x20872f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2087300: lea    r12,[rsp+0x20]
    0x2087305: mov    rdi,r12
    0x2087308: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x208730d: mov    ebx,r15d
    0x2087310: mov    r15,rax
    0x2087313: mov    r12,QWORD PTR [rsp+0x18]
    0x2087318: mov    rdi,r12
    0x208731b: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2087320: lea    r14,[rsp+0x68]
    0x2087325: mov    rdi,r14
    0x2087328: mov    rsi,rax
    0x208732b: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2087330: mov    DWORD PTR [rsp],0x4b
    0x2087337: xor    r9d,r9d
    0x208733a: lea    r13,[rsp+0x58]
    0x208733f: mov    rdi,r13
    0x2087342: mov    rsi,r12
    0x2087345: mov    rdx,r15
    0x2087348: mov    r15d,ebx
    0x208734b: mov    ecx,r15d
    0x208734e: mov    r8,r14
    0x2087351: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x2087356: mov    rdi,rbp
    0x2087359: mov    rsi,r13
    0x208735c: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2087361: test   al,al
    0x2087363: mov    rsi,rbp
    0x2087366: cmovne rsi,r13
    0x208736a: mov    rdi,rbp
    0x208736d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2087372: lea    rbx,[rsp+0x20]
    0x2087377: mov    rdi,rbx
    0x208737a: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x208737f: mov    rdi,rbx
    0x2087382: lea    rsi,[rsp+0x28]
    0x2087387: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x208738c: test   al,al
    0x208738e: jne    2087300
    0x2087394: lea    rsi,[rsp+0x40]
    0x2087399: mov    rdi,QWORD PTR [rsp+0x38]
    0x208739e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20873a3: mov    r12d,DWORD PTR [rsp+0x50]
    0x20873a8: sub    r12d,r15d
    0x20873ab: jle    20874a0
    0x20873b1: lea    rbx,[rsp+0x40]
    0x20873b6: xor    esi,esi
    0x20873b8: mov    rdi,rbx
    0x20873bb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20873c0: mov    rdi,QWORD PTR [rsp+0x18]
    0x20873c5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20873ca: mov    r14,rax
    0x20873cd: mov    rdi,r14
    0x20873d0: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20873d5: mov    QWORD PTR [rsp+0x20],rax
    0x20873da: mov    rdi,r14
    0x20873dd: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20873e2: mov    QWORD PTR [rsp+0x28],rax
    0x20873e7: lea    rdi,[rsp+0x20]
    0x20873ec: jmp    208747f
    0x20873f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2087400: lea    r15,[rsp+0x20]
    0x2087405: mov    rdi,r15
    0x2087408: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x208740d: mov    rbp,rax
    0x2087410: mov    r15,QWORD PTR [rsp+0x18]
    0x2087415: mov    rdi,r15
    0x2087418: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x208741d: lea    r14,[rsp+0x60]
    0x2087422: mov    rdi,r14
    0x2087425: mov    rsi,rax
    0x2087428: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x208742d: mov    DWORD PTR [rsp],0x4b
    0x2087434: mov    r9d,0x25
    0x208743a: lea    r13,[rsp+0x58]
    0x208743f: mov    rdi,r13
    0x2087442: mov    rsi,r15
    0x2087445: mov    rdx,rbp
    0x2087448: mov    ecx,r12d
    0x208744b: mov    r8,r14
    0x208744e: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x2087453: mov    rdi,rbx
    0x2087456: mov    rsi,r13
    0x2087459: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208745e: test   al,al
    0x2087460: mov    rsi,rbx
    0x2087463: cmovne rsi,r13
    0x2087467: mov    rdi,rbx
    0x208746a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208746f: lea    rbp,[rsp+0x20]
    0x2087474: mov    rdi,rbp
    0x2087477: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x208747c: mov    rdi,rbp
    0x208747f: lea    rsi,[rsp+0x28]
    0x2087484: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2087489: test   al,al
    0x208748b: jne    2087400
    0x2087491: lea    rsi,[rsp+0x40]
    0x2087496: mov    rdi,QWORD PTR [rsp+0x38]
    0x208749b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20874a0: mov    rdi,QWORD PTR [rsp+0x18]
    0x20874a5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20874aa: mov    rbx,rax
    0x20874ad: mov    rdi,rbx
    0x20874b0: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20874b5: mov    QWORD PTR [rsp+0x20],rax
    0x20874ba: mov    rdi,rbx
    0x20874bd: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20874c2: mov    QWORD PTR [rsp+0x28],rax
    0x20874c7: lea    rdi,[rsp+0x20]
    0x20874cc: lea    rsi,[rsp+0x28]
    0x20874d1: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20874d6: test   al,al
    0x20874d8: je     208759b
    0x20874de: lea    r15,[rsp+0x20]
    0x20874e3: lea    r12,[rsp+0x80]
    0x20874eb: lea    r14,[rsp+0x28]
    0x20874f0: mov    rdi,r15
    0x20874f3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20874f8: mov    rbx,rax
    0x20874fb: mov    rdi,rbx
    0x20874fe: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2087503: mov    ebp,eax
    0x2087505: mov    rdi,QWORD PTR [rsp+0x30]
    0x208750a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208750f: cmp    ebp,eax
    0x2087511: jne    2087580
    0x2087513: mov    esi,0x1
    0x2087518: mov    rdi,rbx
    0x208751b: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x2087520: test   al,al
    0x2087522: je     2087580
    0x2087524: mov    rdi,QWORD PTR [rsp+0x18]
    0x2087529: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x208752e: mov    rdi,rax
    0x2087531: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2087536: mov    rbp,rax
    0x2087539: mov    rdi,r12
    0x208753c: mov    rsi,rbx
    0x208753f: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2087544: mov    rdi,rbp
    0x2087547: mov    rsi,r12
    0x208754a: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x208754f: test   rax,rax
    0x2087552: je     2087580
    0x2087554: lea    rbx,[rsp+0x40]
    0x2087559: mov    rdi,rbx
    0x208755c: mov    rsi,rax
    0x208755f: mov    rdx,QWORD PTR [rsp+0x18]
    0x2087564: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x2087569: mov    rdi,QWORD PTR [rsp+0x38]
    0x208756e: mov    rsi,rbx
    0x2087571: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2087576: cs nop WORD PTR [rax+rax*1+0x0]
    0x2087580: mov    rdi,r15
    0x2087583: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2087588: mov    rdi,r15
    0x208758b: mov    rsi,r14
    0x208758e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2087593: test   al,al
    0x2087595: jne    20874f0
    0x208759b: mov    rdi,QWORD PTR [rsp+0x30]
    0x20875a0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20875a5: mov    rbx,rax
    0x20875a8: mov    rdi,rbx
    0x20875ab: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20875b0: mov    QWORD PTR [rsp+0x20],rax
    0x20875b5: mov    rdi,rbx
    0x20875b8: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20875bd: mov    QWORD PTR [rsp+0x28],rax
    0x20875c2: lea    r12,[rsp+0x20]
    0x20875c7: lea    rsi,[rsp+0x28]
    0x20875cc: mov    rdi,r12
    0x20875cf: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20875d4: test   al,al
    0x20875d6: je     208763b
    0x20875d8: lea    r15,[rsp+0x20]
    0x20875dd: lea    r14,[rsp+0x28]
    0x20875e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20875f0: mov    rdi,r15
    0x20875f3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20875f8: mov    rbp,rax
    0x20875fb: mov    rdi,rbp
    0x20875fe: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2087603: mov    ebx,eax
    0x2087605: mov    rdi,QWORD PTR [rsp+0x18]
    0x208760a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208760f: cmp    ebx,eax
    0x2087611: jne    2087624
    0x2087613: mov    esi,0x1
    0x2087618: mov    rdi,rbp
    0x208761b: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x2087620: test   al,al
    0x2087622: jne    2087695
    0x2087624: mov    rdi,r15
    0x2087627: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x208762c: mov    rdi,r15
    0x208762f: mov    rsi,r14
    0x2087632: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2087637: test   al,al
    0x2087639: jne    20875f0
    0x208763b: lea    rbx,[rsp+0x20]
    0x2087640: xor    esi,esi
    0x2087642: mov    rdi,rbx
    0x2087645: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208764a: lea    rdi,[rsp+0x48]
    0x208764f: mov    rsi,rbx
    0x2087652: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2087657: test   al,al
    0x2087659: je     208766a
    0x208765b: lea    rsi,[rsp+0x48]
    0x2087660: mov    rdi,rbx
    0x2087663: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2087668: jmp    2087674
    0x208766a: xor    esi,esi
    0x208766c: mov    rdi,rbx
    0x208766f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087674: mov    rdi,rbx
    0x2087677: mov    rbp,QWORD PTR [rsp+0x38]
    0x208767c: mov    rsi,rbp
    0x208767f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2087684: test   al,al
    0x2087686: cmove  rbx,rbp
    0x208768a: mov    rdi,rbp
    0x208768d: mov    rsi,rbx
    0x2087690: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2087695: mov    rbp,QWORD PTR [rsp+0x30]
    0x208769a: mov    rdi,QWORD PTR [rsp+0x18]
    0x208769f: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20876a4: mov    rbx,rax
    0x20876a7: mov    rdi,rbp
    0x20876aa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20876af: mov    rdi,rbx
    0x20876b2: mov    esi,eax
    0x20876b4: call   1ee8660 <GameCore::Player::Stats::GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes) const@plt>
    0x20876b9: test   eax,eax
    0x20876bb: jg     20876e0
    0x20876bd: mov    rdi,QWORD PTR [rsp+0x18]
    0x20876c2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20876c7: mov    rbx,rax
    0x20876ca: mov    rdi,rbp
    0x20876cd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20876d2: mov    rdi,rbx
    0x20876d5: mov    esi,eax
    0x20876d7: call   1f8aa10 <GameCore::Player::Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes) const@plt>
    0x20876dc: test   eax,eax
    0x20876de: jle    2087755
    0x20876e0: mov    rdi,QWORD PTR [rsp+0x18]
    0x20876e5: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x20876ea: mov    rdi,rax
    0x20876ed: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x20876f2: test   eax,eax
    0x20876f4: jne    2087715
    0x20876f6: lea    rbx,[rsp+0x20]
    0x20876fb: mov    esi,0x3e8
    0x2087700: mov    rdi,rbx
    0x2087703: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087708: mov    rdi,QWORD PTR [rsp+0x38]
    0x208770d: mov    rsi,rbx
    0x2087710: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2087715: xor    esi,esi
    0x2087717: mov    rdi,r12
    0x208771a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208771f: mov    rdi,r12
    0x2087722: mov    rbp,QWORD PTR [rsp+0x38]
    0x2087727: mov    rsi,rbp
    0x208772a: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208772f: test   al,al
    0x2087731: cmovne r12,rbp
    0x2087735: mov    rdi,rbp
    0x2087738: mov    rsi,r12
    0x208773b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2087740: mov    rax,rbp
    0x2087743: add    rsp,0x98
    0x208774a: pop    rbx
    0x208774b: pop    r12
    0x208774d: pop    r13
    0x208774f: pop    r14
    0x2087751: pop    r15
    0x2087753: pop    rbp
    0x2087754: ret
    0x2087755: mov    rdi,QWORD PTR [rsp+0x18]
    0x208775a: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x208775f: mov    rdi,rax
    0x2087762: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x2087767: test   eax,eax
    0x2087769: mov    rbp,QWORD PTR [rsp+0x38]
    0x208776e: jle    2087740
    0x2087770: mov    rdi,QWORD PTR [rsp+0x18]
    0x2087775: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x208777a: mov    rbx,rax
    0x208777d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2087782: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087787: mov    rdi,rbx
    0x208778a: mov    esi,eax
    0x208778c: call   1ee8660 <GameCore::Player::Stats::GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes) const@plt>
    0x2087791: test   eax,eax
    0x2087793: jne    2087740
    0x2087795: xor    esi,esi
    0x2087797: mov    rdi,r12
    0x208779a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208779f: mov    rdi,rbp
    0x20877a2: mov    rsi,r12
    0x20877a5: jmp    208772a
    */
    xp2::unimplemented(0x2086db0);
}

} // namespace xp2::GameCore::AI

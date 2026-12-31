#pragma once

#include <cstddef>
#include <EASTL/utility.h>
#include <EASTL/vector.h>
#include "CivTech/SDKSources/EASTL/EASTL/functional.h"

namespace Serialization { class OStream; }

namespace Serialization {

template<class ElementType, class ContainerType>
struct SerializeFromSequenceContainer {
    ::Serialization::OStream & m_saveTo;
    ContainerType & m_container;
    // XP2 declaration 0x1fedc60
    // XP2 declaration 0x1feffc0
    // XP2 declaration 0x1ff10b0
    // XP2 declaration 0x1ff3e20
    // XP2 declaration 0x1ff53f0
    // XP2 declaration 0x1ff63c0
    // XP2 declaration 0x1ffc6f0
    // XP2 declaration 0x1ffc780
    // XP2 declaration 0x20055b0
    // XP2 declaration 0x2005e30
    // XP2 declaration 0x2007040
    // XP2 declaration 0x2007110
    // XP2 declaration 0x20094a0
    // XP2 declaration 0x2009530
    // XP2 declaration 0x20095e0
    // XP2 declaration 0x2009710
    // XP2 declaration 0x20419d0
    // XP2 declaration 0x2045690
    // XP2 declaration 0x2047ec0
    // XP2 declaration 0x20490b0
    // XP2 declaration 0x204a290
    // XP2 declaration 0x204b1f0
    // XP2 declaration 0x20737a0
    // XP2 declaration 0x2074900
    // XP2 declaration 0x2078310
    // XP2 declaration 0x20792e0
    // XP2 declaration 0x207a2b0
    // XP2 declaration 0x207dbe0
    // XP2 declaration 0x208f1c0
    // XP2 declaration 0x2097580
    // XP2 declaration 0x2097740
    // XP2 declaration 0x20981b0
    // XP2 declaration 0x2098280
    // XP2 declaration 0x20ad740
    // XP2 declaration 0x20b6310
    // XP2 declaration 0x20b7e40
    // XP2 declaration 0x21197f0
    // XP2 declaration 0x212c190
    // XP2 declaration 0x212c340
    // XP2 declaration 0x2144b10
    // XP2 declaration 0x214fab0
    // XP2 declaration 0x2150040
    // XP2 declaration 0x2155320
    // XP2 declaration 0x2158460
    // XP2 declaration 0x215add0
    // XP2 declaration 0x2168660
    // XP2 declaration 0x2168970
    // XP2 declaration 0x2168e50
    // XP2 declaration 0x2168ee0
    // XP2 declaration 0x216ca60
    // XP2 declaration 0x217ea80
    // XP2 declaration 0x2180f30
    // XP2 declaration 0x218db10
    // XP2 declaration 0x2194da0
    // XP2 declaration 0x21ad040
    // XP2 declaration 0x21b70d0
    // XP2 declaration 0x21bc210
    // XP2 declaration 0x263e320
    // XP2 declaration 0x264e6e0
    // XP2 declaration 0x264f920
    // XP2 declaration 0x2650cc0
    // XP2 declaration 0x26521c0
    // XP2 declaration 0x265d620
    // XP2 declaration 0x26979a0
    // XP2 declaration 0x26a2ba0
    // XP2 declaration 0x26a3a90
    // XP2 declaration 0x26aad50
    // XP2 declaration 0x26baf10
    // XP2 declaration 0x26bc0b0
    // XP2 declaration 0x26bd250
    // XP2 declaration 0x26c6c70
    // XP2 declaration 0x26ce4b0
    // XP2 declaration 0x26ce610
    // XP2 declaration 0x26ce780
    // XP2 declaration 0x26ce8e0
    // XP2 declaration 0x26cea50
    // XP2 declaration 0x26cebb0
    // XP2 declaration 0x26ced20
    // XP2 declaration 0x26ceee0
    // XP2 declaration 0x26cf0a0
    // XP2 declaration 0x26cf260
    // XP2 declaration 0x26cf420
    // XP2 declaration 0x26cf580
    // XP2 declaration 0x26cf6f0
    // XP2 declaration 0x26cf850
    // XP2 declaration 0x26cf9c0
    // XP2 declaration 0x26cfb80
    // XP2 declaration 0x26cfce0
    // XP2 declaration 0x26cfe50
    // XP2 declaration 0x26cffb0
    // XP2 declaration 0x2732600
    // XP2 declaration 0x2733bf0
    // XP2 declaration 0x2735240
    // XP2 declaration 0x2738f30
    // XP2 declaration 0x273a4e0
    // XP2 declaration 0x2818ad0
    // XP2 declaration 0x282a090
    // XP2 declaration 0x282a120
    // XP2 declaration 0x282a1d0
    // XP2 declaration 0x282a2f0
    // XP2 declaration 0x282b860
    // XP2 declaration 0x28365f0
    // XP2 declaration 0x28384e0
    // XP2 declaration 0x28397a0
    // XP2 declaration 0x2860b80
    // XP2 declaration 0x2860c20
    // XP2 declaration 0x286a0b0
    // XP2 declaration 0x286a150
    // XP2 declaration 0x286a1f0
    // XP2 declaration 0x287c1e0
    // XP2 declaration 0x28832c0
    // XP2 declaration 0x2883370
    // XP2 declaration 0x28a4ad0
    // XP2 declaration 0x28a5dc0
    // XP2 declaration 0x28a7090
    // XP2 declaration 0x28a8390
    // XP2 declaration 0x28a9830
    // XP2 declaration 0x28aac60
    // XP2 declaration 0x28b50e0
    // XP2 declaration 0x28c0770
    // XP2 declaration 0x28c0800
    // XP2 declaration 0x28c0890
    // XP2 declaration 0x28c0920
    // XP2 declaration 0x28c5950
    // XP2 declaration 0x28c8d60
    // XP2 declaration 0x2925880
    // XP2 declaration 0x2926d10
    // XP2 declaration 0x2939730
    // XP2 declaration 0x29398c0
    // XP2 declaration 0x29399c0
    // XP2 declaration 0x29447d0
    // XP2 declaration 0x2950af0
    // XP2 declaration 0x2962960
    // XP2 declaration 0x297b140
    // XP2 declaration 0x297cbd0
    // XP2 declaration 0x297eba0
    // XP2 declaration 0x298be70
    // XP2 declaration 0x298cef0
    // XP2 declaration 0x298dde0
    // XP2 declaration 0x298ecc0
    // XP2 declaration 0x2990730
    // XP2 declaration 0x29917b0
    // XP2 declaration 0x2992840
    // XP2 declaration 0x299e770
    // XP2 declaration 0x29a4bc0
    // XP2 declaration 0x29a5b00
    // XP2 declaration 0x29a6a40
    // XP2 declaration 0x29aad70
    // XP2 declaration 0x29ac390
    // XP2 declaration 0x29b50f0
    // XP2 declaration 0x29d6630
    // XP2 declaration 0x29d79f0
    // XP2 declaration 0x29d8e00
    // XP2 declaration 0x29dcfe0
    // XP2 declaration 0x29e1370
    // XP2 declaration 0x2a0a750
    // XP2 declaration 0x2a13bf0
    // XP2 declaration 0x2a17e50
    // XP2 declaration 0x2a17ee0
    // XP2 declaration 0x2a19fe0
    // XP2 declaration 0x2a2e940
    // XP2 declaration 0x2a38100
    // XP2 declaration 0x2a43660
    // XP2 declaration 0x2a4d640
    // XP2 declaration 0x2a53d10
    // XP2 declaration 0x2a5f0d0
    // XP2 declaration 0x2a601c0
    // XP2 declaration 0x2a61c70
    // XP2 declaration 0x2a63560
    // XP2 declaration 0x2a64460
    // XP2 declaration 0x2a69ae0
    // XP2 declaration 0x2a82480
    // XP2 declaration 0x2a87650
    // XP2 declaration 0x2a88550
    // XP2 declaration 0x2a8f2e0
    // XP2 declaration 0x2a90740
    // XP2 declaration 0x2a91b10
    // XP2 declaration 0x2a92a00
    // XP2 declaration 0x2a93bd0
    // XP2 declaration 0x2a95010
    // XP2 declaration 0x2a96420
    // XP2 declaration 0x2a97350
    // XP2 declaration 0x2a981d0
    // XP2 declaration 0x2abf9f0
    // XP2 declaration 0x2ac5250
    // XP2 declaration 0x2ac6170
    // XP2 declaration 0x2ac8d10
    // XP2 declaration 0x2acb5d0
    // XP2 declaration 0x2acd000
    // XP2 declaration 0x2acdf10
    // XP2 declaration 0x2acee20
    // XP2 declaration 0x2acfd10
    // XP2 declaration 0x2ad0bd0
    // XP2 declaration 0x2ad1ac0
    // XP2 declaration 0x2addc30
    // XP2 declaration 0x2ae93a0
    // XP2 declaration 0x2aea7e0
    // XP2 declaration 0x2aebc20
    // XP2 declaration 0x2aecb50
    // XP2 declaration 0x2aeda40
    // XP2 declaration 0x2af5630
    // XP2 declaration 0x2af75f0
    // XP2 declaration 0x2af8b30
    // XP2 declaration 0x2af9f50
    // XP2 declaration 0x2afb400
    // XP2 declaration 0x2afc7e0
    // XP2 declaration 0x2afdc10
    // XP2 declaration 0x2b19940
    // XP2 declaration 0x2b1acc0
    // XP2 declaration 0x2b1bbc0
    // XP2 declaration 0x2b37860
    // XP2 declaration 0x2b44eb0
    // XP2 declaration 0x2b46890
    // XP2 declaration 0x2b47670
    // XP2 declaration 0x2b48450
    // XP2 declaration 0x2b4b9e0
    // XP2 declaration 0x2b4cdb0
    // XP2 declaration 0x2b67350
    // XP2 declaration 0x2b686e0
    // XP2 declaration 0x2b780b0
    // XP2 declaration 0x2b79a90
    // XP2 declaration 0x2b9ff90
    // XP2 declaration 0x2bb3920
    // XP2 declaration 0x2bb4cc0
    // XP2 declaration 0x2bb6020
    // XP2 declaration 0x2bbfca0
    // XP2 declaration 0x2bc0b80
    // XP2 declaration 0x2c16c90
    // XP2 declaration 0x2c16d40
    // XP2 declaration 0x2c38760
    // XP2 declaration 0x2c444f0
    // XP2 declaration 0x2c50010
    // XP2 declaration 0x2c500a0
    // XP2 declaration 0x2c51080
    // XP2 declaration 0x2c641b0
    // XP2 declaration 0x2c64400
    // XP2 declaration 0x2c64810
    // XP2 declaration 0x2c64cb0
    // XP2 declaration 0x2c64f90
    // XP2 declaration 0x2c65270
    // XP2 declaration 0x2c65550
    // XP2 declaration 0x2c65830
    // XP2 declaration 0x2c65be0
    // XP2 declaration 0x2c65ec0
    // XP2 declaration 0x2d033d0
    // XP2 declaration 0x2d034a0
    // XP2 declaration 0x2d20e80
    // XP2 declaration 0x2dcecc0
    // XP2 declaration 0x2dceeb0
    // XP2 declaration 0x2dd9cf0
    // XP2 declaration 0x2dda2a0
    // XP2 declaration 0x2ddbbf0
    // XP2 declaration 0x2ddd3c0
    // XP2 declaration 0x2dde960
    // XP2 declaration 0x2ddfd30
    // XP2 declaration 0x2de1050
    // XP2 declaration 0x2dea5b0
    // XP2 declaration 0x2dea640
    // XP2 declaration 0x2df4c20
    // XP2 declaration 0x2df6170
    // XP2 declaration 0x2df76c0
    SerializeFromSequenceContainer(::Serialization::OStream & saveTo, ContainerType & container);
    // XP2 declaration 0x1fedc90
    // XP2 declaration 0x1fefff0
    // XP2 declaration 0x1ff10e0
    // XP2 declaration 0x1ff3e50
    // XP2 declaration 0x1ff5420
    // XP2 declaration 0x1ff63f0
    // XP2 declaration 0x1ffc720
    // XP2 declaration 0x1ffc7b0
    // XP2 declaration 0x20055e0
    // XP2 declaration 0x2005e60
    // XP2 declaration 0x2007070
    // XP2 declaration 0x2007140
    // XP2 declaration 0x20094d0
    // XP2 declaration 0x2009560
    // XP2 declaration 0x2009610
    // XP2 declaration 0x2009740
    // XP2 declaration 0x2041a00
    // XP2 declaration 0x20456c0
    // XP2 declaration 0x2047ef0
    // XP2 declaration 0x20490e0
    // XP2 declaration 0x204a2c0
    // XP2 declaration 0x204b220
    // XP2 declaration 0x20737d0
    // XP2 declaration 0x2074930
    // XP2 declaration 0x2078340
    // XP2 declaration 0x2079310
    // XP2 declaration 0x207a2e0
    // XP2 declaration 0x207dc10
    // XP2 declaration 0x208f1f0
    // XP2 declaration 0x20975b0
    // XP2 declaration 0x2097770
    // XP2 declaration 0x20981e0
    // XP2 declaration 0x20982b0
    // XP2 declaration 0x20ad770
    // XP2 declaration 0x20b6340
    // XP2 declaration 0x20b7e70
    // XP2 declaration 0x2119820
    // XP2 declaration 0x212c1c0
    // XP2 declaration 0x212c370
    // XP2 declaration 0x2144b40
    // XP2 declaration 0x214fae0
    // XP2 declaration 0x2150070
    // XP2 declaration 0x2155350
    // XP2 declaration 0x2158490
    // XP2 declaration 0x215ae00
    // XP2 declaration 0x2168690
    // XP2 declaration 0x21689a0
    // XP2 declaration 0x2168e80
    // XP2 declaration 0x2168f10
    // XP2 declaration 0x216ca90
    // XP2 declaration 0x217eab0
    // XP2 declaration 0x2180f60
    // XP2 declaration 0x218db40
    // XP2 declaration 0x2194dd0
    // XP2 declaration 0x21ad070
    // XP2 declaration 0x21b7100
    // XP2 declaration 0x21bc240
    // XP2 declaration 0x263e350
    // XP2 declaration 0x264e710
    // XP2 declaration 0x264f950
    // XP2 declaration 0x2650cf0
    // XP2 declaration 0x26521f0
    // XP2 declaration 0x265d650
    // XP2 declaration 0x26979d0
    // XP2 declaration 0x26a2bd0
    // XP2 declaration 0x26a3ac0
    // XP2 declaration 0x26aad80
    // XP2 declaration 0x26baf40
    // XP2 declaration 0x26bc0e0
    // XP2 declaration 0x26bd280
    // XP2 declaration 0x26c6ca0
    // XP2 declaration 0x26ce4e0
    // XP2 declaration 0x26ce640
    // XP2 declaration 0x26ce7b0
    // XP2 declaration 0x26ce910
    // XP2 declaration 0x26cea80
    // XP2 declaration 0x26cebe0
    // XP2 declaration 0x26ced50
    // XP2 declaration 0x26cef10
    // XP2 declaration 0x26cf0d0
    // XP2 declaration 0x26cf290
    // XP2 declaration 0x26cf450
    // XP2 declaration 0x26cf5b0
    // XP2 declaration 0x26cf720
    // XP2 declaration 0x26cf880
    // XP2 declaration 0x26cf9f0
    // XP2 declaration 0x26cfbb0
    // XP2 declaration 0x26cfd10
    // XP2 declaration 0x26cfe80
    // XP2 declaration 0x26cffe0
    // XP2 declaration 0x2732630
    // XP2 declaration 0x2733c20
    // XP2 declaration 0x2735270
    // XP2 declaration 0x2738f60
    // XP2 declaration 0x273a510
    // XP2 declaration 0x2818b00
    // XP2 declaration 0x282a0c0
    // XP2 declaration 0x282a150
    // XP2 declaration 0x282a200
    // XP2 declaration 0x282a320
    // XP2 declaration 0x282b890
    // XP2 declaration 0x2836620
    // XP2 declaration 0x2838510
    // XP2 declaration 0x28397d0
    // XP2 declaration 0x2860bb0
    // XP2 declaration 0x2860c50
    // XP2 declaration 0x286a0e0
    // XP2 declaration 0x286a180
    // XP2 declaration 0x286a220
    // XP2 declaration 0x287c210
    // XP2 declaration 0x28832f0
    // XP2 declaration 0x28833a0
    // XP2 declaration 0x28a4b00
    // XP2 declaration 0x28a5df0
    // XP2 declaration 0x28a70c0
    // XP2 declaration 0x28a83c0
    // XP2 declaration 0x28a9860
    // XP2 declaration 0x28aac90
    // XP2 declaration 0x28b5110
    // XP2 declaration 0x28c07a0
    // XP2 declaration 0x28c0830
    // XP2 declaration 0x28c08c0
    // XP2 declaration 0x28c0950
    // XP2 declaration 0x28c5980
    // XP2 declaration 0x28c8d90
    // XP2 declaration 0x29258b0
    // XP2 declaration 0x2926d40
    // XP2 declaration 0x2939760
    // XP2 declaration 0x29398f0
    // XP2 declaration 0x2939a00
    // XP2 declaration 0x2944800
    // XP2 declaration 0x2950b20
    // XP2 declaration 0x2962990
    // XP2 declaration 0x297b170
    // XP2 declaration 0x297cc00
    // XP2 declaration 0x297ebd0
    // XP2 declaration 0x298bea0
    // XP2 declaration 0x298cf20
    // XP2 declaration 0x298de10
    // XP2 declaration 0x298ecf0
    // XP2 declaration 0x2990760
    // XP2 declaration 0x29917e0
    // XP2 declaration 0x2992870
    // XP2 declaration 0x299e7a0
    // XP2 declaration 0x29a4bf0
    // XP2 declaration 0x29a5b30
    // XP2 declaration 0x29a6a70
    // XP2 declaration 0x29aada0
    // XP2 declaration 0x29ac3c0
    // XP2 declaration 0x29b5120
    // XP2 declaration 0x29d6660
    // XP2 declaration 0x29d7a20
    // XP2 declaration 0x29d8e30
    // XP2 declaration 0x29dd010
    // XP2 declaration 0x29e13a0
    // XP2 declaration 0x2a0a780
    // XP2 declaration 0x2a13c20
    // XP2 declaration 0x2a17e80
    // XP2 declaration 0x2a17f10
    // XP2 declaration 0x2a1a010
    // XP2 declaration 0x2a2e970
    // XP2 declaration 0x2a38130
    // XP2 declaration 0x2a43690
    // XP2 declaration 0x2a4d670
    // XP2 declaration 0x2a53dc0
    // XP2 declaration 0x2a5f100
    // XP2 declaration 0x2a601f0
    // XP2 declaration 0x2a61ca0
    // XP2 declaration 0x2a63590
    // XP2 declaration 0x2a64490
    // XP2 declaration 0x2a69b10
    // XP2 declaration 0x2a824b0
    // XP2 declaration 0x2a87680
    // XP2 declaration 0x2a88580
    // XP2 declaration 0x2a8f310
    // XP2 declaration 0x2a90770
    // XP2 declaration 0x2a91b40
    // XP2 declaration 0x2a92a30
    // XP2 declaration 0x2a93c00
    // XP2 declaration 0x2a95040
    // XP2 declaration 0x2a96450
    // XP2 declaration 0x2a97380
    // XP2 declaration 0x2a98200
    // XP2 declaration 0x2abfa20
    // XP2 declaration 0x2ac5280
    // XP2 declaration 0x2ac61a0
    // XP2 declaration 0x2ac8d40
    // XP2 declaration 0x2acb600
    // XP2 declaration 0x2acd030
    // XP2 declaration 0x2acdf40
    // XP2 declaration 0x2acee50
    // XP2 declaration 0x2acfd40
    // XP2 declaration 0x2ad0c00
    // XP2 declaration 0x2ad1af0
    // XP2 declaration 0x2addc60
    // XP2 declaration 0x2ae93d0
    // XP2 declaration 0x2aea810
    // XP2 declaration 0x2aebc50
    // XP2 declaration 0x2aecb80
    // XP2 declaration 0x2aeda70
    // XP2 declaration 0x2af5660
    // XP2 declaration 0x2af7620
    // XP2 declaration 0x2af8b60
    // XP2 declaration 0x2af9f80
    // XP2 declaration 0x2afb430
    // XP2 declaration 0x2afc810
    // XP2 declaration 0x2afdc40
    // XP2 declaration 0x2b19970
    // XP2 declaration 0x2b1acf0
    // XP2 declaration 0x2b1bbf0
    // XP2 declaration 0x2b37890
    // XP2 declaration 0x2b44ee0
    // XP2 declaration 0x2b468c0
    // XP2 declaration 0x2b476a0
    // XP2 declaration 0x2b48480
    // XP2 declaration 0x2b4ba10
    // XP2 declaration 0x2b4cde0
    // XP2 declaration 0x2b67380
    // XP2 declaration 0x2b68710
    // XP2 declaration 0x2b780e0
    // XP2 declaration 0x2b79ac0
    // XP2 declaration 0x2b9ffc0
    // XP2 declaration 0x2bb3950
    // XP2 declaration 0x2bb4cf0
    // XP2 declaration 0x2bb6050
    // XP2 declaration 0x2bbfcd0
    // XP2 declaration 0x2bc0bb0
    // XP2 declaration 0x2c16cc0
    // XP2 declaration 0x2c16d70
    // XP2 declaration 0x2c38790
    // XP2 declaration 0x2c44520
    // XP2 declaration 0x2c50040
    // XP2 declaration 0x2c500d0
    // XP2 declaration 0x2c510b0
    // XP2 declaration 0x2c641e0
    // XP2 declaration 0x2c64430
    // XP2 declaration 0x2c64840
    // XP2 declaration 0x2c64ce0
    // XP2 declaration 0x2c64fc0
    // XP2 declaration 0x2c652a0
    // XP2 declaration 0x2c65580
    // XP2 declaration 0x2c65860
    // XP2 declaration 0x2c65c10
    // XP2 declaration 0x2c65ef0
    // XP2 declaration 0x2d03400
    // XP2 declaration 0x2d034d0
    // XP2 declaration 0x2d20eb0
    // XP2 declaration 0x2dcecf0
    // XP2 declaration 0x2dceee0
    // XP2 declaration 0x2dd9d20
    // XP2 declaration 0x2dda2d0
    // XP2 declaration 0x2ddbc20
    // XP2 declaration 0x2ddd3f0
    // XP2 declaration 0x2dde990
    // XP2 declaration 0x2ddfd60
    // XP2 declaration 0x2de1080
    // XP2 declaration 0x2dea5e0
    // XP2 declaration 0x2dea670
    // XP2 declaration 0x2df4c50
    // XP2 declaration 0x2df61a0
    // XP2 declaration 0x2df76f0
    void operator()(ElementType & i);
};

} // namespace Serialization

namespace Serialization { class OStream; }

namespace Serialization {

template<class ElementType, class ContainerType>
struct SerializeFromAssociativeContainer {
    ::Serialization::OStream & m_saveTo;
    ContainerType & m_container;
    // XP2 declaration 0x21ad2c0
    // XP2 declaration 0x2699b20
    // XP2 declaration 0x269adc0
    // XP2 declaration 0x2ac77d0
    // XP2 declaration 0x2ad2aa0
    // XP2 declaration 0x2ad3b80
    // XP2 declaration 0x2add810
    // XP2 declaration 0x2add9b0
    // XP2 declaration 0x2addb30
    // XP2 declaration 0x2addd90
    // XP2 declaration 0x2bab7f0
    // XP2 declaration 0x2bab9c0
    SerializeFromAssociativeContainer(::Serialization::OStream & saveTo, ContainerType & container);
    // XP2 declaration 0x21ad2f0
    // XP2 declaration 0x2699b50
    // XP2 declaration 0x269adf0
    // XP2 declaration 0x2ac7810
    // XP2 declaration 0x2ad2ad0
    // XP2 declaration 0x2ad3bb0
    // XP2 declaration 0x2add840
    // XP2 declaration 0x2add9e0
    // XP2 declaration 0x2addb60
    // XP2 declaration 0x2adddc0
    // XP2 declaration 0x2bab820
    // XP2 declaration 0x2bab9f0
    void operator()(const ElementType & i);
};

} // namespace Serialization

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include <EASTL/algorithm.h>

namespace Serialization {

// Linux XP2 RVA 0x29e13b0
template<class First, class Second>
OStream& operator<<(OStream& stream, const eastl::pair<First, Second>& value) {
    stream << value.first;
    stream << value.second;
    return stream;
}

// Linux XP2 RVA 0x29e1550
template<class First, class Second>
IStream& operator>>(IStream& stream, eastl::pair<First, Second>& value) {
    stream >> value.first;
    stream >> value.second;
    return stream;
}

// Linux XP2 RVA 0x1feffc0
template<class ElementType, class ContainerType>
SerializeFromSequenceContainer<ElementType, ContainerType>::SerializeFromSequenceContainer(
    OStream& saveTo, ContainerType& container)
    : m_saveTo(saveTo), m_container(container) {
    m_saveTo << static_cast<unsigned>(container.size());
}

// Linux XP2 RVA 0x1fefff0
template<class ElementType, class ContainerType>
void SerializeFromSequenceContainer<ElementType, ContainerType>::operator()(ElementType& element) {
    m_saveTo << element;
}

// Linux XP2 RVA 0x1fefe20
// Linux XP2 RVA 0x269f2d0
// Linux XP2 RVA 0x269fa60
// Linux XP2 RVA 0x282ae60
// Linux XP2 RVA 0x299f0c0
// Linux XP2 RVA 0x299fc40
// Linux XP2 RVA 0x29a0580
// Linux XP2 RVA 0x2a38a80
// Linux XP2 RVA 0x2a69590
// Linux XP2 RVA 0x2de14e0
template<class T, class Container>
void SerializeToSequenceContainer(IStream& stream, Container& container) {
    container.clear();
    unsigned count = 0;
    stream >> count;
    if (count) {
        container.reserve(count);
        for (unsigned i = 0; i < count; ++i) {
            container.push_back();
            stream >> container.back();
        }
    }
}

// Linux XP2 RVA 0x264f570
// Linux XP2 RVA 0x2af5670
template<class T, class A>
IStream& operator>>(IStream& stream, ::Types::Vector<T, A>& values) {
    SerializeToSequenceContainer<T>(stream, values);
    return stream;
}

// Linux XP2 RVA 0x1feff10
// Linux XP2 RVA 0x264f840
// Linux XP2 RVA 0x2af3f10
template<class T, class A>
OStream& operator<<(OStream& stream, const ::Types::Vector<T, A>& values) {
    using Writer = SerializeFromSequenceContainer<const T, const ::Types::Vector<T, A>>;
    eastl::for_each(values.begin(), values.end(), Writer(stream, values));
    return stream;
}

// Linux XP2 RVA 0x264e060
// Linux XP2 RVA 0x2650680
// Linux XP2 RVA 0x2651af0
// Linux XP2 RVA 0x286b1a0
// Linux XP2 RVA 0x29dc8a0
// Linux XP2 RVA 0x29e13e0
// Linux XP2 RVA 0x2a2e240
template<class T>
IStream& operator>>(IStream& stream, eastl::vector<T>& values) {
    SerializeToSequenceContainer<T>(stream, values);
    return stream;
}

// Linux XP2 RVA 0x264e610
// Linux XP2 RVA 0x2650c10
// Linux XP2 RVA 0x2652110
// Linux XP2 RVA 0x26a2af0
// Linux XP2 RVA 0x26a39e0
// Linux XP2 RVA 0x2868a60
// Linux XP2 RVA 0x29dcf30
// Linux XP2 RVA 0x29e1150
// Linux XP2 RVA 0x2a2e1e0
// Linux XP2 RVA 0x2a37a20
// Linux XP2 RVA 0x2a69a30
template<class T>
OStream& operator<<(OStream& stream, const eastl::vector<T>& values) {
    using Writer = SerializeFromSequenceContainer<const T, const eastl::vector<T>>;
    eastl::for_each(values.begin(), values.end(), Writer(stream, values));
    return stream;
}

} // namespace Serialization

#include <EASTL/hash_map.h>

namespace Serialization {

// Linux XP2 RVA 0x2ba90d0
// Linux XP2 RVA 0x2bab8b0
template<class Key, class Value>
OStream& operator<<(OStream& stream, const eastl::hash_map<Key, Value>& map) {
    using Writer = SerializeFromAssociativeContainer<eastl::pair<Key, Value>,
                                                     const eastl::hash_map<Key, Value>>;
    eastl::for_each(map.begin(), map.end(), Writer(stream, map));
    return stream;
}

// Linux XP2 RVA 0x2bab7f0
// Linux XP2 RVA 0x2bab9c0
template<class ElementType, class ContainerType>
SerializeFromAssociativeContainer<ElementType, ContainerType>::SerializeFromAssociativeContainer(
    OStream& saveTo, ContainerType& container)
    : m_saveTo(saveTo), m_container(container) {
    m_saveTo << static_cast<unsigned>(container.size());
}

// Linux XP2 RVA 0x2bab820
// Linux XP2 RVA 0x2bab9f0
template<class ElementType, class ContainerType>
void SerializeFromAssociativeContainer<ElementType, ContainerType>::operator()(const ElementType& element) {
    m_saveTo << element;
}

} // namespace Serialization

#include "CivTech/Libs/Types/Types_Vector.h"

namespace Serialization {

// Linux XP2 RVA 0x1ff5430
// Linux XP2 RVA 0x264bed0
template<class A, String::Encoding E>
OStream& operator<<(OStream& stream, const String::BasicT<A, E>& value) {
    static_assert(E == String::ASCII || E == String::UTF8, "Expected a byte string");
    const unsigned length = static_cast<unsigned>(value.GetLength());
    stream << length;
    stream.Write(value.c_str(), length);
    return stream;
}

// Linux XP2 RVA 0x1ff4d20
// Linux XP2 RVA 0x264d200
template<class A, String::Encoding E>
IStream& operator>>(IStream& stream, String::BasicT<A, E>& value) {
    static_assert(E == String::ASCII || E == String::UTF8, "Expected a byte string");
    unsigned length;
    stream >> length;
    if (length != 0) {
        if (length <= 2048) {
            auto* bytes = static_cast<char*>(__builtin_alloca(length));
            stream.Read(IStream::ReadRequest(length, 16), bytes, length);
            stream.Block();
            value.Assign(bytes, length);
        } else {
            ::Types::Vector<char, ::Types::LinearAlloc::Default<1, 0>> bytes(length);
            bytes.resize(length);
            stream.Read(IStream::ReadRequest(length, 16), &bytes[0], length);
            stream.Block();
            value.Assign(&bytes[0], length);
        }
    }
    return stream;
}

} // namespace Serialization

#include "CivTech/SDKSources/EASTL/EASTL/vector_map.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include <EASTL/list.h>
#include <EASTL/map.h>

#include <utility>

namespace Serialization {

// Linux XP2 RVA 0x2bb1940
// Linux XP2 RVA 0x269ab20
template<class ElementType, class Container>
void SerializeToAssociativeContainer(IStream& stream, Container& container) {
    container.clear();
    unsigned count = 0;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        ElementType element;
        stream >> element;
        container.insert(element);
    }
}

// Linux XP2 RVA 0x2bb1930
template<class Key, class Value>
IStream& operator>>(IStream& stream, eastl::hash_map<Key, Value>& map) {
    SerializeToAssociativeContainer<eastl::pair<Key, Value>>(stream, map);
    return stream;
}

// Linux XP2 RVA 0x269ab10
template<class Key, class Value>
IStream& operator>>(IStream& stream, eastl::map<Key, Value>& map) {
    SerializeToAssociativeContainer<eastl::pair<Key, Value>>(stream, map);
    return stream;
}

// Linux XP2 RVA 0x21abe80
template<class Key, class Value>
OStream& operator<<(OStream& stream, const eastl::map<Key, Value>& map) {
    using Writer = SerializeFromAssociativeContainer<eastl::pair<Key, Value>, const eastl::map<Key, Value>>;
    eastl::for_each(map.begin(), map.end(), Writer(stream, map));
    return stream;
}

// Linux XP2 RVA 0x2abc770
template<class Key, class Value>
IStream& operator>>(IStream& stream, eastl::vector_map<Key, Value>& map) {
    SerializeToAssociativeContainer<eastl::pair<Key, Value>>(stream, map);
    return stream;
}

// A list has no room to reserve.
// Linux XP2 RVA 0x293a020
// Linux XP2 RVA 0x293a460
template<class T, class Container>
void SerializeToSequenceContainer(IStream& stream, eastl::list<T>& container) {
    container.clear();
    unsigned count = 0;
    stream >> count;
    if (count) {
        for (unsigned i = 0; i < count; ++i) {
            container.push_back();
            stream >> container.back();
        }
    }
}

// Linux XP2 RVA 0x2939c20
// Linux XP2 RVA 0x293a210
template<class T>
IStream& operator>>(IStream& stream, eastl::list<T>& values) {
    SerializeToSequenceContainer<T, eastl::list<T>>(stream, values);
    return stream;
}

// Linux XP2 RVA 0x2938630
// Linux XP2 RVA 0x2938690
template<class T>
OStream& operator<<(OStream& stream, const eastl::list<T>& values) {
    using Writer = SerializeFromSequenceContainer<const T, const eastl::list<T>>;
    eastl::for_each(values.begin(), values.end(), Writer(stream, values));
    return stream;
}

// Linux XP2 RVA 0x21abf00
template<class T, T BITS>
IStream& operator>>(IStream& stream, ::Types::StaticBitField<T, BITS>& bits) {
    unsigned count;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        unsigned bit;
        stream >> bit;
        if (bit < static_cast<unsigned>(BITS)) bits.SetBit(bit);
    }
    return stream;
}

// Linux XP2 RVA 0x2c2aa80
template<class T>
IStream& operator>>(IStream& stream, ::Types::HashTable<T, 1, 0>& table) {
    table.Clear();
    unsigned count = 0;
    stream >> count;
    table.Reserve(count);
    for (unsigned i = 0; i < count; ++i) {
        unsigned key = 0;
        T value;
        stream >> key;
        stream >> value;
        table.Set(key, value);
    }
    return stream;
}

// Linux XP2 RVA 0x2c2a190
template<class T>
OStream& operator<<(OStream& stream, const ::Types::HashTable<T, 1, 0>& table) {
    stream << static_cast<unsigned>(table.size());
    for (auto item = table.begin(); item != table.end(); ++item) {
        stream << static_cast<unsigned>(item.key());
        stream << item.value();
    }
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Array.h"

namespace Serialization {

// XP2 uses free overloads for nested containers, ahead of the scalar
// stream member templates. Keep the non-type arguments in their ABI order.
template<class T, class A>
OStream& operator<<(OStream&, const ::Types::Vector<T, A>&);
template<class T, class A>
IStream& operator>>(IStream&, ::Types::Vector<T, A>&);
template<class T, size_t N>
OStream& operator<<(OStream&, const ::Types::StaticArray<T, N>&);
template<class T, size_t N>
IStream& operator>>(IStream&, ::Types::StaticArray<T, N>&);
template<class T, class C, const C& (*F)()>
OStream& operator<<(OStream&, const GameCore::IndexList<T, C, F, void>&);
template<class T, class C, const C& (*F)()>
IStream& operator>>(IStream&, GameCore::IndexList<T, C, F, void>&);

} // namespace Serialization

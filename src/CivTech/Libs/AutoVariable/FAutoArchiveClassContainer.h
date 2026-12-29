#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
class FAutoVariableBase;
class FGameSyncInterface;

#include "CivTech/Libs/AutoVariable/FAutoVariableTypes.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

template<class ClassType>
class FAutoArchiveClassContainerBase : public FAutoArchive {
    ClassType & m_classInstance;
public:
    // XP2 declaration 0x1fe85c0
    // XP2 declaration 0x2019350
    // XP2 declaration 0x2021c00
    // XP2 declaration 0x203f710
    // XP2 declaration 0x20714c0
    // XP2 declaration 0x20a9190
    // XP2 declaration 0x20b49c0
    // XP2 declaration 0x20ba910
    // XP2 declaration 0x2104aa0
    // XP2 declaration 0x211aa30
    // XP2 declaration 0x212a430
    // XP2 declaration 0x213d7f0
    // XP2 declaration 0x2143b60
    // XP2 declaration 0x2151a00
    // XP2 declaration 0x216a710
    // XP2 declaration 0x217b080
    // XP2 declaration 0x218a970
    // XP2 declaration 0x21a3fb0
    // XP2 declaration 0x21ad930
    // XP2 declaration 0x21ba390
    // XP2 declaration 0x24433b0
    // XP2 declaration 0x264d340
    // XP2 declaration 0x265b9a0
    // XP2 declaration 0x2691120
    // XP2 declaration 0x2698a10
    // XP2 declaration 0x269fe90
    // XP2 declaration 0x26a8fb0
    // XP2 declaration 0x26b9410
    // XP2 declaration 0x26e64f0
    // XP2 declaration 0x2833940
    // XP2 declaration 0x287a3a0
    // XP2 declaration 0x288d300
    // XP2 declaration 0x2921c40
    // XP2 declaration 0x293ed20
    // XP2 declaration 0x294ee90
    // XP2 declaration 0x29615b0
    // XP2 declaration 0x2975db0
    // XP2 declaration 0x297bdb0
    // XP2 declaration 0x298a680
    // XP2 declaration 0x29a0a50
    // XP2 declaration 0x29ab320
    // XP2 declaration 0x29b3d80
    // XP2 declaration 0x29d4bc0
    // XP2 declaration 0x29dbbb0
    // XP2 declaration 0x2a025f0
    // XP2 declaration 0x2a09390
    // XP2 declaration 0x2a145f0
    // XP2 declaration 0x2a18920
    // XP2 declaration 0x2a1c730
    // XP2 declaration 0x2a2ef80
    // XP2 declaration 0x2a4a210
    // XP2 declaration 0x2a56c70
    // XP2 declaration 0x2a5e300
    // XP2 declaration 0x2a67e60
    // XP2 declaration 0x2a6c690
    // XP2 declaration 0x2a83e00
    // XP2 declaration 0x2ac0200
    // XP2 declaration 0x2ae60a0
    // XP2 declaration 0x2aeef30
    // XP2 declaration 0x2af57f0
    // XP2 declaration 0x2b07e40
    // XP2 declaration 0x2b0e6a0
    // XP2 declaration 0x2b157a0
    // XP2 declaration 0x2b1d5d0
    // XP2 declaration 0x2b25d90
    // XP2 declaration 0x2b3d4c0
    // XP2 declaration 0x2b558d0
    // XP2 declaration 0x2b5cdc0
    // XP2 declaration 0x2b62d70
    // XP2 declaration 0x2b752f0
    // XP2 declaration 0x2b85860
    // XP2 declaration 0x2b8e8f0
    // XP2 declaration 0x2b98d20
    // XP2 declaration 0x2b9d110
    // XP2 declaration 0x2bac9a0
    // XP2 declaration 0x2bbceb0
    // XP2 declaration 0x2bc6820
    // XP2 declaration 0x2bfefc0
    // XP2 declaration 0x2c02c40
    // XP2 declaration 0x2c0db20
    // XP2 declaration 0x2c1cf00
    // XP2 declaration 0x2c511a0
    // XP2 declaration 0x2dcf580
    // XP2 declaration 0x2dda930
    // XP2 declaration 0x2dec6a0
    // XP2 declaration 0x2df3800
    FAutoArchiveClassContainerBase(ClassType & owner, const AutoVariableString & typeName, FGameSyncInterface * gameSyncManager);
    ClassType & owner();
    const ClassType & owner() const;
    // XP2 declaration 0x1fe8620
    // XP2 declaration 0x20193b0
    // XP2 declaration 0x2021c60
    // XP2 declaration 0x203f770
    // XP2 declaration 0x2071520
    // XP2 declaration 0x20a91f0
    // XP2 declaration 0x20b4a20
    // XP2 declaration 0x20ba970
    // XP2 declaration 0x2104b00
    // XP2 declaration 0x211aa90
    // XP2 declaration 0x212a490
    // XP2 declaration 0x213d850
    // XP2 declaration 0x2143bc0
    // XP2 declaration 0x2151a60
    // XP2 declaration 0x216a770
    // XP2 declaration 0x217b0e0
    // XP2 declaration 0x218a9d0
    // XP2 declaration 0x21a4010
    // XP2 declaration 0x21ad990
    // XP2 declaration 0x21ba3f0
    // XP2 declaration 0x2443410
    // XP2 declaration 0x264d3a0
    // XP2 declaration 0x265ba00
    // XP2 declaration 0x2691180
    // XP2 declaration 0x2698a70
    // XP2 declaration 0x269fef0
    // XP2 declaration 0x26a9010
    // XP2 declaration 0x26b9470
    // XP2 declaration 0x26e6550
    // XP2 declaration 0x28339a0
    // XP2 declaration 0x287a400
    // XP2 declaration 0x288d360
    // XP2 declaration 0x2921ca0
    // XP2 declaration 0x293ed80
    // XP2 declaration 0x294eef0
    // XP2 declaration 0x2961610
    // XP2 declaration 0x2975e10
    // XP2 declaration 0x297be10
    // XP2 declaration 0x298a6e0
    // XP2 declaration 0x29a0ab0
    // XP2 declaration 0x29ab380
    // XP2 declaration 0x29b3de0
    // XP2 declaration 0x29d4c20
    // XP2 declaration 0x29dbc10
    // XP2 declaration 0x2a02650
    // XP2 declaration 0x2a093f0
    // XP2 declaration 0x2a14650
    // XP2 declaration 0x2a18980
    // XP2 declaration 0x2a1c790
    // XP2 declaration 0x2a2efe0
    // XP2 declaration 0x2a4a270
    // XP2 declaration 0x2a56cd0
    // XP2 declaration 0x2a5e360
    // XP2 declaration 0x2a67ec0
    // XP2 declaration 0x2a6c6f0
    // XP2 declaration 0x2a83e60
    // XP2 declaration 0x2ac0260
    // XP2 declaration 0x2ae6100
    // XP2 declaration 0x2aeef90
    // XP2 declaration 0x2af5850
    // XP2 declaration 0x2b07ea0
    // XP2 declaration 0x2b0e700
    // XP2 declaration 0x2b15800
    // XP2 declaration 0x2b1d630
    // XP2 declaration 0x2b25df0
    // XP2 declaration 0x2b3d520
    // XP2 declaration 0x2b55930
    // XP2 declaration 0x2b5ce20
    // XP2 declaration 0x2b62dd0
    // XP2 declaration 0x2b75350
    // XP2 declaration 0x2b858c0
    // XP2 declaration 0x2b8e950
    // XP2 declaration 0x2b98d80
    // XP2 declaration 0x2b9d170
    // XP2 declaration 0x2baca00
    // XP2 declaration 0x2bbcf10
    // XP2 declaration 0x2bc6880
    // XP2 declaration 0x2bff020
    // XP2 declaration 0x2c02ca0
    // XP2 declaration 0x2c0db80
    // XP2 declaration 0x2c1cf60
    // XP2 declaration 0x2c51200
    // XP2 declaration 0x2dcf5e0
    // XP2 declaration 0x2dda990
    // XP2 declaration 0x2dec700
    // XP2 declaration 0x2df3860
    virtual const AutoVariableString * getVariableName(const FAutoVariableBase & var) const;
    // XP2 declaration 0x1fe86d0
    // XP2 declaration 0x2019460
    // XP2 declaration 0x2021d10
    // XP2 declaration 0x203f820
    // XP2 declaration 0x20715d0
    // XP2 declaration 0x20a92a0
    // XP2 declaration 0x20b4ad0
    // XP2 declaration 0x20baa20
    // XP2 declaration 0x2104bb0
    // XP2 declaration 0x211ab40
    // XP2 declaration 0x212a540
    // XP2 declaration 0x213d900
    // XP2 declaration 0x2143c70
    // XP2 declaration 0x2151b10
    // XP2 declaration 0x216a820
    // XP2 declaration 0x217b190
    // XP2 declaration 0x218aa80
    // XP2 declaration 0x21a40c0
    // XP2 declaration 0x21ada40
    // XP2 declaration 0x21ba4a0
    // XP2 declaration 0x24434c0
    // XP2 declaration 0x264d450
    // XP2 declaration 0x265bab0
    // XP2 declaration 0x2691230
    // XP2 declaration 0x2698b20
    // XP2 declaration 0x269ffa0
    // XP2 declaration 0x26a90c0
    // XP2 declaration 0x26b9520
    // XP2 declaration 0x26e6600
    // XP2 declaration 0x2833a50
    // XP2 declaration 0x287a4b0
    // XP2 declaration 0x288d410
    // XP2 declaration 0x2921d50
    // XP2 declaration 0x293ee30
    // XP2 declaration 0x294efa0
    // XP2 declaration 0x29616c0
    // XP2 declaration 0x2975ec0
    // XP2 declaration 0x297bec0
    // XP2 declaration 0x298a790
    // XP2 declaration 0x29a0b60
    // XP2 declaration 0x29ab430
    // XP2 declaration 0x29b3e90
    // XP2 declaration 0x29d4cd0
    // XP2 declaration 0x29dbcc0
    // XP2 declaration 0x2a02700
    // XP2 declaration 0x2a094a0
    // XP2 declaration 0x2a14700
    // XP2 declaration 0x2a18a30
    // XP2 declaration 0x2a1c840
    // XP2 declaration 0x2a2f090
    // XP2 declaration 0x2a4a320
    // XP2 declaration 0x2a56d80
    // XP2 declaration 0x2a5e410
    // XP2 declaration 0x2a67f70
    // XP2 declaration 0x2a6c7a0
    // XP2 declaration 0x2a83f10
    // XP2 declaration 0x2ac0310
    // XP2 declaration 0x2ae61b0
    // XP2 declaration 0x2aef040
    // XP2 declaration 0x2af5900
    // XP2 declaration 0x2b07f50
    // XP2 declaration 0x2b0e7b0
    // XP2 declaration 0x2b158b0
    // XP2 declaration 0x2b1d6e0
    // XP2 declaration 0x2b25ea0
    // XP2 declaration 0x2b3d5d0
    // XP2 declaration 0x2b559e0
    // XP2 declaration 0x2b5ced0
    // XP2 declaration 0x2b62e80
    // XP2 declaration 0x2b75400
    // XP2 declaration 0x2b85970
    // XP2 declaration 0x2b8ea00
    // XP2 declaration 0x2b98e30
    // XP2 declaration 0x2b9d220
    // XP2 declaration 0x2bacab0
    // XP2 declaration 0x2bbcfc0
    // XP2 declaration 0x2bc6930
    // XP2 declaration 0x2bff0d0
    // XP2 declaration 0x2c02d50
    // XP2 declaration 0x2c0dc30
    // XP2 declaration 0x2c1d010
    // XP2 declaration 0x2c512b0
    // XP2 declaration 0x2dcf690
    // XP2 declaration 0x2ddaa40
    // XP2 declaration 0x2dec7b0
    // XP2 declaration 0x2df3910
    virtual void setVariableName(const FAutoVariableBase & var, const AutoVariableString & name);
protected:
    // XP2 declaration 0x1fe87c0
    // XP2 declaration 0x2019550
    // XP2 declaration 0x2021e00
    // XP2 declaration 0x203f910
    // XP2 declaration 0x20716c0
    // XP2 declaration 0x20a9390
    // XP2 declaration 0x20b4bc0
    // XP2 declaration 0x20bab10
    // XP2 declaration 0x2104ca0
    // XP2 declaration 0x211ac30
    // XP2 declaration 0x212a630
    // XP2 declaration 0x213d9f0
    // XP2 declaration 0x2143d60
    // XP2 declaration 0x2151c00
    // XP2 declaration 0x216a910
    // XP2 declaration 0x217b280
    // XP2 declaration 0x218ab70
    // XP2 declaration 0x21a41b0
    // XP2 declaration 0x21adb30
    // XP2 declaration 0x21ba590
    // XP2 declaration 0x24435b0
    // XP2 declaration 0x264d540
    // XP2 declaration 0x265bba0
    // XP2 declaration 0x2691320
    // XP2 declaration 0x2698c10
    // XP2 declaration 0x26a0090
    // XP2 declaration 0x26a91b0
    // XP2 declaration 0x26b9610
    // XP2 declaration 0x26e66f0
    // XP2 declaration 0x2833b40
    // XP2 declaration 0x287a5a0
    // XP2 declaration 0x288d500
    // XP2 declaration 0x2921e40
    // XP2 declaration 0x293ef20
    // XP2 declaration 0x294f090
    // XP2 declaration 0x29617b0
    // XP2 declaration 0x2975fb0
    // XP2 declaration 0x297bfb0
    // XP2 declaration 0x298a880
    // XP2 declaration 0x29a0c50
    // XP2 declaration 0x29ab520
    // XP2 declaration 0x29b3f80
    // XP2 declaration 0x29d4dc0
    // XP2 declaration 0x29dbdb0
    // XP2 declaration 0x2a027f0
    // XP2 declaration 0x2a09590
    // XP2 declaration 0x2a147f0
    // XP2 declaration 0x2a18b20
    // XP2 declaration 0x2a1c930
    // XP2 declaration 0x2a2f180
    // XP2 declaration 0x2a4a410
    // XP2 declaration 0x2a56e70
    // XP2 declaration 0x2a5e500
    // XP2 declaration 0x2a68060
    // XP2 declaration 0x2a6c890
    // XP2 declaration 0x2a84000
    // XP2 declaration 0x2ac0400
    // XP2 declaration 0x2ae62a0
    // XP2 declaration 0x2aef130
    // XP2 declaration 0x2af59f0
    // XP2 declaration 0x2b08040
    // XP2 declaration 0x2b0e8a0
    // XP2 declaration 0x2b159a0
    // XP2 declaration 0x2b1d7d0
    // XP2 declaration 0x2b25f90
    // XP2 declaration 0x2b3d6c0
    // XP2 declaration 0x2b55ad0
    // XP2 declaration 0x2b5cfc0
    // XP2 declaration 0x2b62f70
    // XP2 declaration 0x2b754f0
    // XP2 declaration 0x2b85a60
    // XP2 declaration 0x2b8eaf0
    // XP2 declaration 0x2b98f20
    // XP2 declaration 0x2b9d310
    // XP2 declaration 0x2bacba0
    // XP2 declaration 0x2bbd0b0
    // XP2 declaration 0x2bc6a20
    // XP2 declaration 0x2bff1c0
    // XP2 declaration 0x2c02e40
    // XP2 declaration 0x2c0dd20
    // XP2 declaration 0x2c1d100
    // XP2 declaration 0x2c513a0
    // XP2 declaration 0x2dcf780
    // XP2 declaration 0x2ddab30
    // XP2 declaration 0x2dec8a0
    // XP2 declaration 0x2df3a00
    AutoVariableNameMap * getNames() const;
};

class AutoVariableString;
class FAutoVariableBase;
class FGameSyncInterface;

template<class ClassType>
class FAutoArchiveClassContainer : public FAutoArchiveClassContainerBase<ClassType> {
public:
    // XP2 declaration 0x1fe2b80
    // XP2 declaration 0x2018e30
    // XP2 declaration 0x201fae0
    // XP2 declaration 0x2036d50
    // XP2 declaration 0x206c540
    // XP2 declaration 0x20a8540
    // XP2 declaration 0x20b3ea0
    // XP2 declaration 0x20ba800
    // XP2 declaration 0x2100b10
    // XP2 declaration 0x21190a0
    // XP2 declaration 0x2126d10
    // XP2 declaration 0x213c5e0
    // XP2 declaration 0x2142930
    // XP2 declaration 0x214e130
    // XP2 declaration 0x2166f90
    // XP2 declaration 0x2179700
    // XP2 declaration 0x21896c0
    // XP2 declaration 0x21a3150
    // XP2 declaration 0x21ac110
    // XP2 declaration 0x21b99f0
    // XP2 declaration 0x241c020
    // XP2 declaration 0x264c140
    // XP2 declaration 0x265a440
    // XP2 declaration 0x2661ef0
    // XP2 declaration 0x2697320
    // XP2 declaration 0x269e8c0
    // XP2 declaration 0x26a8360
    // XP2 declaration 0x26b7770
    // XP2 declaration 0x26e54a0
    // XP2 declaration 0x2831f60
    // XP2 declaration 0x28789a0
    // XP2 declaration 0x288cf30
    // XP2 declaration 0x2920fc0
    // XP2 declaration 0x293de90
    // XP2 declaration 0x294ea00
    // XP2 declaration 0x2960e30
    // XP2 declaration 0x2974170
    // XP2 declaration 0x297a6b0
    // XP2 declaration 0x2987620
    // XP2 declaration 0x299d840
    // XP2 declaration 0x29aa810
    // XP2 declaration 0x29b3350
    // XP2 declaration 0x29d3890
    // XP2 declaration 0x29db490
    // XP2 declaration 0x2a01f80
    // XP2 declaration 0x2a08fb0
    // XP2 declaration 0x2a13310
    // XP2 declaration 0x2a177f0
    // XP2 declaration 0x2a1c250
    // XP2 declaration 0x2a2e2d0
    // XP2 declaration 0x2a48f60
    // XP2 declaration 0x2a56b60
    // XP2 declaration 0x2a5bef0
    // XP2 declaration 0x2a67470
    // XP2 declaration 0x2a6c4f0
    // XP2 declaration 0x2a7f1d0
    // XP2 declaration 0x2ab5330
    // XP2 declaration 0x2ae3560
    // XP2 declaration 0x2aeed30
    // XP2 declaration 0x2af4240
    // XP2 declaration 0x2b07900
    // XP2 declaration 0x2b0d1b0
    // XP2 declaration 0x2b13ee0
    // XP2 declaration 0x2b1d420
    // XP2 declaration 0x2b252f0
    // XP2 declaration 0x2b32f60
    // XP2 declaration 0x2b55740
    // XP2 declaration 0x2b5cd90
    // XP2 declaration 0x2b61cd0
    // XP2 declaration 0x2b74200
    // XP2 declaration 0x2b84ee0
    // XP2 declaration 0x2b8df40
    // XP2 declaration 0x2b983d0
    // XP2 declaration 0x2b9c560
    // XP2 declaration 0x2ba97e0
    // XP2 declaration 0x2bbc180
    // XP2 declaration 0x2bc65f0
    // XP2 declaration 0x2bfcd40
    // XP2 declaration 0x2bfd3d0
    // XP2 declaration 0x2c0d0b0
    // XP2 declaration 0x2c1c860
    // XP2 declaration 0x2c4ece0
    // XP2 declaration 0x2dce6c0
    // XP2 declaration 0x2dd88a0
    // XP2 declaration 0x2de9da0
    // XP2 declaration 0x2df22d0
    FAutoArchiveClassContainer(ClassType & owner, const AutoVariableString & typeName, FGameSyncInterface * gameSyncManager);
    // XP2 declaration 0x1fe8790
    // XP2 declaration 0x2019520
    // XP2 declaration 0x2021dd0
    // XP2 declaration 0x203f8e0
    // XP2 declaration 0x2071690
    // XP2 declaration 0x20a9360
    // XP2 declaration 0x20b4b90
    // XP2 declaration 0x20baae0
    // XP2 declaration 0x2104c70
    // XP2 declaration 0x211ac00
    // XP2 declaration 0x212a600
    // XP2 declaration 0x213d9c0
    // XP2 declaration 0x2143d30
    // XP2 declaration 0x2151bd0
    // XP2 declaration 0x216a8e0
    // XP2 declaration 0x217b250
    // XP2 declaration 0x218ab40
    // XP2 declaration 0x21a4180
    // XP2 declaration 0x21adb00
    // XP2 declaration 0x21ba560
    // XP2 declaration 0x2443580
    // XP2 declaration 0x264d510
    // XP2 declaration 0x265bb70
    // XP2 declaration 0x26912f0
    // XP2 declaration 0x2698be0
    // XP2 declaration 0x26a0060
    // XP2 declaration 0x26a9180
    // XP2 declaration 0x26b95e0
    // XP2 declaration 0x26e66c0
    // XP2 declaration 0x2833b10
    // XP2 declaration 0x287a570
    // XP2 declaration 0x288d4d0
    // XP2 declaration 0x2921e10
    // XP2 declaration 0x293eef0
    // XP2 declaration 0x294f060
    // XP2 declaration 0x2961780
    // XP2 declaration 0x2975f80
    // XP2 declaration 0x297bf80
    // XP2 declaration 0x298a850
    // XP2 declaration 0x29a0c20
    // XP2 declaration 0x29ab4f0
    // XP2 declaration 0x29b3f50
    // XP2 declaration 0x29d4d90
    // XP2 declaration 0x29dbd80
    // XP2 declaration 0x2a027c0
    // XP2 declaration 0x2a09560
    // XP2 declaration 0x2a147c0
    // XP2 declaration 0x2a18af0
    // XP2 declaration 0x2a1c900
    // XP2 declaration 0x2a2f150
    // XP2 declaration 0x2a4a3e0
    // XP2 declaration 0x2a56e40
    // XP2 declaration 0x2a5e4d0
    // XP2 declaration 0x2a68030
    // XP2 declaration 0x2a6c860
    // XP2 declaration 0x2a83fd0
    // XP2 declaration 0x2ac03d0
    // XP2 declaration 0x2ae6270
    // XP2 declaration 0x2aef100
    // XP2 declaration 0x2af59c0
    // XP2 declaration 0x2b08010
    // XP2 declaration 0x2b0e870
    // XP2 declaration 0x2b15970
    // XP2 declaration 0x2b1d7a0
    // XP2 declaration 0x2b25f60
    // XP2 declaration 0x2b3d690
    // XP2 declaration 0x2b55aa0
    // XP2 declaration 0x2b5cf90
    // XP2 declaration 0x2b62f40
    // XP2 declaration 0x2b754c0
    // XP2 declaration 0x2b85a30
    // XP2 declaration 0x2b8eac0
    // XP2 declaration 0x2b98ef0
    // XP2 declaration 0x2b9d2e0
    // XP2 declaration 0x2bacb70
    // XP2 declaration 0x2bbd080
    // XP2 declaration 0x2bc69f0
    // XP2 declaration 0x2bff190
    // XP2 declaration 0x2c02e10
    // XP2 declaration 0x2c0dcf0
    // XP2 declaration 0x2c1d0d0
    // XP2 declaration 0x2c51370
    // XP2 declaration 0x2dcf750
    // XP2 declaration 0x2ddab00
    // XP2 declaration 0x2dec870
    // XP2 declaration 0x2df39d0
    virtual AutoVariableString debugDump(const FAutoVariableBase & var) const;
    // XP2 declaration 0x1fe87a0
    // XP2 declaration 0x2019530
    // XP2 declaration 0x2021de0
    // XP2 declaration 0x203f8f0
    // XP2 declaration 0x20716a0
    // XP2 declaration 0x20a9370
    // XP2 declaration 0x20b4ba0
    // XP2 declaration 0x20baaf0
    // XP2 declaration 0x2104c80
    // XP2 declaration 0x211ac10
    // XP2 declaration 0x212a610
    // XP2 declaration 0x213d9d0
    // XP2 declaration 0x2143d40
    // XP2 declaration 0x2151be0
    // XP2 declaration 0x216a8f0
    // XP2 declaration 0x217b260
    // XP2 declaration 0x218ab50
    // XP2 declaration 0x21a4190
    // XP2 declaration 0x21adb10
    // XP2 declaration 0x21ba570
    // XP2 declaration 0x2443590
    // XP2 declaration 0x264d520
    // XP2 declaration 0x265bb80
    // XP2 declaration 0x2691300
    // XP2 declaration 0x2698bf0
    // XP2 declaration 0x26a0070
    // XP2 declaration 0x26a9190
    // XP2 declaration 0x26b95f0
    // XP2 declaration 0x26e66d0
    // XP2 declaration 0x2833b20
    // XP2 declaration 0x287a580
    // XP2 declaration 0x288d4e0
    // XP2 declaration 0x2921e20
    // XP2 declaration 0x293ef00
    // XP2 declaration 0x294f070
    // XP2 declaration 0x2961790
    // XP2 declaration 0x2975f90
    // XP2 declaration 0x297bf90
    // XP2 declaration 0x298a860
    // XP2 declaration 0x29a0c30
    // XP2 declaration 0x29ab500
    // XP2 declaration 0x29b3f60
    // XP2 declaration 0x29d4da0
    // XP2 declaration 0x29dbd90
    // XP2 declaration 0x2a027d0
    // XP2 declaration 0x2a09570
    // XP2 declaration 0x2a147d0
    // XP2 declaration 0x2a18b00
    // XP2 declaration 0x2a1c910
    // XP2 declaration 0x2a2f160
    // XP2 declaration 0x2a4a3f0
    // XP2 declaration 0x2a56e50
    // XP2 declaration 0x2a5e4e0
    // XP2 declaration 0x2a68040
    // XP2 declaration 0x2a6c870
    // XP2 declaration 0x2a83fe0
    // XP2 declaration 0x2ac03e0
    // XP2 declaration 0x2ae6280
    // XP2 declaration 0x2aef110
    // XP2 declaration 0x2af59d0
    // XP2 declaration 0x2b08020
    // XP2 declaration 0x2b0e880
    // XP2 declaration 0x2b15980
    // XP2 declaration 0x2b1d7b0
    // XP2 declaration 0x2b25f70
    // XP2 declaration 0x2b3d6a0
    // XP2 declaration 0x2b55ab0
    // XP2 declaration 0x2b5cfa0
    // XP2 declaration 0x2b62f50
    // XP2 declaration 0x2b754d0
    // XP2 declaration 0x2b85a40
    // XP2 declaration 0x2b8ead0
    // XP2 declaration 0x2b98f00
    // XP2 declaration 0x2b9d2f0
    // XP2 declaration 0x2bacb80
    // XP2 declaration 0x2bbd090
    // XP2 declaration 0x2bc6a00
    // XP2 declaration 0x2bff1a0
    // XP2 declaration 0x2c02e20
    // XP2 declaration 0x2c0dd00
    // XP2 declaration 0x2c1d0e0
    // XP2 declaration 0x2c51380
    // XP2 declaration 0x2dcf760
    // XP2 declaration 0x2ddab10
    // XP2 declaration 0x2dec880
    // XP2 declaration 0x2df39e0
    virtual AutoVariableString stackTraceRemark(const FAutoVariableBase & var) const;
};

#include <algorithm>

unsigned int FAutoArchive_CreateClassNameMap();
AutoVariableNameMap* FAutoArchive_GetClassNameMap(unsigned int mapID);

// Linux XP2 RVA 0x2a67e60
template<class ClassType>
FAutoArchiveClassContainerBase<ClassType>::FAutoArchiveClassContainerBase(
    ClassType& owner, const AutoVariableString& typeName, FGameSyncInterface* gameSyncManager)
    : FAutoArchive(typeName, gameSyncManager), m_classInstance(owner) {}

// Linux XP2 RVA 0x2a67470
template<class ClassType>
FAutoArchiveClassContainer<ClassType>::FAutoArchiveClassContainer(
    ClassType& owner, const AutoVariableString& typeName, FGameSyncInterface* gameSyncManager)
    : FAutoArchiveClassContainerBase<ClassType>(owner, typeName, gameSyncManager) {}

// Linux XP2 RVA 0x2a67ec0
template<class ClassType>
const AutoVariableString* FAutoArchiveClassContainerBase<ClassType>::getVariableName(const FAutoVariableBase& var) const {
    auto pos = std::find(this->variables.begin(), this->variables.end(), &var);
    const size_t index = pos - this->variables.begin();
    AutoVariableNameMap* names = getNames();
    if (names) {
        AutoVariableNameMap::const_iterator it = names->find(index);
        if (it != names->end()) return &it->second;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a67f70
template<class ClassType>
void FAutoArchiveClassContainerBase<ClassType>::setVariableName(
    const FAutoVariableBase& var, const AutoVariableString& name) {
    AutoVariableNameMap* names = getNames();
    if (names) {
        const size_t index = std::distance(this->variables.begin(), std::find(this->variables.begin(), this->variables.end(), &var));
        AutoVariableNameMap::const_iterator it = names->find(index);
        if (it == names->end()) (*names)[index] = name;
    }
}

// Linux XP2 RVA 0x2a68060
template<class ClassType>
AutoVariableNameMap* FAutoArchiveClassContainerBase<ClassType>::getNames() const {
    static unsigned int sNameMapID = FAutoArchive_CreateClassNameMap();
    return FAutoArchive_GetClassNameMap(sNameMapID);
}

// Linux XP2 RVA 0x2a68030
template<class ClassType>
AutoVariableString FAutoArchiveClassContainer<ClassType>::debugDump(const FAutoVariableBase&) const {
    return AutoVariableString();
}

// Linux XP2 RVA 0x2a68040
template<class ClassType>
AutoVariableString FAutoArchiveClassContainer<ClassType>::stackTraceRemark(const FAutoVariableBase&) const {
    return AutoVariableString();
}

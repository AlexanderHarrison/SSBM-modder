typedef struct SubactionField {
    U8 bit_start;
    U8 bit_end;
    bool is_signed;
    Text name;
} SubactionField;

typedef struct Subaction {
    U8 opcode;
    U32 size;
    Text name;
    SubactionField *fields;
    size_t field_count;
} Subaction;

#define SUBACTION(title, opcode, size, name, ...) \
    static SubactionField SubactionField_##title[] = { __VA_ARGS__ };\
    static Subaction Subaction_##title = { opcode, size, NAME(name), SubactionField_##title, countof(SubactionField_##title) }

// 0x80005940
static Subaction Subaction_End = { 0, 1, NAME("End"), NULL, 0 };

// 0x8000594C
SUBACTION(SkipFrames, 0x1, 1, "Skip Frames",
    { 6, 32, false, NAME("Frames") },
);

// 0x80005994
SUBACTION(WaitForFrame, 0x2, 1, "Wait for Frame",
    { 6, 32, false, NAME("Frame") },
);

// 0x800059DC
SUBACTION(LoopStart, 0x3, 1, "Loop Start",
    { 6, 32, false, NAME("Iterations") },
);

// 0x80005A30
static Subaction Subaction_LoopEnd = { 0x4, 1, NAME("Loop End"), NULL, 0 };

// 0x80005A88
SUBACTION(SubroutineCall, 0x5, 1, "Subroutine Call",
    { 0, 32, false, NAME("Pointer") }, // TODO WTF!!! Isn't this where the opcode is stored???
);

// 0x80005AC4
static Subaction Subaction_SubroutineReturn = { 0x6, 1, NAME("Subroutine Return"), NULL, 0 };

// 0x80005AE4
SUBACTION(GoTo, 0x7, 1, "Go To",
    { 0, 32, false, NAME("Pointer") }, // TODO WTF!!! Isn't this where the opcode is stored???
);

// TODO: how is this different from Subaction_End?
// 0x80005B00
static Subaction Subaction_Finish = { 0x8, 1, NAME("Finish"), NULL, 0 };

// 0x80005B18
SUBACTION(BackgroundFlash, 0x9, 1, "Background Flash?",
    { 6, 14, false, NAME("unk1") },
    { 14, 32, false, NAME("unk2") },
);

// ftAction_80071028
SUBACTION(GFX, 0xA, 5, "GFX",
    { 6, 14, false, NAME("Bone ID") },
    { 14, 15, false, NAME("Use common bone ids (?)") },
    { 15, 16, false, NAME("Destroy on state change") },
    { 16, 17, false, NAME("Use some special bone") },
    { 32, 48, false, NAME("GFX ID") },
    { 48, 64, false, NAME("GFX variable") }, // purpose depends on the GFX id
    
    // These are in increments of 1/256 melee units
    { 64, 80, true, NAME("Offset X") },
    { 80, 96, true, NAME("Offset Y") },
    { 96, 112, true, NAME("Offset Z") },
    { 112, 128, false, NAME("Range X") },
    { 128, 144, false, NAME("Range Y") },
    { 144, 160, false, NAME("Range Z") },
);

// ftAction_8007121C
SUBACTION(CreateHitbox, 0xB, 5, "Create Hitbox",
    { 6, 9, false, NAME("Hitbox ID") },
    { 9, 12, false, NAME("Hitbox group (?)") },
    { 12, 13, false, NAME("Only hit grabbed fighter (?)") },
    { 13, 21, false, NAME("Bone ID") },
    { 21, 22, false, NAME("Use common bone IDs (?)") },
    { 22, 32, false, NAME("Damage") },
    { 32, 48, false, NAME("Size") },
    { 48, 64, true, NAME("Offset X") },
    { 64, 80, true, NAME("Offset Y") },
    { 80, 96, true, NAME("Offset Z") },
    { 96, 105, false, NAME("Knockback angle") },
    { 105, 114, false, NAME("Knockback growth") },
    { 114, 123, false, NAME("Weight-dependent set knockback") }, // kb base and kb growth are ignored if non-zero
    { 123, 124, false, NAME("Item hit interaction (?)") },
    { 124, 125, false, NAME("Ignore thrown fighters (?)") },
    { 125, 126, false, NAME("Ignore fighter scale (?)") },
    { 126, 127, false, NAME("Clank (?)") },
    { 127, 128, false, NAME("Rebound (?)") },
    { 128, 137, false, NAME("Base knockback") },

    // Normal, Fire, Electric, Slash, Coin, Ice, Sleep (103 Frames), Sleep (412 Frames), Grab, Grounded (97 Frames),
    // Cape, Empty, Disable, Darkness, Screw Attack, Poison Flower, Nothing (No Graphic)
    { 137, 142, false, NAME("Element") },
    { 142, 150, true, NAME("Shield damage") }, // TODO: is this actually signed?
    { 150, 153, false, NAME("Hit SFX severity") }, // Weak, medium, strong

    // None, NHit (Punch), MHit (Kick), SwdHit (Sword), SJP_Hit (Super Jump/Coin), MHit+Bat
    // Harisen (Fan), EleHit (Electric), FireHit (Fire), Nage_Kamu (Yoshi Chew), KameKr_Hit (Shell Hit),
    // GHit (Energy), Peach_Item (Pan, Club, Racket), IceHit (Bat)
    { 153, 158, false, NAME("Hit SFX") },
    { 158, 159, false, NAME("Hit grounded fighters") },
    { 159, 160, false, NAME("Hit airborne fighters") },
);

// ftAction_8007162C
SUBACTION(AdjustHitboxDamage, 0xC, 1, "Adjust Hitbox Damage",
    { 6, 9, false, NAME("Hitbox ID") },
    { 9, 32, false, NAME("Damage") },
);

// ftAction_8007169C
SUBACTION(AdjustHitboxSize, 0xD, 1, "Adjust Hitbox Size",
    { 6, 30, false, NAME("Hitbox ID") },
    { 30, 31, false, NAME("Type (?)") },
    { 31, 32, false, NAME("Value (?)") },
);

// ftAction_80071708
SUBACTION(AdjustHitboxInteraction, 0xE, 1, "Adjust Hitbox Interaction",
    { 6, 9, false, NAME("Hitbox ID") },
    { 9, 32, false, NAME("Size") },
);

// ftAction_80071784
SUBACTION(RemoveHitbox, 0xF, 1, "Remove Hitbox",
    { 6, 32, false, NAME("Hitbox ID") }
);

// ftAction_800717D8
static Subaction Subaction_RemoveAllHitboxes = { 0x10, 1, NAME("Remove All Hitboxes"), NULL, 0 };

// ftAction_80071B50
SUBACTION(PlaySFX, 0x11, 3, "Play SFX",
    { 6, 14, false, NAME("Behaviour (?)") },
    { 14, 32, false, NAME("Unknown (?)") },
    { 32, 64, false, NAME("SFX ID") },
    { 64, 72, false, NAME("Volume") },
    { 72, 80, false, NAME("Pan") },
);

// ftAction_80071CCC
SUBACTION(PlaySmashAttackSFX, 0x12, 1, "Play Smash Attack SFX",
    { 6, 32, false, NAME("Value (?)") }
);

// ftAction_80071820
SUBACTION(SetFlag, 0x13, 1, "Set Flag",
    { 6, 8, false, NAME("Flag") },
    { 8, 32, false, NAME("Value (?)") },
);

// ftAction_800718A4
SUBACTION(ReverseDirection, 0x14, 1, "Reverse Direction",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071908
SUBACTION(ThrowFlag1, 0x15, 1, "Set Throw Flag x10 at x2210",
    { 6, 32, false, NAME("Set 0x8 instead") },
);

// ftAction_8007192C
static Subaction Subaction_ThrowFlag2 = { 0x16, 1, NAME("Set Throw Flag x40 at x2210"), NULL, 0 };

// ftAction_80071950
static Subaction Subaction_StartIASA = { 0x17, 1, NAME("Start IASA"), NULL, 0 };

// ftAction_80071974
static Subaction Subaction_ThrowFlag3 = { 0x18, 1, NAME("Set Throw Flag x80 at x2210"), NULL, 0 };

// ftAction_80071998
SUBACTION(SetJumpState, 0x19, 1, "Jump State (?)",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071A14
SUBACTION(SetHurtboxState1, 0x1A, 1, "Set All Hurtbox States 1 (?)",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071A58
SUBACTION(SetHurtboxState2, 0x1B, 1, "Set All Hurtbox States 2 (?)",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071A58
SUBACTION(SetBoneState, 0x1C, 1, "Set Bone Hurtbox State (?)",
    { 6, 14, false, NAME("Bone ID") },
    { 14, 32, false, NAME("Value (?)") },
);

// ftAction_80071AE8
SUBACTION(EnableJabFollowup, 0x1D, 1, "Set Jab Followup (?)",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071B28
SUBACTION(SetRapidJabFlag, 0x1E, 1, "Set Rapid Jab Flag (?)",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071D40
SUBACTION(ChangeModelState, 0x1F, 1, "Change Model State (?)",
    { 6, 13, true, NAME("Arg 1 (?)") },
    { 13, 32, true, NAME("Arg 2 (?)") },
);

// ftAction_80071D94
static Subaction Subaction_ResetModelStates = { 0x20, 1, NAME("Reset Model State (?)"), NULL, 0 };

// ftAction_80071DCC
static Subaction Subaction_HideModels = { 0x21, 1, NAME("Hide Models (?)"), NULL, 0 };

// ftAction_80071E04
SUBACTION(Throw, 0x22, 3, "Throw",
    { 6, 9, false, NAME("Throw type (?)") },
    { 9, 32, false, NAME("Damage") },

    { 32, 41, false, NAME("Knockback angle") },
    { 41, 50, false, NAME("Knockback growth") },
    { 50, 59, false, NAME("Weight-dependent set knockback") }, // kb base and kb growth are ignored if non-zero
    
    { 64, 73, false, NAME("Base knockback") },

    // Normal, Fire, Electric, Slash, Coin, Ice, Sleep (103 Frames), Sleep (412 Frames), Grab, Grounded (97 Frames),
    // Cape, Empty, Disable, Darkness, Screw Attack, Poison Flower, Nothing (No Graphic)
    { 73, 77, false, NAME("Element") },
    { 77, 80, false, NAME("Hit SFX severity") }, // Weak, medium, strong

    // None, NHit (Punch), MHit (Kick), SwdHit (Sword), SJP_Hit (Super Jump/Coin), MHit+Bat
    // Harisen (Fan), EleHit (Electric), FireHit (Fire), Nage_Kamu (Yoshi Chew), KameKr_Hit (Shell Hit),
    // GHit (Energy), Peach_Item (Pan, Club, Racket), IceHit (Bat)
    { 80, 84, false, NAME("Hit SFX") },
);

// ftAction_80071F34
SUBACTION(SetHeldItemVisibility, 0x23, 1, "Set Held Item Visibility (?)",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071F78
SUBACTION(SetHeadItemInvisibility, 0x24, 1, "Set Head Item Visibility (?)",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071FA0
SUBACTION(SetCharacterInvisibility, 0x25, 1, "Set Character Visibility (?)",
    { 6, 32, false, NAME("Value (?)") },
);

// ftAction_80071FC8
SUBACTION(RandomSFX, 0x26, 7, "Play Random SFX (?)",
    { 6, 32, false, NAME("Unknown") },
    { 32, 64, false, NAME("SFX ID 1") },
    { 64, 96, false, NAME("SFX ID 2") },
    { 96, 128, false, NAME("SFX ID 3") },
    { 128, 160, false, NAME("SFX ID 4") },
    { 160, 192, false, NAME("SFX ID 5") },
    { 192, 224, false, NAME("SFX ID 6") },
);

// ftAction_80072320
SUBACTION(UnknownSFX, 0x27, 4, "Unknown SFX (?)",
    { 6, 8, false, NAME("Unk 1") },
    { 8, 16, false, NAME("Unk 2") },
    { 16, 24, false, NAME("Unk 3") },
    { 24, 32, false, NAME("Unk 4") },
    { 32, 64, false, NAME("SFX ID") },
    { 64, 96, false, NAME("Unk 5") },
    { 96, 104, false, NAME("Unk 6") },
    { 104, 112, false, NAME("Unk 7") },
    { 112, 120, false, NAME("Unk 8") },
    { 120, 128, false, NAME("Unk 9") },
);

// ftAction_800726F4
SUBACTION(AnimateTexture, 0x28, 1, "Animate Texture",
    { 6, 7, false, NAME("Animate two TOBJs") },
    { 7, 14, false, NAME("TOBJ idx 1") },
    { 14, 21, false, NAME("TOBJ idx 2") },
    { 21, 32, false, NAME("Frame") },
);

// ftAction_800727C8
SUBACTION(AnimateModel, 0x29, 1, "Animate Model (?)",
    { 6, 13, false, NAME("Part idx") },
    { 13, 20, false, NAME("Anim idx") },
    { 20, 32, false, NAME("Frame") },
);

// ftAction_80072894
SUBACTION(ChangeParasolItemState, 0x2A, 1, "Change Parasol Item State (?)",
    { 6, 19, false, NAME("Unk 1") },
    { 19, 32, false, NAME("Unk 2") },
);

// ftAction_800728F8
SUBACTION(Rumble1, 0x2B, 1, "Rumble 1 (?)",
    { 6, 7, false, NAME("Unk Flag") },
    { 7, 19, false, NAME("Unk 1") },
    { 19, 32, false, NAME("Unk 2") },
);

// ftAction_8007297C 
SUBACTION(Rumble2, 0x2C, 1, "Rumble 2 (?)",
    { 6, 32, false, NAME("Unknown") },
);

// ftAction_800729D4
SUBACTION(Sword, 0x2D, 1, "Unknown Sword (?)",
    { 6, 8, false, NAME("Flag") },
    { 8, 18, false, NAME("Unk 1") },
    { 18, 32, false, NAME("Unk 2") },
);

// ftAction_80072A5C
SUBACTION(StartColourAnimation, 0x2E, 1, "Start Colour Animation (?)",
    { 6, 14, false, NAME("Col anim idx (?)") },
    { 14, 32, false, NAME("Duration (?)") },
);

// ftAction_80072ABC
SUBACTION(RemoveColourAnimation, 0x2F, 1, "Colour Animation (?)",
    { 6, 14, false, NAME("Col anim idx (?)") },
);

// ftAction_80072B14
SUBACTION(SetShadowVisibility, 0x30, 1, "Set Shadow Visibility (?)",
    { 6, 32, false, NAME("Show (?)") },
);

// ftAction_80072B3C
SUBACTION(SetSwordTrail, 0x31, 1, "Set Sword Trail",
    { 6, 7, true, NAME("Beam sword (?)") },
    { 7, 32, true, NAME("Trail state (?)") }, // -1 for none?
);

// ftAction_80072B94
SUBACTION(SetBonePhysics, 0x32, 1, "Toggle Bone Physics",
    { 6, 32, false, NAME("Bone ID") },
);

// ftAction_80072BF4
SUBACTION(SelfDamage, 0x33, 1, "Self Damage",
    { 6, 32, true, NAME("Damage") },
);

// ftAction_80072C6C
SUBACTION(UnknownInverseKinematics, 0x34, 1, "Inverse Kinematics (?)",
    { 6, 32, false, NAME("Unk 1") },
);

// ftAction_80072CB0
SUBACTION(SetHasModelAddition, 0x35, 1, "Set Has Model Addition (?)",
    { 6, 32, false, NAME("Unk 1") },
);

// ftAction_80072CD8
SUBACTION(Footstep, 0x36, 3, "Footstep (?)",
    { 6, 32, false, NAME("Unk 1") },
    { 32, 64, false, NAME("SFX ID") },
    { 64, 80, false, NAME("Unk 2") },
    { 80, 88, false, NAME("Volume") },
    { 88, 96, false, NAME("Pan") },
);

// ftAction_80072E4C
SUBACTION(UnkSoundAndGFX, 0x37, 3, "Unknown Sound and GFX (?)",
    { 6, 32, false, NAME("GFX ID") },
    { 32, 64, false, NAME("SFX ID") },
    { 64, 80, false, NAME("Unk 1") },
    { 80, 88, false, NAME("Volume") },
    { 88, 96, false, NAME("Pan") },
);

// ftAction_80073008
SUBACTION(SmashAttackChargePoint, 0x38, 3, "Smash Attack Charge Point (?)",
    { 6, 8, false, NAME("Unk 1") },
    { 8, 16, false, NAME("Charge frames (?)") },
    { 16, 32, false, NAME("Charge rate (?)") },
    { 32, 40, false, NAME("Colour animation (?)") },
    { 40, 64, false, NAME("Unk 2") },
);

// ftAction_800730B8
SUBACTION(UnkSmashVibrate, 0x39, 1, "Unknown Smash Vibrate (?)",
    { 6, 7, false, NAME("Unk flag") },
    { 7, 15, false, NAME("Unk vibrate timer") },
);

// ftAction_80073118
SUBACTION(UnkWindGFX, 0x3A, 4, "Unknown Wind GFX (?)",
    { 6, 32, false, NAME("Unk 1") },
    { 32, 64, false, NAME("Unk 2") },
    { 64, 96, false, NAME("Unk 3") },
    { 96, 128, false, NAME("Unk 4") },
);

Subaction *subaction_lookup[] = {
    &Subaction_End,
    &Subaction_SkipFrames,
    &Subaction_WaitForFrame,
    &Subaction_LoopStart,
    &Subaction_LoopEnd,
    &Subaction_SubroutineCall,
    &Subaction_SubroutineReturn,
    &Subaction_GoTo,
    &Subaction_Finish,
    &Subaction_BackgroundFlash,
    &Subaction_GFX,
    &Subaction_CreateHitbox,
    &Subaction_AdjustHitboxDamage,
    &Subaction_AdjustHitboxSize,
    &Subaction_AdjustHitboxInteraction,
    &Subaction_RemoveHitbox,
    &Subaction_RemoveAllHitboxes,
    &Subaction_PlaySFX,
    &Subaction_PlaySmashAttackSFX,
    &Subaction_SetFlag,
    &Subaction_ReverseDirection,
    &Subaction_ThrowFlag1,
    &Subaction_ThrowFlag2,
    &Subaction_StartIASA,
    &Subaction_ThrowFlag3,
    &Subaction_SetJumpState,
    &Subaction_SetHurtboxState1,
    &Subaction_SetHurtboxState2,
    &Subaction_SetBoneState,
    &Subaction_EnableJabFollowup,
    &Subaction_SetRapidJabFlag,
    &Subaction_ChangeModelState,
    &Subaction_ResetModelStates,
    &Subaction_HideModels,
    &Subaction_Throw,
    &Subaction_SetHeldItemVisibility,
    &Subaction_SetHeadItemInvisibility,
    &Subaction_SetCharacterInvisibility,
    &Subaction_RandomSFX,
    &Subaction_UnknownSFX,
    &Subaction_AnimateTexture,
    &Subaction_AnimateModel,
    &Subaction_ChangeParasolItemState,
    &Subaction_Rumble1,
    &Subaction_Rumble2,
    &Subaction_Sword,
    &Subaction_StartColourAnimation,
    &Subaction_RemoveColourAnimation,
    &Subaction_SetShadowVisibility,
    &Subaction_SetSwordTrail,
    &Subaction_SetBonePhysics,
    &Subaction_SelfDamage,
    &Subaction_UnknownInverseKinematics,
    &Subaction_SetHasModelAddition,
    &Subaction_Footstep,
    &Subaction_UnkSoundAndGFX,
    &Subaction_SmashAttackChargePoint,
    &Subaction_UnkSmashVibrate,
    &Subaction_UnkWindGFX,
};

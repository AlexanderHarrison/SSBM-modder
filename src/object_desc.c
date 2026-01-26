typedef enum ObjKind {
    ObjKind_F32,
    ObjKind_I32,
    ObjKind_String,

    ObjKind_FighterData,
    ObjKind_FighterCommonAttributes,
    ObjKind_FighterActionTable,
    ObjKind_FighterAction,
    
    ObjKind_Count,
} ObjKind;

typedef struct ObjField {
    U32 offset;
    ObjKind kind;
    Text name;
} ObjField;

typedef struct Obj {
    ObjField *fields;
    size_t field_count;
    ObjKind kind;
    Text name;
} Obj;

#define FIELD(offset, kind, name) { offset, kind, { name, sizeof(name)-1 } }
#define OBJECT(title, name, ...) \
    static ObjField ObjField_##title[] = { __VA_ARGS__ };\
    static Obj Obj_##title = { ObjField_##title, countof(ObjField_##title), ObjKind_##title, { name, sizeof(name)-1 } }

OBJECT(FighterCommonAttributes, "Fighter Common Attributes",
    FIELD(0x00, ObjKind_F32, "Walk initial speed"                                   ),
    FIELD(0x04, ObjKind_F32, "Walk acceleration"                                    ),
    FIELD(0x08, ObjKind_F32, "Walk max speed"                                       ),
    FIELD(0x0C, ObjKind_F32, "Walk animation speed"                                 ),
    FIELD(0x10, ObjKind_F32, "Walk mid point"                                       ),
    FIELD(0x14, ObjKind_F32, "Walk fast speed"                                      ),
    FIELD(0x18, ObjKind_F32, "Friction"                                             ),
    FIELD(0x1C, ObjKind_F32, "Dash initial speed"                                   ),
    FIELD(0x20, ObjKind_F32, "Stop turn initial speed 1"                            ),
    FIELD(0x24, ObjKind_F32, "Stop turn initial speed 2"                            ),
    FIELD(0x28, ObjKind_F32, "Run initial speed"                                    ),
    FIELD(0x2C, ObjKind_F32, "Run animation speed"                                  ),
    FIELD(0x30, ObjKind_F32, "Dash lockout direction"                               ),
    FIELD(0x34, ObjKind_F32, "Dash duration"                                        ),
    FIELD(0x38, ObjKind_F32, "Jump squat"                                           ),
    FIELD(0x3C, ObjKind_F32, "Jump initial horizontal speed"                        ),
    FIELD(0x40, ObjKind_F32, "Fullhop initial vertical speed"                       ),
    FIELD(0x44, ObjKind_F32, "Jump retained ground momentum factor"                 ),
    FIELD(0x48, ObjKind_F32, "Jump max initial horizontal speed"                    ),
    FIELD(0x4C, ObjKind_F32, "Shorthop initial vertical speed"                      ),
    FIELD(0x50, ObjKind_F32, "Double jump horizontal speed factor"                  ),
    FIELD(0x54, ObjKind_F32, "Double jump vertical speed factor"                    ),
    FIELD(0x58, ObjKind_I32, "Jump count"                                           ),
    FIELD(0x5C, ObjKind_F32, "Fall gravity"                                         ),
    FIELD(0x60, ObjKind_F32, "Fall max downwards speed"                             ),
    FIELD(0x64, ObjKind_F32, "Drift adjustable acceleration"                        ),
    FIELD(0x68, ObjKind_F32, "Drift base acceleration"                              ),
    FIELD(0x6C, ObjKind_F32, "Drift max speed"                                      ),
    FIELD(0x70, ObjKind_F32, "Drift friction"                                       ),
    FIELD(0x74, ObjKind_F32, "Fastfall downwards speed"                             ),
    FIELD(0x78, ObjKind_F32, "Max air horizontal speed"                             ),
    FIELD(0x7C, ObjKind_F32, "Jab 2 input window"                                   ),
    FIELD(0x80, ObjKind_F32, "Jab 3 input window"                                   ),
    FIELD(0x84, ObjKind_F32, "Turn frames until direction change"                   ),
    FIELD(0x88, ObjKind_F32, "Weight"                                               ),
    FIELD(0x8C, ObjKind_F32, "Model scale"                                          ),
    FIELD(0x90, ObjKind_F32, "Shield max size"                                      ),
    FIELD(0x94, ObjKind_F32, "Shield break vertical speed"                          ),
    FIELD(0x98, ObjKind_I32, "Jab rapid input window"                               ),
    FIELD(0x9C, ObjKind_F32, "Clank animation speed factor"                         ),
    FIELD(0xA0, ObjKind_I32, "Disable rng water sprinkles on-hit gfx"               ),
    FIELD(0xA4, ObjKind_I32, "Unknown xA4"                                          ),
    FIELD(0xA8, ObjKind_F32, "Ledge jump horizontal speed"                          ),
    FIELD(0xAC, ObjKind_F32, "Ledge jump vertical speed"                            ),
    FIELD(0xB0, ObjKind_F32, "Item throw speed factor"                              ),
    FIELD(0xB4, ObjKind_F32, "Item damage factor"                                   ),
    FIELD(0xB8, ObjKind_F32, "Side B retained momentum factor"                      ),
    FIELD(0xBC, ObjKind_F32, "Yoshi Egg Size"                                       ),
    FIELD(0xC0, ObjKind_F32, "Yoshi Egg Hurtbox Z1"                                 ),
    FIELD(0xC4, ObjKind_F32, "Yoshi Egg Hurtbox Y1"                                 ),
    FIELD(0xC8, ObjKind_F32, "Yoshi Egg Hurtbox X1"                                 ),
    FIELD(0xCC, ObjKind_F32, "Yoshi Egg Hurtbox Z2"                                 ),
    FIELD(0xD0, ObjKind_F32, "Yoshi Egg Hurtbox Y2"                                 ),
    FIELD(0xD4, ObjKind_F32, "Yoshi Egg Hurtbox X2"                                 ),
    FIELD(0xD8, ObjKind_F32, "Yoshi Egg Hurtbox Size"                               ),
    FIELD(0xDC, ObjKind_F32, "Kirby Spit Star Size"                                 ),
    FIELD(0xE0, ObjKind_F32, "Kirby Spit Star Damage"                               ),
    FIELD(0xE4, ObjKind_F32, "Normal landing lag"                                   ),
    FIELD(0xE8, ObjKind_F32, "NAir landing lag"                                     ),
    FIELD(0xEC, ObjKind_F32, "FAir landing lag"                                     ),
    FIELD(0xF0, ObjKind_F32, "BAir landing lag"                                     ),
    FIELD(0xF4, ObjKind_F32, "UAir landing lag"                                     ),
    FIELD(0xF8, ObjKind_F32, "DAir landing lag"                                     ),
    FIELD(0xFC, ObjKind_F32, "Nametag height"                                       ),
    FIELD(0x100, ObjKind_F32, "Walltech X offset"                                    ),
    FIELD(0x104, ObjKind_F32, "Walljump horizontal speed"                            ),
    FIELD(0x108, ObjKind_F32, "Walljump vertical speed"                              ),
    FIELD(0x10C, ObjKind_F32, "Ceiling Tech horizontal speed"                        ),
    FIELD(0x110, ObjKind_F32, "Entry platform size"                                  ),
    FIELD(0x114, ObjKind_F32, "Bunny hood left X"                                    ),
    FIELD(0x118, ObjKind_F32, "Bunny hood left Y"                                    ),
    FIELD(0x11C, ObjKind_F32, "Bunny hood left Z"                                    ),
    FIELD(0x120, ObjKind_F32, "Bunny hood right X"                                   ),
    FIELD(0x124, ObjKind_F32, "Bunny hood right Y"                                   ),
    FIELD(0x128, ObjKind_F32, "Bunny hood right Z"                                   ),
    FIELD(0x12C, ObjKind_F32, "Bunny hood size"                                      ),
    FIELD(0x130, ObjKind_F32, "Flower X"                                             ),
    FIELD(0x134, ObjKind_F32, "Flower Y"                                             ),
    FIELD(0x138, ObjKind_F32, "Flower Z"                                             ),
    FIELD(0x13C, ObjKind_F32, "Flower size"                                          ),
    FIELD(0x140, ObjKind_F32, "Screw attack KB"                                      ),
    FIELD(0x144, ObjKind_F32, "Screw attack size"                                    ),

    // You need to have at least this speed into the wall to allow a walljump.
    // I believe you can lose speed after and still walljump, you just need to hit this condition at some point. Weird.
    FIELD(0x148, ObjKind_F32, "Walljump min horizontal speed into wall"              ),
    FIELD(0x14C, ObjKind_F32, "Freezie frozen size"                                  ),
    FIELD(0x150, ObjKind_F32, "Freezie frozen X offset"                              ),
    FIELD(0x154, ObjKind_F32, "Freezie frozen Y speed"                               ),
    FIELD(0x158, ObjKind_F32, "Freezie escape Y speed"                               ),
    FIELD(0x15C, ObjKind_F32, "Freezie escape max X speed"                           ),
    FIELD(0x160, ObjKind_F32, "Respawn platform size"                                ),
    FIELD(0x164, ObjKind_F32, "Warp start hitbox size"                               ),
    FIELD(0x168, ObjKind_F32, "Unk 0x168"                                            ),
    FIELD(0x16C, ObjKind_I32, "Camera zoom target bone"                              ),
    FIELD(0x170, ObjKind_F32, "Magnified X Sway"                                     ),
    FIELD(0x174, ObjKind_F32, "Magnified Y Sway"                                     ),
    FIELD(0x178, ObjKind_F32, "Magnified Z Sway"                                     ),
    FIELD(0x17C, ObjKind_F32, "Footstool Y offset"                                   ),
    
    // TODO: turn into flags
    FIELD(0x180, ObjKind_I32, "Weight independent throw flags"                       ),
);

OBJECT(FighterAction, "Fighter Action",
    FIELD(0x00, ObjKind_String, "Action Name"),
);

OBJECT(FighterData, "Fighter Data",
    FIELD(0x00, ObjKind_FighterCommonAttributes, "Common Attributes"),
    FIELD(0x0C, ObjKind_FighterActionTable, "Actions"),
    // FIELD(0x14, ObjKind_ActionTable, "Demo Actions"),
);

Obj *obj_struct_from_kind[ObjKind_Count] = {
    NULL, // ObjKind_F32,
    NULL, // ObjKind_I32,
    NULL, // ObjKind_String,

    &Obj_FighterData,
    &Obj_FighterCommonAttributes,
    NULL, // FighterActionTable
    &Obj_FighterAction,
};


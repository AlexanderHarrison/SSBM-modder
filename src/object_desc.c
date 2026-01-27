#define NAME(S) { S, sizeof(S)-1 }

// Maybe modify and populate should be merged into an iterator?

typedef void (*ModifyFn)(Ctx *ctx, UIR_Rect *v, DatObject *, Text name);

static void modify_f32                 (Ctx *, UIR_Rect *, DatObject *, Text);
static void modify_i32                 (Ctx *, UIR_Rect *, DatObject *, Text);
static void modify_hex32               (Ctx *, UIR_Rect *, DatObject *, Text);
static void modify_string              (Ctx *, UIR_Rect *, DatObject *, Text);
static void modify_fields              (Ctx *, UIR_Rect *, DatObject *, Text);
static void modify_fighter_action_table(Ctx *, UIR_Rect *, DatObject *, Text);
static void modify_fighter_subactions  (Ctx *, UIR_Rect *, DatObject *, Text);

typedef void (*PopulateFn)(DatObject *, Type *);

static void populate_fighter_action_table(DatObject *, Type *);

typedef struct Field {
    U32 offset;
    bool is_ptr;
    Type *type;
    Text name;
} Field;

struct Type {
    Field *fields;
    size_t field_count;
    U32 size; // zero = variable size
    Text name;
    ModifyFn modify_fn;
    PopulateFn populate_fn;
};

static Type Type_F32 = {
    .size = 4,
    .name = NAME("float"),
    .modify_fn = modify_f32,
};

static Type Type_I32 = {
    .size = 4,
    .name = NAME("int"),
    .modify_fn = modify_i32,
};

static Type Type_Hex32 = {
    .size = 4,
    .name = NAME("hex"),
    .modify_fn = modify_hex32,
};

// This isn't considered a pointer object so we can edit it inline.
static Type Type_String = {
    .size = 4,
    .name = NAME("String"),
    .modify_fn = modify_string,
};

#define FIELD(offset, type, name) { offset, false, type, NAME(name) }
#define FIELD_PTR(offset, type, name) { offset, true, type, NAME(name) }
#define TYPE(title, size, name, ...) \
    static Field Field_##title[] = { __VA_ARGS__ };\
    static Type Type_##title = { Field_##title, countof(Field_##title), size, NAME(name), modify_fields, NULL }

TYPE(FighterCommonAttributes, 0x184, "Fighter Common Attributes",
    FIELD(0x00, &Type_F32, "Walk initial speed"),
    FIELD(0x04, &Type_F32, "Walk acceleration"),
    FIELD(0x08, &Type_F32, "Walk max speed"),
    FIELD(0x0C, &Type_F32, "Walk animation speed"),
    FIELD(0x10, &Type_F32, "Walk mid point"),
    FIELD(0x14, &Type_F32, "Walk fast speed"),
    FIELD(0x18, &Type_F32, "Friction"),
    FIELD(0x1C, &Type_F32, "Dash initial speed"),
    FIELD(0x20, &Type_F32, "Stop turn initial speed 1"),
    FIELD(0x24, &Type_F32, "Stop turn initial speed 2"),
    FIELD(0x28, &Type_F32, "Run initial speed"),
    FIELD(0x2C, &Type_F32, "Run animation speed"),
    FIELD(0x30, &Type_F32, "Dash lockout direction"),
    FIELD(0x34, &Type_F32, "Dash duration"),
    FIELD(0x38, &Type_F32, "Jump squat"),
    FIELD(0x3C, &Type_F32, "Jump initial horizontal speed"),
    FIELD(0x40, &Type_F32, "Fullhop initial vertical speed"),
    FIELD(0x44, &Type_F32, "Jump retained ground momentum factor"),
    FIELD(0x48, &Type_F32, "Jump max initial horizontal speed"),
    FIELD(0x4C, &Type_F32, "Shorthop initial vertical speed"),
    FIELD(0x50, &Type_F32, "Double jump horizontal speed factor"),
    FIELD(0x54, &Type_F32, "Double jump vertical speed factor"),
    FIELD(0x58, &Type_I32, "Jump count"),
    FIELD(0x5C, &Type_F32, "Fall gravity"),
    FIELD(0x60, &Type_F32, "Fall max downwards speed"),
    FIELD(0x64, &Type_F32, "Drift adjustable acceleration"),
    FIELD(0x68, &Type_F32, "Drift base acceleration"),
    FIELD(0x6C, &Type_F32, "Drift max speed"),
    FIELD(0x70, &Type_F32, "Drift friction"),
    FIELD(0x74, &Type_F32, "Fastfall downwards speed"),
    FIELD(0x78, &Type_F32, "Max air horizontal speed"),
    FIELD(0x7C, &Type_F32, "Jab 2 input window"),
    FIELD(0x80, &Type_F32, "Jab 3 input window"),
    FIELD(0x84, &Type_F32, "Turn frames until direction change"),
    FIELD(0x88, &Type_F32, "Weight"),
    FIELD(0x8C, &Type_F32, "Model scale"),
    FIELD(0x90, &Type_F32, "Shield max size"),
    FIELD(0x94, &Type_F32, "Shield break vertical speed"),
    FIELD(0x98, &Type_I32, "Jab rapid input window"),
    FIELD(0x9C, &Type_F32, "Clank animation speed factor"),
    FIELD(0xA0, &Type_I32, "Disable rng water sprinkles on-hit gfx"),
    FIELD(0xA4, &Type_I32, "Unknown xA4"),
    FIELD(0xA8, &Type_F32, "Ledge jump horizontal speed"),
    FIELD(0xAC, &Type_F32, "Ledge jump vertical speed"),
    FIELD(0xB0, &Type_F32, "Item throw speed factor"),
    FIELD(0xB4, &Type_F32, "Item damage factor"),
    FIELD(0xB8, &Type_F32, "Side B retained momentum factor"),
    FIELD(0xBC, &Type_F32, "Yoshi egg Size"),
    FIELD(0xC0, &Type_F32, "Yoshi egg hurtbox Z1"),
    FIELD(0xC4, &Type_F32, "Yoshi egg hurtbox Y1"),
    FIELD(0xC8, &Type_F32, "Yoshi egg hurtbox X1"),
    FIELD(0xCC, &Type_F32, "Yoshi egg hurtbox Z2"),
    FIELD(0xD0, &Type_F32, "Yoshi egg hurtbox Y2"),
    FIELD(0xD4, &Type_F32, "Yoshi egg hurtbox X2"),
    FIELD(0xD8, &Type_F32, "Yoshi egg hurtbox size"),
    FIELD(0xDC, &Type_F32, "Kirby spit star size"),
    FIELD(0xE0, &Type_F32, "Kirby spit star damage"),
    FIELD(0xE4, &Type_F32, "Normal landing lag"),
    FIELD(0xE8, &Type_F32, "NAir landing lag"),
    FIELD(0xEC, &Type_F32, "FAir landing lag"),
    FIELD(0xF0, &Type_F32, "BAir landing lag"),
    FIELD(0xF4, &Type_F32, "UAir landing lag"),
    FIELD(0xF8, &Type_F32, "DAir landing lag"),
    FIELD(0xFC, &Type_F32, "Nametag height"),
    FIELD(0x100, &Type_F32, "Walltech X offset"),
    FIELD(0x104, &Type_F32, "Walljump horizontal speed"),
    FIELD(0x108, &Type_F32, "Walljump vertical speed"),
    FIELD(0x10C, &Type_F32, "Ceiling tech horizontal speed"),
    FIELD(0x110, &Type_F32, "Entry platform size"),
    FIELD(0x114, &Type_F32, "Bunny hood left X"),
    FIELD(0x118, &Type_F32, "Bunny hood left Y"),
    FIELD(0x11C, &Type_F32, "Bunny hood left Z"),
    FIELD(0x120, &Type_F32, "Bunny hood right X"),
    FIELD(0x124, &Type_F32, "Bunny hood right Y"),
    FIELD(0x128, &Type_F32, "Bunny hood right Z"),
    FIELD(0x12C, &Type_F32, "Bunny hood size"),
    FIELD(0x130, &Type_F32, "Flower X"),
    FIELD(0x134, &Type_F32, "Flower Y"),
    FIELD(0x138, &Type_F32, "Flower Z"),
    FIELD(0x13C, &Type_F32, "Flower size"),
    FIELD(0x140, &Type_F32, "Screw attack KB"),
    FIELD(0x144, &Type_F32, "Screw attack size"),

    // You need to have at least this speed into the wall to allow a walljump.
    // I believe you can lose speed after and still walljump, you just need to hit this condition at some point. Weird.
    FIELD(0x148, &Type_F32, "Walljump min horizontal speed into wall"),

    FIELD(0x14C, &Type_F32, "Freezie frozen size"),
    FIELD(0x150, &Type_F32, "Freezie frozen X offset"),
    FIELD(0x154, &Type_F32, "Freezie frozen Y speed"),
    FIELD(0x158, &Type_F32, "Freezie escape Y speed"),
    FIELD(0x15C, &Type_F32, "Freezie escape max X speed"),
    FIELD(0x160, &Type_F32, "Respawn platform size"),
    FIELD(0x164, &Type_F32, "Warp start hitbox size"),
    FIELD(0x168, &Type_F32, "Unk 0x168"),
    FIELD(0x16C, &Type_I32, "Camera zoom target bone"),
    FIELD(0x170, &Type_F32, "Magnified X sway"),
    FIELD(0x174, &Type_F32, "Magnified Y sway"),
    FIELD(0x178, &Type_F32, "Magnified Z sway"),
    FIELD(0x17C, &Type_F32, "Footstool Y offset"),
    
    // TODO: turn into flags
    FIELD(0x180, &Type_I32, "Weight independent throw flags"),
);

static Type Type_FighterSubactions = {
    .name = NAME("Fighter Subactions"),
    .modify_fn = modify_fighter_subactions,
};

TYPE(FighterAction, 0x18, "Fighter Action",
    FIELD(0x00, &Type_String, "Action name"),
    FIELD(0x04, &Type_I32, "Animation offset"),
    FIELD(0x08, &Type_I32, "Animation size"),
    FIELD_PTR(0x0C, &Type_FighterSubactions, "Subactions"),
    FIELD(0x10, &Type_Hex32, "Flags"),
    // FIELD(0x14, &Type_I32, "Unknown"),
);

static Type Type_FighterActionTable = {
    .name = NAME("Fighter Action Table"),
    .modify_fn = modify_fighter_action_table,
    .populate_fn = populate_fighter_action_table,
};

TYPE(FighterData, 0x60, "Fighter Data",
    FIELD_PTR(0x00, &Type_FighterCommonAttributes, "Common Attributes"),
    FIELD_PTR(0x0C, &Type_FighterActionTable, "Actions"),
    // FIELD(0x14, Type_ActionTable, "Demo Actions"),
);

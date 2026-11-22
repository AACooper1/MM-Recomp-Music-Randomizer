#include "util/globals.h"

extern Logger logger;

RECOMP_IMPORT(".", int check_seed_exists(unsigned char* savePath));

#define OPTIONS_MAX 64

RECOMP_IMPORT(".", void music_rando_begin_randomization());
typedef enum {
    OPTION_RADIO,
    OPTION_BOOL
} MusicRando_OptionType;

typedef struct StartMenu_Option_t {
    const char* name;
    const char** options;
    int num_options;
    int default_value;
    unsigned long* config_value;
} StartMenu_Option;

typedef struct MusicRando_SeedSettings_t {
    unsigned long randomization_off;
    unsigned long track_types;
    // unsigned long disable_randomize_suns_song;
} MusicRando_SeedSettings;

typedef struct StartMenu_Option_Element_t {
    RecompuiResource container;
    RecompuiResource label;
    RecompuiResource radio;

    StartMenu_Option* option;
} StartMenu_Option_Element;

typedef struct StartMenu_t {
    RecompuiContext context;
    RecompuiResource root;
    RecompuiResource container;
    
    RecompuiResource header;
    RecompuiResource header_label;

    RecompuiResource body;
    StartMenu_Option_Element options[OPTIONS_MAX];

    RecompuiResource footer;
    RecompuiResource start_button;
    RecompuiResource music_menu_button;

    RecompuiColor bg_color;
    RecompuiColor modal_color;
    RecompuiColor border_color;

    bool ready;
    bool shown;
} StartMenu;

GameState* gState;
bool game_started;

bool musicMenuRequested;
bool musicMenuReady;
bool musicMenuShown;

extern bool randomization_complete;

extern bool is_existing_seed;

extern MusicRando_SeedSettings seedSettings;

// MM Functions
extern void ConsoleLogo_Main(GameState* thisx);
extern void ConsoleLogo_Destroy(GameState* thisx);

// Other music rando functions
extern void music_rando_update_db();
extern RecompuiContext musicMenuContext;

// start_menu.c functions

void music_rando_startup_menu_main();
void start_button_pressed(RecompuiResource resource, const RecompuiEventData* event, void* userdata);
void open_music_menu(RecompuiResource resource, const RecompuiEventData* event, void* userdata);
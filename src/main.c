#include "port.h"
#ifdef ZT_R505_CAMPAIGNS
#include "../new/campaign/zt_campaign_select.h"
#include "bzt/bzt_native.h"
#include "bzt/bzt_frontend_runtime.h"
#endif
#ifdef ZT_R393_LAUNCH
#include "../new/multiplayer/zt_mp_launch.h"
#endif
#ifdef ZT_R321_CRASH
#include "native_crash_r321.h"
#endif
#include "rom_discovery.h"
#include "native_original_startup.h"
#include "boot_stage2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(const char *name) {
    fprintf(stderr, 
#if defined(ZT_R393_LAUNCH)
                    "Zero Tolerance RE #19 R568 host-driven multiplayer (experimental)\n"
#elif defined(ZT_R313_RELEASE)
                    "Zero Tolerance RE #13 native Linux port, R371\n"
#elif defined(ZT_R312_CANDIDATE)
                    "Zero Tolerance RE #12 native Linux port, R312 experimental\n"
#elif defined(ZT_R311_CANDIDATE)
                    "Zero Tolerance RE #12 native Linux port, R311 experimental\n"
#else
                    "Zero Tolerance RE #11 native Linux port, R301\n"
#endif
            "Usage: %s [--version] [--campaign zero|beyond] [--beyond-probe] [--rom ORIGINAL.bin] [--world 0..2] [--level 0..15] [--dump-grid] [--gui] [--play] [--debug-init] [--dump-menu-frame PATH.ppm] [--preview-menu] [--interactive-character-select]\n"
            "Without --rom, auto-detects the exact retail ROM beside the executable\nby its 2 MiB size and SHA-256, regardless of filename.\n",
            name);
}

static int parse_number(const char *s, unsigned max_value, unsigned *out) {
    char *end = NULL;
    unsigned long v;
    /* The CLI describes decimal level numbers. C's base-0 parsing treats
     * "08"/"09" as invalid octal and accepts "-0". Decimal is the default;
     * retain the existing explicit 0x hexadecimal notation. */
    if (!s || s[0] < '0' || s[0] > '9') return -1;
    v = strtoul(s, &end, s[0]=='0' && (s[1]=='x' || s[1]=='X') ? 16 : 10);
    if (!end || *end != '\0' || v > max_value) return -1;
    *out = (unsigned)v;
    return 0;
}
static int zt_main(int argc, char **argv) {
    ZTNativePort *p;
    const char *rom = NULL;
    const char *dump_menu_frame = NULL;
    int preview_menu = 0, interactive_character_select = 0;
    char auto_rom[4096];
#ifdef ZT_R505_CAMPAIGNS
    int campaign=0,beyond_probe=0;
#endif
    unsigned world = 0u, level = 0u;
    int dump = 0, gui = 0, play = 0, debug_init = 0, ret = 0;
#ifdef ZT_R321_CRASH
    zt_crash_init("R568");
#endif
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--version") == 0) { 
#if defined(ZT_R393_LAUNCH)
            puts("Zero Tolerance RE #19 R568 host-driven multiplayer (experimental)");
#elif defined(ZT_R313_RELEASE)
            puts("Zero Tolerance RE #13 R371");
#elif defined(ZT_R312_CANDIDATE)
            puts("Zero Tolerance RE #12 R312 experimental");
#elif defined(ZT_R311_CANDIDATE)
            puts("Zero Tolerance RE #12 R311 experimental");
#else
            puts("Zero Tolerance RE #11 R301");
#endif
             return 0; }
#ifdef ZT_R505_CAMPAIGNS
        else if (strcmp(argv[i],"--beyond-probe")==0) {campaign=2;beyond_probe=1;}
        else if (strcmp(argv[i],"--campaign")==0 && i+1<argc) {
            const char *choice=argv[++i];
            if(!strcmp(choice,"zero"))campaign=1;
            else if(!strcmp(choice,"beyond"))campaign=2;
            else {usage(argv[0]);return 2;}
        }
#endif
        else if (strcmp(argv[i], "--rom") == 0 && i+1 < argc) rom = argv[++i];
        else if (strcmp(argv[i], "--world") == 0 && i+1 < argc &&
                 parse_number(argv[++i], 2u, &world) == 0) { debug_init = 1; }
        else if (strcmp(argv[i], "--level") == 0 && i+1 < argc &&
                 parse_number(argv[++i], 15u, &level) == 0) { debug_init = 1; }
        else if (strcmp(argv[i], "--dump-grid") == 0) { dump = 1; debug_init = 1; }
        else if (strcmp(argv[i], "--gui") == 0) { gui = 1; debug_init = 1; }
        else if (strcmp(argv[i], "--play") == 0) { play = 1; debug_init = 1; }
        else if (strcmp(argv[i], "--debug-init") == 0) debug_init = 1;
        else if (strcmp(argv[i], "--dump-menu-frame") == 0 && i+1 < argc)
            dump_menu_frame = argv[++i];
        else if (strcmp(argv[i], "--preview-menu") == 0) preview_menu = 1;
        else if (strcmp(argv[i], "--interactive-character-select") == 0) interactive_character_select = 1;
        else { usage(argv[0]); return 2; }
    }
#ifdef ZT_R321_CRASH
    zt_crash_sample(1,0,0,0,0);
#endif
#ifdef ZT_R505_CAMPAIGNS
    if(argc==1){
        int choice=zt_campaign_select();
        if(choice==0)return 0;
        if(choice<0){fprintf(stderr,"Cannot open campaign selector; retaining the original headless Zero Tolerance launch.\n");choice=1;}
        campaign=choice;
    }
    if(!campaign&&rom&&bzt_identify_file(rom))campaign=2;
    if(campaign==2){
        char status[256];
        if(!rom&&bzt_find_rom(auto_rom,sizeof auto_rom))rom=auto_rom;
        if(!rom){fprintf(stderr,"Beyond Zero Tolerance ROM not found beside executable.\n");return 4;}
        if(bzt_probe(rom,status,sizeof status)){fprintf(stderr,"%s\n",status);return 4;}
        fprintf(stderr,"%s\n",status);
        if(beyond_probe)return 0;
        if(debug_init||interactive_character_select){fprintf(stderr,"Beyond gameplay and character selection are not reconstructed.\n");return 9;}
        if(dump_menu_frame)return bzt_frontend_dump(rom,dump_menu_frame)?7:0;
        return bzt_frontend_run_window(rom)?7:0;
    }
#endif
    if (!rom) {
        int located = zt_rom_find_next_to_executable(auto_rom, sizeof(auto_rom));
        if (located != 1) {
            fprintf(stderr, located == 0
                    ? "No matching 1994 retail ROM found beside this executable.\n"
                    : "Unable to inspect executable directory for a retail ROM.\n");
            fprintf(stderr, "Place your original 2 MiB ROM next to the actual "
                    "zt_pc / zt_pc_clang binary,\nor supply --rom /path/to/your/ROM.\n"
                    "Required SHA-256: %s\n", ZT_RETAIL_SHA256);
            return 4;
        }
        rom = auto_rom;
        printf("Auto-detected original retail ROM: %s\n", rom);
        (void)fflush(stdout);
    }
    p = (ZTNativePort *)calloc(1u, sizeof(*p));
    if (!p) return 3;
    ret = zt_port_load_rom(p, rom);
    if (ret) { free(p); return 4; }
#if defined(ZT_R393_LAUNCH) && !defined(ZT_R401_IN_PROCESS)
    if(!zt_mp_launch_set_rom(rom))fprintf(stderr,"Multiplayer ROM path unavailable\n");
#endif
    /* Normal launch must take the original cartridge's title/menu path.
     * The source is incomplete: stop at the first unrecovered 68000 call,
     * instead of initializing an arbitrary map and returning success. */
    if (!debug_init && !dump_menu_frame && !preview_menu && !interactive_character_select) {
#ifdef ZT_R321_CRASH
        zt_crash_sample(2,0,0,0,0);
#endif
        ret = zt_port_original_frontend(p);
#ifdef ZT_R321_CRASH
        zt_crash_event(ret?"frontend_error":"frontend_closed");
#endif
        zt_port_free(p);free(p);
        return ret ? 7 : 0;
    }
    if (!debug_init) {
        ZTNativeOriginalStartup state;
        /* Original $BF2 VDP register tables run in the earlier cartridge
         * boot path. Stage that exact recovered fragment before $29DA;
         * this does NOT imply the remaining original boot is complete. */
        int vdp_boot=zt_vdp_init_bf2(p->native.rom,p->native.rom_len,&p->bus);
        int pad_detect = vdp_boot==0 ? zt_port_joypad_detect(p) : -1;
        int boot = vdp_boot==0 && pad_detect==0 ? zt_native_original_title_graphics_with_audio(
            &p->bus, &p->z80_commands, &state) : -1;
        fprintf(stderr, "ROM SHA-256: %s (exact retail match)\n", ZT_RETAIL_SHA256);
        if (boot == -2)
            fprintf(stderr, "ORIGINAL MAIN MENU NOT YET RUNNABLE: "
                            "unimplemented original callback 0x%06X.\n"
                            "R147: original menu sound/32-frame selection animation now uses native C adapters.\n"
                            "Authentic power-on title/menu and native gameplay scheduler remain unfinished.\n"
                            "This is a native C development build, not the "
                            "playable game. No substitute PC menu is used.\n",
                    state.blocked_pc);
        else if (boot==-4)
            fprintf(stderr, "Original character-selection graphics and per-frame native input are available in development mode.\n"
                            "Original POWER-ON title, New Game/Options and gameplay remain unfinished.\n");
        else
            fprintf(stderr, "Original title/menu startup incomplete "
                            "(status %d).\n", boot);
        if(dump_menu_frame && zt_native_menu_vdp_save_ppm(
                 &p->native.menu_vdp,dump_menu_frame,320u,224u)!=0){
            fprintf(stderr,"Unable to write ROM-derived VDP snapshot: %s\n",dump_menu_frame);
            zt_port_free(p);free(p);return 8;
        }
        if(dump_menu_frame)
            fprintf(stderr,"Wrote incomplete original-menu VDP frame to %s\n",dump_menu_frame);
        if(interactive_character_select && (boot!=-4 ||
             zt_port_character_select_dev(p,&state)!=0)){
            fprintf(stderr,"Interactive character-selection dev view not available.\n");
            zt_port_free(p);free(p);return 6;
        }
        if(preview_menu && zt_port_menu_preview(p)!=0){
            zt_port_free(p);free(p);return 6;
        }
        zt_port_free(p); free(p);
        return (dump_menu_frame||preview_menu||interactive_character_select)?0:7;
    }
    ret = zt_port_load_level(p, world, level);
    if (ret) {
        fprintf(stderr, "Level reconstruction failed: %d\n", ret);
        zt_port_free(p); free(p); return 5;
    }
    printf("ROM SHA-256: %s (exact retail match)\n", ZT_RETAIL_SHA256);
    printf("Native C recovered subset: world=%u level=%u selector=0x%02X\n",
           world, level, p->level.selector);
    printf("Reconstructed map: 32x32, copied=%zu bytes, grid=0x%06X\n",
           p->level.bytes_copied, p->grid.grid_address);
    printf("Reconstructed spawn: cell=%u, x=0x%04X y=0x%04X, found=%u\n",
           p->spawn.tile_index, p->spawn.world_x, p->spawn.world_y,
           (unsigned)p->spawn.found);
    printf("Unsupported hardware reads=%u writes=%u\n",
           p->native.unsupported_reads, p->native.unsupported_writes);
    puts("STATUS: native asset/level initialization vertical slice; NOT playable.");
    if (dump) zt_port_dump_map(p);
    if (play) { if (zt_port_play(p) != 0) ret = 6; }
    else if (gui && zt_port_gui(p) != 0) ret = 6;
    zt_port_free(p);
    free(p);
    return ret;
}

int main(int argc,char **argv){
#if defined(ZT_R400_INTEGRATED) && !defined(ZT_R401_IN_PROCESS)
    /* Isolate the native runtime from the parked single-player host. */
    if(argc>1 && strcmp(argv[1],"--multiplayer-runtime")==0)
        return zt_mp_runtime_main(argc-1,argv+1);
#endif
#ifdef ZT_R321_CRASH
    /* Version queries retain normal CLI behavior without a supervisor. */
    if(!(argc==2&&strcmp(argv[1],"--version")==0)){
        int supervised=zt_crash_supervise();if(supervised>=0)return supervised;
    }
#endif
    int status=zt_main(argc,argv);
#ifdef ZT_R321_CRASH
    zt_crash_finish(status);
#endif
    return status;
}
